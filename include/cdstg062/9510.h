// 9510.h -- what cdstg062's map unit defines (src/cdstg062/9510.c; placeholder names, R7)

#ifndef CDSTG062_9510_H
#define CDSTG062_9510_H

#include "cdstg/cdstg.h"

s32  func_80158560( s32 kind );
void func_801585BC( void );
void func_80158674( void );
s32  func_80158510( void );
void func_80158538( void );
void func_8015872C( s32 n );
void func_801589A0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_80158DFC( unkActorBody_t *body, s32 x, s32 z );
s32  func_80159008( unkActorBody_t *body, s32 *dx, s32 *dz );
void func_80159470( s32 n, UnkActor_8003ADE8 *actor );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_801598EC[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern s16                  D_801598AC[2][4][4];    // per set and sprite of func_8015872C: x, y, both * 16
extern DR_MODE              D_80159930[2];      // per buffer: the draw mode of D_80159960
extern DR_MODE              D_80159948[2];      // per buffer: the draw mode of D_80159A00
extern SPRT                 D_80159960[2][4];   // per buffer: four semi-transparent sprites
extern SPRT                 D_80159A00[2][4];   // per buffer: four more (code 0x67)
extern unk800D2D38_t        D_80159AA0[32];     // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern TILE                 D_8015A4D8[2];      // per buffer: a blue screen-wide tile
extern s32                  D_8015A4A4;     // the party leader's x last frame (func_80159470)
extern s32                  D_8015A4A8;     // and z
extern u8                   D_8015A4B0[6][6];   // the 3 x 3 tiles about a place in half tiles: their
                                                // ground kinds (func_80158DFC)

#endif /* CDSTG062_9510_H */
