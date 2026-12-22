// 706C.h -- what cdstg107's map unit defines (src/cdstg107/706C.c; placeholder names, R7)

#ifndef CDSTG107_706C_H
#define CDSTG107_706C_H

#include "cdstg/cdstg.h"

// one of the 64 particles of D_80157690 (placeholder names, R7): Map_ResetFountainPoint starts it
typedef struct {
    s16     unk_0;      // x, in 16ths
    s16     unk_2;      // z
    s16     unk_4;      // step in x
    s16     unk_6;      // step in z
    s16     unk_8;      // delay (Map_StartFountain: 4 i)
    s16     unk_A;
} unkStage107Particle_t;

void Map_ResetFountainPoint( s32 i );
void Map_StartFountain( s32 n );
void Map_StepFountain( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartRisers( s32 n );
void Map_StepRisers( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern unkStage107Particle_t D_80157690[64]; // the particles
extern DR_MODE              D_80157998[2];  // per buffer: the particles' draw mode
extern SPRT                 D_801579B0[2][64]; // per buffer: the particles' sprites

#endif /* CDSTG107_706C_H */
