// btl_main.h -- what btl_main.c defines

#ifndef MAIN_BTL_MAIN_H
#define MAIN_BTL_MAIN_H

#include "common.h"
#include "main/btl_local.h"

// one of the eight time bars of the debug meter (invented names, R7)
typedef struct {
    s16 first;                  /* first row */
    s16 last;                   /* last row */
    s16 color[3];
} meterBar_t;

// per btlObjs record, its number records in this frame (invented names, R7)
typedef struct {
    u8  count;                  /* live ones on the record (Btl_DrawNums) */
    u8  placed;                 /* stacked so far (Btl_StackNums) */
} btlNumCount_t;

// the entry of fieldDefs per battle field btlBackdropId (Btl_InitField, Btl_StartFieldClutAnim;
// invented names, R7)
typedef struct {
    u8  r;                      /* the backdrop's colour (ctx->backdropColor) */
    u8  g;
    u8  b;
    u8  clutW;                  /* the width of the CLUT the field's colour lists cycle, 0 none */
} btlFieldDef_t;

// an event battle (eventEncounters; invented names, R7)
typedef struct {
    s16 id;                     /* the encounter, compared with btlEncounter, -1 ends */
    s16 gella;                  /* nonzero: BTLF_EVENT_GELLA too */
} eventEncounter_t;

// where one Btl_GetFile kind's images go in VRAM (copied whole by Btl_LoadImages and
// btl_uppereffect's Btl_EffectFadeOut; invented names, R7)
typedef struct {
    s16 x;                      /* the image's place (Sys_LzLoadImage) */
    s16 y;
    s16 clutX;                  /* its CLUT row (LoadImage) */
    s16 clutY;
    s16 clutFile;               /* the file ids of both */
    s16 imageFile;
} btlImageArea_t;

// one unit slot of a battle file group (Btl_InitGroups; invented names, R7)
typedef struct {
    union {
        s32 word;           // the unit's fileIds, copied whole (Btl_InitGroups)
        u8  file[4];        // its four file ids, kind 4: the model, its second file, the second
                            // model, the animation (btl_state's Btl_StateLoadMonsters)
    }       files;
    s32     x;              // the unit's start home; y is raised to 0
    s32     y;
    s32     z;
} btlFileSlot_t;

// a group of the battle file: its monster record, which the units point at (unit->def), and its
// four unit slots
typedef struct {
    btlMonster_t            monster;
    btlFileSlot_t           slots[4];
} btlFileGroup_t;

// the start of the battle file Btl_GetFile( 3, 0 ), which btl_state's Btl_StatePartyEnter keeps in
// btlFile (invented names, R7)
typedef struct {
    u8      imageKinds[0x6];    // per image slot: 1 a 64-wide image, 2 a 128-wide one
                                // (Btl_LoadImages)
    s16     groupCount;         // the groups (Btl_InitGroups; btl_state's Btl_StateLoadMonsters)
    u8      unk_8[0xC];
    s32     eyeX;               // the camera's two points (Btl_LoadCameraHome)
    s32     eyeY;
    s32     eyeZ;
    s32     atX;
    s32     atY;
    s32     atZ;
    btlFileGroup_t groups[4];   // the groups, groupCount of them (Btl_InitGroups); guess: 4,
                                // since the party is ctx->groups.group[GROUP_PARTY]
} btlFile_t;

// .data
extern meterBar_t       meterBars[8];       // the debug meter's bars (Sys_InitMeter)
extern VECTOR           btlCentreInit;      // copied whole into ctx->centre (Btl_InitCtx)
extern MATRIX           btlShadowInit;      // copied into ctx->shadowMatrix (identity)
extern MATRIX           btlColorMatrixInit; // copied into ctx->light.colorHome (Btl_InitLight)
extern btlFieldDef_t    fieldDefs[67];      // per battle field (btlBackdropId)
extern eventEncounter_t eventEncounters[23]; // the event battles, -1 ends (Btl_Reset)
extern char             *effectFileNames[13];   // by effectHostOverlay: the host files of the
                                                // CDEF overlays (Btl_LoadFile kind 70)
extern char             *guardianFileNames[21]; // by summonPlace: "BGD00".. (kind 60)
// where Btl_LoadImages puts each kind's images: the field's three runs (kind 1), the party's
// (kind 2), the encounter's (kind 3) and the Guardians' or effects' (kinds 4, 7)
extern btlImageArea_t   fieldImageArea0;
extern btlImageArea_t   fieldImageArea1;
extern btlImageArea_t   fieldImageArea2;
extern btlImageArea_t   partyImageArea;
extern btlImageArea_t   encounterImageArea;
extern btlImageArea_t   overlayImageArea;

// .sdata
extern s32      viewTurnSteps;      // the debug view's turn, frames left (Sys_DebugKeys)
extern CVECTOR  btlTmdColorInit;    // the colours of ctx's tmdColor, colorGT3 and
                                    // colorG3 (Btl_InitCtx)
extern CVECTOR  btlColorGT3Init;
extern CVECTOR  btlColorG3Init;
extern SVECTOR  btlTurnInit;        // copied whole into ctx->turn (Btl_InitCtx)
extern CVECTOR  btlLightColor;      // the colour of Btl_InitLight

// the file tables of Btl_GetFile, by kind 1..6, at the fixed addresses Btl_LoadFile reads to:
// the battle field (CDFLR), the party's models (CDPL00/01), the two parts of the encounter
// (CDEN: the battle file and images, then the monsters' models), the effect overlay (CDEF) and
// the Guardian's second part (CDGD)
extern u_long   **fieldFiles;
extern u_long   **partyFiles;
extern u_long   **encounterFiles;
extern u_long   **monsterFiles;
extern u_long   **effectFiles;
extern u_long   **guardianFiles;

extern s16      btlEffectsLeft;     // effects still running: the overlays count it down, the
                                    // command handlers (btl_spellcmd, btl_enemycmd, btl_menu) wait
                                    // for 0
extern u8       *btlWorkFree;       // .sbss common: the overlay work area after its unit objects
                                    // (Btl_InitCtx); type open, no other reader known
extern s32      fieldClutAnim;      // .sbss: the field's CLUT animation (Gfx_StartClutAnim),
                                    // -1 none (Btl_StartFieldClutAnim)
extern s32      readState;          // .sbss: the state of Btl_StepRead's read, 99 done
extern s32      imageStep;          // .sbss: Btl_LoadImages's step (0, 99 out of turn)
extern btlImageArea_t imageAreas[2]; // .bss: the areas Btl_LoadImages continues from
extern u8       partyNumCount;      // .sbss: entries in partyNums (Btl_DrawNums)
extern u8       otherNumCount;      // .sbss: entries in otherNums
extern u8       partyNums[4];       // .sbss: the number records of party units (Btl_DrawNums)
extern u8       otherNums[12];      // .sbss: the number records of the others (size: to the end
                                    // of .sbss)
extern btlNumCount_t numCounts[11]; // .bss: per btlObjs record (Btl_DrawNums, Btl_StackNums)
extern s32      numOffsets[12];     // .bss: per number record, added to its y (Btl_StackNums
                                    // sets it; size: to the end of .bss)
extern DR_MODE  *btlNextDrMode;     // .sbss common: the next free DR_MODE (btl_model's
                                    // Btl_AddDrMode)

// read only by this unit's C so far (owners open)
extern s32      debugEncounter;     // .sbss common: the encounter picked with the buttons in
                                    // debug mode (btl_model)
extern DR_MODE  *btlDrModes[2];     // the DR_MODEs per buffer (Btl_Draw starts btlNextDrMode at
                                    // one)
extern s32      btlLinesUsed;       // .sbss common: btlLines records the line sets use (btl_draw,
                                    // btl_camera)
extern s32      camShotKind;        // .sbss common: the kind of shot Btl_PickCamShot drew
                                    // (btl_shot; btl_camera's fixed shot sets 17)
extern s16      btlEncounter;       // .sbss common: the encounter, -1 none (btl_model,
                                    // btl_state, btl_camera)
extern s16      summonPlace;        // .sbss common btl_main reaches through $gp: indexes
                                    // btl_camera's summonEyes (btl_party sets it)
extern s16      btlBackdropId;      // .sbss common: indexes fieldDefs (btl_model, btl_draw,
                                    // btl_camera)
extern s16      D_800D2EE0;         // .sbss common: cleared by Btl_Start
extern u8       D_800D2CAA;         // .sbss common: cleared by Btl_Start
extern s32      D_800D2CF4;         // .sbss commons Btl_Enter clears when a battle is set
extern s32      D_800D2CF8;         // up (D_800D2D40 to 0x40); D_800D2D5C
extern s32      D_800D2D2C;         // is also read by btl_anim (4: quad animations step in
                                    // BTLMODE_CAMERA)
extern s32      D_800D2D40;
extern s32      D_800D2D54;
extern s32      D_800D2D5C;
extern s32      btlFrameMode;       // BTLMODE_* (Btl_Frame)
extern s32      D_800D2D7C;
extern s32      btlHoldFrames;      // .sbss common: the frames left of BTLMODE_HOLD (btl_monster's
                                    // Btl_MonsterReact: 12)
extern actionFiles_t *actionFiles;  // .sbss common: the files of the action under way
                                    // (btl_status's Btl_LoadActionFiles; btl_party; invented, R7)
// the effect overlay Btl_LoadFile reads (Btl_LoadActionFiles sets them): its index in the archive
// BIN_CDEF + effectBin
extern s16      effectOverlay;
extern s16      effectBin;
extern s32      effectHostOverlay;  // the effect overlay Btl_LoadFile reads by name
                                    // (effectFileNames; Btl_LoadActionFiles; invented, R7)
extern s16      meterHolds[2];      // .sbss common: frames meterPeaks[i] is held
                                    // (Sys_HoldMeterPeak)
extern s32      actingObjId;        // .sbss common: the objId of the unit whose command starts
                                    // (btl_state); no reader
extern btlFile_t *btlFile;          // .sbss common: the battle file (btl_state sets it)
extern s16      meterPeaks[2];      // .sbss common: peak levels (Sys_HoldMeterPeak)
extern POLY_G4  btlBackdrops[2][2]; // .bss common: per buffer, set up by Btl_ResetRecords; [0] the
                                    // battle's backdrop (Btl_DrawField, btl_draw)
extern POLY_F4  meterPrims[2][8];   // .bss common: the debug meter's bars, per buffer
extern u8       meterTextPrims[2][0x50];    // .bss common: the debug meter's text primitives,
                                            // per buffer
extern u8       modeCharPrims[2][0x140];    // .bss common: Fld_DrawModeChars's text primitives,
                                            // per buffer

//
// btl_main.c
//

// the debug meter and keys
void Sys_InitMeter( void );
void Sys_HoldMeterPeak( s32 value, s32 i, s32 div );
void Sys_DrawMeter( u_long *ot, s32 buf );
void Sys_ResetMeter( void );
u32  Sys_DebugKeys( u32 pad );                  // returns pad, 0 once used
void func_80066BB4( u_long *ot, s32 buf );      // empty; main passes ot[4] + 1 and the buffer

// the player's mode characters
void Fld_DrawModeChars( u_long **ot, s32 buf ); // draws into ot[4] (main()'s OTs, sys_main.h)

// the model block drawers: handwritten GTE routines (ORIGINAL-ASM), each draws one block of a
// model's records (the kind in the comment; the primitive from its tag length) into the OT; the
// callers are btl_draw's Btl_DrawMesh..Btl_DrawFieldMesh. 0x80067074 (POLY_FT3s, no caller) has
// no prototype
void Btl_DrawBlockGT3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                                // kind 0xA: POLY_GT3s
void Btl_DrawBlockGT3Lit( btlMeshBlock_t *hdr, u8 *verts, u8 *normals, CVECTOR *colour,
                          u_long *ot, s32 depth, s32 flag );    // kind 0xA, lit by normals
void Btl_DrawFieldBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, u_long *ot2,
                         s32 depth2, s32 flag, CVECTOR *colour, s32 otz );
                                                // kind 0x8: the field's POLY_FT3s
void Btl_DrawShadowBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                                // kind 0xC: the shadow's POLY_F3s
void Btl_DrawBlockG3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag );
                                                // kind 0xE: POLY_G3s
// kind 0xC: the shadow. Projects each vertex of tex's current block not yet done (at shadowVerts +
// the record's offsets; pad 1 marks it) onto the plane at -view->trans.vy (the word it reads at
// +0x10) along dx, dz per unit of height (btl_draw's Btl_DrawShadow passes the light's x and z over
// its y, << 12, and view = &obj->view); out is scratch for the transformed vertex. view's type
// is open (a word at +0x10 is read)
void Btl_CastShadow( btlMesh_t *tex, VECTOR *out, view_t *view, s32 dx, s32 dz );

// the battle's files
u_long *Btl_GetFile( s32 kind, s32 id );        // file id of kind 1..6 (fieldFiles ..)

// start-up
void Btl_Init( void );
void Btl_InitLayerPrims( btlCtx_t *ctx );       // unreachable (see btl_main.c)
void Btl_InitLayer( btlCtx_t *ctx );            // no caller

// setting up a battle
void Btl_ResetScreen( btlCtx_t *ctx );          // sets ctx->offsetX..projDist from gameSettings
void Btl_InitCtx( btlCtx_t *ctx );              // clears all of ctx, sets up its pools
s32  Btl_InitField( btlCtx_t *ctx );            // the field model
void Btl_StartFieldClutAnim( void );
void Btl_StopFieldClutAnim( void );
s32  Btl_InitAnimObjs( btlCtx_t *ctx );         // ctx is not read
s32  Btl_ResetCamera( btlCtx_t *ctx );
s32  Btl_InitLight( btlCtx_t *ctx );            // the field's light
void Btl_ClearEffects( btlCtx_t *ctx );
void Btl_BuildPartyList( void );                // partyList from gameState.formation
s32  Btl_InitParty( btlCtx_t *ctx );
s32  Btl_InitGroups( btlCtx_t *ctx );           // the enemy groups from btlFile
void Btl_LoadCameraHome( btlCtx_t *ctx );       // ctx's camera points from btlFile
s32  Btl_ResetRecords( btlCtx_t *ctx );         // the battle's records and primitives
void Btl_Reset( btlCtx_t *ctx, s32 what );
void Btl_CountRounds( btlCtx_t *ctx );          // into gameState.rounds and escapes

// entering, running and leaving a battle
void Btl_Start( s32 arg0 );                     // arg0: fld_encounter Fld_RunEncounter passes 0,
                                                // unread
void Btl_Enter( void );
void Btl_RestoreFieldQuads( void );
s32  Btl_Frame( u32 pad );                      // the battle's frame; returns pad
void Btl_Leave( void );
void Btl_Draw( u_long **ot, s32 buf );          // draws the battle into main()'s OTs
void Btl_ListEffects( void );

// reading the files
s32  Btl_StepRead( s32 mode, s32 i, s32 offset, u_long *buf, s32 size );
s32  Btl_LoadFile( s32 arg0, s32 arg1 );        // Btl_LoadActionFiles (btl_status) returns it
s32  Btl_LoadImages( s32 kind );                // kind 1..7 (a jump table); the callers drop
                                                // the result

// the message and status boxes
void Btl_AddBoxes( void );
void Btl_OpenBoxes( btlCtx_t *ctx );
void Btl_CloseBoxes( void );
void Btl_DrawBoxes( btlCtx_t *ctx, u_long **ot, s32 buf );

// the numbers
POLY_FT4 *Btl_SetNumSprite( btlNum_t *num, s32 i, POLY_FT4 *prim );    // returns garbage
void Btl_StackNums( btlCtx_t *ctx, u8 *list, u8 n, s32 kind );
void Btl_DrawNums( btlCtx_t *ctx, u_long **ot, s32 buf );

// the debug camera
void Btl_PadCamera( s32 pad, btlCtx_t *ctx );   // moves the camera by the pad
void *Btl_PrintCamera( u_long *ot, void *prim );    // returns the next free primitive

// chances, moves and small helpers
s32  Btl_Chance( s32 range, s32 chance );       // 1 when rand() % range < chance
s32  Btl_PickWeighted( s32 *weights, s32 n, s32 total );
s32  Btl_Vary( s32 value, s32 percent, s32 dir );
s32  Btl_StepMove( btlMove_t *move );
s32  Btl_EaseMove( btlMove_t *move );
void Btl_RunMove( btlMove_t *move );
void Btl_SwapShorts( s16 *a, s16 *b );
s32  Btl_LowestBit( s32 flags, s32 n );
void Btl_MulMovePos( btlMove_t *move, s32 scale );
void Btl_DivMovePos( btlMove_t *move, s32 scale );

#endif /* MAIN_BTL_MAIN_H */
