// 9290.h -- what cdstg041's map unit defines (src/cdstg041/9290.c; placeholder names, R7)

#ifndef CDSTG041_9290_H
#define CDSTG041_9290_H

#include "cdstg/cdstg.h"

s32  func_801582B8( s32 kind );
void func_80158314( s32 n );
s32  func_80159240( unk800D2D38_t *rec );
s32  func_80158290( void );
void func_8015835C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_801597A8[];   // the handler table main dispatches through

#endif /* CDSTG041_9290_H */
