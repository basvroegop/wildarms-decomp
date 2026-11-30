// 5CC4.h -- what cdstg079's map unit defines (src/cdstg079/5CC4.c; placeholder names, R7)

#ifndef CDSTG079_5CC4_H
#define CDSTG079_5CC4_H

#include "cdstg/cdstg.h"

void func_80155554( void );
void func_80154CC4( s32 n );
void func_80154DB8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80154F6C( s32 n );
void func_801551EC( unk800D2D38_t *rec );
void func_8015533C( s32 id );
void func_80155388( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015583C[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80155888[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80155C88[32]; // the animation records of the records

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80156290[2];  // per buffer: the draw mode of D_801562A8
extern SPRT                 D_801562A8[2];  // per buffer: a sprite over the screen

#endif /* CDSTG079_5CC4_H */
