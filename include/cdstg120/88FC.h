// 88FC.h -- what cdstg120's map unit defines (src/cdstg120/88FC.c; placeholder names, R7)

#ifndef CDSTG120_88FC_H
#define CDSTG120_88FC_H

#include "cdstg/cdstg.h"

void func_801578FC( void );
s32  func_80157A48( unk800D2D38_t *rec );
void func_80157A98( unk800D2D38_t *rec );
void func_80157AEC( s32 id );
s32  func_80157C84( void );
void func_8015827C( void );
void func_80158264( void );
void func_80157BC0( s32 id );
void func_80157B4C( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_80158720[];   // the handler table main dispatches through
extern unk800D2D38_t D_80158800[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG120_88FC_H */
