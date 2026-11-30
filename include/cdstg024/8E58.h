// 8E58.h -- what cdstg024's map unit defines (src/cdstg024/8E58.c; placeholder names, R7)

#ifndef CDSTG024_8E58_H
#define CDSTG024_8E58_H

#include "cdstg/cdstg.h"

void func_80157E58( s32 n );
void func_80157F20( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158368[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_801583A0[32]; // the records main runs the program for

#endif /* CDSTG024_8E58_H */
