// 50C4.h -- what cdstg080's map unit defines (src/cdstg080/50C4.c; placeholder names, R7)

#ifndef CDSTG080_50C4_H
#define CDSTG080_50C4_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  Map_IsAnimDone( progRec_t *rec );
void Map_StartBand( s32 n );
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_801544DC( s32 n );
void func_801545C8( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_801547EC( s32 n );
void func_801549B8( progRec_t *rec );
void func_80154B08( s32 n );
void func_80154BE0( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80155040[2];  // per buffer: the draw mode of D_801550B0
extern SPRT                 D_80155058[2];  // per buffer: Map_StartBand's band
extern DR_TWIN              D_80155080[2][2];   // per buffer: the band's texture windows
extern SPRT                 D_801550B0[2][240]; // per buffer: one sprite per screen line
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // per record: the animation of func_801547EC's
extern s32                  D_80158034;     // a wave phase (Map_StartBand clears it)
extern DR_MODE              D_80158040[2];  // per buffer: the draw mode of D_80155058

#endif /* CDSTG080_50C4_H */
