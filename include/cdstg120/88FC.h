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
void func_80157968( s32 n );
void func_80157B34( unk800D2D38_t *rec );
void func_80157C0C( unk800D2D38_t *rec );
void func_80157CB8( s32 n, UnkActor_8003ADE8 *actor );
void func_80157F5C( s32 n, UnkActor_8003ADE8 *actor );
void func_80158290( void );
void func_801582E4( void );
void func_80158364( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158720[5];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s8                   D_80158700[32]; // the shake of func_80157CB8's actor: x offsets
extern unkStageSpot_t       *D_801587B8[5]; // the party's spot lists, by script variable 0
extern unk800D2D38_t D_80158800[32];    // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern unkActorAnim_t       D_80158C00[32]; // the animation records of the records
extern s16                  D_80159208[31]; // the kept unk_19 of the map's rectangles

#endif /* CDSTG120_88FC_H */
