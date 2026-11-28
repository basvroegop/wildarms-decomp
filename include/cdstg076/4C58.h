// 4C58.h -- what cdstg076's map unit defines (src/cdstg076/4C58.c; placeholder names, R7)

#ifndef CDSTG076_4C58_H
#define CDSTG076_4C58_H

#include "cdstg/cdstg.h"

void func_80153C58( s32 n );
void func_80153D38( unk800D2D38_t *rec, char **argv );
void func_80153DDC( s32 n );
void func_801540C0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015448C( s32 n );
void func_801545F0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80154958( s32 n );
void func_80154A5C( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80154C08( s32 n );
void func_80154CE4( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80154DDC( s32 n );
void func_80154F04( unk800D2D38_t *rec, char **argv, u32 arg );
void func_801550F4( s32 n );
void func_801551A0( unk800D2D38_t *rec );
void func_80155270( s32 n );
void func_80155420( unk800D2D38_t *rec );
void func_80155778( s32 n );
void func_801558B4( unk800D2D38_t *rec );
void func_80155AA4( s32 n );
void func_80155B8C( unk800D2D38_t *rec );
void func_80155D5C( s32 n );
void func_80155EDC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80155C70( s16 i );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156668[12];  // the handler table main dispatches through

// this unit's .data (still asm)
extern SVECTOR              D_8015DE90[];   // past the program's end (its bss)

#endif /* CDSTG076_4C58_H */
