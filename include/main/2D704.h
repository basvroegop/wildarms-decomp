// 2D704.h -- what 2D704.c defines

#ifndef MAIN_2D704_H
#define MAIN_2D704_H

#include "common.h"
#include "main/281D4.h"

// the 0x80-byte records at D_8012DEA8 (placeholder names, R7): Fld_SpawnEffect fills a free one
// and runs the init handler of its kind (D_800C7EA4), Fld_RunEffects the update handler of each
// used one. They start with an animation record: the handlers pass the record itself to
// Fld_InitAnim (Fld_StartAnimEffect, Fld_StartOrbit, Fld_StartSkates), and a body at +0x30
typedef struct unk8012DEA8_s {
    fldAnim_t       unk_0;
    fldPlace_t      unk_30;     // its place, a record like the party's (its unk_28: 1 + the
                                // actor Fld_EffectHanpan hits): Fld_PlaceAnim takes unk_0 as a
                                // body; unk_0.unk_26 the layer (Fld_EffectGuitar: the leader's),
                                // unk_0.unk_20 set by Fld_SpawnEffect
    s32             unk_60;     // kind, 0 for a free record
    s32             unk_64;
    s32             unk_68;
    s32             unk_6C;
    s32             unk_70;     // unk_70..unk_78 start as unk_30.unk_0.unk_4..unk_C
    s32             unk_74;
    s32             unk_78;
    s32             unk_7C;
} unk8012DEA8_t;

// a kind's handlers in D_800C7EA4: unk_0 gets Fld_SpawnEffect's arg1, arg2 (Fld_StartOrbit passes
// them on to Fld_InitAnim), unk_4 runs each frame (Fld_RunEffects)
typedef struct {
    void    (*unk_0)( unk8012DEA8_t *rec, s32 id, s32 arg2 );
    void    (*unk_4)( unk8012DEA8_t *rec );
} unk8012DEA8Kind_t;

// this unit's .data (still asm); the tables by direction (fldBody_t.unk_20, 0..23)
extern u8   D_800C7DE4[24];         // Fld_StartFootprint: the animation entry
extern u8   D_800C7DFC[24];
extern s8   D_800C7E14[24];         // the x offset
extern s8   D_800C7E2C[24];         // the z offset
extern u8   D_800C7E44[24];         // Fld_StartHanpan: the animation entry (less 5)
extern u8   D_800C7E5C[24];
extern u8   D_800C7E74[24];         // Fld_StartGrapple: the animation entry
extern u8   D_800C7E8C[24];
extern unk8012DEA8Kind_t D_800C7EA4[];  // per kind; kind 0 (free) has none
extern s8   D_800C7F54[6];          // Fld_BreakActor: the x and y offsets of the six splashes
extern s8   D_800C7F5C[6];
extern u8   D_800C7F64[8];          // Fld_GetQuarterAttr: the attribute in mode 0 of D_801341E8

// this unit's .sdata
extern s32  D_800D261C;             // frames counted by Fld_RunEffects (also read by 1EEF4)

// .sbss commons this unit reaches through $gp (defined here)
extern s32  D_800D2CBC;             // set by Fld_ClearEffects
extern s32  D_800D2DCC;
extern s32  D_800D2E20;
extern s32  D_800D2E4C;
extern s32  D_800D2F8C;
extern s32  D_800D305C;             // cleared by Fld_StartGrapple; Fld_EffectGrapple
extern s32  D_800D3060;

// read only by this unit's C so far (owners open: .bss, .sbss)
extern unk8012DEA8_t D_8012DEA8[40];
extern s32  fldRunning;
extern u16  D_800D304A;             // the low half of Fld_ReadTileAhead's attribute word
extern fldAnim_t D_800E0590;
extern s16  D_8012D828[];           // a trail (Fld_StartHanpan fills 16 entries): animation entry,
extern s16  D_8012D880[];           // direction,
extern s32  D_8012DAC0[];           // x
extern s32  D_8012DB38[];           // and z
extern s32  D_8010E160;             // in the range of D_8010DFB8 (see 74684's D_8010E14C)
extern u8   D_80134B58[6][6];       // .bss: the quarter-tile attributes around a place
                                    // (Fld_LoadQuarterAttrs), two rows and columns per tile

//
// 2D704.c
//
void Fld_ClearEffects( s32 keep );    // frees the D_8012DEA8 records (with keep > 0, not kinds
                                    // 12, 13 and 15)
unk8012DEA8_t *Fld_GetEffect( s32 i );
void Fld_StartAnimEffect( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_EffectAnim( unk8012DEA8_t *rec );
void Fld_StartScatter( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartBombs( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartShard( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartPGlove( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartFootprint( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartOrbit( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartHanpan( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_PlaceAnim( fldAnim_t *anim, fldBody_t *body, fldLayer_t *layer );
void Fld_StartGuitar( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_EffectGuitar( unk8012DEA8_t *rec );
void Fld_StartSkates( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_EffectSkates( unk8012DEA8_t *rec );
void Fld_SetFootprints( s32 n );       // sets D_800D2DCC
s32  Fld_GetFootprints( void );
void Fld_StartGrapple( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_StartTear( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_EffectTear( unk8012DEA8_t *rec );
void Fld_StartRadar( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void Fld_EffectRadar( unk8012DEA8_t *rec );
s32  Fld_SpawnEffect( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7, s32 arg8 );   // index of the record it fills, or -1; arg1,
                                            // arg2 go to the kind's init handler
void Fld_RunEffects( void );        // the records' frame
s32  Fld_CountEffects( s32 kind );    // records of kind in D_8012DEA8
void Fld_FreeEffects( s32 kind );    // frees them
void Fld_BreakActor( fldBody_t *body, fldActor_t *actor, s32 kind );   // body is
                                                                            // actor's unk_3C
s32  Fld_GetQuarterAttr( fldBody_t *body, s32 dx, s32 dz );    // the quarter tile's attribute
s32  Fld_ReadTileAhead( gameState_t *game, s32 mask, s32 flag );
s32  Fld_GetActorTileWord( fldActor_t *actor );
s32  Fld_GetActorTile( fldActor_t *actor );   // the tile under the actor
void Fld_LoadQuarterAttrs( fldBody_t *body, s32 x, s32 z );
s32  Fld_FindSlope( fldBody_t *body, s32 *dx, s32 *dz );   // the slope direction, -1 none
s32  Fld_BlockStep( fldBody_t *body, s32 *dx, s32 *dz, s32 mode );
s32  Fld_LeaderHitsActor( s32 dx, s32 dz );  // tests the actors at the player's place moved by dx, dz

#endif /* MAIN_2D704_H */
