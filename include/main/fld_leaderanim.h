// fld_leaderanim.h -- what fld_leaderanim.c defines: the leader's animation (Fld_PickLeaderAnim),
// its tables, and the step and floor sounds

#ifndef MAIN_FLD_LEADERANIM_H
#define MAIN_FLD_LEADERANIM_H

#include "common.h"
#include "main/game_state.h"

// this unit's .data (still asm): the leader's animation entry and flags (bit 0 the flip, the
// rest / 2 picks the resource of leaderAnimRes) by state, each by the view-relative direction
// 0..23 (Fld_PickLeaderAnim; invented names, R7)
extern u8   standAnims[24];             // standing ([12]: the fixed pose of mode 3)
extern u8   standFlags[24];
extern u8   walkAnims[24];
extern u8   walkFlags[24];
extern u8   bounceAnims[24];            // Fld_StartBounce, and hanging on the Grapple
extern u8   bounceFlags[24];
extern u8   knockDownAnims[24];         // a knock with knock.state < 0
extern u8   knockDownFlags[24];
extern u8   knockBackAnims[24];         // and > 0
extern u8   knockBackFlags[24];
extern u8   throwAnims[24];             // the lift's states 4..6
extern u8   throwFlags[24];
extern u8   fullDashAnims[24];          // dashing at full speed
extern u8   fullDashFlags[24];
extern u8   dashAnims[24];              // building up to it, or slowing down
extern u8   dashFlags[24];
extern u8   jumpAnims[24];
extern u8   jumpFlags[24];
extern u8   fallAnims[24];              // BODYF_FALLING
extern u8   fallFlags[24];
extern u8   landAnims[24];              // the end of a jump, and the drop
extern u8   landFlags[24];
extern u8   slideAnims[24];             // no direction held on attribute 0x40000 ground
extern u8   slideFlags[24];
extern u8   grabAnims[24];              // the lift's states 1, 2
extern u8   grabFlags[24];
extern u8   carryAnims[24];             // and 3: standing, walking
extern u8   carryFlags[24];
extern u8   carryWalkAnims[24];
extern u8   carryWalkFlags[24];
extern u8   pushAnims[24];              // walking against an ACTF_PUSHABLE actor
extern u8   pushFlags[24];
extern u8   *toolAnims[12];             // by tool (TOOL_*): entry, flags and the loops
extern u8   *toolFlags[12];             // (Fld_InitAnim's last argument)
extern u8   toolLoops[12];
extern u8   flightAnims[24];            // vehicle 1, in the air: its entry, its shadow's and the
extern u8   flightShadowAnims[24];      // flags of both
extern u8   flightFlags[24];
extern u8   vehicle0Anims[24];          // riding vehicle 0
extern u8   vehicle0Flags[24];
extern u8   vehicle2Anims[24];          // and vehicle 2
extern u8   vehicle2Flags[24];
extern u16  leaderAnimRes[8];           // the animation resources

// this unit's .sdata (invented names, R7). The sounds are set by the map programs
// (Fld_DoMapRequests, fld_program)
extern s16  leaderIdleTime;             // frames the leader has stood idle, up to 0x708
                                        // (Fld_PickLeaderAnim)
extern s16  footprintStepCount;         // frames walked on ground kind 1, the footprints';
                                        // fld_player clears it (Fld_EndKnock)
extern s32  stepSound;                  // the step sound on other ground, 0 for none; fld_script
                                        // sets it for vehicle 2 and clears it
extern s16  stepCount;                  // frames walked, counted for it
extern s32  pushFloorSound;             // the sound of a pushing floor (Fld_StepPushFloor)
extern s16  pushFloorPlaying;           // 1 while it plays
extern s32  footprintStepSound;         // the step sound on ground kind 1
extern s32  hurtSound;                  // the sound of a damage floor (Fld_HurtParty)

//
// fld_leaderanim.c
//
// The leader's animation. pad and walking are whole words: the callee does not extend them, and
// fld_player's Fld_RunPlayer passes Fld_StepStrips's s32 (the pad word: the callee tests it against
// the directions' mask 0x1000000F) and a word it loads from its frame, tested only for zero
void Fld_PickLeaderAnim( gameState_t *game, s32 pad, s32 walking );

#endif /* MAIN_FLD_LEADERANIM_H */
