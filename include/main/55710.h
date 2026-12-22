// 55710.h -- what 55710.c defines

#ifndef MAIN_55710_H
#define MAIN_55710_H

#include "common.h"
#include "main/btl_local.h"

// one of the eight time bars of the debug meter
typedef struct {
    s16 unk_0;                  /* first row */
    s16 unk_2;                  /* last row */
    s16 unk_4[3];               /* colour */
} UnkBar_80066330;

// per btlObjs record, its number records in this frame (Btl_DrawNums counts them in unk_0;
// Btl_StackNums reads unk_0 and steps unk_1)
typedef struct {
    u8  unk_0;
    u8  unk_1;
} UnkNumCount_8006B530;

// the entry of D_800C8BCC per btlBackdropId (Btl_InitField, Btl_StartFieldClutAnim)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u8  unk_2;
    u8  unk_3;                  /* width of the image Btl_StartFieldClutAnim loads, 0 none */
} UnkBg_800C8BCC;

typedef struct {
    s16 unk_0;                  /* compared with btlEncounter, -1 ends */
    s16 unk_2;                  /* flag */
} UnkPair_800689A4;

// copied whole by Btl_LoadImages and Btl_EffectFadeOut (8CCB8)
typedef struct {
    s16 unk_0;                  /* VRAM x? */
    s16 unk_2;                  /* VRAM y? */
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
} UnkArea_80069CE0;

// one unit slot of a battle file group (Btl_InitGroups; placeholder names, R7)
typedef struct {
    union {
        s32 word;           // the unit's unk_188, copied whole (Btl_InitGroups)
        u8  file[4];        // its four file ids, kind 4: the model, its second file, the second
                            // model, the animation (62670's Btl_StateLoadMonsters)
    }       unk_0;
    s32     unk_4;          // unk_4..unk_C: the unit's start unk_158; unk_8 is raised to 0
    s32     unk_8;
    s32     unk_C;
} UnkFileSlot_800D2FB0;

// a group of the battle file: its record, which the units point at (unit->unk_8), and its four
// unit slots
typedef struct {
    btlMonster_t            unk_0;
    UnkFileSlot_800D2FB0    unk_8C[4];
} UnkFileGroup_800D2FB0;

// the start of the battle file Btl_GetFile( 3, 0 ), which 62670's Btl_StatePartyEnter keeps in
// btlFile (invented name, R7; member names placeholders)
typedef struct {
    u8      unk_0[0x6];     // Btl_LoadImages reads bytes from the start
    s16     unk_6;          // a count (Btl_InitGroups; 62670's Btl_StateLoadMonsters)
    u8      unk_8[0xC];
    s32     unk_14;         // x, y, z of the camera's two points (Btl_LoadCameraHome)
    s32     unk_18;
    s32     unk_1C;
    s32     unk_20;
    s32     unk_24;
    s32     unk_28;
    UnkFileGroup_800D2FB0 unk_2C[4];    // the groups, unk_6 of them (Btl_InitGroups); guess: 4,
                                        // since the party is ctx->groups.group[GROUP_PARTY]
} UnkFile_800D2FB0;

// .data
extern UnkBar_80066330  D_800C8B2C[8];
extern VECTOR           btlCentreInit;      // copied whole into ctx->centre (Btl_InitCtx)
extern MATRIX           D_800C8B8C;
extern MATRIX           D_800C8BAC;
extern UnkBg_800C8BCC   D_800C8BCC[67];
extern UnkPair_800689A4 D_800C8CD8[23];
extern char             *D_800C8D34[13];
extern char             *D_800C8D68[21];
extern UnkArea_80069CE0 D_800C8DBC;
extern UnkArea_80069CE0 D_800C8DC8;
extern UnkArea_80069CE0 D_800C8DD4;
extern UnkArea_80069CE0 D_800C8DE0;
extern UnkArea_80069CE0 D_800C8DEC;
extern UnkArea_80069CE0 D_800C8DF8;

// .sdata
extern s32      D_800D2744;         // Sys_DebugKeys
extern CVECTOR  D_800D2748;         // locals of Btl_InitCtx
extern CVECTOR  D_800D274C;
extern CVECTOR  D_800D2750;
extern SVECTOR  btlTurnInit;        // copied whole into ctx->turn (Btl_InitCtx)
extern CVECTOR  btlLightColor;      // the colour of Btl_InitLight

// the file tables of Btl_GetFile
extern u_long   **D_800D2760;
extern u_long   **D_800D2764;
extern u_long   **D_800D2768;
extern u_long   **D_800D276C;
extern u_long   **D_800D2770;
extern u_long   **D_800D2774;

extern s16 btlEffectsLeft;          // effects still running: the overlays count it down, the
                                    // command handlers (7762C, 7D52C, 7EDCC) wait for 0
extern u8  *D_800D3020;             // .sbss common: the overlay work area after its unit objects
                                    // (Btl_InitCtx); type open, no other reader known
extern s32 D_800D2A28;              // .sbss: the id Btl_StartFieldClutAnim gets from func_8002F6E8, -1 none
extern s32 D_800D2A2C;              // .sbss: the state of Btl_StepRead's read
extern s32 D_800D2A30;              // .sbss: Btl_LoadImages's step state (0, 99 out of turn)
extern UnkArea_80069CE0 D_800DCA28[2];  // .bss: the areas Btl_LoadImages continues from
extern u8  D_800D2A38;              // .sbss: entries in D_800D2A40 (Btl_DrawNums)
extern u8  D_800D2A3C;              // .sbss: entries in D_800D2A44
extern u8  D_800D2A40[4];           // .sbss: the number records of party units (Btl_DrawNums)
extern u8  D_800D2A44[12];          // .sbss: the number records of the others (size: to the end
                                    // of .sbss)
extern UnkNumCount_8006B530 D_800DCA40[11];   // .bss: per btlObjs record (Btl_DrawNums,
                                              // Btl_StackNums)
extern s32 D_800DCA58[12];          // .bss: per number record, added to its y (Btl_StackNums
                                    // sets it; size: to the end of .bss)
extern DR_MODE *btlNextDrMode;      // .sbss common: the next free DR_MODE (5BA18's Btl_AddDrMode)

// read only by this unit's C so far (owners open)
extern s32      D_800D2E7C;         // .sbss common (5BA18 too)
extern DR_MODE  *btlDrModes[2];     // the DR_MODEs per buffer (Btl_Draw starts btlNextDrMode at
                                    // one)
extern s16      btlEncounter;       // .sbss common: the encounter, -1 none (5BA18, 6824C)
extern s16      summonPlace;        // .sbss common 55710 reaches through $gp: indexes 6824C's
                                    // summonEyes (712B4 sets it)
extern s16      btlBackdropId;      // .sbss common: indexes D_800C8BCC (5BA18, 6491C, 6824C)
extern s16      D_800D2EE0;         // .sbss common: cleared by Btl_Start
extern u8       D_800D2CAA;         // .sbss common: cleared by Btl_Start
extern s32      D_800D2CF4;         // .sbss commons Btl_Enter clears when a battle is set
extern s32      D_800D2CF8;         // up (D_800D2D40 to 0x40); D_800D2D5C and D_800D2D78 are
extern s32      D_800D2D2C;         // also read by 6491C (and 74684), from asm
extern s32      D_800D2D40;
extern s32      D_800D2D54;
extern s32      D_800D2D5C;
extern s32      D_800D2D78;
extern s32      D_800D2D7C;
extern s32      D_800D2DB0;         // .sbss common 55710 reaches through $gp (Btl_LoadFile);
                                    // 5BA18's func_80071740 sets it (mode 2)
extern s16      D_800D2FA8[2];      // .sbss common: frames D_800D2FD0[i] is held (Sys_HoldMeterPeak)
extern UnkFile_800D2FB0 *btlFile;     // .sbss common: the battle file (62670 sets it)
extern s16      D_800D2FD0[2];      // .sbss common: peak levels (Sys_HoldMeterPeak)
extern POLY_G4  btlBackdrops[2][2]; // .bss common: per buffer, set up by Btl_ResetRecords; [0] the
                                    // battle's backdrop (Btl_DrawField, 6491C)
extern POLY_F4  D_80132458[2][8];   // .bss common: the debug meter's bars, per buffer
extern u8       D_80114D08[2][0x50]; // .bss common: the debug meter's text primitives, per buffer
extern u8       D_80117718[2][0x140]; // .bss common: Fld_DrawModeChars's text primitives, per buffer

//
// 55710.c
//
void Sys_InitMeter( void );
void Sys_HoldMeterPeak( s32 value, s32 i, s32 div );
void Sys_DrawMeter( u_long *ot, s32 buf );
void Sys_ResetMeter( void );
u32  Sys_DebugKeys( u32 pad );          // the debug view keys; returns pad, 0 once used
void func_80066BB4( u_long *ot, s32 buf );   // empty; main passes ot[4] + 1 and the buffer
void Fld_DrawModeChars( u_long **ot, s32 buf );     // draws into ot[4] (main()'s OTs, 10770.h)
// handwritten GTE routines (ORIGINAL-ASM): each draws one block of a model's records (the
// kind in the comment) into the OT; the callers are 6491C's Btl_DrawMesh..Btl_DrawFieldMesh
void Btl_DrawBlockGT3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xA
void Btl_DrawBlockGT3Lit( btlMeshBlock_t *hdr, u8 *verts, u8 *normals, CVECTOR *colour, u_long *ot,
                    s32 depth, s32 flag );    // kind 0xA, lit
void Btl_DrawFieldBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, u_long *ot2,
                    s32 depth2, s32 flag, CVECTOR *colour, s32 otz );    // kind 0x8
void Btl_DrawShadowBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xC
void Btl_DrawBlockG3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xE
// kind 0xC, ORIGINAL-ASM: the shadow. Projects each vertex of tex's current block not yet done
// (at unk_24 + the record's offsets; pad 1 marks it) onto the plane at -view->unk_C.vy (the word
// it reads at +0x10) along dx, dz per unit of height (6491C's Btl_DrawShadow passes the light's x
// and z over its y, << 12, and view = &obj->unk_0); out is scratch for the transformed vertex
void Btl_CastShadow( btlMesh_t *tex, VECTOR *out, view_t *view, s32 dx, s32 dz );
                                    // arg2's type is open (a word at +0x10 is read)
u_long *Btl_GetFile( s32 kind, s32 id );          // the loaded file id of kind 1..6
void Btl_Init( void );
void func_80067714( btlCtx_t *ctx );
void func_800677E8( btlCtx_t *ctx );
void Btl_ResetScreen( btlCtx_t *ctx );          // sets ctx->offsetX..projDist from gameSettings
void Btl_InitCtx( btlCtx_t *ctx );              // clears all of ctx, sets up its pools (btl_local.h)
s32  Btl_InitField( btlCtx_t *ctx );            // sets up the field model
void Btl_StartFieldClutAnim( void );
void Btl_StopFieldClutAnim( void );
s32  Btl_InitAnimObjs( btlCtx_t *ctx );            // ctx is not read
s32  Btl_ResetCamera( btlCtx_t *ctx );
s32  Btl_InitLight( btlCtx_t *ctx );            // the field's light
void Btl_ClearEffects( btlCtx_t *ctx );
void Btl_BuildPartyList( void );
s32  Btl_InitParty( btlCtx_t *ctx );
s32  Btl_InitGroups( btlCtx_t *ctx );           // sets up the enemy groups from btlFile
void Btl_LoadCameraHome( btlCtx_t *ctx );       // ctx's camera points from btlFile
s32  Btl_ResetRecords( btlCtx_t *ctx );         // sets up the battle's records and primitives
void Btl_Reset( btlCtx_t *ctx, s32 what );
void Btl_CountRounds( btlCtx_t *ctx );
void Btl_Start( s32 arg0 );           // arg0: 546B4 func_800653E0 passes 0, unread
void Btl_Enter( void );
void Btl_RestoreFieldQuads( void );
s32  Btl_Frame( u32 pad );         // the battle's frame; returns pad
void Btl_Leave( void );
void Btl_Draw( u_long **ot, s32 buf );          // draws the battle into main()'s OTs
void Btl_ListEffects( void );
s32  Btl_StepRead( s32 mode, s32 i, s32 offset, u_long *buf, s32 size );
s32  Btl_LoadFile( s32 arg0, s32 arg1 );     // func_80071740 (5BA18) returns its result
s32  Btl_LoadImages( s32 kind );      // kind 1..7 (a jump table); the callers drop the result
void Btl_AddBoxes( void );
void Btl_OpenBoxes( btlCtx_t *ctx );
void Btl_CloseBoxes( void );
void Btl_DrawBoxes( btlCtx_t *ctx, u_long **ot, s32 buf );
void Btl_StackNums( btlCtx_t *ctx, u8 *list, u8 n, s32 kind );
void Btl_DrawNums( btlCtx_t *ctx, u_long **ot, s32 buf );
POLY_FT4 *Btl_SetNumSprite( btlNum_t *num, s32 i, POLY_FT4 *prim );   // returns garbage
void Btl_PadCamera( s32 pad, btlCtx_t *ctx );           // moves the camera by the pad
void *Btl_PrintCamera( u_long *ot, void *prim );  // returns the next free primitive
s32  Btl_Chance( s32 range, s32 chance );            // 1 when rand() % range < chance
s32  Btl_PickWeighted( s32 *weights, s32 n, s32 total );
s32  Btl_Vary( s32 value, s32 percent, s32 dir );
s32  Btl_StepMove( btlMove_t *move );
s32  Btl_EaseMove( btlMove_t *move );
void Btl_RunMove( btlMove_t *move );
void Btl_SwapShorts( s16 *a, s16 *b );
s32  Btl_LowestBit( s32 flags, s32 n );
void Btl_MulMovePos( btlMove_t *move, s32 scale );
void Btl_DivMovePos( btlMove_t *move, s32 scale );

#endif /* MAIN_55710_H */
