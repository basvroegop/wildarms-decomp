// btl_local.h -- the battle subsystem: context, groups, units, commands and the shared battle
// objects
//
// Owner: the battle units together (btl_model, btl_turn, btl_status, btl_target, btl_state,
// btl_anim, btl_draw, btl_camera, btl_shot, btl_unit, btl_party, btl_monster, btl_effect,
// btl_armcmd, btl_fastdrawcmd, btl_spellcmd, btl_enemycmd, btl_itemcmd, btl_stateeffect, btl_menu,
// btl_partywin, btl_forcewin .. btl_uppereffect). The battle context btlCtx and the other objects
// here are commons whose defining unit is open, so the shared-headers lane keeps this header; each
// battle unit's own prototypes and data are in its unit header.

#ifndef MAIN_BTL_LOCAL_H
#define MAIN_BTL_LOCAL_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"     // view_t, the GTE view the battle objects carry too

typedef struct btlUnit_t btlUnit_t;
typedef struct btlCtx_t btlCtx_t;

/* ===== Constants ===== */

// The screen and the GTE in battle (invented names, R7). Btl_ResetScreen puts the GTE's screen
// centre at SCREEN_CENTRE_X, SCREEN_CENTRE_Y (game_state.h) moved by the settings' screen offset,
// and the projection distance (SetGeomScreen) at BTL_PROJ_DIST; Btl_ShakeCamera moves the centre.
// Records drawn "on the screen" (btlLineSet_t without LSF_WORLD, btlAnimObj_t with AOF_SCREEN)
// are put BTL_PROJ_DIST in front of the eye without the camera, so that their x and y are pixels
// from the screen centre
#define BTL_PROJ_DIST           0x200
// The OTs the battle draws into (main()'s, sys_main.h): ot[0] and ot[2] have BTL_OT_LEN entries,
// ot[1] and ot[3] BTL_OT_SHORT_LEN. A primitive whose depth (otz) is BTL_OT_LEN or more is not
// drawn: that is the battle's far clip (Btl_DrawObjs, Btl_DrawTmd, Btl_DrawLines); entry
// BTL_OT_LEN - 1 is the back (the backdrop, Btl_DrawField)
#define BTL_OT_LEN              0x800
#define BTL_OT_SHORT_LEN        0x200

// The camera's two moves (btlCam_t.moves): the eye, and the point it looks at
#define CAM_EYE                 0
#define CAM_AT                  1

// btlCam_t.flags
#define CAMF_EYE                0x1     // the eye's handler is running
#define CAMF_AT                 0x2     // the point's handler is running
#define CAMF_SHAKE              0x4     // Btl_ShakeCamera shakes the screen centre

// The camera handlers (btlCam_t.handler; camEyeHandlers, camAtHandlers)
#define CAMH_STOP               0
#define CAMH_HOME               1       // from where it is back home in 16 frames
#define CAMH_SET_HOME           2       // at home at once
#define CAMH_PRESET             3       // at home, or with camera setting 2 and up at camPresets
#define CAMH_MOVE               4       // runs the move from where it is (eased with its ease)
#define CAMH_EYE_CIRCLE         5       // the eye circles `from`: to.vx the radius, to.vy the angle
#define CAMH_EYE_SPIRAL         6       // ... with a growing radius, falling
#define CAMH_AT_UNIT_MID        5       // the point halfway along the followed unit's move
#define CAMH_AT_UNIT            6       // the point on the followed unit's move

// btlLight_t.flags and handlers
#define LIGHTF_MOVE             0x1     // the light's handler is running
#define LIGHTF_COLOR            0x2     // colorMove runs (btl_effect)
#define LIGHTF_BACK             0x4     // backMove runs (btl_effect)
#define LIGHTH_STOP             0
#define LIGHTH_HOME             1
#define LIGHTH_MOVE             2
#define LIGHTH_CIRCLE           3

// The party's group: btlGroups_t.group[GROUP_PARTY] (Btl_InitParty), the targetGroup of a
// command at the party
#define GROUP_PARTY             4

// The battle's states (btlCtx_t.state, Btl_SetState; invented names, R7): the entries of
// btlStateHandlers (btl_anim's .data), run once a frame by Btl_RunState; all of them are
// btl_state's
enum {
    BTL_STATE_START,            // the camera sweeps in; btlEncounter is picked
    BTL_STATE_LOAD_PARTY,       // the party's models, one a frame
    BTL_STATE_PARTY_ENTER,      // the party walks in; then the battle file and the groups load
    BTL_STATE_CAMERA_HOME,      // the camera goes home
    BTL_STATE_LOAD_MONSTERS,    // the monsters' models, one a frame
    BTL_STATE_MONSTERS_APPEAR,  // they grow in, then the map script's battle start
    BTL_STATE_ENCOUNTER,        // a new round: "Preemptive Strike!!!" or "Ambushed!!!"
    BTL_STATE_INPUT,            // the party's commands (the battle menu, btl_menu); running away
    BTL_STATE_RUN_FAILED,       // back after a failed escape
    BTL_STATE_RUN,              // the party runs away (step 10 on: and fails)
    BTL_STATE_END,              // the screen fades out and the battle ends (Btl_CountRounds)
    BTL_STATE_TURN,             // a turn starts: the turn order (Btl_BuildOrder)
    BTL_STATE_NEXT_UNIT,        // the next unit in the order
    BTL_STATE_PARTY_ACT,        // a party unit starts its command
    BTL_STATE_MONSTER_ACT,      // a monster picks and starts its command
    BTL_STATE_ACTED,            // the command is done: won, lost, or the next unit
    BTL_STATE_TURN_END,         // every unit has acted: back to BTL_STATE_INPUT
    BTL_STATE_WON_NO_EXP,       // won, nothing to share out
    BTL_STATE_VICTORY,          // won: the victory poses
    BTL_STATE_REWARDS,          // experience, levels, gella and items
    BTL_STATE_EVENT_END,        // an event battle won (BTLF_EVENT): the map script, the last
                                // monster falls
    BTL_STATE_COUNT
};

// btlFrameMode: what Btl_Frame (btl_main) does this frame (invented names, R7)
#define BTLMODE_RUN             0       // the battle goes on
#define BTLMODE_HOLD            1       // it stands still for btlHoldFrames frames (a critical hit:
                                        // Btl_MonsterReact, btl_monster)
#define BTLMODE_CAMERA          0x80    // debug: the buttons move the camera (Btl_PadCamera)

// btlCtx_t.flags (invented names, R7). Btl_Reset (btl_main) sets them as a battle starts:
// BTLF_SURPRISE one time in ten, then BTLF_FIRST by a chance (Btl_RollSurprise; the accessory
// ABIL_NO_SURPRISE takes the surprise back); a battle of the map (RUNF_SCRIPT) has BTLF_FIRST |
// BTLF_NO_RUN, and BTLF_EVENT for the encounters (btlEncounter) listed in eventEncounters
#define BTLF_FIRST              0x1     // the party moves first: with BTLF_SURPRISE
                                        // "Preemptive Strike!!!" (the monsters wait a round)
#define BTLF_SURPRISE           0x2     // a surprise round; without BTLF_FIRST "Ambushed!!!"
                                        // (the party waits); cleared at the round's end
#define BTLF_INPUT              0x4     // the battle menu takes the party's commands (btl_menu)
#define BTLF_NO_RUN             0x8     // running away fails at once (Btl_TryRun)
#define BTLF_EVENT              0x10    // an event battle: won, it ends through the map script
                                        // (BTL_STATE_EVENT_END), and it pays no gella
#define BTLF_EVENT_GELLA        0x20    // ... except with this (btl_monster)
#define BTLF_SURPRISE_MASK      ( BTLF_FIRST | BTLF_SURPRISE )

// The battle's messages (invented names, R7): the ids of Btl_ShowMessage (btl_unit), which builds
// btlMessages[id] ("Preemptive Strike!!!", ..; for a party of two or more the next entry, "'s
// party runs away.") with the names and numbers its kind (btlMessageKinds[id]) puts in
#define BTL_MSG_PREEMPTIVE      0       // "Preemptive Strike!!!"
#define BTL_MSG_AMBUSHED        1       // "Ambushed!!!"
#define BTL_MSG_RUNS_AWAY       2       // " runs away."
#define BTL_MSG_RUN_FAILED      4       // " failed to run away!"
#define BTL_MSG_CANT_RUN        6       // " Unable to run!!!"
#define BTL_MSG_EXHAUSTED       7       // " is exhausted...": the party is beaten
#define BTL_MSG_EXP             9       // "<n> EXP received."
#define BTL_MSG_LEVEL_UP        11      // " has gone up a level!!!"
#define BTL_MSG_GELLA           12      // "<n> gella received."
#define BTL_MSG_ITEM            13      // "<item> acquired."
#define BTL_MSG_MASTERED        15      // " has been mastered!!"
#define BTL_MSG_ITEM_USED       27      // "<item> used!" (Btl_PartyUseItem)
#define BTL_MSG_NO_RUN          28      // "Can't run from this battle!"
#define BTL_MSG_CRITICAL        29      // "A Critical Hit!!!" (Btl_MonsterReact)
#define BTL_MSG_HEADS           32      // "It's heads!" (the 1 Gella Coin, btl_itemcmd)
#define BTL_MSG_TAILS           33      // "It's tails!"
#define BTL_MSG_DOUBLED         34      // "Gella & EXP doubled!" (the Lucky Card, btl_itemcmd)
#define BTL_MSG_POWER_RELEASED  35      // "<item> power released!": FORCE_MYSTIC's item
#define BTL_MSG_SKILL           36      // a party skill's name: the ARM, Fast Draw or spell
                                        // (Btl_PartyStartSkill)
#define BTL_MSG_ENEMY_SKILL     39      // a monster's skill or spell name (Btl_MonsterStartSkill)
#define BTL_MSG_COUNTER         40      // "Counterattack!" (Btl_PartyCounter, Btl_MonsterCounter)
#define BTL_MSG_RESTLESS        41      // " is restless!" (Btl_MonsterRestless)
#define BTL_MSG_FORCE           42      // a Force command's name and "!" (forceNames;
                                        // Btl_PartyAim)
#define BTL_MSG_GUARDIAN        56      // the Guardian's name, by summonPlace (Btl_PartySummon)
#define BTL_MSG_TAKES_BLOW      61      // "<item> takes the blow!": ABIL_SACRIFICE's accessory
                                        // (Btl_PartyDown)
#define BTL_MSG_NO_MP           66      // "Not enough MP!"
#define BTL_MSG_SILENCED        67      // "Silenced!": UST_SILENCE stops the skill

// A party unit's Force commands (btlUnit_t.force, 1..4; invented names, R7, from forceNames, four
// per character: forceNames[slot * 4 + force - 1]). The second is every character's "Summon
// Guardian"
#define FORCE_LOCK_ON           1       // Rudy's "ARM Lock On": the ARM always hits
                                        // (btl_armhit)
#define FORCE_PROTECTOR         3       // Rudy's "Protector"
#define FORCE_FURY_SHOT         4       // Rudy's "Fury Shot": the ARM's attack times three
#define FORCE_ACCELERATOR       1       // Jack's "Accelerator": he acts first (Btl_BuildOrder)
#define FORCE_SONIC_VISION      3       // Jack's "Sonic Vision"
#define FORCE_DOUBLE_ATTACK     4       // Jack's "Double Attack": two commands a turn
#define FORCE_MYSTIC            1       // Cecilia's "Mystic": an item's hidden power
#define FORCE_DUAL_CAST         4       // Cecilia's "Dual Cast": two spells a turn
#define FORCE_SUMMON            2

// A unit's ability bits (btlUnit_t.abilities, tested with Btl_TestBit; invented names, R7): a party
// unit's come from its accessory (its itemDef_t.abilities), named by the accessories' help lines; a
// monster's from its kind's flags (Btl_LoadMonsterAbilities). Bits 0..7 refuse the ailments
// UST_POISON .. UST_FLASH (the "Nullify ~Poison^." .. "Nullify ~Flash^." items; Btl_ResistsState)
#define ABIL_NO_AILMENTS        8       // "Nullify all abnormal status." (with 0..7)
#define ABIL_REGEN_HP           9       // "Recover HP/battle turn, step."
#define ABIL_FORCE_UP           10      // "Enhance Force increase."
#define ABIL_NO_FATAL           11      // "Resist fatal attacks."
#define ABIL_DOUBLE_GELLA       12      // "2x Gella 25% of the time."
#define ABIL_NO_SURPRISE        13      // "Avoid surprise attacks 100%."
#define ABIL_ABSORB_MAGIC       14      // "Absorb enemy's magic as MP."
#define ABIL_SACRIFICE          15      // "Sacrifice to revive ally."
#define ABIL_REGEN_MP           16      // "Recover MP/battle turn, step."
#define ABIL_MAX_HP_25          17      // "Increase MAX HP 25%."
#define ABIL_MAX_HP_50          18
#define ABIL_MAX_MP_25          19
#define ABIL_MAX_MP_50          20
#define ABIL_DOUBLE_ATTACK      22      // "2x attack 75% of the time."
#define ABIL_LEFT_WEAPON        23      // "Weapon for the left hand."
#define ABIL_NO_BANISH          24      // refuses "Banish" (Spell_Banish) and
#define ABIL_NO_PRISON          25      // "Prison" (Spell_Prison); monsters only
#define ABIL_NO_SLEEP           26      // refuses UST_SLEEP (Btl_ResistsState); monsters only

// A unit's state bits (stateBits, with stateTimers and stateValues per bit; Btl_TestBit,
// Btl_SetBit, Btl_ClearBit), named after the spells that set them: their spellFns handlers
// (game_spell), by spellNames id (invented names, R7). The ailments 0..8 are the modes of
// Spell_TryState that the last ten spell ids ("Poison" .. "Bad Omen") pass; Btl_ResistsState
// refuses them all under UST_LOCK_STATE. The boosts take a value (stateValues; "Arm. Down",
// "Slow Down" and "Heavy" make it negative)
#define UST_POISON              0
#define UST_DISEASE             1       // also stops healing (Spell_Heal, Game_UseCureItem)
#define UST_SILENCE             2
#define UST_NULLIFY             3
#define UST_CONFUSION           4
#define UST_AMNESIA             5
#define UST_BAD_OMEN            6
#define UST_FLASH               7       // "Flash"
#define UST_SLEEP               8       // "Sleep"; "Awaken" clears it
#define UST_DOWN                9       // "Revive" clears it; stops healing (guess: knocked out)
#define UST_HYPER               11
#define UST_SHIELD              12      // "Shield", "Hi-Shield"; lowered by "Arm. Down"
#define UST_QUICK               14      // "Quick"; lowered by "Slow Down", "Heavy"
#define UST_PROTECT             16
#define UST_SUCTION             17
#define UST_HIDE                18
#define UST_DARK_BLOW           20
#define UST_LIGHT_BLOW          21
#define UST_RAGE                22      // "Rage", "Anger"
#define UST_REFLECT             23      // "Reflect", "Hi-Reflect"
#define UST_AIR_SCREEN          24      // "Air Screen", "Hi-Screen"
#define UST_PRISON              25
#define UST_LIFE_GUARD          26
#define UST_COUNTER_UP          28
#define UST_BOMB                29
#define UST_SOUL_GUARD          30
#define UST_LOCK_STATE          31      // no state can be set (Btl_ResistsState)
#define UST_BANISH              32
#define UST_DUMMY_DOLL          40      // its value: the unit's maxHp
#define UST_RANDOMIZER          41      // the spell was drawn by "Randomizer" (SPELL_RANDOMIZER,
                                        // Btl_StartCmd): its cost is paid, once (Btl_PaySpell)
#define UST_ERASER              42
#define UST_PROTECTOR           43      // Rudy's FORCE_PROTECTOR is on (Btl_ReadyParty): he takes
                                        // the hits meant for the others (Btl_PartyProtect)

// The battle's state bits (btlStates_t; invented names, R7), by the spell and item handlers
// that set them (game_spell, game_item)
#define BST_AWAKEN              0       // "Awaken"
#define BST_ANTI_MAGIC          2       // "Anti Magic": no spell is cast (Btl_IsMagicBlocked)
#define BST_GELLA_COIN          5       // "1 Gella Coin": its value counts to 3
#define BST_LUCKY_CARD          6       // "Lucky Card"

/* ===== Monsters, commands and moves ===== */

// A monster kind (type and member names invented, R7): the group record of the battle file that a
// unit's def points at, shared by all units of the group (Btl_InitGroups, btl_main; used by
// btl_turn, btl_status, btl_target, btl_state, btl_ai, btl_auto_rudy, btl_auto_jack). A monster
// unit takes its HP and MP from here (Btl_LoadHp, Btl_LoadMp), a party unit from its gameChar_t
typedef struct {
    u8  count;                  /* units in the group (Btl_InitGroups) */
    u8  texPage;                /* the texture page of its models, from x 0x140 on (0xFF: none; */
    u8  clutRow;                /* Btl_StateLoadMonsters), their CLUT row, from y 0x1E0 on, */
    u8  texMode;                /* and the page's colour mode (Btl_SetMeshTexture's tp) */
    u16 name;                   /* the group's name (btlGroup_t.name) */
    u16 radius;                 /* times 10: the unit's radius */
    u8  anims[8];               /* per command slot (the command's entry): its animation
                                   (Btl_GetMonsterAnim, btl_unit) */
    u8  sizeKind;               /* the unit's */
    u8  height;                 /* times 10: the unit's */
    u16 scale;                  /* the unit's */
    s32 offsetX;                /* the unit's offset (Btl_InitGroups) */
    s32 offsetY;
    s32 offsetZ;
    s32 camOffsetX;             /* the unit's camOffset */
    s32 camOffsetY;
    s32 camOffsetZ;
    u8  animFrames[4][8];       /* four frame lists of the attack animation, one per command
                                   kind (Btl_GetMonsterAnimFrames, btl_unit); 99 or 0xFF ends a
                                   list (btl_monster). animFrames[0][6] is an id 0x39..0x43 for
                                   Snd_Play (btl_monster) */
    s32 hp;                     /* a monster unit's hp and maxHp (Btl_LoadHp) */
    s32 maxHp;
    s16 mp;                     /* its mp and maxMp (Btl_LoadMp) */
    s16 maxMp;
    u8  level;                  /* the unit's level (Btl_InitGroups, btl_main) */
    u8  attackElements;         /* ELEM_*, the unit's (Btl_LoadElements) */
    u8  weakElements;
    u8  resistElements;
    u8  absorbElements;
    u8  nullElements;
    u16 attack;                 /* six stats Btl_LoadMonsterStats (btl_unit) copies to a unit's */
    u16 sorcery;                /* baseStats (STAT_*); its STAT_LUCK is always 2 */
    u16 defence;
    u16 response;
    u16 parry;
    u16 resistance;
    u8  runRates[2];            /* the AI (btl_ai, copied to aiRunRates): [0] the chance in 100
                                   that the monster gives up its skills, [1] that it then runs
                                   away (CMD_RUN_AWAY) rather than idles (CMD_RESTLESS) */
    u8  skills[8];              /* the command slots (the command's entry): an enemySkillNames id,
                                   0xFF a plain attack (CMD_ENEMY_ATTACK; Btl_SetMonsterAttack
                                   takes the last slot i with skillRates[i] set and skills[i] 0xFF,
                                   or i 7) */
    u8  skillRates[8];          /* each slot's chance in 100 (btl_ai's Btl_PickMonsterSkill,
                                   copied to aiSkillRates) */
    u16 gella;                  /* the rewards: added to ctx->gella and ctx->exp when the */
    u16 exp;                    /* unit is beaten (btl_monster); btl_state pays them out */
    u8  ai;                     /* the AI (monsterAiFns, btl_ai) */
    u8  unk_81;
    u8  stealItem;              /* the item Jack's "Trickster" steals and the chance in 100 */
    u8  stealChance;            /* (Btl_FastDrawHitTrickster, btl_fastdrawhit) */
    u8  dropItem;               /* the item it leaves when beaten and the chance in 100 */
    u8  dropChance;             /* (Btl_MonsterBeaten, btl_monster) */
    u8  unk_86;
    u8  traits;                 /* btl_enemycmd tests 0x80 */
    u16 flags;                  /* flags; btl_monster tests 0x8000 */
    u8  beatenAnim;
    u8  moveKinds;              /* four 2-bit fields, one per command kind: how the monster
                                   moves (Btl_GetMonsterMoveKind, btl_unit) */
} btlMonster_t;

// btlMonster_t.flags (invented names, R7)
#define MONF_BOSS               0x8000  // a boss: no state or instant death takes hold of it
                                        // (Spell_Sleep .., Btl_GuardianDeathRune), its own
                                        // shots, music and end (Btl_MonsterBeaten)
#define MONF_NO_STATES          0x4000  // refuses the ailments, Banish, Prison and fatal hits
                                        // (Btl_LoadMonsterAbilities; 0x2000: some of them)
#define MONF_NO_PRISON          0x1

// btlMonster_t.traits (invented names, R7)
#define MONT_DODGES             0x1     // steps aside from a parried hit (Btl_MonsterDodge)
#define MONT_COUNTERS           0x2     // counterattacks (Btl_MonsterCounter)
#define MONT_SHAKES             0x8     // shakes the screen as it moves (Btl_ShakeForUnit)
#define MONT_UNDEAD             0x10    // the healing of Btl_GuardianLoveRune beats it
#define MONT_WALKS              0x80    // goes up to the target for a skill too (Btl_MonsterAim,
                                        // btl_enemycmd), taking half as long again

// The kinds of a command (btlCmd_t.kind; invented names, R7): the party's from the battle
// menu's callbacks (btl_unit's Btl_PickAttack ..) and the Auto Battle (btl_auto ..), through
// Btl_SetPartyCmd and its wrappers; the monsters' from btl_ai's picker. Btl_CalcDamage takes
// each kind's amount and element: CMD_SKILL by the party slot an ARM (armDefs), a Fast Draw
// (fastDrawDefs) or a spell (spellDefs), CMD_GUARDIAN guardianDefs, CMD_ENEMY_SKILL
// enemySkillDefs, CMD_ENEMY_SPELL spellDefs. CMD_DEFEND raises defence, resistance and parry by
// 50 (Btl_ApplyStateStats) and the Force gauge twice as fast (Btl_UpdateGauge)
#define CMD_NONE                0
#define CMD_ATTACK              1
#define CMD_DEFEND              2
#define CMD_SKILL               3
#define CMD_ITEM                4
#define CMD_GUARDIAN            5
#define CMD_RESTLESS            0xFB    // a monster does nothing: " is restless!"
                                        // (Btl_MonsterRestless; btl_ai's picker)
#define CMD_RUN_AWAY            0xFC    // a monster flees: " runs away." (Btl_MonsterRunAway)
#define CMD_ENEMY_SKILL         0xFD
#define CMD_ENEMY_SPELL         0xFE
#define CMD_ENEMY_ATTACK        0xFF
#define CMD_SECOND              0x10    // in cmds[0].kind: the unit runs cmds[1] (Jack's
                                        // FORCE_DOUBLE_ATTACK, Btl_StatePartyAct)

// A command (type and member names invented, R7): a unit's cmds and cmd (used by btl_unit,
// btl_monster, btl_enemycmd, btl_itemcmd, btl_ai .. btl_auto_cecilia). Word-aligned:
// btl_turn's Btl_BuildOrder copies whole records with lw/sw (a 2-aligned record gives lwl/lwr); no
// member is read as a word, so the alignment is stated rather than modelled by a guessed member
typedef struct {
    u8  kind;                   /* CMD_* */
    u8  action;                 /* what to do: the ARM, Fast Draw, spell or item id, the rune, or a
                                   monster's skill (enemySkillNames and enemySkillCmds) */
    u8  entry;                  /* where it was picked: the place in the party member's list, or the
                                   slot of btlMonster_t.skills */
    u8  arg;                    /* the second pick with an item (Btl_SetCmdArg), a Fast Draw used
                                   for the first time (Btl_ShowMastered), or a monster's target
                                   picked already */
    s16 targetGroup;            /* the target's group (GROUP_PARTY: the party) */
    s16 targetSlot;             /* its slot, -1 = every unit of the group */
} __attribute__(( aligned( 4 ) )) btlCmd_t;

// A move (0x3C bytes; invented names, R7): a point going from `from` to `to` in `frames` frames, in
// 24.8 fixed point (Btl_SetMovePos and Btl_SetMoveTo shift a VECTOR up by 8, Btl_PlaceView divides
// by 256). Btl_StepMove sets pos = to + ( from - to ) * left / frames, so pos starts at from;
// Btl_EaseMove instead shrinks the distance by ease / 256 a frame. The circling handlers
// (btl_camera, btl_upperstart's Btl_CircleMoveXZ) use `to` as a radius and an angle around `from`,
// and ease as the turn per frame. The three positions are PsyQ VECTORs: btl_camera's Btl_ForceRings
// copies one whole into a view's VECTOR translation
typedef struct {
    s32             frames;     /* the move's length in frames */
    s32             left;       /* frames left, counted down to 0 */
    s32             ease;       /* 0: linear (Btl_StepMove); else the factor / 256 of
                                   Btl_EaseMove */
    VECTOR          from;
    VECTOR          to;
    VECTOR          pos;        /* where the point is now */
} btlMove_t;

/* ===== Effects ===== */

// one 0x40-byte entry of an effect (Btl_MoveEffectEntries; member names invented, R7): a moving
// point
typedef struct {
    u8                  flags;      /* bit 0 in use */
    u8                  gfxId;
    u8                  objId;
    u8                  arg;
    btlMove_t           move;
} btlEffectEntry_t;

// An effect (0x40C bytes; type and member names invented, R7): the 32 records btlEffects points at
// (used by btl_party, btl_monster, btl_effect, btl_stateeffect, btl_upperstart,
// btl_uppereffect); btl_effect's Btl_RunEffects runs handler kind of btlEffectFns on each record in
// use (Btl_ListEffects: step not 0)
typedef struct {
    s16                     step;       /* the handler's step; 0 free */
    s16                     kind;       /* the handler: btlEffectFns below 100, from 100
                                           btl_upperstart's Btl_RunUpperEffects */
    s16                     count;      /* entries used */
    s16                     timer;      /* btl_effect sets 60, btl_stateeffect 0x7D00 and, to end
                                           it, 1 */
    btlEffectEntry_t        entries[16];
    btlUnit_t               *unit;      /* the unit the effect belongs to */
} btlEffect_t;

// An effect's arguments (0x14 bytes; invented names, R7): btlEffectArgs[i] belongs to effect record
// i of btlEffects. The spawners fill it (btl_upperstart, the overlays' Btl_SpawnEffects), the
// effect handlers read it (btl_uppereffect, the overlays)
typedef struct {
    btlUnit_t           *unit;      /* the unit the effect comes from */
    btlUnit_t           *target;    /* its target */
    s32                 flags;      /* the spawn flags (btlSpawn_t.flags in the overlays) */
    s32                 arg;        /* read as a word by the battle overlays */
    s32                 arg2;       /* a word: every battle-overlay access is lw/sw (cdef04,
                                       cdef06, cdef08, cdef09); main does not touch it */
} btlEffectArg_t;

// one ray of a burst (used by btl_monster's Btl_StepBeatenRays and cdef07's Btl_StepBlowRays;
// invented names, R7): drawn from outer - length to outer, grey at the outer end
typedef struct {
    s16 length;                 /* the ray's length (100..149) */
    s16 outer;                  /* its outer end, shrinks by 24 a frame */
    s16 angle;                  /* its angle, turns by 16 a frame (cdef07: 32) */
    s16 delay;                  /* frames before the ray starts */
} btlRay_t;

/* ===== Units and groups ===== */

// A battle unit (0x1D8 bytes; type and member names invented, R7): the element that
// Btl_PickUnitByHp and Btl_GetCharUnit return (used by btl_model, btl_turn, btl_status, btl_target,
// btl_state, btl_enemycmd, btl_itemcmd, btl_stateeffect, btl_partywin, btl_forcewin,
// btl_ai .. btl_auto_cecilia). A party unit's chr is its character; a monster's def its monster
// kind
struct btlUnit_t {
    s16                     slot;           /* its index in its group's unit[]; btl_itemcmd tests
                                               2 */
    s16                     group;          /* its group's index (GROUP_PARTY for the party) */
    gameChar_t              *chr;           /* a party unit's character, NULL for others */
    btlMonster_t            *def;
    s32                     hp;             /* kept in chr's hp/maxHp, mp/maxMp for a party */
    s32                     maxHp;          /* unit (Btl_LoadHp..Btl_SaveMp) */
    s32                     mp;
    s32                     maxMp;
    u8                      level;          /* a party unit's chr->level, a monster's
                                               def->level (btl_main) */
    u8                      stateBits[7];   /* state bits, tested with Btl_TestBit; the
                                               first byte is kept in chr->states */
    s8                      stateTimers[0x38]; /* a counter per state bit (Btl_ClearStates) */
    s16                     stateValues[0x38]; /* a value per state bit (Btl_GetStateValue) */
    s16                     baseStats[STAT_COUNT]; /* by STAT_*: Btl_SetupStats (btl_unit) fills
                                               them from statTotals or the def record
                                               (Btl_LoadMonsterStats) */
    s16                     stats[STAT_COUNT]; /* the stats in use, by STAT_*: Btl_SetupStats
                                               copies baseStats here, Btl_ApplyStateStats adds the
                                               states' boosts */
    u8                      attackElements; /* ELEM_* of its plain attack (Btl_CalcDamage): the
                                               equipment's and the def's (Btl_LoadElements); the
                                               Dark and Light Blow states make it ELEM_EVIL,
                                               ELEM_HOLY */
    u8                      weakElements;   /* the ELEM_* that hit it double, resistElements */
    u8                      resistElements; /* half, absorbElements as healing, nullElements */
    u8                      absorbElements; /* not at all (Btl_ElementFactor, btl_unit); from the */
    u8                      nullElements;   /* equipment's records or the def's */
    u8                      abilities[4];   /* the ABIL_* bits of the accessory (its
                                               abilities, Btl_LoadAccessoryAbilities) or the
                                               monster kind (Btl_LoadMonsterAbilities);
                                               Btl_TestBit */
    u8                      force;          /* the Force command in use, 1..4 (FORCE_*), 0 for
                                               none: forceNames[slot * 4 + force - 1] */
    u8                      forceLevel;     /* the Force gauge's level, one per 25 (0..4) */
    u8                      forceCost;      /* the gauge points the Force command in use takes
                                               (25 a level, Btl_SetForce) */
    s16                     gauge;          /* the Force gauge, 0..100 (Btl_UpdateGauge, btl_unit)
                                               */
    u8                      unk_FE[2];
    u32                     flags;          /* btl_enemycmd tests 0x2 */
    u16                     radius;         /* its size on the ground: two units touch at the
                                               sum of both (Btl_GetTouchDist) */
    u16                     height;
    u8                      sizeKind;       /* 0..7, 2 for the party: the extent of the effects
                                               around it (Btl_SizeKindRadius) and the camera's
                                               distance (Btl_SizeKindShotDist) */
    u8                      stealItem;      /* its def's (Btl_InitGroups); not read */
    u8                      stealChance;
    u8                      dropItem;       /* the item it drops: stored in ctx->drops (btl_monster)
                                               */
    u8                      dropChance;     /* percent chance of that (Btl_Chance) */
    u8                      defends;        /* its CMD_DEFEND commands this turn, 1 under
                                               UST_PROTECTOR (Btl_CountDefends, btl_unit): the
                                               guard pose (btl_model); cleared by Btl_ClearCmds */
    u8                      hitElements;    /* the ELEM_* of the hit it takes (Btl_CalcDamage) */
    u8                      unk_10F;
    btlCmd_t                cmds[2];        /* commands; kind bit 0x10 selects [1] (btl_state) */
    btlCmd_t                counterCmd;     /* a counter command Btl_TryReflect (btl_unit) sets up
                                               */
    btlCmd_t                *cmd;           /* the current one of cmds */
    u16                     hitByGroup;     /* the unit that hits it: its group and slot */
    u16                     hitBySlot;      /* (Btl_CalcDamage) */
    btlEffect_t             *effects[8];    /* the unit's effects; Btl_EndStateEffect ends one,
                                               Btl_InitParty (btl_main) clears all eight */
    s16                     orderPlace;     /* a party unit's place in the party's turn order
                                               (Btl_RankPartyBySpeed; Btl_BuildOrder merges the
                                               party in by it); 0xFF out of the party */
    s16                     hits;           /* hits taken and not yet counted: a factor of
                                               Btl_CalcDamage, which clears it */
    s32                     hitAmount;      /* the hit's amount before Btl_CalcDamage (a skill's
                                               power), then its damage (Btl_PartyProtect) */
    VECTOR                  home;           /* Btl_SetMovePos starts move from it */
    VECTOR                  offset;         /* added by Btl_GetUnitPos and Btl_GetUnitAimPos;
                                               Btl_CamAtUnitMid aims at move.pos plus it */
    VECTOR                  camOffset;      /* Btl_CamAtUnit aims at move.pos plus it */
    s32                     fileIds;        /* from the battle file slot (Btl_InitGroups);
                                               Btl_InitParty clears it with memset */
    u8                      beatenAnim;     /* btl_state passes beatenAnim - 1 to Btl_PlayAnim */
    u8                      step;           /* step of the unit's handler (btl_party, btl_monster)
                                               */
    u16                     handler;        /* UNITH_*: Btl_ForEachUnit (btl_unit) runs entry
                                               handler of partyHandlers or monsterHandlers; lhu
                                               everywhere */
    s32                     (*stepFn)( s32 idx, btlCtx_t *ctx, btlUnit_t *unit );
                                            /* the step handler: Btl_InitParty (btl_main) sets
                                               btl_party's Btl_RunPartyHandler, the monsters'
                                               Btl_RunMonsterHandler */
    btlMove_t               move;           /* where the unit is (Btl_RunState puts its view
                                               there each frame) */
    s16                     objId;          /* its btlObjs record */
    s16                     scale;          /* its model's scale, 4096 = 1 (Btl_ScaleUnit; the
                                               monsters grow to it, Btl_StateMonstersAppear) */
    s32                     stolenGella;    /* added to ctx->extraGella (btl_monster) */
};

// A unit's handlers (btlUnit_t.handler; invented names, R7): the entries of
// partyHandlers (btl_party's Btl_Party*) and monsterHandlers (btl_monster's Btl_Monster*), the same
// step at the same index in both. Btl_StartCmd starts a command at UNITH_START (attack, skill) or
// UNITH_AIM (item, the monsters' commands); each handler runs its unit->step and hands on by
// setting the next
#define UNITH_IDLE              0       // waiting; the step's end
#define UNITH_START             1       // a party command's retarget
#define UNITH_AIM               2       // faces the target (the party: the Force's start)
#define UNITH_ATTACK            3       // the plain attack, its frames and hits
#define UNITH_RETURN            4       // back to its place (the target dodges until then)
#define UNITH_TAKE_HIT          5       // parry, critical hit and damage of a hit taken
#define UNITH_REACT             6       // the hit's animation and effects
#define UNITH_DAMAGE            7       // the number shown, HP taken off
#define UNITH_DODGE             8       // a parried hit
#define UNITH_COUNTER           9       // "Counterattack!"
#define UNITH_DOWN              10      // HP 0: down (the party) or beaten (the monsters)
#define UNITH_SKILL             11      // a skill's name and cost (13 the same handler)
#define UNITH_RUN_SKILL         12      // the skill's effect
#define UNITH_USE_ITEM          14      // the party: an item's name and use
#define UNITH_RUN_AWAY          14      // the monsters: CMD_RUN_AWAY
#define UNITH_RUN_ITEM          15      // the party: the item's effect
#define UNITH_RESTLESS          15      // the monsters: CMD_RESTLESS
#define UNITH_SUMMON            17      // the party: a Guardian comes (19 the same handler)
#define UNITH_GUARDIAN          18      // the party: the Guardian's attack
#define UNITH_PROTECT           20      // the party: Rudy takes a hit for another (UST_PROTECTOR)
#define UNITH_GO_HOME           21      // the party: back to its place once the effects are done

// The battle's state record at btlCtx_t.states (invented names, R7), the context's counterpart
// of a unit's stateBits, stateTimers, stateValues. One object: btl_unit's Btl_StepAllStates passes
// its address to Btl_StepBattleStates, which hands it with a bit number to Btl_StepBattleState;
// that one reaches the counter at +2 and the value at +0x12 from it, and game_spell's Spell_Field
// keeps it in a register to reach value 1
typedef struct {
    u8  bits[2];                /* the state bits: tested with Btl_TestBit, set with
                                   Btl_SetBit (btl_enemyhit, game_item, game_spell) */
    s8  timers[16];             /* a counter per state bit (btl_enemyhit sets [1] to -10) */
    u16 values[16];             /* a value per state bit: [1] flags (btl_enemyhit sets 0x20,
                                   btl_unit reads its low byte), [5] counted up by
                                   Btl_ItemCmdGellaCoin (btl_itemcmd) and raised to 3 by
                                   game_item */
} btlStates_t;

// A group of units (0x780 bytes in btlGroups_t; invented names, R7; used by btl_model, btl_turn,
// btl_target, btl_state, btl_stateeffect, btl_menu, btl_auto_cecilia): its units in use are
// unit[ids[0..count - 1]]
typedef struct {
    s32                 index;          /* its index; GROUP_PARTY for the party (Btl_InitParty) */
    u8                  unk_4[0x2];
    s16                 menuChoice;     /* the ring's choice: 0 fight, 2 run (Btl_PickFight,
                                           Btl_PickRun); btl_state compares it with Btl_TryRun's
                                           result */
    u16                 name;           /* the group's name in monsterNames (loaded with lhu:
                                           Btl_ShowMessage, Btl_MonsterWinDraw) */
    s16                 count;          /* entries used in ids */
    s32                 ids[4];         /* indices into unit */
    btlUnit_t           unit[4];
    s32                 unk_77C;        /* Btl_InitParty clears the party's */
} btlGroup_t;

// The groups of a battle (0x2598 bytes at btlCtx_t.groups; invented names, R7), one object:
// Btl_InitGroups (btl_main) fills all of it through one pointer to ctx + 0x50, and Btl_BuildOrder
// (btl_turn) walks it through one; both reach the count, the list and the groups from that base.
// Built like a group: the groups in use are group[ids[0..count - 1]]
typedef struct {
    s32                 count;          /* entries used in ids */
    s32                 ids[4];         /* indices into group */
    btlGroup_t          group[5];       /* [GROUP_PARTY] the party; btl_enemycmd reaches it directly
                                           */
    s32                 unk_2594;       /* cleared by Btl_InitGroups (btl_main) */
} btlGroups_t;

/* ===== Meshes and numbers ===== */

// the model data at btlMesh_t.data: groups of blocks, each block a header and its records; a
// record holds one primitive twice (double-buffered) and 12 more bytes
typedef struct {
    u16     count;                  /* records after the header */
    u16     kind;                   /* bits 0-3: the record kind, 0x8, 0xA or 0xE */
} btlMeshBlock_t;

// the last three words of a record: byte offsets of its vertices (Btl_TmdConvG3, btl_tmd)
typedef struct {
    POLY_FT3    poly[2];            /* kind 0x8 */
    u_long      vertOffsets[3];     /* not written by btl_tmd's Btl_TmdConvFT3 */
} btlMeshFT3_t;

typedef struct {
    POLY_GT3    poly[2];            /* kind 0xA */
    u_long      vertOffsets[3];
} btlMeshGT3_t;

typedef struct {
    POLY_F3     poly[2];            /* kind 0xC (btl_tmd's Btl_TmdConvF3) */
    u_long      vertOffsets[3];
} btlMeshF3_t;

typedef struct {
    POLY_G3     poly[2];            /* kind 0xE */
    u_long      vertOffsets[3];
} btlMeshG3_t;

// A mesh (type and member names invented, R7): what Btl_SetMeshTexture sets up at btlObj_t.mesh,
// cursors into the model data (Btl_SetMeshTexture sets the textures of the kinds 0x8 and 0xA,
// btl_effect's Btl_ResetObjColors the colours of 0xA and 0xE)
typedef struct {
    u8                  *data;
    u8                  *verts;     /* data + its word 2 (Btl_InitField, btl_main) */
    u8                  *recs;      /* data + its word 1 */
    u_long              *cursor;    /* a group count, then per group a block count and the
                                       blocks' offsets from data */
    btlMeshBlock_t      *block;     /* the current block */
    btlMeshFT3_t        *ft3;       /* its records, by kind */
    btlMeshGT3_t        *gt3;
    btlMeshG3_t         *g3;
    u8                  unk_20[0x4];
    u8                  *shadowVerts;  /* the shadow vertices Btl_CastShadow (btl_main) reads */
    u16                 blocksLeft; /* blocks left in the group */
    u8                  groups;
    u8                  flags;      /* the btlObj_t's flags while it is drawn (Btl_DrawObjs) */
} btlMesh_t;

// one texture rectangle of a btlNum_t (invented names, R7)
typedef struct {
    s16 u;
    s16 v;
    s16 w;
    s16 h;
} btlNumRect_t;

// A number (0x5C bytes; type and member names invented, R7): the 11 records at btlCtx_t.nums, a
// number or word drawn as up to five sprites (btl_unit's Btl_ShowNum takes a free one,
// Btl_SetNumDigits sets the digits; btl_main's Btl_DrawNums draws them with Btl_SetNumSprite,
// Btl_OpenBoxes clears them)
typedef struct {
    s32                 state;      /* 0 free; 1 set by Btl_ShowNum */
    s32                 kind;       /* 0..6 (Btl_ShowNum's jump table) */
    btlNumRect_t        rects[5];   /* per sprite: its texture rectangle */
    s16                 x[5];       /* per sprite: its place */
    s16                 y[5];
    s16                 turn[5];    /* per sprite (Btl_SetNumDigits; Btl_DrawNums steps it) */
    u16                 grow;       /* counted down by 0x10 (Btl_DrawNums) */
    s32                 count;      /* sprites used in rects (Btl_SetNumDigits: 5 at most) */
    s32                 frames;     /* frames left */
    s32                 objId;      /* the btlObjs record it belongs to */
} btlNum_t;

/* ===== Light and camera ===== */

// The light (0x140 bytes at btlCtx_t.light; type and member names invented, R7): its place is a
// move, run by handler `handler` of lightHandlers (btl_camera's Btl_RunLight); Btl_DrawObjs turns
// the light matrix towards each model from it. The colour matrix and the back colour have moves of
// their own (btl_effect)
typedef struct {
    u32                 flags;      /* LIGHTF_* */
    VECTOR              home;       /* where the move goes back to (Btl_SetMoveTo,
                                       Btl_InitLight) */
    btlMove_t           move;
    SVECTOR             angles;     /* towards the model being drawn (Btl_DrawObjs) */
    MATRIX              matrix;     /* the light matrix (Btl_AnimateObj, Btl_DrawObjs) */
    MATRIX              color;      /* SetColorMatrix's: column 2 is set by Btl_SetLightColor */
    MATRIX              colorHome;  /* what Btl_ReturnLightColor returns color's column 2 to */
    CVECTOR             back;       /* SetBackColor's: set by Btl_SetLightColor */
    CVECTOR             backHome;   /* what Btl_ReturnLightColor returns back to */
    btlMove_t           colorMove;  /* moves color's column 2 */
    btlMove_t           backMove;   /* moves back */
    s16                 handler;    /* LIGHTH_*; 0 stops */
    s16                 lastHandler; /* handler when it last ran: a handler starts on a change */
    s32                 unk_13C;
} btlLight_t;

// The camera (0xF8 bytes at btlCtx_t.cam; type and member names invented, R7): two moves, the eye
// (moves[CAM_EYE]) and the point it looks at (moves[CAM_AT]), each run by its handler, of
// camEyeHandlers and camAtHandlers (btl_camera's Btl_RunCamEye, Btl_RunCamAt). Btl_SetCamera turns
// the camera towards the point (angles; no roll) and builds matrix from it; the draw functions
// then place each record at its translation less the eye's, turned by matrix
typedef struct {
    u32                 flags;      /* CAMF_*; CAMF_SHAKE set by Btl_StartShake */
    VECTOR              home[2];    /* where move i goes home to (Btl_SetMoveTo,
                                       Btl_ResetCamera, Btl_LoadCameraHome) */
    btlMove_t           moves[2];   /* the sign of [CAM_EYE].pos.vx picks the direction of
                                       Btl_CamOrbit (btl_state) */
    SVECTOR             angles;     /* vx pitch, vy yaw (Btl_SetCamera) */
    MATRIX              matrix;     /* the camera's rotation (Btl_SetCamera); copied whole into
                                       a btlObjViews record (Btl_DrawObjs) */
    MATRIX              turnMatrix; /* matrix times the turn of ctx->turn (Btl_SetCamera); the
                                       btlAnimObjs and the btlModels with flag 0x20 use it */
    s16                 handler[2]; /* the handler of move i (CAMH_*); 0 stops */
    s16                 lastHandler[2]; /* handler when it last ran: it starts on a change */
    btlUnit_t           *follow[2]; /* the unit move i follows (CAMH_AT_UNIT_MID, CAMH_AT_UNIT) */
    s16                 shakeFrames; /* frames of the shake */
    s16                 shakeSize;  /* its size, in pixels, shrinking by one a frame */
} btlCam_t;

/* ===== The battle context ===== */

// The battle context, btlCtx (type and member names invented, R7; searched by Btl_PickUnitByHp;
// used by btl_model .. btl_state, btl_enemycmd .. btl_partywin, btl_forcewin,
// btl_ai .. btl_auto_cecilia). Btl_InitCtx (btl_main) clears all 0x7578 bytes. light and cam are
// objects of their own: Btl_Frame (btl_main) passes them by address to btl_camera's Btl_RunLight
// and Btl_RunCamEye/Btl_RunCamAt
struct btlCtx_t {
    u16                 step;           /* step within the current state; 0 on entry */
    u16                 state;          /* the btlStateHandlers entry (Btl_SetState) */
    s32                 (*stateFn)( s32 state, btlCtx_t *ctx );        /* runs state (Btl_Frame):
                                           Btl_RunState */
    u16                 rounds;         /* counted up to 99 by btl_state */
    s16                 unk_A;
    s32                 orderLen;       /* entries used in order */
    u16                 order[12];      /* the turn order (Btl_BuildOrder): group << 8 | slot;
                                           Btl_NextInOrder takes entry orderPos into group, slot */
    s32                 orderPos;
    s32                 group;          /* the acting unit: its group, an index into groups.group */
    s32                 slot;           /* and its slot in the group's unit[] */
    s32                 cmdSlot;        /* which of its cmds it runs (btl_state) */
    u32                 flags;          /* bits 0-1 a mode (btl_state) */
    s32                 exp;            /* the rewards (btl_monster adds the beaten units',
                                           btl_state */
    s32                 gella;          /* pays them out): experience, gella, the units' */
    s32                 extraGella;     /* stolenGella, and the dropped items */
    u8                  drops[6];       /* dropCount entries used */
    u8                  unk_4E;
    u8                  dropCount;
    btlGroups_t         groups;
    btlGroup_t          *party;         /* &groups.group[GROUP_PARTY]; Btl_GetCharUnit indexes its
                                           unit[] */
    btlStates_t         states;         /* the battle's state bits, counters and values;
                                           Btl_ClearBattleStates clears them */
    u8                  unk_261E[0x2];
    MATRIX              partMatrices[12][32]; /* per model id, its parts' matrices
                                                 (Btl_AnimateObj); guess: 12 rows, one per model
                                                 id as in partFlags */
    MATRIX              drawMatrices[32]; /* a part's matrix in the world, while a model is drawn
                                             (Btl_DrawMesh) */
    s16                 partFlags[12][32]; /* per model id, its parts' flags (bit 0: hidden) */
    u8                  *animBufs[3];   /* per party model (id 0..2), its animation buffer */
    u16                 quadCount;      /* quads used in quads: Btl_StepQuadAnim adds them below
                                           256, Btl_DrawAnimObjs clears it */
    u8                  unk_5D2E[0x2];
    s16                 quads[256][4][2];   /* four corners, x and y each (Btl_StepQuadAnim copies
                                               eight halfwords; Btl_DrawQuadAnim projects them
                                               with z 0); guess: [4][2] */
    VECTOR              lightDir;       /* the light's direction at the model being drawn:
                                           VectorNormal output (Btl_DrawObjs); Btl_DrawShadow
                                           divides vx << 12 by vy */
    MATRIX              shadowCamMatrix; /* Btl_DrawShadow: cam.matrix times shadowMatrix */
    SVECTOR             *shadowVerts;   /* 1200 vertices at layerGlowPrims + 0x1800 (Btl_InitCtx);
                                           pad is a flag, Btl_ResetRecords clears it */
    s32                 fieldFlags;     /* not 0: the field is drawn (Btl_Draw); bit 0x2:
                                           fieldColorMove runs (btl_effect), waited on by
                                           btl_party, btl_monster */
    view_t              fieldView;      /* the field model's view (Btl_InitField, Btl_DrawField) */
    btlMesh_t           fieldTex;       /* set up by Btl_SetFieldTexture (Btl_InitField) */
    CVECTOR             fieldColorHome; /* the colour Btl_ReturnFieldColor returns fieldColor to */
    CVECTOR             fieldColor;     /* the field's tint, moved by fieldColorMove (btl_effect) */
    CVECTOR             backdropColor;  /* the backdrop's colour, times fieldColor / 128 */
    btlMove_t           fieldColorMove; /* from `from` to `to`, now pos (btl_effect) */
    u8                  unk_6E28[0x4];
    view_t              layerView;      /* a map layer in the battle, like the field's fldLayers: */
    fldLayer_t          layer;          /* only the unreachable Btl_InitLayer, Btl_InitLayerPrims
                                           (btl_main) and Btl_AddLayer (btl_draw) use it */
    u8                  unk_6ED8[0xC];
    btlLight_t          light;          /* run by Btl_RunLight (btl_camera); btl_effect moves its
                                           colour */
    btlCam_t            cam;            /* run by Btl_RunCamEye, Btl_RunCamAt (btl_camera) */
    btlEffect_t         *effects;       /* the effect records */
    btlNum_t            nums[11];
    s32                 offsetX;        /* the GTE's screen centre (SetGeomOffset in
                                           Btl_SetCamera): SCREEN_CENTRE_X, Y plus the */
    s32                 offsetY;        /* settings' screen offset (Btl_ResetScreen), shaken by
                                           Btl_ShakeCamera */
    s32                 projDist;       /* SetGeomScreen's: BTL_PROJ_DIST (Btl_ResetScreen) */
    s32                 clockStep;      /* the animation clock (Btl_AnimateObjs): its step a */
    s32                 clock;          /* frame by the frame rate (btl_model), and its time */
    s32                 buttons;        /* the controller's buttons (Btl_Frame); bits 8-11 tested
                                           by Btl_StateWaitButtons */
    s32                 pressed;        /* the ones new this frame */
    u8                  unk_7530[0x4];
    CVECTOR             tmdColor;       /* white; Btl_DrawTmd puts a packet's mode in cd */
    CVECTOR             colorGT3;       /* white, code POLY_GT3 (Btl_DrawBlockGT3Lit) */
    CVECTOR             colorG3;        /* white, code POLY_G3; no reader */
    VECTOR              centre;         /* the middle of the battle field: copied whole from
                                           btlCentreInit (btl_main) and into a move's pos
                                           (Btl_SetMoveToTarget); the camera looks at it */
    SVECTOR             turn;           /* a turn of the camera, copied whole from btlTurnInit
                                           (btl_main; lwl/lwr: SVECTOR's halfword alignment) */
    MATRIX              shadowMatrix;   /* from btlShadowInit (identity) */
};

// the callbacks of the command drivers (btl_enemycmd's Btl_RunEnemySkill, btl_spellcmd's
// Btl_RunSupportSpell, Btl_RunAttackSpell, Btl_RunStateSpell and Btl_RunDrainSpell): start runs
// once when the command starts, act and actAll on a target, slotFn on the target's group and slot
typedef void (*btlUnitFn_t)( btlCtx_t *ctx, btlUnit_t *unit );
// RULE-EXCEPTION: R25, act returns int: the callbacks with C bodies (btl_upperstart's
// Btl_StartAwakenEffect, func_800A32A4, Btl_StartDummyDollEffect) are int functions that return no
// value (retail keeps $v0 live at their exits: implicit int); the drivers ignore the result
typedef s32 (*btlActFn_t)( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
typedef void (*btlSlotFn_t)( btlCtx_t *ctx, s32 group, s32 slot );

/*
================
Btl_SetState

The battle state handlers (listed by btlStateHandlers, run by Btl_RunState) leave their state
through this (invented name, R7)
================
*/
static inline void Btl_SetState( btlCtx_t *ctx, s32 state )
{
    ctx->step = 0;
    ctx->state = state;
}

/* ===== Models ===== */

// one 0x4C-byte part of a battle model, in btlObj_t.parts (invented names, R7)
typedef struct {
    u8      id;
    u8      parent;             /* the parent part, 0 for none (Btl_ComposePart) */
    u8      dirty;              /* to do: 1 set, 2 added to (Btl_PosePart); cleared once its
                                   matrix is composed with the parent's */
    u8      flags;              /* bit 0: hidden (ctx->partFlags) */
    VECTOR  rot;
    SVECTOR scale;              /* 4096 = 1 */
    VECTOR  trans;
    MATRIX  matrix;
} btlObjPart_t;

// the animation of a battle model at btlObj_t.anim (Btl_AnimateObj runs it; invented names, R7).
// One object: Btl_AnimateObj keeps its address in a register and hands it to Btl_PosePartAt
typedef struct {
    u8      *file;              /* the animation file (Btl_GetFile) */
    u8      *frameData;         /* file + 2 */
    u8      *cursor;            /* the command cursor, from file + 6 */
    u8      flags;              /* 0x1 done (btl_monster and btl_enemycmd wait for it), 0x8; a
                                   restart keeps 0x4 and 0x8 */
    u8      unk_D[0x3];
    u8      *unk_10;            /* file + 8 */
    s16     frame;              /* the frame (btl_state, btl_party, btl_armcmd ..
                                   btl_enemycmd) */
    u8      partCount;          /* parts from 5 on that are copied to ctx->partMatrices */
    u8      next;               /* the animation to load (btl_model); Btl_PartyIdle waits for 4 */
    u8      loaded;             /* the one loaded; 0xFF none (btl_model), Btl_AnimateObj loads next
                                   when they differ */
    u8      firstFile;
} btlObjAnim_t;

// a screen position two ways (invented type name, R7): RotTransPers stores both halves at once
// into the word (Btl_DrawObjs, btl_draw); btl_monster's Btl_StepBeatenRays reads x and y
typedef union {
    DVECTOR xy;
    long    sxy;
} btlSxy_t;

// btlObj_t.flags (invented names, R7)
#define OBJF_LIVE               0x1     // animated and drawn (Btl_AnimateObjs, Btl_DrawObjs)
#define OBJF_HIDDEN             0x2     // its mesh is not drawn (Btl_DrawMesh)
#define OBJF_BLINK              0x4     // OBJF_HIDDEN flips every other frame (Btl_DrawObjs)
#define OBJF_UNLIT              0x8     // not lit by its normals (Btl_DrawMesh; Btl_ResetObjColors)
#define OBJF_OWN_LIGHT          0x10    // lit by its own colorMatrix, backColor, lightAngles
                                        // (Btl_SetObjLight) instead of ctx->light

// A unit's model (0xA94 bytes; type and member names invented, R7): the records btlObjs points at,
// one per unit objId; the third argument of the enemySkillCmds handlers (used by btl_state,
// btl_monster, btl_enemycmd, btl_itemcmd). It starts with the unit's view: Btl_RunState (btl_anim)
// hands the record to the view functions as a view, Btl_SetObjLight (btl_effect) reads the
// translation at +0xC and the word after the view, and btl_state counts the view's heading and
// grows its scale
typedef struct {
    view_t          view;       /* btl_state: view.heading < 0 counts up, 0 starts, then grows the
                                   scale; btl_monster sets the facing rot.vy (Btl_AngleTo) */
    SVECTOR anchor;             /* the unit's offset (Btl_SetObjAnchor); added to the translation by
                                   Btl_SetObjLight (btl_effect); the point Btl_DrawObjs projects
                                   with RotTransPers for the numbers */
    btlSxy_t screen;            /* its screen position */
    s16 depth;                  /* RotTransPers's result (Btl_DrawObjs); 0 off screen */
    u8  unk_5A[0x2];
    btlMesh_t mesh;             /* set up by Btl_SetMeshTexture (btl_party) */
    u_long  *normals;           /* a second kind-6 file of the model (Btl_PartySummon) */
    btlMesh_t shadowMesh;       /* a second set of cursors: Btl_DrawShadow walks it */
    btlObjPart_t parts[32];     /* the parts of its model (Btl_PosePart, Btl_ComposePart) */
    btlObjAnim_t anim;          /* its animation (Btl_AnimateObj, Btl_PosePartAt) */
    u8  flags;                  /* OBJF_*: 0x1 also tested by the effect handlers (btl_monster); 0x8
                                   set by Btl_ResetObjColors, 0x10 by Btl_SetObjLight, 0x20 by
                                   Btl_SetObjTint */
    u8  shadow;                 /* bit 0x1: its shadow is drawn (Btl_DrawObjs); cleared by
                                   btl_monster */
    u32 colorMode : 4;          /* mode of Btl_SetObjTint (a bitfield in the word at flags) */
    u32 clutRow :   4;          /* its CLUT row (Btl_UpdateObjTints) */
    u8  colorStep;              /* step of the mode (Btl_UpdateObjTints) */
    VECTOR  lightPos;           /* the translation plus anchor (Btl_SetObjLight, btl_effect) */
    SVECTOR lightAngles;        /* copied whole to ctx->light.angles, then each of vx, vy, vz
                                   turned by 0x80 (Btl_DrawObjs) */
    MATRIX  colorMatrix;        /* a colour matrix and a colour (Btl_SetObjLight, btl_effect) */
    CVECTOR backColor;
} btlObj_t;

// the battle commands of the ARMs and the Fast Draws (Btl_RunArmCmd, Btl_RunFastDrawCmd): a
// driver, its flags and three callbacks, which the drivers call on a target with a fourth
// argument (0, or 4)
typedef void (*btlSkillActFn_t)( btlCtx_t *ctx, btlUnit_t *unit,
                                 btlUnit_t *target, s32 arg3 );
typedef s32 (*btlSkillCmdFn_t)( btlCtx_t *ctx, btlUnit_t *unit,
                                btlObj_t *obj, s32 flags, btlSkillActFn_t act,
                                btlSkillActFn_t act2, btlSkillActFn_t act3 );

typedef struct {
    btlSkillCmdFn_t     run;        /* the driver: Btl_ArmShot, Btl_FastDrawTrickster, ... */
    s32                 flags;      /* the driver's flags, e.g. 0x800, 0x2000 */
    btlSkillActFn_t     act;
    btlSkillActFn_t     act2;
    btlSkillActFn_t     act3;
} btlSkillCmd_t;

// an enemy skill handler (btl_enemyhit's enemySkillFns, by enemySkillNames id) or a Guardian
// handler (btl_guardianhit's guardianFns, by rune index): unit acts with id on the unit of group
// and slot (invented name, R7)
typedef s32 (*skillFn_t)( btlUnit_t *unit, s32 id, s32 group, s32 slot );

// The units to take out of the battle (invented names, R7): Btl_QueueRemoval (btl_turn) appends
// one, Btl_StateActed (btl_state) runs Btl_RemoveUnit on each and empties it. One object: both
// units reach the count as an in-struct reference
typedef struct {
    s32 count;
    u8  groups[8];
    u8  slots[8];                   // parallel to groups; its extent is assumed
} btlRemovals_t;

// A box of the battle screen (invented names, R7): btlMsgBox, the message box Btl_ShowMessage
// (btl_unit) fills, and btlStatusBox, the party's status panel; btl_main sets up their panels
// (Btl_AddBoxes) and draws them (Btl_DrawBoxes). The battle state handlers clear state; retail
// orders those stores as in-struct references. 0x2C bytes, the size that puts btlStatusBox's end at
// statusPanels
typedef struct {
    s16         state;      // 0 closed; 1 just opened (the button cannot close it yet), then 2
    u8          flags;      // BOXF_*
    u8          icon;       // the item whose icon BOXF_ICON shows beside the text (itemNames)
    menuPanel_t panel;
    RECT        rect;       // where the panel is (Btl_AddBoxes)
    s32         timer;      // frames left to show it (40 from Btl_ShowMessage)
    s32         textW;      // the text's width (Btl_PrintMessage), negative: the whole box
} btlBox_t;

// btlBox_t.flags (invented names, R7; Btl_ShowMessage's arg5)
#define BOXF_SKIP               0x1     // button 0x80 closes it once it is shown
#define BOXF_HOLD               0x2     // stays up: the timer is held at 127
#define BOXF_ICON               0x4     // shows the item icon (Btl_ShowMessage, kind 4)

// one of the 24-byte records of the pool btlLines, a line in 3D with a colour at each end
// (invented names, R7); a line set takes count of them from first
typedef struct {
    CVECTOR color0;             /* the colour at p0 */
    SVECTOR p0;
    CVECTOR color1;             /* the colour at p1 */
    SVECTOR p1;
} btlLine_t;

// btlLineSet_t.flags (invented names, R7)
#define LSF_SHOWN               0x1     // drawn (Btl_DrawLineSets)
#define LSF_WORLD               0x2     // in the world, through the camera; else on the screen,
                                        // BTL_PROJ_DIST in front of the eye
#define LSF_SORTED              0x4     // into ot[2] at each line's depth; else into ot[3], at
                                        // depth / 32 (LSF_WORLD) or at its back (Btl_DrawLines)
#define LSF_SEMI                0x8     // semi-transparent, with the DR_MODE mode

// A line set (invented names, R7): one of the 16 at btlLineSets; Btl_NewLineSet sets one up,
// Btl_DrawLineSets draws them
typedef struct {
    u8                      used;       /* in use */
    u8                      flags;      /* LSF_* */
    s16                     mode;       /* the DR_MODE's (Btl_AddDrMode) */
    view_t                  view;       /* Gfx's reset by Btl_ResetView */
    s16                     first;      /* its first record of btlLines */
    s16                     count;      /* records */
    btlLine_t               *lines;     /* &btlLines[first] */
} btlLineSet_t;

// the model of a btlModels record, as Btl_OpenModel opens it (invented names, R7): a TMD, whose
// object table follows a 12-byte header; vertTop, normalTop and primTop are the first object's
// words 0, 2 and 4 (PsyQ's TMD object: vert_top, normal_top, primitive_top) made addresses
typedef struct {
    u_long  *file;                      /* Btl_GetFile's result */
    u_long  top;                        /* address of the object table, after 3 words */
    u_long  *obj;                       /* its first object */
    u_long  vertTop;                    /* top + the object's word 0 */
    u_long  normalTop;                  /* top + word 2 */
    u_long  primTop;                    /* top + word 4 */
} btlTmd_t;

// The primitives of a TMD (invented type names, R7): the header word of each, then its body by the
// header's mode. The member names are those of the PsyQ libgs TMD_P_F3, TMD_P_TF3, TMD_P_G3G,
// TMD_P_TG3, TMD_P_NF3 and TMD_P_TNF3, whose layouts these are less that word. Btl_TmdConvPrims
// (btl_tmd) converts the lit ones, Btl_SetTmdTexture (btl_model) moves the texture of tmdGT3_t,
// and Btl_DrawTmd (btl_draw) draws the two unlit ones
typedef struct {
    u8  olen;
    u8  ilen;
    u8  flag;
    u8  mode;
} tmdHeader_t;

typedef struct {
    u8  r0, g0, b0, code;
    u16 n0, v0;
    u16 v1, v2;
} tmdF3_t;                              // mode 0x20

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 v1, v2;
} tmdFT3_t;                             // mode 0x24

typedef struct {
    u8  r0, g0, b0, code;
    u8  r1, g1, b1, dummy1;
    u8  r2, g2, b2, dummy2;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} tmdG3_t;                              // mode 0x30

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} tmdGT3_t;                             // mode 0x34

typedef struct {
    u8  r0, g0, b0, code;
    u16 v0, v1;
    u16 v2, p;
} tmdNF3_t;                             // mode 0x21: flat, not lit

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u8  r0, g0, b0, p0;
    u16 v0, v1;
    u16 v2, p1;
} tmdTNF3_t;                            // mode 0x25: textured, flat, not lit

// btlModel_t.flags (invented names, R7)
#define MDLF_SHOWN              0x1     // drawn (Btl_DrawModels; set by the effect handlers)
#define MDLF_SHORT_OT           0x2     // into ot[3]; else ot[2]
#define MDLF_CLUT               0x4     // textured faces on CLUT row clutRow (8: black, opaque)
#define MDLF_COLOR              0x8     // all faces in the colour color (Btl_DrawTmd)
#define MDLF_OPAQUE             0x10    // textured faces opaque
#define MDLF_TURNED             0x20    // through cam.turnMatrix instead of cam.matrix

// A model (0x70 bytes; invented names, R7): the 72 records at btlModels (Btl_SetModel,
// Btl_GetEntryObj)
typedef struct {
    u8              used;
    u8              flags;              /* MDLF_* */
    u8              clutRow;
    u8              modelId;            /* the model id of tmd */
    view_t          view;
    long            screen;             /* screen position: RotTransPers's sxy
                                           (Btl_DrawModels) */
    btlTmd_t        tmd;
    u8              color[0x4];
} btlModel_t;

// The 0x3C-byte animation at +0x50 of a btlAnimObjs record (invented names, R7): Btl_StepQuadAnim
// and Btl_DrawQuadAnim (btl_anim) take its address, and Btl_StepQuadAnim reaches +0x3B through it.
// Its file has the four sections of an actor's animation (game_state.h, as fld_anim's Fld_InitAnim
// opens them)
typedef struct {
    u_long              *file;          /* a file of Btl_GetFile (Btl_InitAnimObjs, btl_main) */
    fldAnimEntry_t      *entries;       /* section 0, 16 bytes past the file's header plus the */
    fldAnimFrame_t      *frames;        /* byte offset in its word 0 (entries) .. word 3 */
    fldAnimPart_t       *parts;         /* (cells) */
    fldAnimCell_t       *cells;
    u8                  loops;          /* loops left; at 1 it stops (paused, shown cleared) */
    u8                  paused;
    u8                  shown;          /* drawn when set */
    u8                  unk_17;
    s16                 entry;          /* the entry of entries to play */
    s16                 entrySet;       /* the entry set up (Btl_StepQuadAnim sets it up again
                                           when entry differs) */
    u16                 stepped;        /* records stepped in the entry */
    u16                 quadEnd;        /* ctx->quadCount after its quads (Btl_DrawAnimObjs) */
    VECTOR              scale;          /* the scale for ScaleMatrix (Btl_DrawAnimObjs); vx and
                                           vy 0x1000 from Btl_SetAnimObj and
                                           Btl_StartUpperEffect, set by Btl_InitAnimObjs and
                                           the effect overlays */
    u16                 entryLeft;      /* frames left in the entry (its count) */
    u16                 frame;          /* the record of frames playing */
    u16                 frameLeft;      /* frames left in the record; 0x8000: held */
    u16                 part;           /* the record's part of parts; 0xFFFF: none */
    u16                 partCells;      /* the part's cells */
    u16                 cell;           /* the next cell of cells */
} btlQuadAnim_t;

// btlAnimObj_t.flags (invented names, R7)
#define AOF_USED                0x1     // in use, animated and drawn (Btl_DrawAnimObjs)
#define AOF_SHORT_OT            0x2     // into ot[3]; else ot[2]
#define AOF_SCREEN              0x4     // on the screen, BTL_PROJ_DIST in front of the eye;
                                        // else in the world, through the camera

// An animated sprite object (0x8C bytes; invented names, R7): the 72 records at btlAnimObjs
// (Btl_GetEntryObj, Btl_StartEntryAnim, Btl_SetAnimObj)
typedef struct {
    s32             flags;              /* AOF_*, 0 when free; 0x8 (Btl_StartEntryAnim) */
    view_t          view;
    btlQuadAnim_t   anim;
} btlAnimObj_t;

// per btlObjs record, the matrices it was last drawn with (Btl_DrawObjs; btl_main's Btl_StackNums
// sets them again; invented names, R7)
typedef struct {
    MATRIX  cam;                /* the camera's, ctx->cam.matrix */
    MATRIX  matrix;             /* the camera's times the record's */
} btlObjView_t;

// the shared battle objects (owners open; invented names, R7)
extern btlCtx_t         *btlCtx;            // the battle context (also read by game_item,
                                            // game_spell, btl_main, btl_model, btl_turn,
                                            // btl_status, btl_target, btl_anim, btl_draw,
                                            // btl_unit, btl_stateeffect, btl_menu,
                                            // btl_forcewin, btl_auto, btl_enemyhit,
                                            // btl_guardianhit)
extern btlObj_t         *btlObjs;           // the units' models, one record per objId
extern btlLineSet_t     *btlLineSets;       // 16 line sets (btl_draw, btl_main, btl_camera,
                                            // btl_monster)
extern btlModel_t       *btlModels;         // 72 models (btl_draw, btl_main, btl_upperstart)
extern btlLine_t        *btlLines;          // the lines of the line sets (btl_draw, btl_camera)
// the battle's primitive pools, one per buffer: set up by Btl_InitCtx and Btl_ResetRecords
// (btl_main)
extern POLY_FT4         *btlNumPrims[2];    // 50 sprites (btl_main's Btl_DrawNums)
extern POLY_FT3         *btlModelFT3s[2];   // 512 (btl_draw's Btl_DrawModels)
extern POLY_F3          *btlModelF3s[2];    // 512 (Btl_DrawModels)
extern LINE_G2          *btlLinePrims[2];   // 256 (btl_draw's Btl_DrawLineSets)
extern btlObjView_t     btlObjViews[12];    // .bss (btl_draw, btl_main)
extern btlAnimObj_t     *btlAnimObjs;       // 72 animated sprite objects (btl_main,
                                            // btl_upperstart, btl_uppereffect)
extern btlRemovals_t    btlRemovals;    // the units to take out (Btl_QueueRemoval)
extern btlBox_t         btlStatusBox;      // the party's status panel (Btl_DrawPartyStatus)
extern btlEffect_t      *btlEffects;        // the 32 effect records (btl_main, btl_effect,
                                            // btl_upperstart, btl_uppereffect)
extern btlEffectArg_t   btlEffectArgs[32];  // their arguments, record by record (.bss common)
extern s16              btlEffectList[32];  // the indices of those in use, -1 ends (btl_main,
                                            // btl_effect, btl_upperstart)
extern u32              btlButtons;         // the controller's buttons; set by Btl_Frame (btl_main,
                                            // $gp), read by Btl_PickEncounter (btl_model)
extern btlBox_t         btlMsgBox;          // the message box; state tested by the btl_enemycmd
                                            // state machine (btl_state, btl_party, btl_monster,
                                            // btl_fastdrawcmd, btl_spellcmd, btl_enemycmd,
                                            // btl_itemcmd)
extern s32              btlLoadState;       // .sbss common: the read of the battle field
                                            // (Btl_LoadFile kind 1), -1 once it is in; cleared when
                                            // a battle starts (Btl_Start, btl_main, through $gp);
                                            // btl_stateeffect, fld_encounter
extern VECTOR           *D_800D2D30;        // .sbss common no main code reaches: the battle
                                            // overlays point it at a place (cdef08, cdef09)

// Main's view of the overlay functions it calls at fixed addresses in 0x8017C000 (and of
// Card_PollEvents in UT0.OVR). Each CDEF/CDGD overlay holds its own functions there, and two
// overlays can hold different functions at one address, so the overlay units (which define
// BTL_OVERLAY, include/<module>/<unit>.h) declare their functions in their own headers instead.
// Only an address that main uses for one overlay has that overlay's name here (Btl_Fx*, invented,
// R7); the rest keep func_8017xxxx, with the overlays' names in a comment. A Guardian's functions
// (cdgd00..20) main reaches only through its tables guardianCmds and btlOverlayEffectFns.
#ifndef BTL_OVERLAY
//
// the battle overlays: cdef06's effects of the items (btl_itemcmd)
//
s32  Card_PollEvents( void );         // reads the controllers in battle; 0 lets Sys_ReadPads
                                    // (sys_pad) read them
void Btl_FxHealBerry( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C2B4( btlCtx_t *ctx, btlUnit_t *target );     // cdef06: Btl_FxPotionBerry
void Btl_FxMegaBerry( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxMagicCarrot( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxReviveFruit( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxFullRevive( btlCtx_t *ctx, btlUnit_t *target );
void Btl_FxCure( btlCtx_t *ctx, btlUnit_t *target, s32 item );
void Btl_FxNectar( btlCtx_t *ctx, btlUnit_t *target, u8 item );
void Btl_FxSheriffWhop( btlCtx_t *ctx, btlUnit_t *target );
void func_8017C65C( btlCtx_t *ctx, btlUnit_t *target );     // cdef06: Btl_FxBulletClip;
                                    // cdgd15: Btl_EffectRays

// cdef04's effects of the Force commands "Fury Shot" and "Mystic", which Btl_PartyAim (btl_party)
// starts on a target
void Btl_FxFuryShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxMystic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

// command callbacks (btlActFn_t) that btl_spellcmd's handlers pass to its drivers, and that
// btl_enemycmd's enemySkillKinds lists
void func_8017C000( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
                                    // cdef04: Btl_FxLockOn, which Btl_PartyAim (btl_party) calls;
                                    // cdef12: Btl_FxRainbow; cdef05: Btl_FxEnemyAttack
void Btl_FxSaint( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFlashStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017C07C( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
                                    // cdef09: Btl_FxFlash; cdef05: Btl_FxEnemyAilment
void Btl_FxSaintHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBreak( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLifeDrain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBlast( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxRainbowHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxDarkness( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBanish( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBreakHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBanishHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxArmDown( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSlowDown( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxDarknessHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSleepStart( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxMpDrain( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSleep( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFlame( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLuckyShot( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSleepHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFlameHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxConfusion( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLuckyShotHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxShield( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLifeGuard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHyper( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxConfusionHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxProtect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSuction( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHide( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHiRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CBF4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
                                    // cdef10: Btl_FxHiHeal; cdgd01: Btl_EffectShots
void Btl_FxRestore( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxRevive( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxHeal( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreeze( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxField( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxCounterUp( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxAntiMagic( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxBomb( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFreezeHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CF28( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
                                    // cdef08: Btl_FxDispell; cdgd08: Btl_EffectSurge
void Btl_FxSoulGuard( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxDispellHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSpark( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxLockState( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSilence( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxSilenceHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D368( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
                                    // cdef07: Btl_FxRage; cdgd17: Btl_EffectShotTrail
void Btl_FxVortex( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxAirScreen( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxVortexHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxQuick( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

// cdef02's effects that the drivers of the Fast Draws (btl_fastdrawcmd) call
void Btl_FxHealBlade( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxFastDrawHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxPsychoCrack( btlCtx_t *ctx, btlUnit_t *target );
void func_8017CFC8( btlCtx_t *ctx, btlUnit_t *unit );   // cdef02: Btl_FxMeteorDiveStart;
                                    // cdgd11: Btl_EffectFreeze; cdgd20: Btl_EffectGather
void Btl_FxMeteorDiveHit( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );

// cdef01's effect functions that Btl_ArmWildBunch (btl_armcmd) calls; retail passes no target to
// Btl_FxWildBunchStart and Btl_FxWildBunchSpray (cdef01 defines them as command callbacks whose
// target they never read)
void Btl_FxWildBunchStart( btlCtx_t *ctx, btlUnit_t *unit );
void Btl_FxWildBunch( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void Btl_FxWildBunchSpray( btlCtx_t *ctx, btlUnit_t *unit );

// command handlers that btl_spellcmd's spellCmds handlers hand on to
s32  Btl_RunAnalyzeSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunValkyrieSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunBlowSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunPrisonSpell( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
#endif /* BTL_OVERLAY */

//
// the battle overlays (BIN\CDEF.BIN, BIN\CDGD.BIN at 0x8017C000; reports/overlays.md): types
// several of their units use. Each overlay's own objects and prototypes are in its unit header
// (include/<module>/<unit>.h).
//

// The 0x24-byte spawn record of the effect overlays (invented names, R7): the setup functions fill
// it, and the spawner (Btl_SpawnEffects in cdef00..03) starts `records` effect records of `count`
// entries each from it, each entry a btlMove_t from the unit to the target (or from *from to *to)
typedef struct {
    s32     flags;          /* SPAWNF_*; the low bits go to btlEffectArgs[id].flags */
    u8      count;          /* entries per record (at most 16) */
    u8      records;        /* effect records to start */
    u8      entryFlags;     /* the entries' flags */
    u8      gfxId;          /* the entries' gfxId */
    u8      frames;         /* the entries' move.frames */
    u8      left;           /* their move.left (SPAWNF_STAGGER: the step per entry) */
    u8      ease;           /* their move.ease */
    u8      timer;          /* the records' timer */
    s32     arg;            /* to btlEffectArgs[id].arg */
    s32     arg2;           /* to btlEffectArgs[id].arg2 */
    s16     fromLift;       /* SPAWNF_LIFT_FROM */
    s16     toLift;         /* SPAWNF_LIFT_TO */
    s32     kind;           /* the effect kind for Btl_StartUpperEffect (btl_upperstart) */
    VECTOR  *from;          /* SPAWNF_POINTS: where the entries start */
    VECTOR  *to;            /* SPAWNF_POINTS: where they go */
} btlSpawn_t;

// btlSpawn_t.flags, high byte (invented names, R7); the low bits go on to the btlEffectArgs record
#define SPAWNF_POINTS           0x01000000  // from *from to *to; else from the unit to the target
#define SPAWNF_SCATTER          0x02000000  // each entry's end moved by a random -63..64 in x, y
#define SPAWNF_TURN             0x04000000  // the entries' models turned by the overlay's rotation
#define SPAWNF_SCALE            0x08000000  // ... and scaled by its scale
#define SPAWNF_LIFT_FROM        0x10000000  // the start raised by fromLift times the unit's height
#define SPAWNF_LIFT_TO          0x20000000  // the end raised by toLift times the target's height
#define SPAWNF_STAGGER          0x40000000  // entry i waits frames + left * i + a random part
#define SPAWNF_TIMER_STEP       0x80000000  // the records' timer is timer times the entry count

// the effect kinds from 100 on (btlEffect_t.kind, invented names, R7): Btl_RunUpperEffects
// (btl_upperstart) runs kind FXKIND_CDEFnn + i with cdefnnEffectFns[i], and FXKIND_OVERLAY + i
// with btlOverlayEffectFns[i] (the Guardians, cdgd00..20). Each overlay's header names its own
// kinds after the handler (FXKIND_GLOW: Btl_EffectGlow)
#define FXKIND_PLAIN            100     // Btl_EffectPlain, and so on: btlUpperEffectFns
#define FXKIND_BURST            101
#define FXKIND_MODEL_BURST      102
#define FXKIND_SPIRAL           103
#define FXKIND_RING             104
#define FXKIND_ABSORB           105
#define FXKIND_AWAKEN           106
#define FXKIND_REFLECT          107
#define FXKIND_DUMMY_DOLL       108     // 109 is func_800A5AC4 (a spell without a name)
#define FXKIND_FADE_OUT         110
#define FXKIND_CDEF06           200
#define FXKIND_CDEF04           300
#define FXKIND_CDEF07           400
#define FXKIND_CDEF08           500
#define FXKIND_CDEF10           600
#define FXKIND_CDEF11           700
#define FXKIND_CDEF05           800
#define FXKIND_CDEF00           900
#define FXKIND_CDEF02           1000
#define FXKIND_CDEF09           1100
#define FXKIND_CDEF12           1200
#define FXKIND_CDEF03           1300
#define FXKIND_CDEF01           1400
#define FXKIND_OVERLAY          1500

// btlEffectArg_t.flags of the effects cdef00..03 share: the low bits of spawn.flags, which
// Btl_SpawnEffects hands on (invented names, R7). An overlay's header names the bits only it has
#define FXF_SHOWN               0x1     // the obj or model is shown from the start
#define FXF_LIGHT               0x2     // the scene's light goes along, to the effect's colour
#define FXF_OBJ_LIGHT           0x4     // glow: the unit's own light goes along
#define FXF_SCATTER_REVERSE     0x8     // scatter: from where it ends back to where it starts
#define FXF_SCATTER_RISE        0x10    // scatter: straight up (down with FXF_SCATTER_REVERSE)
#define FXF_SCATTER_SPREAD      0x20    // scatter: the pieces spread over the unit's size
#define FXF_MOVE                0x80    // models: the mode's Btl_Move* runs every frame
#define FXF_TRAIL               0x200   // models: sprites stay behind (animation 0x91)
#define FXF_PUFF                0x400   // models: a puff at the end of a move
#define FXF_LINE_RING           0x800   // models: a ring of lines there
#define FXF_LATE_LIGHT          0x1000  // the light goes along only once the wait is over
#define FXF_KEEP_LIGHT          0x2000  // the light is left where it went
#define FXF_RED                 0x4000  // the light's colour
#define FXF_GREEN               0x8000
#define FXF_BLUE                0x10000
#define FXF_GREY                0x20000

#endif /* MAIN_BTL_LOCAL_H */
