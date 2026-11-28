// A800.h -- what cdstg065's map unit defines (src/cdstg065/A800.c; placeholder names, R7)

#ifndef CDSTG065_A800_H
#define CDSTG065_A800_H

#include "cdstg/cdstg.h"

s32  func_80159800( s32 kind );
void func_8015985C( void );
void func_80159914( void );
void func_80159AD8( s32 n );
void func_80159B94( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159AC0( void );
void func_801599CC( void );
void func_80159A48( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A1D0[1];  // the handler table main dispatches through

#endif /* CDSTG065_A800_H */
