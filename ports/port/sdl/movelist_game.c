/*
 * movelist_game.c  The move list's pictures, from the player's own game as it starts: its letters, signs, company
 * logos, screens and portraits. From the Dreamcast disc, Japanese or with the English patch, or from the arcade's
 * image, which has no signs: those are drawn here.
 */

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "movelist_game.h"

typedef struct { uint16_t* px; uint32_t n; } WORDS;
typedef struct { uint8_t* data; uint32_t size; } BYTES;
typedef struct { const uint8_t* at; uint32_t left; int w, h, format, kind; } TEXTURE;

static uint32_t u16(const uint8_t* p) { return p[0] | (uint32_t)p[1] << 8; }
static uint32_t u32(const uint8_t* p) { return u16(p) | u16(p + 2) << 16; }

/* lz_unpack16 of the game's, kept inside both ends; at most `most` words */
static WORDS unpack(const uint8_t* p, uint32_t size, uint32_t most) {
    WORDS out = { malloc((size_t)most * 2), 0 };
    uint32_t i = 0, end = size / 2, flag = 0, bit = 0, w, n;
    while (out.px != NULL && i < end && out.n < most) {
        if (!bit) {
            flag = u16(p + i++ * 2), bit = 0x8000;
            continue;
        }
        w = u16(p + i++ * 2);
        if (!(flag & bit)) {
            out.px[out.n++] = (uint16_t)w;
        } else {
            n = w >> 11, w &= 0x7ff;
            if (!n) {
                if (i >= end) break;
                n = u16(p + i++ * 2);
            }
            if (!w && !n) break;
            if (w > out.n) break;
            for (; n > 0 && out.n < most; n--, out.n++) {
                out.px[out.n] = w ? out.px[out.n - w] : 0;
            }
        }
        bit >>= 1;
    }
    return out;
}

static uint32_t spread(uint32_t v) {
    uint32_t r = 0, b;
    for (b = 0; b < 10; b++) {
        r |= (v >> b & 1) << 2 * b;
    }
    return r;
}

static uint32_t colour(uint32_t p, int format) {    /* 0xAARRGGBB */
    uint32_t a = 255, r, g, b;
    if (format == 1) {
        r = (p >> 11) * 255 / 31, g = (p >> 5 & 63) * 255 / 63, b = (p & 31) * 255 / 31;
    } else if (format == 2) {
        a = (p >> 12) * 17, r = (p >> 8 & 15) * 17, g = (p >> 4 & 15) * 17, b = (p & 15) * 17;
    } else {
        a = p >> 15 ? 255 : 0, r = (p >> 10 & 31) * 255 / 31, g = (p >> 5 & 31) * 255 / 31, b = (p & 31) * 255 / 31;
    }
    return a << 24 | r << 16 | g << 8 | b;
}

/* a dot of a square texture, twiddled or in blocks of four from a book; the game keeps them upside down */
static uint32_t dot(const TEXTURE* t, int x, int y) {
    uint32_t at;
    y = t->h - 1 - y;
    if (t->kind == 1) {
        at = (spread((uint32_t)x) << 1 | spread((uint32_t)y)) * 2;
    } else {
        at = 2048 + (spread((uint32_t)x / 2) << 1 | spread((uint32_t)y / 2));
        if (at >= t->left) return 0;
        at = (t->at[at] * 4u + (x & 1) * 2u + (y & 1)) * 2;
    }
    return at + 2 <= t->left ? colour(u16(t->at + at), t->format) : 0;
}

static int header(const BYTES* f, uint32_t at, uint32_t base, const WORDS* px, TEXTURE* t) {
    uint32_t type, where;
    if (at > f->size || f->size - at < 16) return 0;
    t->w = (int)u16(f->data + at), t->h = (int)u16(f->data + at + 2), type = u32(f->data + at + 4);
    where = u32(f->data + at + 8) - base;
    if (t->w < 8 || t->w > 1024 || t->w != t->h || (t->w & (t->w - 1)) || where >= px->n * 2) return 0;
    t->format = type & 3, t->kind = type >> 8 & 255;
    t->at = (const uint8_t*)px->px + where, t->left = px->n * 2 - where;
    return t->kind == 1 || t->kind == 3;
}

/* texture i of a file of models */
static int texture(const BYTES* pol, const WORDS* px, int i, TEXTURE* t) {
    uint32_t heads;
    if (pol->size < 16) return 0;
    heads = u32(pol->data + 8) - (u32(pol->data) - 16);
    return heads < pol->size && pol->size - heads >= 16 &&
           header(pol, heads + (uint32_t)i * 16, u32(pol->data + heads + 8), px, t);
}

static int cut(PICTURE* to, const TEXTURE* t, int x, int y, int w, int h) {
    uint32_t* px = x + w <= t->w && y + h <= t->h ? malloc((size_t)(w * h) * 4) : NULL;
    int i, j;
    if (px == NULL) return 0;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            px[j * w + i] = dot(t, x + i, y + j);
        }
    }
    to->px = px, to->w = w, to->h = h;
    return 1;
}

/* ---- the letters: the ranking's alphabet, and the marks it lacks ---- */

static const char order[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890&?!_-\1\1,.";
static const struct { char c; int w, n, tall, top; const char* rows[11]; } own[] = {
    { '"', 8, 5, 1, 1, { "###..###", "###..###", "###..###", ".##...##", "##...##." } },
    { '\'', 3, 5, 1, 1, { "###", "###", "###", ".##", "##." } },
    { '%', 14, 11, 2, 0, { "####......####", "####.....####.", "####....####..", "####...####...", "......####....",
                          ".....####.....", "....####......", "...####...####", "..####....####", ".####.....####", "####......####" } },
    { '/', 11, 8, 2, 3, { ".......####", "......####.", ".....####..", "....####...", "...####....", "..####.....",
                         ".####......", "####......." } },
    { ':', 4, 10, 1, 6, { "####", "####", "####", "", "", "", "", "####", "####", "####" } },
    { '(', 6, 11, 2, 0, { "..####", ".####.", "####..", "####..", "####..", "####..", "####..", "####..", "####..", ".####.", "..####" } },
    { ')', 6, 11, 2, 0, { "####..", ".####.", "..####", "..####", "..####", "..####", "..####", "..####", "..####", ".####.", "####.." } },
    { '>', 10, 11, 2, 0, { "####......", ".####.....", "..####....", "...####...", "....####..", ".....####.", "....####..",
                          "...####...", "..####....", ".####.....", "####......" } },
    { '<', 10, 11, 2, 0, { "......####", ".....####.", "....####..", "...####...", "..####....", ".####.....", "..####....",
                          "...####...", "....####..", ".....####.", "......####" } },
};

static void letters_make(const TEXTURE* t, LETTER_SHAPE* to) {
    int c, i, j, k;
    for (c = 32; c < 127; c++, to++) {
        const char up = (char)(c >= 'a' && c <= 'z' ? c - 32 : c), *at = strchr(order, up);
        uint32_t all = 0;
        memset(to, 0, sizeof *to);
        to->w = 9;
        if (at != NULL) {
            const int x = (int)(at - order) % 8 * 29 + 3, y = (int)(at - order) / 8 * 29 + 3;
            for (j = 0; j < 24; j++) {
                for (i = 0; i < 24; i++) {
                    to->rows[j] |= (uint32_t)(dot(t, x + i, y + j) >> 24 > 127) << i;
                }
                all |= to->rows[j];
            }
            for (i = 0; all && !(all >> i & 1); i++) {
            }
            for (j = 0; j < 24; j++) {
                to->rows[j] >>= i;
            }
            for (to->w = 0, all >>= i; all; all >>= 1) {
                to->w++;
            }
        }
        for (k = 0; k < (int)(sizeof own / sizeof own[0]); k++) {
            if (own[k].c != c) continue;
            to->w = (uint32_t)own[k].w;
            for (j = 0; j < own[k].n * own[k].tall; j++) {
                for (i = 0; own[k].rows[j / own[k].tall][i]; i++) {
                    to->rows[own[k].top + j > 23 ? 23 : own[k].top + j] |= (uint32_t)(own[k].rows[j / own[k].tall][i] == '#') << i;
                }
            }
        }
    }
}

/* ---- the signs ---- */

#define RED_HOLD 0xffff0810u
static const uint32_t discs[4] = { 0xffff6b6b, 0xff7b7bff, 0xffffff00, 0xff00e784 };   /* LK HK LP HP */

static int r_of(uint32_t c) { return (int)(c >> 16 & 255); }
static int g_of(uint32_t c) { return (int)(c >> 8 & 255); }
static int b_of(uint32_t c) { return (int)(c & 255); }
static int warm(uint32_t c) { return c >> 24 && r_of(c) > 180 && b_of(c) < 90 && g_of(c) > 60; }    /* an arrow's yellows */

static uint32_t* at(PICTURE* p, int x, int y) { return &((uint32_t*)p->px)[y * p->w + x]; }

/* the English sheet's L or H taken out of a kick or a fist, for the handheld's own letter */
static void unletter(PICTURE* p, int n) {
    const uint32_t ground = n < 22 ? *at(p, 13, 6) : *at(p, 5, 13);
    int i, j;
    for (j = 0; j < 14; j++) {
        for (i = 0; i < (j < 11 ? n == 21 || n == 23 ? 12 : 10 : 5); i++) {
            uint32_t* q = at(p, i, j);
            const int r = r_of(*q), g = g_of(*q), b = b_of(*q), on = *q >> 24 != 0;
            const int d = (2 * i - 23) * (2 * i - 23) + 4 * (j - 12) * (j - 12);    /* four times the distance squared */
            if (on && ((r > 150 && g > 150 && b > 150) || (r < 60 && g < 60 && b < 60))) {
                *q = d < 360 ? ground : d < 472 ? 0xff000000 : 0;
            }
        }
    }
}

/* the Japanese sheet: its "hold" signs say so in kana, and its buttons are discs with the Dreamcast's letters. The
   holds are made from the plain arrows, in red as the English patch has them, and the discs cleared */
static void from_japanese(PICTURE* s) {
    static const uint8_t plain[5] = { 5, 7, 9, 0, 0 };
    int n, i, j;
    for (n = 15; n < 20; n++) {
        for (j = 0; j < 24; j++) {
            for (i = 0; i < 24; i++) {
                const uint32_t c = *at(&s[plain[n - 15]], i, j);
                if (n == 18 && i >= 16) continue;       /* the arrow up, as it is there */
                *at(&s[n], i, j) = warm(c) && !(n == 17 && j >= 13) ? RED_HOLD : c;
            }
        }
    }
    for (n = 20; n < 24; n++) {
        for (j = 0; j < 24; j++) {
            for (i = 0; i < 24; i++) {
                if ((2 * i - 23) * (2 * i - 23) + (2 * j - 23) * (2 * j - 23) < 256) {
                    *at(&s[n], i, j) = discs[n - 20];
                }
            }
        }
    }
}

static int signs_cut(const TEXTURE* t, PICTURE* s, int* plain_buttons) {
    int n, red = 0, i;
    for (n = 0; n < SIGNS; n++) {
        static const uint8_t last[5][4] = { { 96, 96, 16, 16 }, { 112, 96, 8, 24 }, { 120, 96, 8, 24 }, { 96, 112, 16, 16 }, { 0, 120, 8, 8 } };
        if (!(n < 24 ? cut(&s[n], t, n % 5 * 24, n / 5 * 24, 24, 24)
                     : cut(&s[n], t, last[n - 24][0], last[n - 24][1], last[n - 24][2], last[n - 24][3]))) return 0;
    }
    for (i = 0; i < 24 * 24; i++) {
        red += s[15].px[i] >> 24 && r_of(s[15].px[i]) > 200 && g_of(s[15].px[i]) < 60;
    }
    if (red < 10) {
        from_japanese(s);
        *plain_buttons = 1;
    } else {
        for (n = 20; n < 24; n++) {
            unletter(&s[n], n);
        }
    }
    return 1;
}

/* the same signs drawn: a grey pad, and arrows along lines, their points in a 24 by 24 cell */
typedef struct { int8_t n, red, p[10][2]; } WAY;
static const WAY ways[20][2] = {
    { { 2, 0, { { 12, 11 }, { 12, 20 } } } },                       /* down */
    { { 2, 0, { { 11, 12 }, { 20, 12 } } } },
    { { 2, 0, { { 11, 11 }, { 18, 18 } } } },
    { { 2, 0, { { 12, 13 }, { 12, 4 } } } },
    { { 6, 0, { { 10, 10 }, { 10, 19 }, { 14, 18 }, { 17, 16 }, { 19, 13 }, { 20, 9 } } } },     /* a quarter forward */
    { { 2, 0, { { 13, 12 }, { 4, 12 } } } },
    { { 7, 0, { { 4, 10 }, { 5, 15 }, { 8, 18 }, { 12, 19 }, { 16, 18 }, { 19, 15 }, { 20, 10 } } } },   /* a half */
    { { 2, 0, { { 13, 11 }, { 6, 18 } } } },
    { { 6, 0, { { 14, 10 }, { 14, 19 }, { 10, 18 }, { 7, 16 }, { 5, 13 }, { 4, 9 } } } },
    { { 2, 0, { { 13, 9 }, { 4, 9 } } }, { 2, 0, { { 4, 17 }, { 20, 17 } } } },
    { { 7, 0, { { 20, 10 }, { 19, 15 }, { 16, 18 }, { 12, 19 }, { 8, 18 }, { 5, 15 }, { 4, 10 } } } },
    { { 9, 0, { { 12, 4 }, { 6, 6 }, { 4, 12 }, { 6, 18 }, { 12, 20 }, { 18, 18 }, { 20, 12 }, { 19, 9 }, { 17, 6 } } } },   /* a full turn */
    { { 4, 0, { { 8, 8 }, { 17, 8 }, { 9, 17 }, { 20, 17 } } } },
    { { 4, 0, { { 16, 8 }, { 7, 8 }, { 15, 17 }, { 4, 17 } } } },
    { { 2, 0, { { 11, 13 }, { 18, 6 } } } },
    { { 2, 1, { { 13, 12 }, { 4, 12 } } } },                        /* held */
    { { 2, 1, { { 13, 11 }, { 6, 18 } } } },
    { { 2, 1, { { 13, 9 }, { 4, 9 } } }, { 2, 0, { { 4, 17 }, { 20, 17 } } } },
    { { 2, 1, { { 9, 11 }, { 9, 20 } } }, { 2, 0, { { 17, 20 }, { 17, 4 } } } },
    { { 2, 1, { { 12, 11 }, { 12, 20 } } } },
};

static float near_line(float x, float y, const int8_t* a, const int8_t* b) {
    const float dx = (float)(b[0] - a[0]), dy = (float)(b[1] - a[1]), l = dx * dx + dy * dy;
    float t = l > 0 ? ((x - a[0]) * dx + (y - a[1]) * dy) / l : 0;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return hypotf(x - a[0] - t * dx, y - a[1] - t * dy);
}

static void arrow(PICTURE* p, const WAY* w) {
    const int8_t *tip = w->p[w->n - 1], *from = w->p[w->n - 2];
    const float l = hypotf((float)(tip[0] - from[0]), (float)(tip[1] - from[1]));
    const float ux = (tip[0] - from[0]) / l, uy = (tip[1] - from[1]) / l;
    int i, j, k, pass;
    for (pass = 0; pass < 2; pass++) {
        const float grow = pass ? 0 : 1.3f;
        for (j = 0; j < 24; j++) {
            for (i = 0; i < 24; i++) {
                const float x = i + .5f, y = j + .5f, ahead = (x - tip[0]) * ux + (y - tip[1]) * uy;
                const float side = fabsf((y - tip[1]) * ux - (x - tip[0]) * uy);
                int in = ahead > -4 - grow && side < (2 - ahead) * .75f + grow && ahead < 2 + grow, along = 0;
                float best = 99;
                for (k = 0; k + 1 < w->n; k++) {
                    const float d = near_line(x, y, w->p[k], w->p[k + 1]);
                    if (d < best) best = d, along = k;
                }
                in |= best < 1.3f + grow && ahead < 0;
                if (in) {
                    const int g = 140 + 115 * (along + 1) / (w->n - 1);
                    *at(p, i, j) = !pass ? 0xff101010 : w->red ? RED_HOLD : 0xffff0000 | (uint32_t)(g > 255 ? 255 : g) << 8;
                }
            }
        }
    }
}

static int signs_draw(PICTURE* s) {
    static const char* const marks[5][16] = {
        { "", "", "", "", ".....####", ".....#oo#", ".....#oo#", "..####oo####", "..#oooooooo#", "..#oooooooo#", "..####oo####",
          ".....#oo#", ".....#oo#", ".....####" },
        { NULL }, { NULL },
        { "", "", "", "..oooo..ooooo", ".oo..oo.oo..oo", ".oo..oo.oo..oo", ".oo..oo.oo..oo", ".oo..oo.ooooo", ".oo..oo.oo.oo",
          ".oo..oo.oo..oo", ".oo..oo.oo..oo", ".oo..oo.oo..oo", "..oooo..oo..oo" },
        { "", "", "..oo", ".oooo", ".oooo", "..oo" } };
    int n, i, j;
    for (n = 0; n < SIGNS; n++) {
        const int w = n < 24 ? 24 : n == 24 || n == 27 ? 16 : 8, h = n < 24 || n == 25 || n == 26 ? 24 : w;
        s[n].px = calloc((size_t)(w * h), 4), s[n].w = w, s[n].h = h;
        if (s[n].px == NULL) return 0;
        for (j = 0; j < h; j++) {
            for (i = 0; i < w; i++) {
                const int x = abs(2 * i - 23), y = abs(2 * j - 23);
                if (n < 20) {
                    if ((x < 8 && y < 20) || (x < 20 && y < 8)) *at(&s[n], i, j) = 0xff303030;
                    if ((x < 6 && y < 18) || (x < 18 && y < 6)) *at(&s[n], i, j) = 0xffa5a5a5;
                } else if (n < 24) {
                    if (x * x + y * y < 400) *at(&s[n], i, j) = x * x + y * y < 320 ? discs[n - 20] : 0xff101010;
                } else if (n == 25 || n == 26) {
                    const float d = fabsf(hypotf((n == 25 ? i : 7 - i) + .5f - 12, j + .5f - 12) - 9.5f);
                    if (j > 2 && j < 21 && d < 1) *at(&s[n], i, j) = 0xffffffff;
                }
            }
        }
        if (n < 20) {
            arrow(&s[n], &ways[n][0]);
            if (ways[n][1].n) arrow(&s[n], &ways[n][1]);
        } else if (n == 24 || n > 26) {
            for (j = 0; j < h && marks[n - 24][j] != NULL; j++) {
                for (i = 0; marks[n - 24][j][i]; i++) {
                    if (marks[n - 24][j][i] != '.') *at(&s[n], i, j) = marks[n - 24][j][i] == 'o' ? 0xffffffff : 0xff101010;
                }
            }
        }
    }
    return 1;
}

/* ---- all of it ---- */

static int portraits(GAME_PICTURES* g, MOVELIST_READ read) {
    BYTES f = { NULL, 0 };
    WORDS u = { NULL, 0 };
    int n, x, y, ok = 0;
    if (read("DC01FAC.BIN", &f.data, &f.size)) {        /* the select's, 128 by 128, and three for the right side */
        g->faces = 38, g->face_size = 128;
        u = unpack(f.data, f.size, 38 * 16384);
        g->face = malloc(38 * 16384 * 2);
        ok = u.px != NULL && g->face != NULL && u.n == 38 * 16384;
        for (n = 0; ok && n < 38; n++) {
            for (y = 0; y < 128; y++) {
                for (x = 0; x < 128; x++) {
                    g->face[n * 16384 + y * 128 + x] = u.px[n * 16384 + (int)(spread((uint32_t)x) << 1 | spread(127 - (uint32_t)y))];
                }
            }
        }
        free(u.px);
    } else if (read("PL_FACETEX.BIN", &f.data, &f.size) && f.size > 70 * 4) {   /* the fight's, 64 by 64, each groove's */
        g->faces = 70, g->face_size = 64;
        g->face = malloc(70 * 4096 * 2);
        ok = g->face != NULL;
        for (n = 0; ok && n < 70; n++) {
            const uint32_t at = u32(f.data + n * 4);
            if (at >= f.size) {
                ok = 0;
                break;
            }
            u = unpack(f.data + at, f.size - at, 4096);
            ok = u.px != NULL && u.n == 4096;
            for (y = 0; ok && y < 64; y++) {
                for (x = 0; x < 64; x++) {
                    const uint32_t p = u.px[spread((uint32_t)x) << 1 | spread(63 - (uint32_t)y)];
                    g->face[n * 4096 + y * 64 + x] = (uint16_t)(p >> 15 ? (p & 0x7fe0) << 1 | (p >> 4 & 0x20) | (p & 31) : 0x1926);     /* their shadow is dark */
                }
            }
            free(u.px);
        }
    }
    free(f.data);
    return ok;
}

int movelist_game(GAME_PICTURES* g, MOVELIST_READ read) {
    /* the groove select's screens: the texture, and which of its sixteen */
    static const uint8_t wall[SCREENS][3] = { { 1, 1, 3 }, { 12, 0, 0 }, { 14, 1, 1 }, { 4, 2, 1 }, { 16, 1, 3 }, { 2, 0, 0 }, { 6, 1, 2 },
                                              { 11, 1, 2 }, { 9, 0, 2 }, { 14, 3, 2 }, { 7, 2, 1 }, { 16, 2, 0 }, { 12, 2, 1 } };
    BYTES pol = { NULL, 0 }, tex = { NULL, 0 }, lev = { NULL, 0 };
    WORDS px = { NULL, 0 };
    TEXTURE t;
    int i, ok;
    memset(g, 0, sizeof *g);
    ok = read("DM09POL.BIN", &pol.data, &pol.size) && read("DM09TEX.BIN", &tex.data, &tex.size);
    if (ok) {
        px = unpack(tex.data, tex.size, 1 << 20);
        ok = px.px != NULL && texture(&pol, &px, 5, &t) && t.w == 256;
        if (ok) letters_make(&t, g->letters);
        free(px.px);
    }
    free(pol.data), free(tex.data);
    pol.data = tex.data = NULL;
    ok = ok && read("DM00POL.BIN", &pol.data, &pol.size) && read("DM00TEX.BIN", &tex.data, &tex.size);
    if (ok) {
        px = unpack(tex.data, tex.size, 1 << 20);
        ok = px.px != NULL && texture(&pol, &px, 19, &t) && cut(&g->logos[0], &t, 0, 0, 256, 46) && cut(&g->logos[1], &t, 28, 47, 203, 50);
        for (i = 0; ok && i < SCREENS; i++) {
            ok = texture(&pol, &px, wall[i][0], &t) && cut(&g->screens[i], &t, wall[i][1] * 64, wall[i][2] * 64, 64, 64);
        }
        free(px.px);
    }
    free(pol.data), free(tex.data);
    if (ok && read("SPR_LEV.BIN", &lev.data, &lev.size)) {      /* the training's command list's */
        BYTES all;
        px = unpack(lev.data, lev.size, 1 << 17);
        all.data = (uint8_t*)px.px, all.size = px.n * 2;
        ok = px.px != NULL && header(&all, 0, 0, &px, &t) && signs_cut(&t, g->signs, &g->plain_buttons);
        free(px.px);
    } else if (ok) {
        g->plain_buttons = 1;
        ok = signs_draw(g->signs);
    }
    free(lev.data);
    ok = ok && portraits(g, read);
    if (!ok) movelist_game_free(g);
    return ok;
}

void movelist_game_free(GAME_PICTURES* g) {
    int i;
    for (i = 0; i < SIGNS; i++) free((void*)g->signs[i].px);
    for (i = 0; i < SCREENS; i++) free((void*)g->screens[i].px);
    free((void*)g->logos[0].px), free((void*)g->logos[1].px), free(g->face);
    memset(g, 0, sizeof *g);
}
