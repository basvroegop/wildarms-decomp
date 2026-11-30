// B820.h -- what cdstg043's map unit defines (src/cdstg043/B820.c; placeholder names, R7)

#ifndef CDSTG043_B820_H
#define CDSTG043_B820_H

#include "cdstg/cdstg.h"

void func_8015AACC( void );
void func_8015A820( s32 n );
void func_8015A8D0( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015ADB4[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015ADF0[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_8015B1F0[32]; // per record: the animation of func_8015A820's

#endif /* CDSTG043_B820_H */
