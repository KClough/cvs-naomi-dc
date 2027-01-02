/*
 * movelist.c  The move list on a handheld's second screen: what it shows, its display and its touch
 *
 * The game's thread only looks at the fight now and then and, when something the list shows has changed, wakes a
 * low-priority thread, which draws the page into memory and copies it to the display. That thread sleeps otherwise.
 * The display is a plain DRM buffer on SDL's own device (the DRM master): no GPU work and no waiting for a picture.
 *
 * CVSPRO_LIST_DISPLAY (a connector, "DSI-1") turns it on; its pictures are read from the game once, as it starts;
 * CVSPRO_LIST_SHOT=<path>: each page drawn is saved there as a PPM, for tests.
 */
#if defined(__linux__) && defined(CVSPRO_SDL3) && defined(CVSPRO_OSC)
#define _GNU_SOURCE
#include "sdl_front.h"

#include <dirent.h>
#include <drm/drm.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_mode.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/eventfd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "input_sdl.h"
#include "movelist.h"
#include "naomi_host.h"

enum { SW = 1024, SH = 768 };

static struct {
    int on, fd, wake, touch, stop;
    uint32_t crtc, connector, handle, fb, pitch;
    struct drm_mode_modeinfo mode;
    uint8_t* screen;
    size_t size;
    int min_x, max_x, min_y, max_y;
    int at_x, at_y;                         /* where the last touch was */
    uint32_t* px;
    SDL_Thread* thread;
    SDL_Mutex* lock;
    MOVELIST_STATE now;     /* under the lock */
} list = { .fd = -1, .wake = -1, .touch = -1, .max_x = 1, .max_y = 1 };

static int drm(unsigned long request, void* arg) {
    int r;
    do {
        r = ioctl(list.fd, request, arg);
    } while (r == -1 && (errno == EINTR || errno == EAGAIN));
    return r;
}

/* the DSI connector named, its preferred mode, and its CRTC: the one it has, else one no other connector uses */
static int find_output(const char* name) {
    enum { MAX = 16 };
    uint32_t connectors[MAX], crtcs[MAX], encoders[MAX], used = 0;
    struct drm_mode_card_res res = { 0 };
    struct drm_mode_modeinfo modes[MAX];
    unsigned i, j, k, m, encoder_count = 0;
    if (drm(DRM_IOCTL_MODE_GETRESOURCES, &res) || res.count_connectors > MAX || res.count_crtcs > MAX) {
        return 0;
    }
    res.connector_id_ptr = (uintptr_t)connectors, res.crtc_id_ptr = (uintptr_t)crtcs;
    res.count_fbs = res.count_encoders = 0;
    if (drm(DRM_IOCTL_MODE_GETRESOURCES, &res)) {
        return 0;
    }
    for (i = 0; i < res.count_connectors; i++) {
        struct drm_mode_get_connector c = { .connector_id = connectors[i] };
        struct drm_mode_get_encoder e = { 0 };
        uint32_t crtc;
        char is[16] = "";
        if (drm(DRM_IOCTL_MODE_GETCONNECTOR, &c)) {
            continue;
        }
        if (c.connector_type == DRM_MODE_CONNECTOR_DSI) {
            snprintf(is, sizeof is, "DSI-%u", c.connector_type_id);
        }
        e.encoder_id = c.encoder_id;
        crtc = c.encoder_id && !drm(DRM_IOCTL_MODE_GETENCODER, &e) ? e.crtc_id : 0;
        if (strcmp(is, name) != 0) {
            for (k = 0; k < res.count_crtcs; k++) {
                used |= crtc && crtcs[k] == crtc ? 1u << k : 0;
            }
            continue;
        }
        if (!c.count_modes || c.count_modes > MAX || c.count_encoders > MAX) {
            return 0;
        }
        c.modes_ptr = (uintptr_t)modes, c.encoders_ptr = (uintptr_t)encoders, c.count_props = 0;
        if (drm(DRM_IOCTL_MODE_GETCONNECTOR, &c) || c.connection != 1 || !c.count_modes) {
            return 0;
        }
        list.connector = connectors[i], list.crtc = crtc, encoder_count = c.count_encoders;
        list.mode = modes[0];
        for (m = 0; m < c.count_modes; m++) {
            if (modes[m].type & DRM_MODE_TYPE_PREFERRED) {
                list.mode = modes[m];
                break;
            }
        }
    }
    for (k = 0; k < encoder_count && !list.crtc; k++) {
        struct drm_mode_get_encoder e = { .encoder_id = encoders[k] };
        if (drm(DRM_IOCTL_MODE_GETENCODER, &e)) {
            continue;
        }
        for (j = 0; j < res.count_crtcs && !list.crtc; j++) {
            if ((e.possible_crtcs >> j & 1) && !(used >> j & 1)) {
                list.crtc = crtcs[j];
            }
        }
    }
    return list.connector && list.crtc;
}

static const char* open_screen(void) {
    struct drm_mode_create_dumb create = { .width = SW, .height = SH, .bpp = 32 };
    struct drm_mode_fb_cmd2 fb = { .width = SW, .height = SH, .pixel_format = DRM_FORMAT_XRGB8888 };
    struct drm_mode_map_dumb map = { 0 };
    struct drm_mode_crtc crtc = { .mode_valid = 1 };
    void* at;
    if (list.mode.hdisplay != SW || list.mode.vdisplay != SH) return "not 1024x768";
    if (drm(DRM_IOCTL_MODE_CREATE_DUMB, &create)) return "no buffer";
    list.handle = create.handle, list.pitch = create.pitch, list.size = create.size;
    fb.handles[0] = create.handle, fb.pitches[0] = create.pitch;
    if (drm(DRM_IOCTL_MODE_ADDFB2, &fb)) return "no framebuffer";
    list.fb = fb.fb_id;
    map.handle = create.handle;
    if (drm(DRM_IOCTL_MODE_MAP_DUMB, &map)) return "no map";
    at = mmap(NULL, list.size, PROT_READ | PROT_WRITE, MAP_SHARED, list.fd, (off_t)map.offset);
    if (at == MAP_FAILED) return "no memory for it";
    list.screen = at;
    memset(list.screen, 0, list.size);
    crtc.crtc_id = list.crtc, crtc.fb_id = list.fb, crtc.mode = list.mode;
    crtc.set_connectors_ptr = (uintptr_t)&list.connector, crtc.count_connectors = 1;
    return drm(DRM_IOCTL_MODE_SETCRTC, &crtc) ? "mode not set" : NULL;
}

/* where the last touch was, before this program read any: the next one tells only what differs from it */
static int last_touch(int fd, int code) {
    struct { uint32_t code; int32_t at; } slot = { (uint32_t)code, 0 };
    return ioctl(fd, EVIOCGMTSLOTS(sizeof slot), &slot) < 0 ? 0 : slot.at;
}

/* the first touch screen */
static void open_touch(void) {
    DIR* dir = opendir("/dev/input");
    struct dirent* entry;
    while (dir != NULL && list.touch < 0 && (entry = readdir(dir)) != NULL) {
        struct input_absinfo x, y;
        char path[300];
        int fd;
        if (strncmp(entry->d_name, "event", 5) != 0) {
            continue;
        }
        snprintf(path, sizeof path, "/dev/input/%s", entry->d_name);
        fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
        if (fd < 0) {
            continue;
        }
        if (ioctl(fd, EVIOCGABS(ABS_MT_POSITION_X), &x) == 0 && ioctl(fd, EVIOCGABS(ABS_MT_POSITION_Y), &y) == 0 &&
            x.maximum > x.minimum && y.maximum > y.minimum) {
            list.touch = fd;
            list.min_x = x.minimum, list.max_x = x.maximum, list.min_y = y.minimum, list.max_y = y.maximum;
            list.at_x = last_touch(fd, ABS_MT_POSITION_X), list.at_y = last_touch(fd, ABS_MT_POSITION_Y);
        } else {
            close(fd);
        }
    }
    if (dir != NULL) {
        closedir(dir);
    }
}

/* 1 when a finger has just come down, at x, y of the screen */
static int tapped(int* x, int* y) {
    struct input_event ev;
    int began = 0, tap = 0;
    ssize_t n;
    while ((n = read(list.touch, &ev, sizeof ev)) == (ssize_t)sizeof ev) {
        if (ev.type == EV_ABS && ev.code == ABS_MT_POSITION_X) {
            list.at_x = ev.value;
        } else if (ev.type == EV_ABS && ev.code == ABS_MT_POSITION_Y) {
            list.at_y = ev.value;
        } else if (ev.type == EV_KEY && ev.code == BTN_TOUCH) {
            began = ev.value != 0;
        } else if (ev.type == EV_SYN && ev.code == SYN_REPORT && began) {
            began = 0, tap = 1;
            *x = (list.at_x - list.min_x) * SW / (list.max_x - list.min_x + 1);
            *y = (list.at_y - list.min_y) * SH / (list.max_y - list.min_y + 1);
        }
    }
    if (n < 0 && errno != EAGAIN && errno != EINTR) {   /* gone: not asked again and again */
        close(list.touch);
        list.touch = -1;
    }
    return tap;
}

static void save_shot(void) {
    const char* path = getenv("CVSPRO_LIST_SHOT");
    FILE* f = path != NULL ? fopen(path, "wb") : NULL;
    int i;
    if (f == NULL) {
        return;
    }
    fprintf(f, "P6\n%d %d\n255\n", SW, SH);
    for (i = 0; i < SW * SH; i++) {
        fputc(list.px[i] >> 16 & 255, f), fputc(list.px[i] >> 8 & 255, f), fputc(list.px[i] & 255, f);
    }
    fclose(f);
}

static int SDLCALL worker(void* unused) {
    MOVELIST_STATE was;
    int page = 0, other = 0, side, y, first = 1;
    (void)unused;
    {       /* only the time the game leaves over */
        struct sched_param none = { 0 };
        if (sched_setscheduler(0, SCHED_IDLE, &none) != 0) {
            setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), 19);
        }
    }
    memset(&was, 0, sizeof was);
    while (!SDL_GetAtomicInt((SDL_AtomicInt*)&list.stop)) {
        struct pollfd p[2] = { { .fd = list.wake, .events = POLLIN }, { .fd = list.touch, .events = POLLIN } };
        MOVELIST_STATE s;
        uint64_t n;
        int tx, ty, draw = first;
        if (!first) {
            poll(p, 2, -1);     /* a touch screen not found is -1, which poll leaves out */
        }
        if (p[0].revents) {
            SDL_Delay(200);     /* a cursor moving on, or a scene being loaded: once it has settled */
            if (read(list.wake, &n, sizeof n) < 0) {
                n = 0;
            }
        }
        SDL_LockMutex(list.lock);
        s = list.now;
        SDL_UnlockMutex(list.lock);
        /* whose list: the first person's, or the other fighter's after a tap on their picture */
        side = s.person[0] || !s.person[1] ? 0 : 1;
        if (memcmp(&s, &was, sizeof s) != 0) {
            int k = side ^ other;
            if (s.playing != was.playing || s.person[0] != was.person[0] || s.person[1] != was.person[1]) {
                other = 0, page = 0;
            } else if (s.pl_type[k] != was.pl_type[k] || s.groove[k] != was.groove[k] || s.ex[k] != was.ex[k]) {
                page = 0;
            }
            was = s, draw = 1;
        }
        if (p[1].revents && tapped(&tx, &ty) && s.playing) {
            if (ty < 150 && tx > 820) {
                other ^= 1, page = 0, draw = 1;
            } else if (ty >= 150) {
                page += tx < SW / 2 ? -1 : 1, draw = 1;
            }
        }
        first = 0;
        if (!draw) {
            continue;
        }
        movelist_draw(list.px, &s, side ^ other, &page);
        for (y = 0; y < SH; y++) {
            memcpy(list.screen + (size_t)y * list.pitch, list.px + y * SW, SW * 4);
            if (y % 64 == 63) {
                SDL_Delay(1);   /* the memory shared with the picture being drawn: 256 KB at a time */
            }
        }
        save_shot();
    }
    return 0;
}

/* how the handheld marks the first button bound; the pad's letters stand as Nintendo's */
static void label_of(int pl, int action, char out[4]) {
    static const struct { int code; const char* name; } marks[] = {
        { SDL_GAMEPAD_BUTTON_SOUTH, "A" }, { SDL_GAMEPAD_BUTTON_EAST, "B" }, { SDL_GAMEPAD_BUTTON_WEST, "X" },
        { SDL_GAMEPAD_BUTTON_NORTH, "Y" }, { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, "L1" },
        { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, "R1" }, { SDL_GAMEPAD_BUTTON_LEFT_STICK, "L3" },
        { SDL_GAMEPAD_BUTTON_RIGHT_STICK, "R3" }, { SDL_GAMEPAD_BUTTON_BACK, "SEL" }, { SDL_GAMEPAD_BUTTON_START, "STA" },
    };
    const BINDING* b = bindings[pl][action];
    unsigned i;
    int k;
    memcpy(out, "-\0\0", 4);
    for (k = 0; k < MAX_BINDINGS && b[k].type != BIND_NONE; k++) {
        if (b[k].type == BIND_BUTTON) {
            for (i = 0; i < sizeof marks / sizeof marks[0]; i++) {
                if (marks[i].code == b[k].code) {
                    strncpy(out, marks[i].name, 3);
                    return;
                }
            }
        } else if (b[k].type == BIND_AXIS && (b[k].code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || b[k].code == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) {
            strcpy(out, b[k].code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? "L2" : "R2");
            return;
        }
    }
}

void movelist_frame(void) {
    static MOVELIST_STATE last;
    static HOST_FIGHT f;
    static unsigned count;
    const HOST_PROGRAM* program;
    MOVELIST_STATE s;
    uint64_t one = 1;
    int i, k;
    static int trace = -1;      /* CVSPRO_LIST_TRACE: says when it shows, without a second screen too (tests) */
    if (trace < 0) {
        trace = getenv("CVSPRO_LIST_TRACE") != NULL;
    }
    if ((!list.on && !trace) || count++ % 6 != 0) {
        return;
    }
    memset(&s, 0, sizeof s);
    program = naomi_program();
    if (program != NULL && program->fight != NULL) {
        program->fight(&f);
        s.playing = f.playing && !(f.pl[0].cpu_flag && f.pl[1].cpu_flag);
        for (i = 0; i < 2; i++) {
            s.pl_type[i] = f.pl[i].pl_type, s.groove[i] = f.pl[i].groove_no == 1, s.ex[i] = f.pl[i].ex_flag != 0;
            s.person[i] = !f.pl[i].cpu_flag;
            s.there[i] = f.pl[i].be_flag != 0;
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 4; k++) {
            label_of(i, 4 + k, s.label[i][k]);
        }
    }
    if (memcmp(&s, &last, sizeof s) == 0) {
        return;
    }
    if (trace && (s.playing != last.playing || (s.playing && memcmp(s.pl_type, last.pl_type, 2) != 0))) {
        host_log("move list: %s, fighters %d %d, round %d", s.playing ? "shown" : "hidden", s.pl_type[0], s.pl_type[1], f.round_no);
    }
    if (!list.on) {
        last = s;
        return;
    }
    if (!SDL_TryLockMutex(list.lock)) {     /* never waits for the other thread: next time */
        return;
    }
    list.now = last = s;
    SDL_UnlockMutex(list.lock);
    if (write(list.wake, &one, sizeof one) < 0) {
        last.playing = -1;
    }
}

/* a file of the running game's: the Dreamcast's by name, the arcade's where its table (src/file_tbl.c) has it */
static int from_game(const char* name, uint8_t** data, uint32_t* size) {
    static const struct { const char* name; uint32_t at, size; } arcade[] = {
        { "DM00POL.BIN", 0x06623aa0, 0x24400 }, { "DM00TEX.BIN", 0x068e2140, 0x6f320 },
        { "DM09POL.BIN", 0x06826440, 0x170c0 }, { "DM09TEX.BIN", 0x06b57aa0, 0x130e0 },
        { "PL_FACETEX.BIN", 0x06e5ef60, 0x5c800 },
    };
    unsigned i;
    *data = NULL, *size = 0;
    if (naomi_program() == &dc_program) {
        long n = 0;
        DC_FILE* f = dc_file_open(dc_gd_path(name), &n);
        if (f == NULL) {
            return 0;
        }
        *data = n > 0 ? malloc((size_t)n) : NULL;
        *size = *data != NULL ? (uint32_t)dc_file_read(f, 0, *data, (size_t)n) : 0;
        dc_file_close(f);
        return *data != NULL && *size == (uint32_t)n;
    }
    for (i = 0; i < sizeof arcade / sizeof arcade[0]; i++) {
        if (strcmp(arcade[i].name, name) == 0) {
            *data = malloc(arcade[i].size), *size = arcade[i].size;
            return *data != NULL && naomi_rom_read(arcade[i].at, *data, arcade[i].size);
        }
    }
    return 0;
}

void movelist_open(void* sdl_window) {
    const char *name = getenv("CVSPRO_LIST_DISPLAY"), *why;
    const Uint64 start = SDL_GetTicksNS();
    if (list.on || sdl_window == NULL || name == NULL || *name == '\0') {
        return;
    }
    if (!movelist_read(from_game)) {
        host_log("move list: its pictures are not in the game's files");
        movelist_close();
        return;
    }
    host_log("move list: its pictures read in %u ms", (unsigned)((SDL_GetTicksNS() - start) / 1000000));
    list.fd = (int)SDL_GetNumberProperty(SDL_GetWindowProperties(sdl_window), SDL_PROP_WINDOW_KMSDRM_DRM_FD_NUMBER, -1);
    if (list.fd < 0 || !find_output(name)) {
        host_log("move list: display %s not found", name);
        movelist_close();
        return;
    }
    why = open_screen();
    list.px = malloc(SW * SH * 4);
    list.lock = SDL_CreateMutex();
    list.wake = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    if (why == NULL && (list.px == NULL || list.lock == NULL || list.wake < 0)) {
        why = "no memory";
    }
    if (why == NULL) {
        open_touch();
        list.thread = SDL_CreateThread(worker, "movelist", NULL);
        why = list.thread == NULL ? "no thread" : NULL;
    }
    if (why != NULL) {
        host_log("move list: %s: %s", name, why);
        movelist_close();
        return;
    }
    list.on = 1;
    host_log("move list: on %s, touch %s", name, list.touch >= 0 ? "found" : "not found");
}

void movelist_close(void) {
    uint64_t one = 1;
    list.on = 0;
    if (list.thread != NULL) {
        SDL_SetAtomicInt((SDL_AtomicInt*)&list.stop, 1);
        if (write(list.wake, &one, sizeof one) < 0) {
            host_log("move list: not woken");
        }
        SDL_WaitThread(list.thread, NULL);
    }
    if (list.touch >= 0) close(list.touch);
    if (list.wake >= 0) close(list.wake);
    if (list.screen != NULL) munmap(list.screen, list.size);
    if (list.fb) drm(DRM_IOCTL_MODE_RMFB, &list.fb);    /* (turns the screen's picture off) */
    if (list.handle) {
        struct drm_mode_destroy_dumb d = { .handle = list.handle };
        drm(DRM_IOCTL_MODE_DESTROY_DUMB, &d);
    }
    if (list.lock != NULL) SDL_DestroyMutex(list.lock);
    free(list.px);
    movelist_drop();
    memset(&list, 0, sizeof list);
    list.fd = list.wake = list.touch = -1;
}
#else
#include "movelist.h"
void movelist_open(void* sdl_window) { (void)sdl_window; }
void movelist_frame(void) {}
void movelist_close(void) {}
#endif
