/*
 * movelist_draw.c  One page of the move list, drawn by the CPU into memory
 * In the game's own look: its wall of screens, its ovals and plates, and the black panel of its own command list with
 * its bands, signs and letters. The pictures come from the player's own game (movelist_game.c), the moves from
 * movelist_moves.h.
 */

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "movelist.h"
#include "movelist_game.h"
#include "movelist_moves.h"

enum { W = 1024, H = 768, FIGHTERS = 35, CARDS = 8, GROOVE_LIST = 61 };
enum { S_LEFT = 5, S_LK = 20, S_HK, S_LP, S_HP, S_PLUS, S_OPEN, S_CLOSE, S_OR, S_NEXT, T_THEN = 036, T_ROW, T_WORD = 32, T_AND = 0177 };
enum { LETTER = 24, CAP = 21, GAP = 2 };    /* the letters' rows, the height of a capital, and what parts two */

#define RGB(r, g, b) ((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b))
#define WHITE RGB(255, 255, 255)
#define YELLOW RGB(255, 222, 0)
#define MAGENTA RGB(255, 0, 255)
#define CYAN RGB(0, 214, 230)

static GAME_PICTURES game;
static uint32_t* out;

int movelist_read(MOVELIST_READ read) { return movelist_game(&game, read); }
void movelist_drop(void) { movelist_game_free(&game); }

static uint32_t mix(uint32_t a, uint32_t b, int t) {    /* t of 256 of b */
    uint32_t rb = (a & 0xff00ff) * (256 - t) + (b & 0xff00ff) * t, g = (a & 0xff00) * (256 - t) + (b & 0xff00) * t;
    return (rb >> 8 & 0xff00ff) | (g >> 8 & 0xff00);
}

static void dot(int x, int y, uint32_t c, int t) {
    if (x >= 0 && x < W && y >= 0 && y < H && t > 0) {
        out[y * W + x] = t >= 256 ? c : mix(out[y * W + x], c, t);
    }
}

static void rect(int x, int y, int w, int h, uint32_t c) {
    int i, j;
    for (j = y < 0 ? 0 : y; j < y + h && j < H; j++) {
        for (i = x < 0 ? 0 : x; i < x + w && i < W; i++) {
            out[j * W + i] = c;
        }
    }
}

/* how much of a pixel a shape's edge leaves, of 256: d is how far inside it the pixel's middle is */
static int edge(float d) { return d >= .5f ? 256 : d <= -.5f ? 0 : (int)((d + .5f) * 256); }

static float in_oval(float x, float y, float rx, float ry) {
    float a = x / rx, b = y / ry, f = sqrtf(a * a + b * b), g = sqrtf(a * a / (rx * rx) + b * b / (ry * ry));
    return g > 0 ? (1 - f) * f / g : ry;
}

static void oval(int cx, int cy, int rx, int ry, uint32_t c) {
    int i, j;
    for (j = -ry - 1; j <= ry; j++) {
        for (i = -rx - 1; i <= rx; i++) {
            dot(cx + i, cy + j, c, edge(in_oval(i + .5f, j + .5f, rx, ry)));
        }
    }
}

/* a plate with round ends */
static void plate(int x, int y, int w, int h, int r, uint32_t c) {
    int i, j;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            float a = i + .5f < r ? r - i - .5f : i + .5f > w - r ? i + .5f - w + r : 0;
            float b = j + .5f < r ? r - j - .5f : j + .5f > h - r ? j + .5f - h + r : 0;
            dot(x + i, y + j, c, a > 0 && b > 0 ? edge(r - sqrtf(a * a + b * b)) : 256);
        }
    }
}

/* z times as large, its squares kept */
static void picture(const PICTURE* p, int x, int y, int z) {
    int i, j;
    for (j = 0; j < p->h * z; j++) {
        for (i = 0; i < p->w * z; i++) {
            uint32_t c = p->px[j / z * p->w + i / z];
            dot(x + i, y + j, c & 0xffffff, (int)(c >> 24) * 257 >> 8);
        }
    }
}

/* fitted to w by h, each pixel the mean of what it covers */
static void fitted(const PICTURE* p, int x, int y, int w, int h) {
    int i, j, a, b;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            uint32_t n = 0, s[3] = { 0, 0, 0 }, t = 0;
            for (b = 0; b < 4; b++) {
                for (a = 0; a < 4; a++, n++) {
                    uint32_t c = p->px[(j * 4 + b) * p->h / (h * 4) * p->w + (i * 4 + a) * p->w / (w * 4)], k = c >> 24;
                    t += k, s[0] += (c >> 16 & 255) * k, s[1] += (c >> 8 & 255) * k, s[2] += (c & 255) * k;
                }
            }
            if (t) {
                dot(x + i, y + j, RGB(s[0] / t, s[1] / t, s[2] / t), (int)(t / n) * 257 >> 8);
            }
        }
    }
}

/* ---- the game's letters ---- */

static const LETTER_SHAPE* letter(char c) { return &game.letters[(c < 32 || c > 126 ? '?' : c) - 32]; }

static int text_w(const char* s, int n) {
    int w = 0;
    for (; n > 0; n--, s++) {
        w += (int)letter(*s)->w + GAP;
    }
    return w ? w - GAP : 0;
}

/* z halves of its size; in w across when that is less, each pixel then the mean of what it covers */
static void ink(const char* s, int n, int x, int y, int z, int w, uint32_t c) {
    int full = text_w(s, n) * z / 2, at = 0, i, j, k;
    for (; n > 0; n--, s++) {
        const LETTER_SHAPE* g = letter(*s);
        const int gw = (int)g->w * z / 2;
        for (j = 0; j < LETTER * z / 2; j++) {
            const uint32_t bits = g->rows[j * 2 / z];
            if (!bits) continue;
            if (w >= full) {
                for (i = 0; i < gw; i++) {
                    if (bits >> (i * 2 / z) & 1) dot(x + at + i, y + j, c, 256);
                }
            } else {
                for (i = at * w / full; i <= (at + gw) * w / full; i++) {
                    int a = 0;
                    for (k = 0; k < 8; k++) {
                        const int u = (i * 8 + k) * full / (w * 8) - at;
                        a += u >= 0 && u < gw && (bits >> (u * 2 / z) & 1);
                    }
                    dot(x + i, y + j, c, a * 32);
                }
            }
        }
        at += gw + GAP * z / 2;
    }
}

/* with the game's black edge; in most across at the widest (0: as it is). Returns its width */
static int text(const char* s, int n, int x, int y, int z, int most, uint32_t c, int line) {
    int full = text_w(s, n) * z / 2, w = most && full > most ? most : full, i, j;
    for (j = -line; j <= line; j += line ? line : 1) {
        for (i = -line; i <= line; i += line ? line : 1) {
            if (i || j) ink(s, n, x + i, y + j, z, w, 0);
        }
    }
    ink(s, n, x, y, z, w, c);
    return w;
}

/* ---- a move's signs ---- */

/* one sign or word, its row's middle at mid; z: how many times its size, words: their width, of 256. Returns its width */
static int sign(const char** at, int x, int mid, int z, int words, const char label[4][4], int on) {
    const char* s = *at;
    const int t = *s == T_THEN ? T_THEN : *s >= T_WORD ? T_WORD : *s - 1;
    if (t == T_WORD || t == T_THEN) {
        int n = 1, w;
        if (t == T_WORD) {
            while (s[n] >= T_WORD && s[n] != T_AND) n++;
        }
        *at += n + (s[n] == T_AND);
        s = t == T_WORD ? s : ">";
        w = text_w(s, n) * words / 256;
        if (on) {
            text(s, n, x + 2, mid - CAP / 2 - 1, 2, w, t == T_WORD ? YELLOW : WHITE, 0);
        }
        return w + 10;
    }
    ++*at;
    if (on) {
        picture(&game.signs[t], x, mid - game.signs[t].h * z / 2 + (t == S_NEXT ? 6 * z : 0), z);
    }
    if (t >= S_LK && t <= S_HP && on) {
        /* the game marks these L and H; here it is the button that does it on this handheld */
        const char* s = label[t == S_LP ? 0 : t == S_HP ? 1 : t == S_LK ? 2 : 3];
        const int n = (int)strlen(s), most = n > 1 ? 15 * z : 0;
        int w = text_w(s, n) * z / 2;
        w = most && w > most ? most : w;
        if (game.plain_buttons) {
            text(s, n, x + 12 * z - w / 2, mid - 6 * z, z, most, WHITE, z);
        } else {
            text(s, n, x + 1, mid - 12 * z - 1, z, most, WHITE, z);
        }
    }
    return t >= S_PLUS ? game.signs[t].w * z + (t == S_OPEN || t == S_CLOSE ? 2 : 0) : (game.signs[t].w - 1) * z;
}

static int row_w(const char* p, int z, int words, const char label[4][4]) {
    int w = 0;
    while (*p && *p != T_ROW) {
        w += sign(&p, 0, 0, z, words, label, 0);
    }
    return w;
}

static void row(const char* p, int x, int mid, int z, int room, const char label[4][4]) {
    int words = 256;
    while (words > 120 && row_w(p, z, words, label) > room) {
        words -= 8;
    }
    while (*p && *p != T_ROW) {
        x += sign(&p, x, mid, z, words, label, 1);
    }
}

enum { CARD_W = 478, BAND = 31, CARD_H = 123 };

static void card(const MOVE_CARD* m, int x, int y, int groove, const char label[4][4]) {
    static const char* const tag[2][5] = { { "", "LV1-3", "LV3", "", "" }, { "", "SUPER", "MAX, LOW LIFE", "", "" } };
    static const uint32_t bands[5] = { RGB(0, 0, 207), RGB(204, 17, 0), RGB(204, 17, 0), RGB(0, 112, 96), RGB(204, 17, 0) };
    const int mid = y + BAND + (CARD_H - BAND) / 2 - 2;
    const char *t = tag[groove][m->kind], *first = m->signs, *second = strchr(first, T_ROW);
    int room = CARD_W - 20;
    rect(x, y, CARD_W, BAND, bands[m->kind]);
    if (*t) {
        const int w = text_w(t, (int)strlen(t));
        text(t, (int)strlen(t), x + CARD_W - 10 - w, y + 4, 2, 0, YELLOW, 2);
        room -= w + 16;
    }
    text(m->name, (int)strlen(m->name), x + 10, y + 4, 2, room, WHITE, 2);
    if (second == NULL) {
        row(first, x + 12, mid, row_w(first, 3, 200, label) <= CARD_W - 20 ? 3 : 2, CARD_W - 20, label);
    } else {
        row(first, x + 12, mid - 22, 2, CARD_W - 20, label);
        row(second + 1, x + 12, mid + 22, 2, CARD_W - 20, label);
    }
}

/* ---- the top ---- */

/* a portrait of the select's in an oval, between its pixels */
static void face(int n, int cx, int cy, int rx, int ry, int flip) {
    const int big = game.face_size, last = big - 1;
    const uint16_t* s = game.face + n * big * big;
    const int size = rx * 2 + 2, x0 = cx - rx - 1, y0 = cy - ry - size / 16;      /* its width fills the oval */
    int i, j, k, q;
    for (j = -ry - 1; j <= ry; j++) {
        for (i = -rx - 1; i <= rx; i++) {
            const int t = edge(in_oval(i + .5f, j + .5f, rx, ry));
            int u = cx + i - x0, v = cy + j - y0, c[3] = { 0, 0, 0 };
            if (!t) continue;
            u = ((flip ? size - 1 - u : u) * 2 + 1) * big * 128 / size - 128, v = (v * 2 + 1) * big * 128 / size - 128;
            u = u < 0 ? 0 : u, v = v < 0 ? 0 : v;
            for (q = 0; q < 4; q++) {
                int a = (u >> 8) + (q & 1), b = (v >> 8) + (q >> 1), m, p;
                m = (q & 1 ? u & 255 : 256 - (u & 255)) * (q >> 1 ? v & 255 : 256 - (v & 255));
                a = a > last ? last : a, b = b > last ? last : b;
                p = s[b * big + a];
                c[0] += (p >> 11) * m, c[1] += (p >> 5 & 63) * m, c[2] += (p & 31) * m;
            }
            for (k = 0; k < 3; k++) {
                c[k] = (c[k] >> 8) * 255 / ((k == 1 ? 63 : 31) * 256);
            }
            dot(cx + i, cy + j, RGB(c[0], c[1], c[2]), t);
        }
    }
}

/* the groove select's oval: black, a broad white rim, and a thin one of colour */
static void rim(int cx, int cy, int rx, int ry, uint32_t c) {
    oval(cx, cy, rx, ry, 0);
    oval(cx, cy, rx - 4, ry - 4, WHITE);
    oval(cx, cy, rx - 16, ry - 13, 0);
    if (c) {
        oval(cx, cy, rx - 19, ry - 16, c);
    }
}

void movelist_draw(uint32_t* px, const MOVELIST_STATE* s, int side, int* page) {
    const int type = s->pl_type[side], other = s->pl_type[side ^ 1], groove = s->groove[side] == 1, ex = s->ex[side] != 0;
    const MOVE_LIST *l, *g;
    int len, sub, pages, i, j, w, mine, theirs;
    char num[16];
    out = px;
    if (!s->playing || type < 0 || type >= FIGHTERS) {
        rect(0, 0, W, H, 0);        /* nobody plays: the screen is left black */
        *page = 0;
        return;
    }
    l = &move_lists[list_of[ex][type]], g = &move_lists[GROOVE_LIST + groove];
    len = (int)strlen(l->name), sub = (int)strlen(l->form);
    pages = (l->count + CARDS - 1) / CARDS + 1;
    /* the arcade's portraits are two sets, one a groove's */
    mine = type + (game.faces == 2 * FIGHTERS && groove ? FIGHTERS : 0);
    theirs = other + (game.faces == 2 * FIGHTERS && s->groove[side ^ 1] == 1 ? FIGHTERS : 0);
    *page = (*page % pages + pages) % pages;

    /* the wall of screens */
    for (j = 0; j < 6; j++) {
        for (i = 0; i < 8; i++) {
            picture(&game.screens[(i * 5 + j * 3) % SCREENS], i * 128, j * 128, 2);
        }
    }

    /* the top: the fighter, the name on its plate, the groove, and the one they fight */
    plate(150, 48, 420, 82, 20, 0), plate(154, 52, 412, 74, 16, WHITE), plate(154, 60, 404, 58, 12, 0);
    rim(128, 90, 122, 84, MAGENTA);
    face(mine, 128, 90, 98, 64, 0);
    w = text_w(l->name, len) * 2;
    text(l->name, len, 258 + (w < 290 ? (290 - w) / 2 : 0), 67, 4, 290, WHITE, 0);
    if (sub) {
        w = text_w(l->form, sub);
        plate(403 - w / 2 - 22, 118, w + 44, 37, 18, WHITE), plate(403 - w / 2 - 19, 121, w + 38, 31, 15, RGB(0, 0, 176));
        text(l->form, sub, 403 - w / 2, 125, 2, 0, WHITE, 0);
    }
    w = text_w("COMMAND LIST", 12);
    plate(403 - w / 2 - 20, 14, w + 40, 40, 18, WHITE), plate(403 - w / 2 - 16, 18, w + 32, 32, 14, 0);
    text("COMMAND LIST", 12, 403 - w / 2, 23, 2, 0, YELLOW, 0);
    rim(700, 90, 120, 66, 0);
    if (groove) {
        fitted(&game.logos[1], 700 - 84, 90 - 21, 168, 41);
    } else {
        fitted(&game.logos[0], 700 - 95, 90 - 17, 190, 34);
    }
    if (s->there[side ^ 1] && other >= 0 && other < FIGHTERS) {
        /* three have a picture of their own on the right, as in the game's select */
        const int own = game.faces != 38 ? -1 : other == 9 ? 35 : other == 18 ? 36 : other == 25 ? 37 : -1;
        rim(918, 90, 96, 72, CYAN);
        face(own >= 0 ? own : theirs, 918, 90, 73, 52, own < 0);
        plate(886, 138, 64, 34, 8, WHITE), plate(889, 141, 58, 28, 5, 0);
        text("VS", 2, 918 - text_w("VS", 2) / 2, 144, 2, 0, WHITE, 0);
    }

    /* the command list's own panel */
    rect(14, 176, 996, 524, 0), rect(17, 179, 990, 518, WHITE), rect(23, 185, 978, 506, 0);
    {
        const int last = *page == pages - 1, from = last ? 0 : *page * CARDS, count = last ? g->count : l->count;
        for (i = 0; i < CARDS && from + i < count; i++) {
            card((last ? g : l)->moves + from + i, 28 + i % 2 * 490, 192 + i / 2 * (CARD_H + 1), groove, s->label[side]);
        }
    }

    /* the bottom: PRESS START BUTTON's letters, and the count as the select's clock */
    text("< PREV", 6, 40, 723, 2, 0, YELLOW, 3);
    text("NEXT >", 6, W - 40 - text_w("NEXT >", 6), 723, 2, 0, YELLOW, 3);
    rim(W / 2, 733, 74, 33, 0);
    i = snprintf(num, sizeof num, "%d/%d", *page + 1, pages);
    text(num, i, (W - text_w(num, i)) / 2, 722, 2, 0, WHITE, 0);
}
