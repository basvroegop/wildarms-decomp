// B2F8.h -- what cdstg049's map unit defines (src/cdstg049/B2F8.c; placeholder names, R7)

#ifndef CDSTG049_B2F8_H
#define CDSTG049_B2F8_H

#include "cdstg/cdstg.h"

s32  func_8015B7BC( s32 kind );
void func_8015A39C( s32 n );
void func_8015A3E4( s32 n );
s32  func_8015A430( s32 n );
void func_8015A554( s32 n );
void func_8015A824( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015AD2C( s32 n );
void func_8015ADE8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015B354( s32 n );
void func_8015B454( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015B818( s32 n );
void func_8015B96C( unk800D2D38_t *rec );
s32  func_8015A47C( void );
void func_8015A2F8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015C128[4];  // the handler table main dispatches through

#endif /* CDSTG049_B2F8_H */
