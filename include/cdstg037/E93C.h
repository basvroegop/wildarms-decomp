// E93C.h -- what cdstg037's map unit defines (src/cdstg037/E93C.c; placeholder names, R7)

#ifndef CDSTG037_E93C_H
#define CDSTG037_E93C_H

#include "cdstg/cdstg.h"

s32  func_8015D9C0( s32 kind );
void func_8015E264( void );
void func_8015DA1C( void );
void func_8015DAD4( void );
void func_8015DC28( s32 n );
s32  func_8015D93C( void );
void func_8015DC70( void );
void func_8015E14C( s32 id );
void func_8015DCFC( s32 n );
void func_8015DE5C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015E194( unk800D2D38_t *rec );
s32  func_8015E12C( void );
s32  func_8015E25C( void );
void func_8015E2D0( void );
s32  func_8015DB8C( void );
s32  func_8015D964( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E6EC[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015E730[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG037_E93C_H */
