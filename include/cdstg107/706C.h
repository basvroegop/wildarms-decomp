// 706C.h -- what cdstg107's map unit defines (src/cdstg107/706C.c; placeholder names, R7)

#ifndef CDSTG107_706C_H
#define CDSTG107_706C_H

#include "cdstg/cdstg.h"

// one of the 64 particles of D_80157690 (placeholder names, R7): func_8015606C starts it
typedef struct {
    s16     unk_0;      // x, in 16ths
    s16     unk_2;      // z
    s16     unk_4;      // step in x
    s16     unk_6;      // step in z
    s16     unk_8;      // delay (func_801561B0: 4 i)
    s16     unk_A;
} unkStage107Particle_t;

void func_8015606C( s32 i );
void func_801561B0( s32 n );
void func_801562EC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_801565C4( s32 n );
void func_801567B8( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156C48[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80156C88[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80157088[32]; // the animation records of the records
extern unkStage107Particle_t D_80157690[64]; // the particles
extern DR_MODE              D_80157998[2];  // per buffer: the particles' draw mode
extern SPRT                 D_801579B0[2][64]; // per buffer: the particles' sprites

#endif /* CDSTG107_706C_H */
