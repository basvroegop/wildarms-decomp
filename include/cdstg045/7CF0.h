// 7CF0.h -- what cdstg045's map unit defines (src/cdstg045/7CF0.c; placeholder names, R7)

#ifndef CDSTG045_7CF0_H
#define CDSTG045_7CF0_H

#include "cdstg/cdstg.h"

s32  func_80156CF0( void );
void func_80156D18( s32 n );
void func_80156DF8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80156EA8( s32 n );
void func_80157140( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801573C8( void );
void func_801573B0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157644[2];  // the handler table main dispatches through

#endif /* CDSTG045_7CF0_H */
