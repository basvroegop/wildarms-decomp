// 9B60.h -- what cdstg046's map unit defines (src/cdstg046/9B60.c; placeholder names, R7)

#ifndef CDSTG046_9B60_H
#define CDSTG046_9B60_H

#include "cdstg/cdstg.h"

s32  func_80158B60( s32 kind );
void func_80158BBC( void );
void func_80158C8C( void );
void func_80158C74( void );
s32  func_801594B4( UnkActor_8003ADE8 *actor );
void func_80158CA0( s32 n );
void func_80158EAC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015926C( s32 n );
void func_80159334( unk800D2D38_t *rec );
void func_80159500( unk800D2D38_t *rec, char **argv );
void func_80159CC4( s32 n );
void func_80159DE0( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A5CC[4];  // the handler table main dispatches through

#endif /* CDSTG046_9B60_H */
