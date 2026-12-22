// E03C.h -- what cdstg000's map unit defines (src/cdstg000/E03C.c; placeholder names, R7)

#ifndef CDSTG000_E03C_H
#define CDSTG000_E03C_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void func_8015D098( s32 n );
void func_8015D4B4( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_8015DD98( s32 n );
void func_8015E028( progRec_t *rec );
void Map_StartSwayRisers( s32 n );
void Map_StepSwayRisers( progRec_t *rec );
void func_8015E6B8( progRec_t *rec );
void func_8015E824( s32 n );
void func_8015E910( progRec_t *rec );
void Map_StartSparkRing( s32 n );
void Map_StepSparkRing( progRec_t *rec );
void Map_StepRingSpark( progRec_t *rec );
void Map_StartActorSpots8( s32 n );
void Map_StepActorSpots8( progRec_t *rec );
void Map_StartActorSpots4( s32 n );
void Map_StepActorSpots4( progRec_t *rec );
void Map_StartActorSpots10( s32 n );
void Map_StepActorSpots10( progRec_t *rec );
void Map_SetStepSound( void );
s32  func_8015D03C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s16                  D_8015F63C[8][2];   // the spots of Map_StepActorSpots8's actor: x, z
extern s16                  D_8015F65C[4][2];   // the spots of Map_StepActorSpots4's actor
extern s16                  D_8015F66C[10][2];  // the spots of Map_StepActorSpots10's actor
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32];    // the records' animations

// this unit's .data
extern mapHandler_t         mapHandlers[9]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern u32                  D_8015F638;         // a frame count (func_8015D4B4)
extern DR_MODE              D_80160118[2][3];   // per buffer: the draw modes of D_80160160
extern POLY_G4              D_80160160[2][3];   // per buffer: three shaded bands
extern SVECTOR              D_80160238[3];      // their points
extern POLY_FT4             D_80160258[2][6];   // per buffer: six textured quads
extern SVECTOR              D_80160438[6];      // their points
extern DR_TWIN              D_80160468[2][2];   // per buffer: their texture windows  // the handler table main dispatches through

#endif /* CDSTG000_E03C_H */
