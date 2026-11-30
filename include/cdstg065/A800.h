// A800.h -- what cdstg065's map unit defines (src/cdstg065/A800.c; placeholder names, R7)

#ifndef CDSTG065_A800_H
#define CDSTG065_A800_H

#include "cdstg/cdstg.h"

s32  func_80159800( s32 kind );
void func_8015985C( void );
void func_80159914( void );
void func_80159AD8( s32 n );
void func_80159B94( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80159AC0( void );
void func_801599CC( void );
void func_80159A48( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A1D0[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015A208[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_8015AC0C;     // the phase of the first colour wave
extern s32                  D_8015AC10;     // the phase of the second colour wave
extern s32                  D_8015AC14;     // the phase of the third colour wave
extern DR_MODE              D_8015AC20[2];  // per buffer: the draw mode of D_8015AC38
extern POLY_G4              D_8015AC38[2];  // per buffer: a quad over the screen

#endif /* CDSTG065_A800_H */
