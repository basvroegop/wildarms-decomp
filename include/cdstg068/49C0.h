// 49C0.h -- what cdstg068's map unit defines (src/cdstg068/49C0.c; placeholder names, R7)

#ifndef CDSTG068_49C0_H
#define CDSTG068_49C0_H

#include "cdstg/cdstg.h"

void func_801539D8( s32 n );
void func_80153A90( progRec_t *rec );
void func_80153B90( s32 n );
void func_80153C4C( progRec_t *rec );
void func_80153D4C( s32 id );
void func_80153D98( progRec_t *rec );
void func_80153F64( progRec_t *rec );
void func_80153FDC( s32 id );
void func_80154028( progRec_t *rec );
void func_801541C0( progRec_t *rec );
void func_801539C0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80154500[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern progRec_t D_80154560[32];    // this map's progRecs (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            D_80154960[32]; // the animation records of the records

#endif /* CDSTG068_49C0_H */
