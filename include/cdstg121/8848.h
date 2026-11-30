// 8848.h -- what cdstg121's map unit defines (src/cdstg121/8848.c; placeholder names, R7)

#ifndef CDSTG121_8848_H
#define CDSTG121_8848_H

#include "cdstg/cdstg.h"

void func_80157AF4( void );
void func_80157848( s32 n );
void func_801578F8( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157DDC[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80157E18[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80158218[32]; // per record: the animation of func_80157848's

#endif /* CDSTG121_8848_H */
