// AAD0.h -- what cdstg066's map unit defines (src/cdstg066/AAD0.c; placeholder names, R7)

#ifndef CDSTG066_AAD0_H
#define CDSTG066_AAD0_H

#include "cdstg/cdstg.h"

s32  func_80159E58( s32 kind );
void func_8015A020( void );
void func_8015A0D8( void );
void func_80159D78( s32 n );
void func_80159DC0( s32 n );
s32  func_80159E0C( s32 n );
s32  func_80159AD0( void );
void func_80159EB4( s32 id );
void func_80159B20( s32 n );
void func_80159C44( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80159EFC( void );
void func_80159AF8( void );
s32  func_8015A190( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A43C[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015A480[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015AE88[2];  // per buffer: the draw mode of D_8015AEA0
extern POLY_G3              D_8015AEA0[2][2];   // per buffer: two triangles over the screen

#endif /* CDSTG066_AAD0_H */
