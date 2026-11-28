// F068.h -- what cdstg073's map unit defines (src/cdstg073/F068.c; placeholder names, R7)

#ifndef CDSTG073_F068_H
#define CDSTG073_F068_H

#include "cdstg/cdstg.h"

void func_8015E068( s32 n );
void func_8015E154( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015E2A0( s32 n );
void func_8015E348( unk800D2D38_t *rec );
void func_8015E364( s32 n );
void func_8015E450( unk800D2D38_t *rec );
void func_8015E4F0( s32 n );
void func_8015E8BC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015EEDC( s32 id );
void func_8015EF28( unk800D2D38_t *rec );
void func_8015F19C( unk800D2D38_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015F530[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015F590[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG073_F068_H */
