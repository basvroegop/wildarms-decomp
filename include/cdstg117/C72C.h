// C72C.h -- what cdstg117's map unit defines (src/cdstg117/C72C.c; placeholder names, R7)

#ifndef CDSTG117_C72C_H
#define CDSTG117_C72C_H

#include "cdstg/cdstg.h"

void func_8015DE4C( void );
void func_8015B72C( s32 n );
void func_8015B99C( unk800D2D38_t *rec );
void func_8015BAE0( s32 n );
void func_8015BBC8( unk800D2D38_t *rec );
void func_8015BE0C( s32 n );
void func_8015BEFC( unk800D2D38_t *rec );
void func_8015C164( s32 n );
void func_8015C33C( unk800D2D38_t *rec );
void func_8015C7D8( s32 n );
void func_8015C954( unk800D2D38_t *rec );
void func_8015CB70( s32 id );
void func_8015CD20( unk800D2D38_t *rec );
void func_8015CFAC( s32 n );
void func_8015D080( unk800D2D38_t *rec );
void func_8015D218( s32 n );
void func_8015D2BC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015D440( s32 id );
void func_8015D48C( unk800D2D38_t *rec );
void func_8015D658( void );
void func_8015DF84( void );
void func_8015D698( void );
void func_8015D714( void );
void func_8015DEB8( void );
void func_8015DF9C( void );
void func_8015D9F8( void );
s32  func_8015DAA8( void );
void func_8015DB88( void );
void func_8015DC7C( void );
void func_8015DD64( void );
void func_8015D81C( void );
void func_8015D790( void );
void func_8015D904( void );
int  main( int argc, char **argv );

// this unit's .data
extern s16                  D_8015E2C8;     // the place index of a new record
extern s32                  D_8015E2CC[6];  // x of the places
extern s32                  D_8015E2E4[6];  // y of the places
extern s32                  D_8015E2FC[6];  // the animation's unk_1D at each place
extern unkStageHandler_t    D_8015E314[12];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015E3A8[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_8015E7A8[32];  // the animation records of the records (unk_18 picks one)
extern DR_MODE              D_8015EDB0[2];  // per buffer: the draw mode of D_8015EDE8
extern s32                  D_8015EDC8[4];  // x and y of func_8015C164's places
extern s32                  D_8015EDD8[4];
extern POLY_G4              D_8015EDE8[2];  // per buffer: a quad over the screen
extern s32                  D_8015EE30[6];  // x and y the animation restarts at, by place
extern s32                  D_8015EE48[6];

#endif /* CDSTG117_C72C_H */
