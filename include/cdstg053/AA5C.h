// AA5C.h -- what cdstg053's map unit defines (src/cdstg053/AA5C.c; placeholder names, R7)

#ifndef CDSTG053_AA5C_H
#define CDSTG053_AA5C_H

#include "cdstg/cdstg.h"

s32  func_80159EF4( unk800D2D38_t *rec );
s32  func_80159A5C( void );
void func_80159F44( unk800D2D38_t *rec );
void func_80159F98( s32 id );
void func_80159FE0( unk800D2D38_t *rec );
void func_80159A84( s32 n );
void func_80159B84( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80159D28( s32 n, UnkActor_8003ADE8 *actor );
void func_80159E04( s32 n );
void func_80159FF8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A3B4[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015A418[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_8015A818[32]; // per record: the animation of func_80159E04's

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             D_8015AE20[2][6];   // per buffer: func_80159A84's six quads

#endif /* CDSTG053_AA5C_H */
