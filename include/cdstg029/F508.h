// F508.h -- what cdstg029's map unit defines (src/cdstg029/F508.c; placeholder names, R7)

#ifndef CDSTG029_F508_H
#define CDSTG029_F508_H

#include "cdstg/cdstg.h"

void func_80160C28( void );
void func_8015E508( s32 n );
void func_8015E778( unk800D2D38_t *rec );
void func_8015E8BC( s32 n );
void func_8015E9A4( unk800D2D38_t *rec );
void func_8015EBE8( s32 n );
void func_8015ECD8( unk800D2D38_t *rec );
void func_8015EF40( s32 n );
void func_8015F118( unk800D2D38_t *rec );
void func_8015F5B4( s32 n );
void func_8015F730( unk800D2D38_t *rec );
void func_8015F94C( s32 id );
void func_8015FAFC( unk800D2D38_t *rec );
void func_8015FD88( s32 n );
void func_8015FE5C( unk800D2D38_t *rec );
void func_8015FFF4( s32 n );
void func_80160098( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8016021C( s32 id );
void func_80160268( unk800D2D38_t *rec );
void func_80160434( void );
void func_80160D60( void );
void func_80160474( void );
void func_801604F0( void );
void func_80160C94( void );
void func_8016056C( void );
void func_80160D78( void );
void func_801607D4( void );
s32  func_80160884( void );
void func_80160964( void );
void func_80160A58( void );
void func_80160B40( void );
void func_801605F8( void );
void func_801606E0( void );
int  main( int argc, char **argv );

// this unit's .data
extern s16                  D_801610A4;     // the place index of a new record
extern s32                  D_801610A8[6];  // x of the places
extern s32                  D_801610C0[6];  // y of the places
extern s32                  D_801610D8[6];  // the animation's unk_1D at each place
extern unkStageHandler_t    D_801610F0[12];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80161180[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80161580[32];  // the animation records of the records (unk_18 picks one)
extern DR_MODE              D_80161B88[2];  // per buffer: the draw mode of D_80161BC0
extern s32                  D_80161BA0[4];  // x and y of func_8015EF40's places
extern s32                  D_80161BB0[4];
extern POLY_G4              D_80161BC0[2];  // per buffer: a quad over the screen
extern s32                  D_80161C08[6];  // x and y the animation restarts at, by place
extern s32                  D_80161C20[6];

#endif /* CDSTG029_F508_H */
