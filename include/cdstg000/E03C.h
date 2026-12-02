// E03C.h -- what cdstg000's map unit defines (src/cdstg000/E03C.c; placeholder names, R7)

#ifndef CDSTG000_E03C_H
#define CDSTG000_E03C_H

#include "cdstg/cdstg.h"

s32  func_8015EAA0( s32 kind );
void func_8015D098( s32 n );
void func_8015D4B4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015DD98( s32 n );
void func_8015E028( unk800D2D38_t *rec );
void func_8015E404( s32 n );
void func_8015E5C8( unk800D2D38_t *rec );
void func_8015E6B8( unk800D2D38_t *rec );
void func_8015E824( s32 n );
void func_8015E910( unk800D2D38_t *rec );
void func_8015EAFC( s32 n );
void func_8015EB8C( unk800D2D38_t *rec );
void func_8015EDC8( unk800D2D38_t *rec );
void func_8015EE48( s32 n );
void func_8015EEC8( unk800D2D38_t *rec );
void func_8015F020( s32 n );
void func_8015F0A0( unk800D2D38_t *rec );
void func_8015F198( s32 n );
void func_8015F218( unk800D2D38_t *rec );
void func_8015D080( void );
s32  func_8015D03C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  D_8015F63C[8][2];   // the spots of func_8015EEC8's actor: x, z
extern s16                  D_8015F65C[4][2];   // the spots of func_8015F0A0's actor
extern s16                  D_8015F66C[10][2];  // the spots of func_8015F218's actor
extern unk800D2D38_t        D_8015F710[32];     // the records main runs the program for
extern unkActorAnim_t       D_8015FB10[32];     // the animation records of the records

// this unit's .data
extern unkStageHandler_t    D_8015F694[9];

// this unit's data past the program image (its bss; the modules do not model it yet)
extern u32                  D_8015F638;         // a frame count (func_8015D4B4)
extern DR_MODE              D_80160118[2][3];   // per buffer: the draw modes of D_80160160
extern POLY_G4              D_80160160[2][3];   // per buffer: three shaded bands
extern SVECTOR              D_80160238[3];      // their points
extern POLY_FT4             D_80160258[2][6];   // per buffer: six textured quads
extern SVECTOR              D_80160438[6];      // their points
extern DR_TWIN              D_80160468[2][2];   // per buffer: their texture windows  // the handler table main dispatches through

#endif /* CDSTG000_E03C_H */
