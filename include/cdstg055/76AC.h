// 76AC.h -- what cdstg055's map unit defines (src/cdstg055/76AC.c; placeholder names, R7)

#ifndef CDSTG055_76AC_H
#define CDSTG055_76AC_H

#include "cdstg/cdstg.h"

s32  func_801566AC( void );
void func_801566D4( s32 n );
void func_80156750( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156B68[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80156BA0[32]; // the records main runs the program for

#endif /* CDSTG055_76AC_H */
