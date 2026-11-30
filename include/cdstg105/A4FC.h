// A4FC.h -- what cdstg105's map unit defines (src/cdstg105/A4FC.c; placeholder names, R7)

#ifndef CDSTG105_A4FC_H
#define CDSTG105_A4FC_H

#include "cdstg/cdstg.h"

void func_80159894( void );
void func_801594FC( s32 n );
void func_80159610( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80159B7C[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_80159BB8[32]; // the records main runs the program for

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              D_8015A5C0[2];  // per buffer: the draw mode of D_8015A5D8
extern POLY_G4              D_8015A5D8[2][2];   // per buffer: the screen's left and right half

#endif /* CDSTG105_A4FC_H */
