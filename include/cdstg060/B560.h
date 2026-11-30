// B560.h -- what cdstg060's map unit defines (src/cdstg060/B560.c; placeholder names, R7)

#ifndef CDSTG060_B560_H
#define CDSTG060_B560_H

#include "cdstg/cdstg.h"

void func_8015A560( s32 n );
void func_8015A68C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
s16  func_8015A9F8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015AC88[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015ACC0[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015B6C8[2];  // per buffer: the draw mode of D_8015B6E0
extern SPRT                 D_8015B6E0[2][2];   // per buffer: two sprites over the screen

#endif /* CDSTG060_B560_H */
