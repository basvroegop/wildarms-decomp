// 9510.h -- what cdstg062's map unit defines (src/cdstg062/9510.c; placeholder names, R7)

#ifndef CDSTG062_9510_H
#define CDSTG062_9510_H

#include "cdstg/cdstg.h"

s32  func_80158560( s32 kind );
void func_801585BC( void );
void func_80158674( void );
s32  func_80158510( void );
void func_80158538( void );
void func_8015872C( s32 n );
void func_801589A0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159470( unk800D2D38_t *rec, char **argv );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801598EC[2];  // the handler table main dispatches through

#endif /* CDSTG062_9510_H */
