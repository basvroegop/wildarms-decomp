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
void func_80156688( unk800D2D38_t *rec, char **argv, u32 arg );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80156AA8[4];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t D_80156AF8[32];    // the records main runs the program for (the map descriptor points here)

#endif /* CDSTG104_6D84_H */
