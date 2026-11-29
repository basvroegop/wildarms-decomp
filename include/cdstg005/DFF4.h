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
void func_8015D61C( s32 n );
void func_8015D838( unk800D2D38_t *rec );
void func_8015DAB4( unk800D2D38_t *rec );
void func_8015DD40( s32 n );
void func_8015DDF8( unk800D2D38_t *rec );
void func_8015E008( unk800D2D38_t *rec, char **argv );
void func_8015E358( s32 n );
void func_8015E480( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015EBB8( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015EEC0( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015F44C( s32 n );
void func_8015F6AC( unk800D2D38_t *rec, char **argv, u32 arg );
void func_8015CFF4( void );
s32  func_8015D054( void );
s32  func_8015D19C( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8016012C[9];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_801601F8[32];    // the records main runs the program for (the map descriptor points here)
extern char                 *D_801600D8[5]; // the names func_8015CFF4 copies
extern s32                  D_801600EC;     // the party leader's last x (func_8015D054)

#endif /* CDSTG005_DFF4_H */
