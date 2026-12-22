// fld_player.h -- what fld_player.c defines: the party, its leader, a new game, the map; the player
// on the field, its steps and frame

#ifndef MAIN_FLD_PLAYER_H
#define MAIN_FLD_PLAYER_H

#include "common.h"
#include "main/fld_actor.h"

// .data
extern u8               sectorDirs[8];      // a direction per Fld_Direction8 sector
                                            // (Fld_FaceTarget; invented name, R7)

// .sdata (invented names, R7)
extern u8               vehicleBoarded;     // 1 once the leader stands on vehicle kind 0 or 2
                                            // (Fld_StepInput), 0 off it (also
                                            // fld_leaderanim, fld_script's Fld_ScrVehicle)
extern u8               dirPadBits[4][2];   // the pad bits that turn the player up, down, left,
                                            // right: [1] as is, [0] shuffled at a map's start
                                            // (Fld_ShuffleDirPads), used while the leader is
                                            // free and its character has flag 8
extern s16              liftThrowDir;       // the leader's direction when the lifted actor is
                                            // thrown (Fld_StepLift)
extern s16              pushX;              // the floor's push x, z of the frame, +-4
extern s16              pushZ;              // (Fld_StepPushFloor; also menu_main, menu_party,
                                            // fld_encounter)

// .sbss commons this unit reaches through $gp (defined here)
extern s32              leaderId;           // the party leader (Fld_SetLeader); passed to
                                            // Game_GetCharLook by fld_load's Sys_LoadChBin
extern s16              forcedEnemySkill;   // a skill every monster uses while it is set (< 0 for
                                            // none; btl_ai), loaded with a new game
                                            // (Game_InitNewGame; invented name, R7)
extern s32              dropTimer;          // frames until the drop ends (Fld_StepDrop; invented
                                            // name, R7)
extern s16              teleportPlace;      // the entry of teleportPlaces Fld_StepEscape puts the
                                            // party at while worldMode is set (Fld_SetMap:
                                            // -n - 1 for n < 0; invented name, R7)
extern s16              dashMaxSpeed;       // the dash's top speed (0x400, 0x200 on a world map:
                                            // Fld_Init; also fld_leaderanim; invented name,
                                            // R7)
extern s16              leaderSpeed;        // also fld_script; the leader's speed body.speed
                                            // (0x200, 0x400: Fld_Init), compared signed
                                            // (Fld_RunPlayer)
extern s32              turnFrame;          // frame counter of Fld_StepTurn (invented name, R7)
extern s32              savedInvisibleTime; // the player's spellTime (Invisible's time), kept while
                                            // Fld_StepStrips runs (invented name, R7)
extern s16              windowsDelay;       // frames before windowsOn may be set again (30;
                                            // cleared by Fld_Init; invented name, R7)
extern s16              windowsOn;          // the windows of the field may show (Fld_RunPlayer;
                                            // also fld_layer, fld_anim, fld_actorstate; menu_main
                                            // clears it; invented name, R7)
extern s32              fldRunning;         // the field runs this frame: no battle, menu or screen
                                            // and not held (Fld_RunFrame; fld_effect tests it;
                                            // invented name, R7)
extern u8               toolRequest;        // the leader's tool is asked for (set by Fld_RunPlayer;
                                            // fld_tool and fld_script clear it; also menu_main,
                                            // menu_party; invented name, R7)

// read by this unit's C and fld_script's (owner open: .bss)
extern s32              returnArea;         // script variable 102: the area (Fld_SelectArea) of the
                                            // leader's kept place, gameState.partyX.., -1 for
                                            // none (fld_script; invented name, R7)

// owner open (the game tables, rodata)
// The three 8-byte records at charStarts, by character id: where each character starts a new
// game (Game_InitNewGame); sys_main starts the game on the map of the character picked (invented
// names, R7)
typedef struct {
    s16 map;                        // to gameState.charMaps
    u16 x;
    u16 z;
    s16 dir;                        // direction
} charStart_t;

extern charStart_t      charStarts[3];

// read only by this unit's C so far (owners open: .sbss, .bss)
extern s32              leaderClutShown;    // what of the leader's look is in VRAM, -1 nothing
extern s32              leaderCellShown;    // (fld_leaderanim loads it, Sys_LoadChBin resets it)
extern u16              noCarryQuarters;    // the quarter tiles of attribute 5 the leader is
                                            // on: no lifting there (Fld_BlockStep; invented
                                            // name, R7)
extern s32              momentum[24];       // the leader's speed per direction on ground
                                            // with attribute 0x40000 and in the flying vehicle
                                            // (Fld_StepDash, Fld_MoveLeader; invented name, R7)
extern s16              grappleStepX;       // with grappleStepZ: the step the Grapple pulls the
                                            // leader by (Fld_EffectGrapple, Fld_MoveLeader)
extern s32              groundSlippery;     // slippery ground (attribute 0x40000: momentum,
                                            // slideAnims) under the leader this
// groundSlipperyLast: fld_player.c was compiled against another declaration, a larger object
// (decision R in AGENTS.md): it defines GROUND_SLIPPERY_LAST_AS_ARRAY and declares it itself
#ifndef GROUND_SLIPPERY_LAST_AS_ARRAY
extern s32              groundSlipperyLast;  // frame and the one before (Fld_StepDash)
#endif
extern fldAnim_t        liftShadow;         // the carried actor's shadow (Fld_StepLift places it,
                                            // Fld_RunFrame draws it), set up like leaderShadow
                                            // (Fld_Init; invented name, R7)
extern s32              stripSpeeds[24];    // the speed and offset of each strip of the leader's
extern s32              stripOffsets[24];   // sprite (Fld_StepStrips; fld_anim's Fld_RunAnim moves
                                            // the strips by stripOffsets; invented names, R7)

//
// fld_player.c
//
// the party, a new game, the map
s32  Fld_IsDebugWalk( void );
void Fld_SetLeaderLayer( s16 layer );
s32  Fld_ViewDir( s32 dir );        // dir turned by the view, 0..23
void Sys_ResetSaver( void );
void Game_InitNewGame( void );
s32  Game_FindInParty( s32 id );    // 1 + id's party slot, 0 if not in the party
void Fld_SetLeader( s32 id );       // makes id the current leaderId
void Game_SetTool( s32 ch, s32 tool );      // sets gameState.chars[ch].tool
void Fld_SetMap( s32 n );

// setting the player up
void Fld_Init( s32 mode );
s32  func_80030ED8( void );

// momentum
void Fld_ClearMomentum( void );
void Fld_DecayMomentum( s32 skip, s32 n );
s32  Fld_OtherMomentum( s32 skip );
s32  Fld_AnyMomentum( void );

// the player's steps (Fld_RunPlayer's chain): script, turn, input, lift, dash
s32  Fld_StepLeaderScript( gameState_t *game, s32 v );   // v unread (Fld_RunPlayer passes it)
s32  Fld_FaceTarget( gameState_t *game, s32 dir );   // turns the leader to moveTarget
s32  Fld_IsPlayerBusy( void );      // 1 while the player is busy
void Fld_ShuffleDirPads( void );
s32  Fld_StepInput( gameState_t *game, s32 v, s32 *p );
s32  Fld_StepTurn( gameState_t *game, s32 v, s32 *p );
s32  Fld_IsLiftThrown( void );
void Fld_GrabActor( gameState_t *game );
void Fld_DropLift( gameState_t *game );
s32  Fld_StepLift( gameState_t *game, s32 v, s32 *p );
void func_80032964( void );
void Fld_StopDash( gameState_t *game );
s32  Fld_StepDash( gameState_t *game, s32 v, s32 *p );

// the player's steps: knock-back, jump, bounce, fall, drop, mode, scale
void Fld_HurtParty( gameState_t *game, s32 amount, s32 time );
void Fld_KnockBack( gameState_t *game, s32 shakeX, s32 shakeY, s32 n );
void Fld_EndKnock( gameState_t *game );
s32  Fld_IsDashFull( gameState_t *game );
s32  Fld_StepKnock( gameState_t *game, s32 v, s32 *p );
void Fld_StartJump( gameState_t *game, s32 arg1, s32 arg2, s32 n );
void Fld_EndJump( gameState_t *game );
s32  Fld_StepJump( gameState_t *game, s32 v, s32 *p );
void Fld_StartBounce( gameState_t *game );
void Fld_EndBounce( gameState_t *game );
s32  Fld_StepBounce( gameState_t *game, s32 v, s32 *p );
void Fld_StartFall( gameState_t *game );
void Fld_EndFall( gameState_t *game );
s32  Fld_StepFall( gameState_t *game, s32 v, s32 *p );
void Fld_StartDrop( gameState_t *game );
void Fld_EndDrop( gameState_t *game );
s32  Fld_StepDrop( gameState_t *game, s32 v, s32 *p );
void Fld_InitModeChar( fldPlayerChar_t *e, s32 i );
void Fld_SetMode( gameState_t *game, s16 mode );
void Fld_ClearMode( gameState_t *game );
s32  Fld_StepMode( gameState_t *game, s32 v, s32 *p );
void Fld_SetPartyScale( gameState_t *game, s16 mode, s16 x, s16 y, s16 speedX, s16 speedY );
s32  Fld_StepPartyScale( gameState_t *game, s32 v, s32 *p );

// tints
void Fld_ClearTint( fldBody_t *body, fldAnim_t *anim, s32 flag );
void Fld_SetTint( fldBody_t *body, fldAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  Fld_IsTintDone( fldBody_t *body, fldAnim_t *anim );
void Fld_StepTint( fldBody_t *body, fldAnim_t *anim );
void Fld_SetPartyTint( gameState_t *game, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  Fld_IsPartyTintDone( gameState_t *game );
s32  Fld_StepPartyTint( gameState_t *game, s32 v, s32 *p );

// floors and spells
s32  Fld_StepDamageFloor( gameState_t *game, s32 v, s32 *p );
s32  Fld_StepPushFloor( gameState_t *game, s32 v, s32 *p );
void Fld_StopPlayerActs( gameState_t *game );
void Fld_StartEscape( gameState_t *game );
s32  Fld_StepEscape( gameState_t *game, s32 v, s32 *p );
void Fld_StartInvisible( gameState_t *game );
s32  Fld_StepInvisible( gameState_t *game, s32 v, s32 *p );   // p unread (Fld_RunPlayer passes it)
void Fld_StartCurse( gameState_t *game, s32 n );
void Fld_EndCurse( gameState_t *game );
s32  Fld_StepCurse( gameState_t *game, s32 v, s32 *p );   // p unread (Fld_RunPlayer passes it)
void Fld_StartStrips( gameState_t *game, s32 n );
s32  Fld_StepStrips( gameState_t *game, s32 v, s32 *p );  // p unread (Fld_RunPlayer passes it)

// the walk and the frame
void Fld_StepLeader( gameState_t *game, s32 v, s32 dir, s32 *dx, s32 *dz, s32 walk );
void Fld_ScrollView( gameState_t *game, s32 *dx, s32 *dz );
s32  Fld_MoveLeader( gameState_t *game, s32 v, s32 walk );
s32  Fld_RunPlayer( s32 v );
s32  Fld_PlayerFrame( s32 v );
// guess: ot and buf unused: the body reads neither, and Fld_Frame passes them
void Fld_RunFrame( u_long **ot, s32 buf );
void Fld_Frame( u_long **ot, s32 buf );     // main()'s OTs (sys_main.h)

#endif /* MAIN_FLD_PLAYER_H */
