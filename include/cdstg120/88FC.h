// 88FC.h -- what cdstg120's map unit defines (src/cdstg120/88FC.c; placeholder names, R7)

#ifndef CDSTG120_88FC_H
#define CDSTG120_88FC_H

#include "cdstg/cdstg.h"

void func_801578FC( void );
s32  func_80157A48( progRec_t *rec );
void func_80157A98( progRec_t *rec );
void func_80157AEC( s32 id );
s32  func_80157C84( void );
void func_8015827C( void );
void func_80158264( void );
void func_80157BC0( s32 id );
void func_80157B4C( void );
void func_80157968( s32 n );
void func_80157B34( progRec_t *rec );
void func_80157C0C( progRec_t *rec );
void func_80157CB8( s32 n, fldActor_t *actor );
void func_80157F5C( s32 n, fldActor_t *actor );
void func_80158290( void );
void func_801582E4( void );
void func_80158364( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[5]; // the program's effects, by number

// this unit's .data (still asm)
extern s8                   D_80158700[32]; // the shake of func_80157CB8's actor: x offsets
extern layerSpot_t          *D_801587B8[5]; // the party's spot lists, by script variable 0
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern s16                  D_80159208[31]; // the kept unk_19 of the map's rectangles

#endif /* CDSTG120_88FC_H */
