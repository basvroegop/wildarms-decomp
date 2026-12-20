// 70.h -- what cdef00's 70.c defines (BIN\CDEF.BIN entry 0; placeholder unit name, R7)

#ifndef CDEF00_70_H
#define CDEF00_70_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (func_8017D7F0: a < b ? a : b; cdef03's D4.h has the
// other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// .data (still assembly: asm/cdef00/data/44A8.data.s)
extern MATRIX               D_801804A8;     // the colour matrix (func_8017C598)
extern SVECTOR              D_801804D0;     // func_8017C610
extern SVECTOR              D_801804D8;
extern SVECTOR              D_801804E0;     // func_8017C650
extern SVECTOR              D_801804E8;
extern s32                  D_801804F0;     // func_8017C690
extern s32                  D_801804F4;
extern s32                  D_801804F8;
extern s32                  D_801804FC;
extern s32                  D_80180500;
extern s32                  D_80180504;
extern s32                  D_80180508[6];  // the sways of func_8017EB90, by the record word
extern s32                  D_80180520[6];
extern CVECTOR              D_801804C8;     // grey 0x40 (func_8017E758)
extern CVECTOR              D_801804CC;     // the light colour of func_8017DCDC
extern UnkSpawn_8017C070    D_80180548;     // the spawn record
extern s32                  D_8018056C;     // frames run (func_8017FAF4)

s32  func_8017C070( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017ED20( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, UnkModel_800789BC *model );
s32  func_8017E1FC( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *entry,
                    s32 i );
void func_8017C598( s32 r, s32 g, s32 b );
void func_8017C610( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C650( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C690( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C6DC( btlMove_t *move );
void func_8017C7DC( btlCtx_t *ctx, void *who, s32 arg2, s32 flags );
void func_8017C8AC( btlCtx_t *ctx, void *who, s32 flags, s32 arg3, s32 arg4 );
s32  func_8017C980( btlCtx_t *ctx, btlUnit_t *unit, VECTOR *pos, s32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, s32 flags );
void func_8017D2EC( btlEffectEntry_t *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017D4B0( btlEffectEntry_t *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017D674( btlEffectEntry_t *entry, VECTOR pos, s32 mode );
void func_8017D7F0( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017DCDC( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017CC10( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

#endif /* CDEF00_70_H */
