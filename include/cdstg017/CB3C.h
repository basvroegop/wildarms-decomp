// CB3C.h -- what cdstg017's map unit defines (src/cdstg017/CB3C.c; placeholder names, R7)

#ifndef CDSTG017_CB3C_H
#define CDSTG017_CB3C_H

#include "cdstg/cdstg.h"

void func_8015BB3C( s32 n );
void func_8015BC28( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C0F0[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015C128[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015CB30[2];  // per buffer: the draw mode of D_8015CB48
extern SPRT                 D_8015CB48[2];  // per buffer: a sprite over the screen

#endif /* CDSTG017_CB3C_H */
