// D6A0.h -- what cdstg070's map unit defines (src/cdstg070/D6A0.c; placeholder names, R7)

#ifndef CDSTG070_D6A0_H
#define CDSTG070_D6A0_H

#include "cdstg/cdstg.h"

void func_8015C6A0( s32 n );
void func_8015C7FC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  D_8015CC70;     // 1 once func_8015C6A0 has set up the quads

// this unit's .data
extern unkStageHandler_t    D_8015CC74[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015CCB0[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_8015D6B8[2][2];   // per buffer: two textured quads

#endif /* CDSTG070_D6A0_H */
