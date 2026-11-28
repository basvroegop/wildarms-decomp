// E8D8.h -- what cdstg027's map unit defines (src/cdstg027/E8D8.c; placeholder names, R7)

#ifndef CDSTG027_E8D8_H
#define CDSTG027_E8D8_H

#include "cdstg/cdstg.h"

void func_8015FFF8( void );
void func_8015D8D8( s32 n );
void func_8015DB48( unk800D2D38_t *rec );
void func_8015DC8C( s32 n );
void func_8015DD74( unk800D2D38_t *rec );
void func_8015DFB8( s32 n );
void func_8015E0A8( unk800D2D38_t *rec );
void func_8015E310( s32 n );
void func_8015E4E8( unk800D2D38_t *rec );
void func_8015E984( s32 n );
void func_8015EB00( unk800D2D38_t *rec );
void func_8015ED1C( s32 id );
void func_8015EECC( unk800D2D38_t *rec );
void func_8015F158( s32 n );
void func_8015F22C( unk800D2D38_t *rec );
void func_8015F3C4( s32 n );
void func_8015F468( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015F5EC( s32 id );
void func_8015F638( unk800D2D38_t *rec );
void func_8015F804( void );
void func_80160130( void );
void func_8015F844( void );
void func_8015F8C0( void );
void func_80160064( void );
void func_8015F93C( void );
void func_80160148( void );
void func_8015FBA4( void );
s32  func_8015FC54( void );
void func_8015FD34( void );
void func_8015FE28( void );
void func_8015FF10( void );
void func_8015F9C8( void );
void func_8015FAB0( void );
int  main( int argc, char **argv );

// this unit's .data
extern s16                  D_80160474;     // the place index of a new record
extern s32                  D_80160478[6];  // x of the places
extern s32                  D_80160490[6];  // y of the places
extern s32                  D_801604A8[6];  // the animation's unk_1D at each place
extern unkStageHandler_t    D_801604C0[12];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80160550[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80160950[32];  // the animation records of the records (unk_18 picks one)
extern DR_MODE              D_80160F58[2];  // per buffer: the draw mode of D_80160F90
extern s32                  D_80160F70[4];  // x and y of func_8015E310's places
extern s32                  D_80160F80[4];
extern POLY_G4              D_80160F90[2];  // per buffer: a quad over the screen
extern s32                  D_80160FD8[6];  // x and y the animation restarts at, by place
extern s32                  D_80160FF0[6];

#endif /* CDSTG027_E8D8_H */
