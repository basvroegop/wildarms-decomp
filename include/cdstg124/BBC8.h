// BBC8.h -- what cdstg124's map unit defines (src/cdstg124/BBC8.c; placeholder names, R7)

#ifndef CDSTG124_BBC8_H
#define CDSTG124_BBC8_H

#include "cdstg/cdstg.h"

void func_8015ABC8( unk800D2D38_t *rec, s32 speed );
void func_8015AC94( s32 n );
void func_8015AD04( unk800D2D38_t *rec );
void func_8015AE44( unk800D2D38_t *rec, s32 speed );
void func_8015AF2C( s32 n );
void func_8015AF9C( unk800D2D38_t *rec );
void func_8015B0DC( s32 n );
void func_8015B264( unk800D2D38_t *rec );
void func_8015B378( s32 n );
void func_8015B44C( unk800D2D38_t *rec );
void func_8015B688( s32 n );
void func_8015B70C( unk800D2D38_t *rec );
void func_8015B958( s32 id );
void func_8015B9A4( unk800D2D38_t *rec );
void func_8015BB58( void );
void func_8015BACC( void );
int  main( int argc, char **argv );

// this unit's .data
extern s32                  D_8015BDD8[4];  // x and y of func_8015B688's places
extern s32                  D_8015BDE8[4];
extern unkStageHandler_t    D_8015BDF8[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_8015BE58[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_8015C258[32];  // the animation records of the records

#endif /* CDSTG124_BBC8_H */
