// 2D704.h -- what 2D704.c defines

#ifndef MAIN_2D704_H
#define MAIN_2D704_H

#include "common.h"
#include "main/281D4.h"

// .sbss common this unit reaches through $gp
extern s32  D_800D2DCC;

//
// 2D704.c
//
void func_80040018( s32 n );       // sets D_800D2DCC
s32  func_80040024( void );
s32  func_800434BC( UnkActor_8003ADE8 *actor );
s32  func_80044360( unkActorBody_t *body, s32 *dx, s32 *dz, s32 mode );

#endif /* MAIN_2D704_H */
