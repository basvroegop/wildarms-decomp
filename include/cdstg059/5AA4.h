// 5AA4.h -- what cdstg059's map unit defines (src/cdstg059/5AA4.c; placeholder names, R7)

#ifndef CDSTG059_5AA4_H
#define CDSTG059_5AA4_H

#include "cdstg/cdstg.h"

void func_80154AA4( void );
void func_80154B24( s32 n );
void func_80154C10( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154DC0( s32 n );
void func_801550CC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801558C0[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern POLY_FT4             D_80155900[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_80157E80[2][2];   // per buffer: the strips' texture windows
extern unk800D2D38_t        D_80157EB0[32];     // the records main runs the program for
extern DR_MODE              D_801588B8[2];      // per buffer: func_80154B24's draw mode
extern SPRT                 D_801588D0[2];      // per buffer: its sprite

#endif /* CDSTG059_5AA4_H */
