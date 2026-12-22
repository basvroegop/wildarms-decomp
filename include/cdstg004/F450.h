// F450.h -- what cdstg004's map unit defines (src/cdstg004/F450.c; placeholder names, R7)

#ifndef CDSTG004_F450_H
#define CDSTG004_F450_H

#include "cdstg/cdstg.h"

void Map_PushTouchedActor( void );
void func_8015E598( void );
s32  func_8015E554( void );
void func_8015E5DC( void );
void Map_ReleaseActors( void );
int  main( int argc, char **argv );

// this unit's .data (still asm)
extern s32 D_8015F2B4;
extern s32 D_8015F2B8;

#endif /* CDSTG004_F450_H */
