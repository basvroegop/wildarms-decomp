// 8FAC.h -- what cdstg086's map unit defines (src/cdstg086/8FAC.c; placeholder names, R7)

#ifndef CDSTG086_8FAC_H
#define CDSTG086_8FAC_H

#include "cdstg/cdstg.h"

void func_80157FC4( s32 n );
void func_8015807C( unk800D2D38_t *rec );
void func_8015817C( s32 n );
void func_80158238( unk800D2D38_t *rec );
void func_80158338( s32 id );
void func_80158384( unk800D2D38_t *rec );
void func_80158550( unk800D2D38_t *rec );
void func_801585C8( s32 id );
void func_80158614( unk800D2D38_t *rec );
void func_801587AC( unk800D2D38_t *rec );
void func_80157FAC( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80158AEC[6];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80158B50[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80158F50[32]; // the animation records of the records

#endif /* CDSTG086_8FAC_H */
