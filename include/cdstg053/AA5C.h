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
void func_80159B84( unk800D2D38_t *rec, char **argv, u32 arg );
void func_80159D28( unk800D2D38_t *rec, char **argv );
void func_80159E04( s32 n );
void func_80159FF8( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A3B4[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015A418[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG053_AA5C_H */
