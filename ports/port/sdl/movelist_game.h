/*
 * movelist_game.h  The move list's pictures, from the player's own game (movelist_game.c)
 */

#ifndef MOVELIST_GAME_H
#define MOVELIST_GAME_H

#include <stdint.h>

enum { SIGNS = 29, SCREENS = 13 };

typedef struct { const uint32_t* px; int w, h; } PICTURE;      /* 0xAARRGGBB */
typedef struct { uint32_t w, rows[24]; } LETTER_SHAPE;         /* a bit a dot, the lowest on the left */

typedef struct {
    LETTER_SHAPE letters[95];   /* from the space on */
    PICTURE signs[SIGNS], logos[2], screens[SCREENS];
    int plain_buttons;          /* the buttons' signs are discs, without a fist or a foot */
    uint16_t* face;             /* faces portraits of face_size squared, 565 */
    int faces, face_size;
} GAME_PICTURES;

/* a whole file of the game's by its name on the Dreamcast's disc, allocated; 0 when it has none */
typedef int (*MOVELIST_READ)(const char* name, uint8_t** data, uint32_t* size);

int movelist_game(GAME_PICTURES* g, MOVELIST_READ read);        /* 0 when something is missing */
void movelist_game_free(GAME_PICTURES* g);

#endif
