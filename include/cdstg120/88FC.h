// 88FC.h -- what cdstg120's map unit defines (src/cdstg120/88FC.c; placeholder names, R7)

#ifndef CDSTG120_88FC_H
#define CDSTG120_88FC_H

#include "cdstg/cdstg.h"

void func_801578FC( void );
s32  func_80157A48( unk800D2D38_t *rec );
void func_80157A98( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_80158720[];   // the handler table main dispatches through

#endif /* CDSTG120_88FC_H */
