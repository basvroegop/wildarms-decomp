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
void func_8015B630( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015B968( unk800D2D38_t *rec );
s32  func_8015B900( void );
s32  func_8015BA30( void );
void func_8015BAA4( void );
s32  func_8015B360( void );
s32  func_8015B138( void );
void func_8015B7F0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015BEC0[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015BD84[6][8];   // the six quads' corners about the view's origin
extern unkStageSpot_t       *D_8015BEA4[7]; // the party's spot lists, by script variable 0
extern unk800D2D38_t D_8015BF00[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015C908[2];  // per buffer: the draw mode of D_8015C920
extern POLY_G4              D_8015C920[2][6];   // per buffer: six quads

#endif /* CDSTG119_C110_H */
