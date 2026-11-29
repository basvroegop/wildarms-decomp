// E554.h -- what cdstg032's map unit defines (src/cdstg032/E554.c; placeholder names, R7)

#ifndef CDSTG032_E554_H
#define CDSTG032_E554_H

#include "cdstg/cdstg.h"

s32  func_8015D684( s32 kind );
void func_8015D554( void );
void func_8015D6E0( s32 n );
void func_8015D7AC( unk800D2D38_t *rec );
void func_8015D5C0( void );
void func_8015D600( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015DBA8[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern unk800D2D38_t        D_8015DBE0[32]; // the records main runs the program for

#endif /* CDSTG032_E554_H */
