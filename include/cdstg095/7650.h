// 7650.h -- what cdstg095's map unit defines (src/cdstg095/7650.c; placeholder names, R7)

#ifndef CDSTG095_7650_H
#define CDSTG095_7650_H

#include "cdstg/cdstg.h"

void func_80156650( s32 n );
void func_80156850( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157258[1];  // the handler table main dispatches through

// this unit's .data (still asm)
extern DR_MODE              D_80157290[2];      // per buffer: the draw modes of the three sprites
extern DR_MODE              D_801572A8[2];
extern DR_MODE              D_801572C0[2];
extern DR_MODE              D_801572D8[2];      // per buffer: the shaded quad's draw mode
extern SPRT                 D_801572F0[2];      // per buffer: the three sprites
extern SPRT                 D_80157318[2];
extern SPRT                 D_80157340[2];
extern POLY_G4              D_80157368[2];      // per buffer: the shaded quad
extern unk800D2D38_t        D_801573B0[32];     // the records main runs the program for (the map descriptor points here)

// this unit's data past the program image (its bss; the modules do not model it yet)
extern s32                  D_80157DB4;         // the three wave phases (0..0x7FF)
extern s32                  D_80157DB8;
extern s32                  D_80157DBC;

#endif /* CDSTG095_7650_H */
