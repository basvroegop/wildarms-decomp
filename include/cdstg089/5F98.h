// 5F98.h -- what cdstg089's map unit defines (src/cdstg089/5F98.c; placeholder names, R7)

#ifndef CDSTG089_5F98_H
#define CDSTG089_5F98_H

#include "cdstg/cdstg.h"

s32  func_8015570C( s32 kind );
s32  func_8015563C( progRec_t *rec );
void func_80154F98( s32 n );
void func_801551C8( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_801553DC( s32 id );
void func_80155428( progRec_t *rec, s32 i );
void func_801554D0( progRec_t *rec );
void func_8015568C( progRec_t *rec );
void func_80155768( s32 n );
void func_80155820( progRec_t *rec );
void func_80155988( progRec_t *rec );
void func_80155A18( s32 id );
void func_80155A64( progRec_t *rec );
void func_80155ACC( s32 id );
void func_80155B18( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[7]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              D_80156918[2];      // per buffer: func_80154F98's draw mode
extern SPRT                 D_80156930[2];      // per buffer: its sprite
extern DR_TWIN              D_80156958[2][2];   // per buffer: the tile's and the page's texture window

#endif /* CDSTG089_5F98_H */
