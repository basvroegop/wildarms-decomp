// 9718.h -- what cdstg058's map unit defines (src/cdstg058/9718.c; placeholder names, R7)

#ifndef CDSTG058_9718_H
#define CDSTG058_9718_H

#include "cdstg/cdstg.h"

s32  func_80158718( s32 kind );
void func_80158774( void );
void func_8015882C( void );
void func_801589F0( s32 n );
void func_80158AAC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801589D8( void );
void func_801588E4( void );
void func_80158960( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801590E8[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80159120[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_80159B24;     // the phase of the first colour wave
extern s32                  D_80159B28;     // the phase of the second colour wave
extern s32                  D_80159B2C;     // the phase of the third colour wave
extern DR_MODE              D_80159B38[2];  // per buffer: the draw mode of D_80159B50
extern POLY_G4              D_80159B50[2];  // per buffer: a quad over the screen

#endif /* CDSTG058_9718_H */
