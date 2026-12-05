// 6824C.h -- what 6824C.c defines

#ifndef MAIN_6824C_H
#define MAIN_6824C_H

#include "common.h"
#include "main/btl_local.h"

typedef s32 (*UnkCamFn_8007A728)( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );

typedef s32 (*UnkObjFn_8007AFBC)( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );

// this unit's .data (still asm)
extern VECTOR               D_800C9174[21];     // where func_80079778 starts move 0, by D_800D2EB4
extern VECTOR               D_800C92C4[2];
extern VECTOR               D_800C92E4;
extern VECTOR               D_800C92F4[3];
extern u8                   D_800C93A8[7][17];  // percent chance of each kind, by row
extern s32                  D_800C936C[5];      // turns of func_8007B8E4
extern s32                  D_800C9380[4];
extern s32                  D_800C9390[6];
extern UnkCamFn_8007A728    D_800C9324[7];
extern UnkCamFn_8007A728    D_800C9340[7];
extern UnkObjFn_8007AFBC    D_800C935C[4];

// read only by this unit's C so far (owners open: .sbss/.bss commons)
extern s32              D_800D2E74;         // the kind func_8007CF18 drew
extern s32              D_800D2FDC;         // set once kind 11 stopped the moves
extern VECTOR           D_8012D760[2];      // where handler 3 starts move i from

//
// 6824C.c
//
s32  func_80078E6C( UnkUnit_80071C48 *unit, s32 again );
void func_80079158( s32 step );
void func_80079324( UnkCtx_80071C48 *ctx, s32 mask );
void func_80079348( UnkCtx_80071C48 *ctx );
void func_80079824( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80079778( UnkCtx_80071C48 *ctx );
void func_800798F4( UnkCtx_80071C48 *ctx );
void func_800799D0( UnkCtx_80071C48 *ctx, s32 frames );
void func_80079AA8( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames );
void func_80079AD0( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames, s32 keepHeight,
                    s32 scale );
void func_80079BE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8007C504( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // the callee does not
                                                        // read unit; R36: falls off its end
void func_80079DE0( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames, s32 direct );
void func_80079E64( UnkCtx_80071C48 *ctx, s32 step );
void func_8007B138( UnkCtx_80071C48 *ctx, UnkMove_8006C250 *move, s32 frames );
s32  func_8007BD28( UnkCtx_80071C48 *ctx );
s32  func_8007BD34( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
s32  func_8007BD78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // R36: falls off its end
s32  func_8007BE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                    UnkUnit_80071C48 *target );                 // R36: falls off its end
s32  func_8007BEAC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // R36: falls off its end
s32  func_8007BF20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // R36: falls off its end
s32  func_8007BFCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // R36: falls off its end
s32  func_8007C06C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                    UnkUnit_80071C48 *target );                 // R36: falls off its end
void func_8007CAB8( UnkCtx_80071C48 *ctx );     // also passed as a start callback (ctx, unit)
void func_8007CBD8( UnkCtx_80071C48 *ctx );     // also passed as a start callback (ctx, unit)
void func_8007D564( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007D5B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80079FE4( UnkCtx_80071C48 *ctx, s32 frames );
void func_80079BF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2 );
// cdgd00 and cdgd20 call it without this prototype, passing &pos (AGENTS.md "Uitgestelde besluiten")
#ifndef FUNC_80079FA8_UNPROTOTYPED
void func_80079FA8( UnkCtx_80071C48 *ctx, VECTOR pos );
#endif
void func_80079FDC( UnkCtx_80071C48 *ctx );
s32  func_8007A1A0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A1CC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A294( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A3AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A484( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A5B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A6F4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
void func_8007A728( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam );
s32  func_8007A7B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A7E4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A8AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007A9C4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007AA9C( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007ABA8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
s32  func_8007AC70( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx );
void func_8007ACB0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam );
s32  func_8007AD40( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
s32  func_8007AD60( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
s32  func_8007AE00( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
s32  func_8007AE9C( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
s32  func_8007AF90( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
void func_8007AFBC( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj );
void func_8007B000( UnkCtx_80071C48 *ctx );
void func_8007CF18( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    s32 row );
void func_8007D11C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007D140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8007D184( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8007D3AC( UnkCtx_80071C48 *ctx );
void func_8007D3D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80079FF8( UnkCtx_80071C48 *ctx, s32 step, VECTOR from, VECTOR to );
void func_8007A148( UnkCtx_80071C48 *ctx, VECTOR *from, VECTOR *to,
                    s32 frames );
void func_8007BCB8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames );
void func_8007C8B0( UnkCtx_80071C48 *ctx, VECTOR pos, s32 again );
void func_8007CD08( UnkCtx_80071C48 *ctx, VECTOR pos, s32 again );
void func_8007D1B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007D288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007B400( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007B4A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007B5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007B678( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007B744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007B8E4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007BA54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames, s32 step,
                    s32 again, s32 *turns, s32 count, s32 dist );
void func_8007C55C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007C624( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8007D2EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8007C188( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007C368( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );
void func_8007C0F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again );

#endif /* MAIN_6824C_H */
