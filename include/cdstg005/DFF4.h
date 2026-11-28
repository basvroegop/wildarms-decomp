// DFF4.h -- what cdstg005's map unit defines (src/cdstg005/DFF4.c; placeholder names, R7)

#ifndef CDSTG005_DFF4_H
#define CDSTG005_DFF4_H

#include "cdstg/cdstg.h"

s32  func_8015D230( s32 kind );
s32  func_8015D208( void );
s32  func_8015D10C( void );
void func_8015D904( s32 id );
s32  func_8015DFBC( UnkActor_8003ADE8 *actor );
s32  func_8015D0C4( void );
void func_8015D3C0( u8 *dst, u8 *src );
void func_8015D134( void );
s32  func_8015D28C( s32 n );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern unkStageHandler_t    D_8016012C[];   // the handler table main dispatches through
extern unk800D2D38_t D_801601F8[32];    // the records main runs the program for (the map descriptor points here)
extern s32                  D_801600EC;

#endif /* CDSTG005_DFF4_H */
