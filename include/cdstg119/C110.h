// C110.h -- what cdstg119's map unit defines (src/cdstg119/C110.c; placeholder names, R7)

#ifndef CDSTG119_C110_H
#define CDSTG119_C110_H

#include "cdstg/cdstg.h"

s32  func_8015B194( s32 kind );
void func_8015BA38( void );
void func_8015B1F0( void );
void func_8015B2A8( void );
void func_8015B3FC( s32 n );
s32  func_8015B110( void );
void func_8015B444( void );
void func_8015B920( s32 id );
void func_8015B4D0( s32 n );
void func_8015B630( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015B968( unk800D2D38_t *rec );
s32  func_8015B900( void );
s32  func_8015BA30( void );
void func_8015BAA4( void );
s32  func_8015B360( void );
s32  func_8015B138( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015BEC0[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015BF00[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG119_C110_H */
