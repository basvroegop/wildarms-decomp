// CA10.h -- what cdstg036's map unit defines (src/cdstg036/CA10.c; placeholder names, R7)

#ifndef CDSTG036_CA10_H
#define CDSTG036_CA10_H

#include "cdstg/cdstg.h"

void func_8015D420( void );
void func_8015D4E4( void );
void func_8015D4CC( void );
void func_8015D48C( void );
void func_8015CF28( unk800D2D38_t *rec );
s32  func_8015C1D0( void );
void func_8015BA10( s32 n );
void func_8015BD1C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015C21C( s32 n, UnkActor_8003ADE8 *actor );
void func_8015C4DC( s32 n, char **argv );
void func_8015CA00( s32 n, UnkActor_8003ADE8 *actor );
void func_8015CCA4( s32 n );
void func_8015CD54( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015CEDC( s32 n );
s32  func_8015D2A0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015D7EC[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s8                   D_8015D7CC[32]; // the shake of func_8015CA00's actor: x offsets
extern char                 *D_8015D81C;    // the word func_8015D2A0 looks for ("Emiko")
extern u16                  D_8015D850[256];   // the colours func_8015CF28 loads
extern POLY_FT4             D_8015DA50[2][120]; // per buffer: the wave's strips

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_TWIN              D_8015FFD0[2][2];   // per buffer: the strips' texture windows
extern DR_MODE              D_80160000[2];  // per buffer: the draw mode of D_80160A20
extern unk800D2D38_t        D_80160018[32]; // the records main runs the program for
extern POLY_G4              D_80160A20[2];  // per buffer: a quad over the screen

#endif /* CDSTG036_CA10_H */
