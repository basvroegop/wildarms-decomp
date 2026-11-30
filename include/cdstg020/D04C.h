// D04C.h -- what cdstg020's map unit defines (src/cdstg020/D04C.c; placeholder names, R7)

#ifndef CDSTG020_D04C_H
#define CDSTG020_D04C_H

#include "cdstg/cdstg.h"

void func_8015CBC4( void );
void func_8015C04C( s32 n );
void func_8015C240( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015C4D8( s32 n );
void func_8015C580( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
void func_8015C6C4( s32 n );
void func_8015C710( unk800D2D38_t *rec );
void func_8015CA98( void );
void func_8015CA58( void );
void func_8015CAB0( void );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_8015CF3C[3];  // the handler table main dispatches through

// this unit's .data (still asm)
extern RECT                 D_8015CEAC[3];  // the texture areas of func_8015C04C's sprites
extern unkStageSprite_t     D_8015CEC4[15]; // func_8015C04C's sprite places
extern u16                  D_8015CF88[256];   // the colours func_8015C710 loads

// this unit's data past the program image (its bss; the modules do not model it yet)
extern u16                  D_8015D188[256];   // the colours func_8015CAB0 loads
extern POLY_FT4             D_8015D388[2][15];  // per buffer: func_8015C04C's sprites
extern DR_MODE              D_8015D838[2];  // per buffer: the draw mode of func_8015C4D8's quad
extern unk800D2D38_t        D_8015D850[32]; // the records main runs the program for
extern POLY_G4              D_8015E258[2];  // per buffer: func_8015C4D8's quad

#endif /* CDSTG020_D04C_H */
