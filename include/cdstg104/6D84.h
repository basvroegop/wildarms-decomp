// 6D84.h -- what cdstg104's map unit defines (src/cdstg104/6D84.c; placeholder names, R7)

#ifndef CDSTG104_6D84_H
#define CDSTG104_6D84_H

#include "cdstg/cdstg.h"

void func_80155D84( s32 id );
void func_80155DD0( unk800D2D38_t *rec );
void func_80156118( unk800D2D38_t *rec );
void func_801561C8( s32 n );
void func_80156434( unk800D2D38_t *rec );
void func_801565B8( s32 n );
void func_80156688( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156AA8[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80156AF8[32];    // the records main runs the program for (the map descriptor points here)
extern unkActorAnim_t       D_80156EF8[32]; // the animation records of the records

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_80157500[2];  // per buffer: func_801565B8's draw mode
extern SPRT                 D_80157518[2];  // per buffer: its sprite

#endif /* CDSTG104_6D84_H */
