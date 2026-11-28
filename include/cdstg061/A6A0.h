// A6A0.h -- what cdstg061's map unit defines (src/cdstg061/A6A0.c; placeholder names, R7)

#ifndef CDSTG061_A6A0_H
#define CDSTG061_A6A0_H

#include "cdstg/cdstg.h"

s32  func_801596A0( s32 kind );
void func_80159E84( void );
void func_801596FC( s32 n );
void func_80159744( void );
void func_80159BF4( s32 id );
void func_80159D08( s32 id );
void func_801597D0( s32 n );
void func_801598B4( unk800D2D38_t *rec );
void func_80159A20( s32 n );
void func_80159ADC( unk800D2D38_t *rec );
void func_80159C3C( unk800D2D38_t *rec );
void func_80159D50( unk800D2D38_t *rec );
void func_80159E18( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015A158[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015A1A8[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG061_A6A0_H */
