// 49C0.h -- what cdstg068's map unit defines (src/cdstg068/49C0.c; placeholder names, R7)

#ifndef CDSTG068_49C0_H
#define CDSTG068_49C0_H

#include "cdstg/cdstg.h"

void func_801539D8( s32 n );
void func_80153A90( unk800D2D38_t *rec );
void func_80153B90( s32 n );
void func_80153C4C( unk800D2D38_t *rec );
void func_80153D4C( s32 id );
void func_80153D98( unk800D2D38_t *rec );
void func_80153F64( unk800D2D38_t *rec );
void func_80153FDC( s32 id );
void func_80154028( unk800D2D38_t *rec );
void func_801541C0( unk800D2D38_t *rec );
void func_801539C0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80154500[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80154560[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80154960[32]; // the animation records of the records

#endif /* CDSTG068_49C0_H */
