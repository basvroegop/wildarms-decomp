// 77F8.h -- what cdstg102's map unit defines (src/cdstg102/77F8.c; placeholder names, R7)

#ifndef CDSTG102_77F8_H
#define CDSTG102_77F8_H

#include "cdstg/cdstg.h"

void func_801567F8( s32 n );
void func_80156A80( unk800D2D38_t *rec );
void func_80156BD0( s32 i );
void func_80156C98( s32 i );
void func_80156D88( s32 n );
void func_80156FE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern unkStageHandler_t    D_80157A20[2];  // the handler table main dispatches through

// this unit's .data (still asm)
extern CVECTOR              D_801579E4[7];  // the colours of func_80156D88's quads
extern SVECTOR              D_80157A00[4];  // the quads' corners
extern unk800D2D38_t        D_80157A60[32]; // the records main runs the program for
extern unkActorAnim_t       D_80157E60[32]; // the animation records of the records

// this unit's data past the program image (its bss; the modules do not model it yet)
extern SVECTOR              D_80158468;     // func_80156D88's quads: a turn
extern SVECTOR              D_80158470[32]; // per quad: its scale
extern SVECTOR              D_80158570[32]; // per quad: its point
extern MATRIX               D_80158670;     // the quad's matrix
extern SVECTOR              D_80158690[32]; // per quad: its turn
extern SVECTOR              D_80158798;     // the quad's translation (passed as a VECTOR)
extern MATRIX               D_801587A0;     // the quad's own turn as a matrix
extern SVECTOR              D_801587C0[32]; // per quad: its step (1..3 in x and y)
extern SVECTOR              D_801588C0;     // func_80156D88's quads: a turn
extern VECTOR               D_801588C8;     // a quad's point, turned
extern MATRIX               D_801588D8;     // D_801588C0 as a matrix
extern DR_MODE              D_801588F8[2];  // per buffer: the quads' draw mode
extern POLY_F4              D_80158910[2][32];  // per buffer: the quads

#endif /* CDSTG102_77F8_H */
