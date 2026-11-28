// 83FC.h -- what cdstg038's map unit defines (src/cdstg038/83FC.c; placeholder names, R7)

#ifndef CDSTG038_83FC_H
#define CDSTG038_83FC_H

#include "cdstg/cdstg.h"

s32  func_801573FC( s32 kind );
void func_80157458( s32 n );
void func_801574A0( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_801592A0[];   // the handler table main dispatches through

#endif /* CDSTG038_83FC_H */
