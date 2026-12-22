// 8FAC.h -- what cdstg086's map unit defines (src/cdstg086/8FAC.c; placeholder names, R7)

#ifndef CDSTG086_8FAC_H
#define CDSTG086_8FAC_H

#include "cdstg/cdstg.h"

void func_80157FC4( s32 n );
void func_8015807C( progRec_t *rec );
void func_8015817C( s32 n );
void func_80158238( progRec_t *rec );
void func_80158338( s32 id );
void func_80158384( progRec_t *rec );
void func_80158550( progRec_t *rec );
void func_801585C8( s32 id );
void func_80158614( progRec_t *rec );
void func_801587AC( progRec_t *rec );
void func_80157FAC( void );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[6]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG086_8FAC_H */
