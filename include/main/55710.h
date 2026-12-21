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

// per btlObjs record, its number records in this frame (func_8006B530 counts them in unk_0;
// func_8006AC30 reads unk_0 and steps unk_1)
typedef struct {
    u8  unk_0;
    u8  unk_1;
} UnkNumCount_8006B530;

// the entry of D_800C8BCC per btlBackdropId (Btl_InitField, func_80067CB4)
typedef struct {
    u8  unk_0;
    u8  unk_1;
    u8  unk_2;
    u8  unk_3;                  /* width of the image func_80067CB4 loads, 0 none */
} UnkBg_800C8BCC;

typedef struct {
    s16 unk_0;                  /* compared with btlEncounter, -1 ends */
    s16 unk_2;                  /* flag */
} UnkPair_800689A4;

// copied whole by func_80069CE0 and Btl_EffectFadeOut (8CCB8)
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

// the start of the battle file func_8006760C( 3, 0 ), which 62670's Btl_StatePartyEnter keeps in
// btlFile (invented name, R7; member names placeholders)
typedef struct {
    u8      unk_0[0x6];     // func_80069CE0 reads bytes from the start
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
extern s32      D_800D2744;         // func_80066800
extern CVECTOR  D_800D2748;         // locals of Btl_InitCtx
extern CVECTOR  D_800D274C;
extern CVECTOR  D_800D2750;
extern SVECTOR  btlTurnInit;        // copied whole into ctx->turn (Btl_InitCtx)
extern CVECTOR  btlLightColor;      // the colour of Btl_InitLight

// the file tables of func_8006760C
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
extern s32 D_800D2A28;              // .sbss: the id func_80067CB4 gets from func_8002F6E8, -1 none
extern s32 D_800D2A2C;              // .sbss: the state of func_8006933C's read
extern s32 D_800D2A30;              // .sbss: func_80069CE0's step state (0, 99 out of turn)
extern UnkArea_80069CE0 D_800DCA28[2];  // .bss: the areas func_80069CE0 continues from
extern u8  D_800D2A38;              // .sbss: entries in D_800D2A40 (func_8006B530)
extern u8  D_800D2A3C;              // .sbss: entries in D_800D2A44
extern u8  D_800D2A40[4];           // .sbss: the number records of party units (func_8006B530)
extern u8  D_800D2A44[12];          // .sbss: the number records of the others (size: to the end
                                    // of .sbss)
extern UnkNumCount_8006B530 D_800DCA40[11];   // .bss: per btlObjs record (func_8006B530,
                                              // func_8006AC30)
extern s32 D_800DCA58[12];          // .bss: per number record, added to its y (func_8006AC30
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
extern s32      D_800D2CF4;         // .sbss commons func_80068D1C clears when a battle is set
extern s32      D_800D2CF8;         // up (D_800D2D40 to 0x40); D_800D2D5C and D_800D2D78 are
extern s32      D_800D2D2C;         // also read by 6491C (and 74684), from asm
extern s32      D_800D2D40;
extern s32      D_800D2D54;
extern s32      D_800D2D5C;
extern s32      D_800D2D78;
extern s32      D_800D2D7C;
extern s32      D_800D2DB0;         // .sbss common 55710 reaches through $gp (func_80069604);
                                    // 5BA18's func_80071740 sets it (mode 2)
extern s16      D_800D2FA8[2];      // .sbss common: frames D_800D2FD0[i] is held (func_800664B4)
extern UnkFile_800D2FB0 *btlFile;     // .sbss common: the battle file (62670 sets it)
extern s16      D_800D2FD0[2];      // .sbss common: peak levels (func_800664B4)
extern POLY_G4  btlBackdrops[2][2]; // .bss common: per buffer, set up by Btl_ResetRecords; [0] the
                                    // battle's backdrop (Btl_DrawField, 6491C)
extern POLY_F4  D_80132458[2][8];   // .bss common: the debug meter's bars, per buffer
extern u8       D_80114D08[2][0x50]; // .bss common: the debug meter's text primitives, per buffer
extern u8       D_80117718[2][0x140]; // .bss common: func_80066BBC's text primitives, per buffer

//
// 55710.c
//
void func_80066330( void );
void func_800664B4( s32 value, s32 i, s32 div );
void func_8006656C( u_long *ot, s32 buf );
void func_800667CC( void );
u32  func_80066800( u32 pad );          // the debug view keys; returns pad, 0 once used
void func_80066BB4( u_long *ot, s32 buf );   // empty; main passes ot[4] + 1 and the buffer
void func_80066BBC( u_long **ot, s32 buf );     // draws into ot[4] (main()'s OTs, 10770.h)
// handwritten GTE routines (ORIGINAL-ASM): each draws one block of a model's records (the
// kind in the comment) into the OT; the callers are 6491C's Btl_DrawMesh..Btl_DrawFieldMesh
void func_80066DC8( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xA
void func_80066EC8( btlMeshBlock_t *hdr, u8 *verts, u8 *normals, CVECTOR *colour, u_long *ot,
                    s32 depth, s32 flag );    // kind 0xA, lit
void func_80067158( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, u_long *ot2,
                    s32 depth2, s32 flag, CVECTOR *colour, s32 otz );    // kind 0x8
void func_80067354( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xC
void func_80067438( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                    // kind 0xE
// kind 0xC, ORIGINAL-ASM: the shadow. Projects each vertex of tex's current block not yet done
// (at unk_24 + the record's offsets; pad 1 marks it) onto the plane at -view->unk_C.vy (the word
// it reads at +0x10) along dx, dz per unit of height (6491C's Btl_DrawShadow passes the light's x
// and z over its y, << 12, and view = &obj->unk_0); out is scratch for the transformed vertex
void func_8006751C( btlMesh_t *tex, VECTOR *out, view_t *view, s32 dx, s32 dz );
                                    // arg2's type is open (a word at +0x10 is read)
u_long *func_8006760C( s32 kind, s32 id );          // the loaded file id of kind 1..6
void func_80067698( void );
void func_80067714( btlCtx_t *ctx );
void func_800677E8( btlCtx_t *ctx );
void Btl_ResetScreen( btlCtx_t *ctx );          // sets ctx->offsetX..projDist from gameSettings
void Btl_InitCtx( btlCtx_t *ctx );              // clears all of ctx, sets up its pools (btl_local.h)
s32  Btl_InitField( btlCtx_t *ctx );            // sets up the field model
void func_80067CB4( void );
void func_80067D30( void );
s32  func_80067D60( btlCtx_t *ctx );            // ctx is not read
s32  Btl_ResetCamera( btlCtx_t *ctx );
s32  Btl_InitLight( btlCtx_t *ctx );            // the field's light
void func_800680DC( btlCtx_t *ctx );
void func_80068108( void );
s32  Btl_InitParty( btlCtx_t *ctx );
s32  Btl_InitGroups( btlCtx_t *ctx );           // sets up the enemy groups from btlFile
void Btl_LoadCameraHome( btlCtx_t *ctx );       // ctx's camera points from btlFile
s32  Btl_ResetRecords( btlCtx_t *ctx );         // sets up the battle's records and primitives
void func_800689A4( btlCtx_t *ctx, s32 what );
void func_80068BF4( btlCtx_t *ctx );
void Btl_Start( s32 arg0 );           // arg0: 546B4 func_800653E0 passes 0, unread
void func_80068D1C( void );
void func_80068E18( void );
s32  Btl_Frame( u32 pad );         // the battle's frame; returns pad
void func_80068E98( void );
void Btl_Draw( u_long **ot, s32 buf );          // draws the battle into main()'s OTs
void Btl_ListEffects( void );
s32  func_8006933C( s32 mode, s32 i, s32 offset, u_long *buf, s32 size );
s32  func_80069604( s32 arg0, s32 arg1 );     // func_80071740 (5BA18) returns its result
s32  func_80069CE0( s32 kind );      // kind 1..7 (a jump table); the callers drop the result
void func_8006A590( void );
void func_8006A63C( btlCtx_t *ctx );
void func_8006A6E0( void );
void func_8006A718( btlCtx_t *ctx, u_long **ot, s32 buf );
void func_8006AC30( btlCtx_t *ctx, u8 *list, u8 n, s32 kind );
void func_8006B530( btlCtx_t *ctx, u_long **ot, s32 buf );
POLY_FT4 *func_8006AAB4( btlNum_t *num, s32 i, POLY_FT4 *prim );   // returns garbage
void Btl_PadCamera( s32 pad, btlCtx_t *ctx );           // moves the camera by the pad
void *Btl_PrintCamera( u_long *ot, void *prim );  // returns the next free primitive
s32  Btl_Chance( s32 range, s32 chance );            // 1 when rand() % range < chance
s32  Btl_PickWeighted( s32 *weights, s32 n, s32 total );
s32  Btl_Vary( s32 value, s32 percent, s32 dir );
s32  Btl_StepMove( btlMove_t *move );
s32  Btl_EaseMove( btlMove_t *move );
void Btl_RunMove( btlMove_t *move );
void func_8006C4FC( s16 *a, s16 *b );
s32  Btl_LowestBit( s32 flags, s32 n );
void Btl_MulMovePos( btlMove_t *move, s32 scale );
void Btl_DivMovePos( btlMove_t *move, s32 scale );

#endif /* MAIN_55710_H */
