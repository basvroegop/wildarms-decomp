// DFF4.h -- what cdstg005's map unit defines (src/cdstg005/DFF4.c; placeholder names, R7)

#ifndef CDSTG005_DFF4_H
#define CDSTG005_DFF4_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
s32  func_8015D208( void );
s32  func_8015D10C( void );
void Map_StartDrifters( s32 id );
s32  Map_IsActorAnimDone( fldActor_t *actor );
void func_8015DF10( fldActor_t *actor );
s32  func_8015D0C4( void );
void func_8015D3C0( u8 *dst, u8 *src );
void func_8015D134( void );
s32  func_8015D28C( s32 n );
s32  func_8015D3E8( void );
void func_8015D61C( s32 n );
void func_8015D838( progRec_t *rec );
void Map_StepDrifters( progRec_t *rec );
void Map_StartRedFlicker( s32 n );
void Map_StepRedFlicker( progRec_t *rec );
void func_8015E008( s32 n, fldActor_t *actor );
void func_8015E358( s32 n );
void func_8015E480( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_8015EBB8( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_8015EEC0( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartTumblingQuads( s32 n );
void Map_StepTumblingQuads( progRec_t *rec, mapOts_t *arg, s32 buf );
void func_8015CFF4( void );
s32  func_8015D054( void );
s32  func_8015D19C( void );
void Map_RollQuadStep( s32 i );
void Map_ResetQuad( s32 i );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[9]; // the program's effects, by number

// this unit's .data (still asm)
extern CVECTOR              D_801600F0[7];  // the colours of Map_StartTumblingQuads's quads
extern SVECTOR              D_8016010C[4];  // the quads' corners
extern POLY_FT4             D_801601A8[2];  // per buffer: func_8015E358's left quad
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern char                 *D_801600D8[5]; // the names func_8015CFF4 copies
extern s32                  D_801600EC;     // the party leader's last x (func_8015D054)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_80160BFC;     // where func_8015EBB8's quads came to rest: x;
                                            // func_8015E480's turning quad: corner 0's x
extern s32                  D_80160C00;     // func_8015E480's turning quad: corner 1's x
extern s32                  D_80160C04;     // corner 0's y; func_8015EEC0's quads: their height
extern s32                  D_80160C08;     // corner 2's x
extern s32                  D_80160C0C;     // corner 1's y
extern s32                  D_80160C10;     // corner 3's x
extern s32                  D_80160C14;     // corner 2's y
extern s32                  D_80160C18;     // corner 3's y
extern POLY_FT4             D_80160C20[2];  // per buffer: func_8015E358's right quad
extern SVECTOR              D_80160C70;     // Map_StartTumblingQuads's quads: a turn
extern SVECTOR              D_80160C78[32]; // per quad: its scale
extern SVECTOR              D_80160D78[32]; // per quad: its point
extern MATRIX               D_80160E78;     // the quad's matrix
extern SVECTOR              D_80160E98[32]; // per quad: its turn
extern SVECTOR              D_80160FA0;     // Map_StartTumblingQuads's quads: a turn
extern MATRIX               D_80160FA8;     // the quad's own turn as a matrix
extern SVECTOR              D_80160FC8[32]; // per quad: its step (1..3 in x and y)
extern SVECTOR              D_801610C8;     // Map_StartTumblingQuads's quads: a turn
extern VECTOR               D_801610D0;     // a quad's point, turned
extern MATRIX               D_801610E0;     // D_801610C8 as a matrix
extern DR_MODE              D_80161100[2];  // per buffer: the quads' draw mode
extern POLY_F4              D_80161118[2][32];  // per buffer: the quads

#endif /* CDSTG005_DFF4_H */
