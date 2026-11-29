// ED7C.h -- what cdstg033's map unit defines (src/cdstg033/ED7C.c; placeholder names, R7)

#ifndef CDSTG033_ED7C_H
#define CDSTG033_ED7C_H

#include "cdstg/cdstg.h"

s32  func_8015DEAC( s32 kind );
void func_8015DD7C( void );
void func_8015DF08( s32 n );
void func_8015DFD4( unk800D2D38_t *rec );
void func_8015DDE8( void );
void func_8015DE28( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015E3D0[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015E408[32]; // the records main runs the program for

#endif /* CDSTG033_ED7C_H */
