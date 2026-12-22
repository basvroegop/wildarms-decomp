// 3D48.h -- what cdstg092's map unit defines (src/cdstg092/3D48.c; placeholder names, R7)

#ifndef CDSTG092_3D48_H
#define CDSTG092_3D48_H

#include "cdstg/cdstg.h"

s32  func_8015355C( s32 kind );
s32  func_80153954( progRec_t *rec );
void func_80152D48( s32 n );
void func_80152F08( progRec_t *rec );
void func_80153018( s32 n );
void func_80153104( progRec_t *rec );
void func_80153220( s32 n );
void func_80153410( progRec_t *rec );
void func_801535B8( s32 n );
void func_80153704( progRec_t *rec );
void func_801539A4( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG092_3D48_H */
