// 73D8.h -- what cdstg125's map unit defines (src/cdstg125/73D8.c; placeholder names, R7)

#ifndef CDSTG125_73D8_H
#define CDSTG125_73D8_H

#include "cdstg/cdstg.h"

void func_801563D8( s32 n );
void func_801564C4( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80156610( s32 n );
void func_801566B8( unk800D2D38_t *rec );
void func_801566D4( s32 n );
void func_801567C0( unk800D2D38_t *rec );
void func_80156860( s32 n );
void func_80156C2C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015724C( s32 id );
void func_80157298( unk800D2D38_t *rec );
void func_8015750C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801578A0[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80157900[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG125_73D8_H */
