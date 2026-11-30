// 4C98.h -- what cdstg001's map unit defines (src/cdstg001/4C98.c; placeholder names, R7)

#ifndef CDSTG001_4C98_H
#define CDSTG001_4C98_H

#include "cdstg/cdstg.h"

void func_80153C98( s32 n );
void func_80153F40( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801545EC[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80154628[32];     // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_80155030[2][30];  // per buffer: the 5 x 6 grid's quads
extern SVECTOR              D_80155990[30];     // the grid's points
extern DR_TWIN              D_80155A80[2][2];   // per buffer: the tile's and the page's texture window

#endif /* CDSTG001_4C98_H */
