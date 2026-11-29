// E93C.h -- what cdstg037's map unit defines (src/cdstg037/E93C.c; placeholder names, R7)

#ifndef CDSTG037_E93C_H
#define CDSTG037_E93C_H

#include "cdstg/cdstg.h"

s32  func_8015D9C0( s32 kind );
void func_8015E264( void );
void func_8015DA1C( void );
void func_8015DAD4( void );
void func_8015DC28( s32 n );
s32  func_8015D93C( void );
void func_8015DC70( void );
void func_8015E14C( s32 id );
void func_8015DCFC( s32 n );
void func_8015DE5C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015E194( unk800D2D38_t *rec );
s32  func_8015E12C( void );
s32  func_8015E25C( void );
void func_8015E2D0( void );
s32  func_8015DB8C( void );
s32  func_8015D964( void );
void func_8015E01C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E6EC[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_8015E5B0[6][8];   // the six quads' corners about the view's origin
extern unkStageSpot_t       *D_8015E6D0[7]; // the party's spot lists, by script variable 0
extern unk800D2D38_t D_8015E730[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015F138[2];  // per buffer: the draw mode of D_8015F150
extern POLY_G4              D_8015F150[2][6];   // per buffer: six quads

#endif /* CDSTG037_E93C_H */
