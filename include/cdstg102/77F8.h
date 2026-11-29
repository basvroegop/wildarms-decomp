// 77F8.h -- what cdstg102's map unit defines (src/cdstg102/77F8.c; placeholder names, R7)

#ifndef CDSTG102_77F8_H
#define CDSTG102_77F8_H

#include "cdstg/cdstg.h"

void func_801567F8( s32 n );
void func_80156A80( unk800D2D38_t *rec );
void func_80156D88( s32 n );
void func_80156FE8( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157A20[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80157A60[32]; // the records main runs the program for
extern unkActorAnim_t       D_80157E60[32]; // the animation records of the records

#endif /* CDSTG102_77F8_H */
