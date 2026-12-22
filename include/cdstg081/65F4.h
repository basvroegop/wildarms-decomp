// 65F4.h -- what cdstg081's map unit defines (src/cdstg081/65F4.c; placeholder names, R7)

#ifndef CDSTG081_65F4_H
#define CDSTG081_65F4_H

#include "cdstg/cdstg.h"

void func_801555F4( s32 n );
void func_801556B0( progRec_t *rec );
void func_8015586C( s32 n );
void func_801558C0( progRec_t *rec );
void func_80155AEC( s32 n );
void func_80155B48( progRec_t *rec );
void func_80155D30( progRec_t *rec );
void func_80155798( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[4]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG081_65F4_H */
