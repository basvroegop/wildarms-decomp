// fld_script.h -- what fld_script.c defines: the map's start and its areas, the commands of the
// field script and its interpreter

#ifndef MAIN_FLD_SCRIPT_H
#define MAIN_FLD_SCRIPT_H

#include "common.h"
#include "main/game_state.h"
#include "main/fld_actor.h"

extern RECT             textPanelRects[];   // .data: the text box panel rects (menu_window); [3]
                                            // the choice panel's, [4]..[6] infoPanel's ([4] and [5]
                                            // the timer without and with tenths)
extern s32              currentArea;         // returned by Fld_GetArea, -1 for none
extern s32              nextArea;
extern s32              areaGlow;
extern s32              leavingArea;         // set by Fld_MarkActorsLeaving (fld_actor)
extern s32              resetAreaMove;      // Fld_UpdateArea ends the change of area with
                                            // Fld_ResetAreaMove
extern s16              scriptWait;         // .sbss common: what Fld_ScrWait waits for: frames
                                            // left, or a kind below 0
extern s32              breakSound;         // .sbss common: the sound of the next Fld_BreakActor
                                            // (Fld_ScrSound), -1 for 44
extern s32              areaLeft;           // the current area's tile rectangle: left, top
extern s32              areaTop;            // (Fld_SelectArea; also fld_layer)
extern s32              areaCols;           // columns
extern s32              areaRows;           // rows
extern s32              areaToX;            // where it is placed
extern s32              areaToZ;
extern RECT             *textBoxRects;      // the text box's panel rects (Fld_SetupScriptTextBox)
extern s32              textBoxColour;      // the text box's colour flags
extern s32              textPanelFlags;     // the PANELF_* flags of the text box's panel
                                            // (Fld_ScrPlaceTextBox)
extern u8               encounterDelay;     // frames without encounters after a map change: set to
                                            // 2 here, counted down by fld_encounter
extern s32              keepPartyPlace;     // the next map starts the party at gameState.partyX..,
                                            // not at its header's place (Fld_StartMap; invented
                                            // name, R7)

// read only by this unit's C so far (owners open: .sbss commons)
extern s16              scaleY;             // set to 1 by Fld_SetViewSize
extern s16              drawCols;           // the screen's columns + 1 (Fld_SetViewSize)
extern s16              drawRows;           // its rows + 1
extern s16              viewCols;           // its columns
extern s16              scriptScreen;       // the MSCREEN_* screen Fld_ScrOpenMenu opens
extern s16              scriptWaitActor;    // .sbss common defined here: the actor Fld_ScrWait
                                            // waits for
extern s32              flightLevel;        // how high the leader flies: indexes
                                            // flightViews (Fld_StartMap)
extern s32              encounterSound;     // script variable 104: a map sound for the start of a
                                            // battle, 0 for the common one (Fld_RunEncounter)
extern s32              timerSound;         // script variable 105: a map sound each second of the
                                            // on-screen timer, 0 for none (invented names, R7)
extern s16              pendingStartCount;  // .sbss common defined here: how many script
                                            // starts wait (at most 4, Fld_StartActorScript)
extern s32              pendingStartKinds[4];   // the waiting starts: actor kind,
extern s32              pendingStartFlags[4];   // flag to set,
extern fldActor_t       *pendingStartActors[4]; // and actor
extern u8               *mapSoundOffsets;   // .sbss commons defined here: parts of the map data
extern u8               *mapSoundData;      // (Fld_LoadMapData); Sys_GetResource's -9 and -16

// a script command (the table scriptCmds, indexed by the opcode byte; 41 of them): returns -2 to
// go on with the next opcode, -1 to stop for this frame, or an opcode to run again next frame.
// RULE-EXCEPTION: R25, no parameter list: the commands take ( void ) or ( s32 op ), and
// Fld_RunScript calls every one with the opcode and its pad word
typedef s32 (*scriptCmd_t)();

extern scriptCmd_t   scriptCmds[41];     // .data (still asm): the script commands

// a command's result (Fld_RunScript)
#define SCR_NEXT    -2      // go on with the next opcode
#define SCR_YIELD   -1      // stop for this frame

// the opcodes a command tests: the commands that serve two of them, and the second stage of a
// command that waits (its result, run again next frame)
enum {
    SCR_CLOSE_TEXTBOX = 4,      // Fld_ScrCloseTextBox: close the panel
    SCR_CLOSE_TEXTBOX_WAIT,     // ... then wait for it to close
    SCR_TEXT,                   // Fld_ScrText: start the text
    SCR_TEXT_WAIT,              // ... then follow it and the choice
    SCR_SHOW_ACTOR = 0xF,       // Fld_ScrShowActor
    SCR_HIDE_ACTOR,
    SCR_TINT_SET = 0x19,        // Fld_ScrTint, its flag set
    SCR_TINT_CLEAR = 0x1D       // ... and clear
};

//
// fld_script.c
//
void Fld_SetViewSize( s32 flags );
void Fld_ResetAreaMove( void );
void Fld_LoadMapData( void );
void Fld_StartMap( void );
void Fld_SetupScriptTextBox( void );
s32  Fld_ScrSkipText( void );
void Fld_ScrSkipMoves( void );
s32  Fld_ScrGetActor( void );     // an actor id for Fld_GetActor (the callers do not sign-extend)
s32  Fld_ScrCall( void );
s32  Fld_ScrEnd( void );
s32  Fld_ScrCloseTextBox( s32 op );
s32  Fld_ScrLet( void );
s32  Fld_ScrJump( void );
s32  Fld_ScrBreak( void );
s32  Fld_ScrIf( void );
s32  Fld_ScrWhile( void );
void Fld_SelectArea( s32 area );
void Fld_SaveAreaTiles( s32 n );
void Fld_RestoreAreaTiles( s32 area );
void Fld_CopyAreaTiles( s32 n );
void Fld_ChangeArea( void );
void Fld_UpdateArea( void );
s32  Fld_GetArea( void );
void Fld_PlaceParty( s32 x, s32 z, s32 dir );
void Fld_EnterLeaderRect( s32 op );
s32  func_8004D5E0( s32 arg0 );
s32  Fld_ScrShowActor( s32 op );
s32  Fld_ScrMoves( void );
s32  Fld_ScrScreen( void );
s32  Fld_ScrEncounter( void );
s32  Fld_ScrMapProgram( void );
s32  Fld_ScrTint( s32 op );
s32  Fld_ScrBreakActor( void );
s32  Fld_ScrSetTarget( void );
s32  Fld_ScrSound( void );
s32  Fld_ScrMusic( void );
void Fld_ScrEnding( void );
s32  Fld_ScrSetEntrance( void );
void Fld_ScrRestart( void );
s32  Fld_ScrAnimTile( void );
void Fld_StartActorScript( s32 kind, s32 flag, fldActor_t *actor );
void Fld_StartCommonScript( s32 i );
void Fld_StartMapScript( s32 i );
void Fld_StartTimerScript( void );
s32  Fld_RunScript( s32 pad );

#endif /* MAIN_FLD_SCRIPT_H */
