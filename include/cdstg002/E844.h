// E844.h -- what cdstg002's map unit defines (src/cdstg002/E844.c; placeholder names, R7)

#ifndef CDSTG002_E844_H
#define CDSTG002_E844_H

#include "cdstg/cdstg.h"

void func_8015E098( void );
void func_8015E2B0( void );
void func_8015D844( s32 n );
void func_8015D9E8( unk800D2D38_t *rec );
void func_8015DB10( s32 n );
void func_8015DBB8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015DCFC( s32 n );
void func_8015DD48( unk800D2D38_t *rec );
s16  func_8015E15C( void );
void func_8015E144( void );
void func_8015E104( void );
void func_8015E184( void );
void func_8015E298( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E598[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern u16                  D_8015E5E0[256];   // the colours func_8015DD48 loads
extern u16                  D_8015E7E0[256];   // the colours func_8015E184 loads

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015E9E0[2];  // per buffer: the draw mode of func_8015DB10's quad
extern unk800D2D38_t        D_8015E9F8[32]; // the records main runs the program for
extern unkActorAnim_t       D_8015EDF8[32]; // per record: the animation of func_8015D844's
extern POLY_G4              D_8015F400[2];  // per buffer: func_8015DB10's quad

#endif /* CDSTG002_E844_H */
