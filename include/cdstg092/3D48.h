// 3D48.h -- what cdstg092's map unit defines (src/cdstg092/3D48.c; placeholder names, R7)

#ifndef CDSTG092_3D48_H
#define CDSTG092_3D48_H

#include "cdstg/cdstg.h"

s32  func_8015355C( s32 kind );
s32  func_80153954( unk800D2D38_t *rec );
void func_80152D48( s32 n );
void func_80152F08( unk800D2D38_t *rec );
void func_80153018( s32 n );
void func_80153104( unk800D2D38_t *rec );
void func_80153220( s32 n );
void func_80153410( unk800D2D38_t *rec );
void func_801535B8( s32 n );
void func_80153704( unk800D2D38_t *rec );
void func_801539A4( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80153D4C[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80153DA8[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_801541A8[32]; // the animation records of the records

#endif /* CDSTG092_3D48_H */
