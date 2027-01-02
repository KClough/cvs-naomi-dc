/*
 * movelist.h  The move list on a handheld's second screen (movelist.c)
 */

#ifndef MOVELIST_H
#define MOVELIST_H

#include <stdint.h>

#include "movelist_game.h"

/* what the list shows: it is drawn again only when this changes */
typedef struct {
    int8_t pl_type[2], groove[2], ex[2], person[2];
    int8_t there[2];            /* standing in the fight; until then the opponent is not shown */
    int8_t playing;             /* 0: the attract, where nobody plays */
    char label[2][4][4];        /* each player's LP, HP, LK and HK, as the handheld's buttons are marked */
} MOVELIST_STATE;

int movelist_read(MOVELIST_READ read);  /* its pictures, from the game; 0 when they are not all there */
void movelist_drop(void);               /* and let go */
/* side: 0 or 1, the player whose list it is; the page is kept within the list. 1024x768, XRGB8888 */
void movelist_draw(uint32_t* px, const MOVELIST_STATE* s, int side, int* page);

void movelist_open(void* sdl_window);   /* CVSPRO_LIST_DISPLAY (a connector, "DSI-1") turns it on */
void movelist_frame(void);              /* once a picture, from the game's thread */
void movelist_close(void);              /* before SDL closes the display */

#endif
