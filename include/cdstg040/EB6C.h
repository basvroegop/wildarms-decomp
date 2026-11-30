// EB6C.h -- what cdstg040's map unit defines (src/cdstg040/EB6C.c; placeholder names, R7)

#ifndef CDSTG040_EB6C_H
#define CDSTG040_EB6C_H

#include "cdstg/cdstg.h"

s32  func_8015DEEC( s32 kind );
void func_8015E000( void );
void func_8015DF48( void );
void func_8015E06C( s32 n );
void func_8015E128( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015DB6C( void );
void func_8015DEAC( void );
void func_8015DD0C( void );
void func_8015DC08( void );
void func_8015DDD4( void );
void func_8015DE40( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E788[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015E7C0[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_8015F1C4;     // the phase of the first colour wave
extern s32                  D_8015F1C8;     // the phase of the second colour wave
extern s32                  D_8015F1CC;     // the phase of the third colour wave
extern DR_MODE              D_8015F1D8[2];  // per buffer: the draw mode of D_8015F1F0
extern POLY_G4              D_8015F1F0[2];  // per buffer: a quad over the screen

#endif /* CDSTG040_EB6C_H */
