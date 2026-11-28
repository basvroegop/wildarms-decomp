// 98B4.h -- what cdstg106's map unit defines (src/cdstg106/98B4.c; placeholder names, R7)

#ifndef CDSTG106_98B4_H
#define CDSTG106_98B4_H

#include "cdstg/cdstg.h"

s32  func_80159804( s32 kind );
void func_801588B4( s32 n );
void func_80158A1C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80158BC8( s32 n );
void func_80158E48( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015911C( s32 n );
void func_801592C0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801598A4( s32 n );
void func_8015990C( unk800D2D38_t *rec );
void func_80159B5C( unk800D2D38_t *rec );
void func_80159C94( s32 id );
void func_80159CE0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A0A8[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015A108[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG106_98B4_H */
