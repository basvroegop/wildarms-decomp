// otherxa.h -- recorded sound of another game's disc (otherxa.c), for othermusic.c
#ifndef SYS_OTHERXA_H
#define SYS_OTHERXA_H

#include "othermusic.h"

int OtherXa_Make( otherDisc_t *disc, int file, const otherPiece_t *piece, const volatile int *stop, otherSound_t *to, char *why, int size );

#endif
