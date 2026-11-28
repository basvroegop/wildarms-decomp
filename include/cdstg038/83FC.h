// 83FC.h -- what cdstg038's map unit defines (src/cdstg038/83FC.c; placeholder names, R7)

#ifndef CDSTG038_83FC_H
#define CDSTG038_83FC_H

#include "cdstg/cdstg.h"

s32  func_801573FC( s32 kind );
void func_80157458( s32 n );
void func_801574A0( void );
void func_80158E88( s32 id );
void func_8015752C( s32 n );
void func_80157B24( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015846C( s32 n );
void func_801586F4( unk800D2D38_t *rec );
void func_80158844( s32 n );
void func_801589A8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158B04( s32 n );
void func_80158C2C( unk800D2D38_t *rec );
void func_80158ED0( unk800D2D38_t *rec );
void func_80158F98( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801592A0[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_801592F8[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG038_83FC_H */
