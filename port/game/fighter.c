// fighter.c -- the scripted player's hands in a battle: any command for any unit, and what came of it
//
// The commands "battle", "order" and "turn" of the scripted player (port/sys/play.c) end here. An order goes in the way the
// battle menu puts it in, when the menu is open: the unit's command record, then the menu closed. A monster's order goes
// into its list of skills, and its own AI then picks it. So everything after the choice is the game's.
//
// This file sees the game's headers and, unlike btl_blocks.c, uses its globals and functions.
#include "common.h"
#include "main/main.h"
#include "fighter.h"
#include "../include/enemies.h"
#include "../include/mapview.h"

extern void Log_Always( const char *format, ... );
extern int  sprintf( char *buffer, const char *format, ... );

#define ATTACK_PLACE    7               // in a monster's eight skills: the plain attack
#define NO_ANIM         99              // its animation, when a place is not used
#define PLENTY          30000           // HP that no blow ends

static struct {
    int         group, slot;
} acting[8];                            // whose turn it is in a turn "alone"
static int      actingCount;
static int      ordering;               // orders for the next turn have been given
static int      alone;
static int      running;                // a turn has been told to begin
static int      begun;                  // and the battle has left the menu's state
static int      battleEnded;
static int      beaten;                 // the last battle was lost: afterwards the game starts anew and forgets it
static int      shown;                  // frames in which the action could be seen
static int      kinds[40], kindCount;   // the effects of this turn
static int      lastState = -1, lastWho = -1, lastHandler;

/* ===== Who and what ===== */

int Fight_IsOn( void )
{
    return ( runFlags & RUNF_BATTLE ) != 0;
}

// What Fld_StepEncounters does when the steps have run out.
void Fight_Start( int encounter, int backdrop )
{
    fldEncounter.id = encounter;
    fldEncounter.backdrop = backdrop;
    fldEncounter.flags = ENCF_SET;
}

// The battle menu waits for the party's choice.
int Fight_IsMenuOpen( void )
{
    return Fight_IsOn() && btlLoadState == -1 && btlCtx->state == BTL_STATE_INPUT && ( runFlags & RUNF_MENU )
           && battleMenuRing.state == 1;
}

// Unit who: 0..2 a character, from 3 on the monsters in the order they stand; NULL when it is not there.
static btlUnit_t *FindUnit( int who )
{
    btlCtx_t    *ctx = btlCtx;
    int         i, j;

    if ( who < 3 ) {
        for ( i = 0; i < partySize; i++ ) {
            if ( partyList.ids[i] == who ) {
                return &ctx->party->unit[who];
            }
        }
        return NULL;
    }
    who -= 3;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        btlGroup_t *group = &ctx->groups.group[ctx->groups.ids[i]];

        for ( j = 0; j < group->count; j++ ) {
            if ( who-- == 0 ) {
                return &group->unit[group->ids[j]];
            }
        }
    }
    return NULL;
}

// The first unit of the side the action is meant for: TARGET_* as the item, skill and spell tables have them.
static void PickTarget( int targets, int who, int *group, int *slot )
{
    btlUnit_t *foe = FindUnit( 3 );

    if ( targets & TARGETS_FOES ) {
        *group = targets & TARGET_ENEMIES ? -1 : foe->group;
        *slot = targets & ( TARGET_ENEMIES | TARGET_GROUP ) ? -1 : foe->slot;
    } else {
        *group = GROUP_PARTY;
        *slot = targets & TARGET_PARTY ? -1 : who;
    }
}

/* ===== Orders ===== */

// Everybody healthy, with what every command takes and all the Forces learned. The monsters last, and
// do not run away, when lasting is set.
void Fight_Refresh( int lasting )
{
    btlCtx_t    *ctx = btlCtx;
    int         i, j;

    for ( i = 0; i < partySize; i++ ) {
        btlUnit_t *unit = &ctx->party->unit[partyList.ids[i]];

        unit->hp = unit->maxHp;
        unit->mp = unit->maxMp;
        Btl_SaveHp( unit );
        Btl_SaveMp( unit );
        unit->gauge = 100;
        unit->forceLevel = 4;
        gameState.forces[unit->slot].known = 0xF;
    }
    for ( i = 0; i < ctx->groups.count; i++ ) {
        btlGroup_t *group = &ctx->groups.group[ctx->groups.ids[i]];

        for ( j = 0; j < group->count; j++ ) {
            btlUnit_t *unit = &group->unit[group->ids[j]];

            if ( lasting ) {
                unit->maxHp = unit->hp = PLENTY;
                unit->def->runRates[0] = unit->def->runRates[1] = 0;
            }
            unit->mp = unit->maxMp = 999;
        }
    }
}

// Sets a unit's HP, at most what it can have.
int Fight_SetHp( int who, int hp )
{
    btlUnit_t *unit = FindUnit( who );

    if ( !unit ) {
        return 0;
    }
    unit->hp = hp < unit->maxHp ? hp : unit->maxHp;
    if ( unit->chr ) {
        Btl_SaveHp( unit );
    }
    return 1;
}

// Gives a state (UST_*), as the spells do.
int Fight_SetState( int who, int state, int timer, int value )
{
    btlUnit_t *unit = FindUnit( who );

    if ( !unit ) {
        return 0;
    }
    Btl_SetBit( unit, unit->stateBits, state );
    unit->stateTimers[state] = timer;
    unit->stateValues[state] = value;
    return 1;
}

// The skill goes into the monster's own slot for it, or into slot 0, as the only choice.
static int OrderMonster( btlUnit_t *unit, int kind, int action )
{
    btlMonster_t    *def = unit->def;
    int             i, slot = -1;

    if ( kind != CMD_SKILL && kind != CMD_ATTACK && kind != CMD_RUN_AWAY && kind != CMD_RESTLESS ) {
        return 0;
    }
    def->ai = 0;
    def->runRates[0] = def->runRates[1] = 0;
    if ( kind == CMD_RUN_AWAY || kind == CMD_RESTLESS ) {
        def->runRates[0] = 100;
        def->runRates[1] = kind == CMD_RUN_AWAY ? 100 : 0;
        return 1;
    }
    if ( kind == CMD_ATTACK ) {
        def->skillRates[ATTACK_PLACE] = 100;
        for ( i = 0; i < ATTACK_PLACE; i++ ) {
            def->skillRates[i] = 0;
        }
        return 1;
    }
    for ( i = 0; i < 8; i++ ) {
        if ( def->skills[i] == action && slot < 0 ) {
            slot = i;
        }
        def->skillRates[i] = 0;
    }
    if ( slot < 0 ) {
        slot = 0;
    }
    if ( def->anims[slot] == NO_ANIM ) {    // it does not use this place: the movement of its plain attack
        def->anims[slot] = def->anims[ATTACK_PLACE];
    }
    def->skills[slot] = action;
    def->skillRates[slot] = 100;
    return 1;
}

// Puts an order in; 0 when it cannot be given. group -2: the target the action is meant for. second: the first of two
// commands (Double Attack, Dual Cast); force 1..4: with a Force command.
int Fight_Order( int who, int kind, int action, int group, int slot, int force, int second )
{
    btlUnit_t   *unit = FindUnit( who );
    btlCmd_t    *cmd;
    int         targets = TARGET_ENEMY;

    if ( !unit ) {
        return 0;
    }
    if ( !ordering ) {                      // the first order of a turn: what "Fight" in the menu does
        Btl_PickFight( NULL );
        actingCount = 0;
        ordering = 1;
    }
    if ( actingCount < 8 ) {
        acting[actingCount].group = unit->group;
        acting[actingCount++].slot = unit->slot;
    }
    if ( !unit->chr ) {
        return OrderMonster( unit, kind, action );
    }
    cmd = &unit->cmds[second];
    cmd->entry = 0;
    cmd->arg = 0;
    if ( kind == CMD_SKILL && who == CHAR_RUDY ) {
        gameState.arms[0].id = action;
        gameState.arms[0].bullets = Game_GetArmBullets( 0 );
        targets = armDefs[action].targets;
    } else if ( kind == CMD_SKILL && who == CHAR_JACK ) {
        gameState.fastDraws[0].id = action;
        gameState.fastDraws[0].cost = fastDrawDefs[action & 0xF].cost;
        targets = fastDrawDefs[action & 0xF].targets;
    } else if ( kind == CMD_SKILL ) {
        targets = spellDefs[action].targets;
    } else if ( kind == CMD_ITEM ) {
        gameState.items[0] = action;
        gameState.itemCounts[0] = 9;
        targets = ( force == FORCE_MYSTIC && who == CHAR_CECILIA ? itemDefs[action].mysticUse.half >> 11
                                                                 : itemDefs[action].use.half >> 3 ) & 0x1F;
    } else if ( kind == CMD_GUARDIAN ) {
        targets = TARGET_ENEMIES;
        unit->chr->equip[EQUIP_RUNE] = ITEM_FIRST_RUNE + action % RUNE_COUNT;
    }
    if ( group == -2 ) {
        PickTarget( targets, who, &group, &slot );
    }
    cmd->kind = kind;
    cmd->action = action;
    cmd->targetGroup = group;
    cmd->targetSlot = slot;
    if ( second ) {
        unit->cmds[0].kind |= CMD_SECOND;
    }
    if ( force ) {
        Btl_SetForce( btlCtx, who, force - 1 );
        unit->gauge = 100;
    }
    return 1;
}

// Closes the menu, so that the turn begins. alone: only the units with an order act.
void Fight_Begin( int onlyThem )
{
    int i;

    for ( i = 0; i < partySize; i++ ) {
        Btl_CountDefends( btlCtx, partyList.ids[i] );
    }
    Btl_CloseMenu( NULL, MENUCLOSE_ALL );
    btlCtx->flags &= ~BTLF_INPUT;           // else the menu, which runs before the battle's state, opens again
    alone = onlyThem && ordering;
    ordering = 0;
    running = 1;
    battleEnded = begun = 0;
    shown = kindCount = 0;
}

/* ===== The turn ===== */

// Leaves only the units with an order in the turn's order.
static void KeepActing( btlCtx_t *ctx )
{
    int i, j, n = 0;

    for ( i = 0; i < ctx->orderLen; i++ ) {
        for ( j = 0; j < actingCount; j++ ) {
            if ( ctx->order[i] == ( acting[j].group << 8 | acting[j].slot ) ) {
                ctx->order[n++] = ctx->order[i];
                break;
            }
        }
    }
    if ( n ) {
        ctx->orderLen = n;
    }
}

static void NoteKinds( void )
{
    int i, j;

    for ( i = 0; i < 32; i++ ) {
        if ( btlEffects[i].step == 0 ) {
            continue;
        }
        for ( j = 0; j < kindCount && kinds[j] != btlEffects[i].kind; j++ ) {
        }
        if ( j == kindCount && kindCount < 40 ) {
            kinds[kindCount++] = btlEffects[i].kind;
        }
    }
}

// Once a frame while a battle runs.
void Fight_Frame( int log )
{
    btlCtx_t    *ctx = btlCtx;
    btlUnit_t   *unit;
    int         who;

    if ( !Fight_IsOn() ) {
        battleEnded = running;
        return;
    }
    beaten = ( runFlags & RUNF_DEFEATED ) != 0;
    if ( btlLoadState != -1 || !running ) {
        return;
    }
    begun |= ctx->state != BTL_STATE_INPUT;
    if ( ctx->state != lastState ) {
        lastState = ctx->state;
        lastWho = -1;
        if ( log ) {
            Log_Always( "battle: state %d", lastState );
        }
    }
    if ( ctx->state == BTL_STATE_TURN && ctx->step == 1 && alone ) {
        KeepActing( ctx );
    }
    NoteKinds();
    for ( who = 0; who < 9; who++ ) {
        unit = FindUnit( who );
        if ( !unit || unit->handler == UNITH_IDLE ) {
            continue;
        }
        if ( unit->handler == UNITH_RUN_SKILL || unit->handler == UNITH_GUARDIAN
             || unit->handler == ( unit->chr ? UNITH_RUN_ITEM : UNITH_SKILL ) || unit->handler == UNITH_ATTACK ) {
            shown++;
        }
        if ( log && unit->cmd && ( who != lastWho || unit->handler != lastHandler ) ) {
            lastWho = who;
            lastHandler = unit->handler;
            Log_Always( "battle: unit %d handler %d, command 0x%X action %d", who, lastHandler, unit->cmd->kind,
                        unit->cmd->action );
        }
        break;
    }
}

// Whether a message is up that may wait for a button; the menu is not open then.
int Fight_IsMessageUp( void )
{
    return Fight_IsOn() && btlLoadState == -1 && btlMsgBox.state != 0 && !( runFlags & RUNF_MENU );
}

// Whether the turn is over: the menu is open again, or the battle has ended.
int Fight_IsTurnOver( void )
{
    if ( running && ( battleEnded || ( begun && Fight_IsMenuOpen() ) ) ) {
        running = 0;
        return 1;
    }
    return !running;
}

int Fight_Shown( void )
{
    return shown;
}

// The button a player who only wants to fight on presses now: cross on "Fight", on "Attack" and the first monster, and
// on the messages after the battle. In a battle that goes by itself any button would stop that.
int Fight_WantsCross( void )
{
    if ( !Fight_IsOn() || btlLoadState != -1 ) {
        return 0;
    }
    return ( runFlags & RUNF_MENU ) != 0
           || ( btlCtx->state >= BTL_STATE_WON_NO_EXP && btlCtx->state <= BTL_STATE_EVENT_END );
}

// How the battle stands: 0 it goes on, 1 it is over, 2 the party is beaten.
int Fight_Outcome( void )
{
    return Fight_IsOn() ? 0 : beaten ? 2 : 1;
}

int Fight_Rounds( void )
{
    return btlCtx->rounds;
}

// One line on the turn: the effects that ran, who stands, with how much.
void Fight_Report( const char *title )
{
    char    text[400];
    int     i, n = 0, count = 0;

    text[0] = 0;
    for ( i = 0; i < kindCount && n < 360; i++ ) {
        n += sprintf( text + n, " %d", kinds[i] );
    }
    if ( battleEnded ) {
        Log_Always( "battle: %s: over; effects%s", title, text );
        return;
    }
    for ( i = 0; i < 9; i++ ) {
        btlUnit_t *unit = FindUnit( i );

        count += unit != NULL;
    }
    Log_Always( "battle: %s: goes on, %d units; %d frames seen; overlay %d.%d, effects%s", title, count, shown, effectBin,
                effectOverlay, text );
}

/* ===== What every monster is weak against ===== */

#define GROUPS_FILE     "\\BIN\\CDEN.BIN;1"
#define GROUPS          420             // of monsters, with so many bytes for each,
#define GROUP_BYTES     0x47800
#define GROUP_START     0x100           // and in them its btlFile_t
#define KINDS           256

// For every kind of monster on the disc, as it comes and under Eraser: whether the marks of hpbars.c say the same as the game's own arithmetic when a
// blow with each of the elements alone hits. The game's functions do all of it, on a unit of our own. Says how many there are; 0: they differ.
int Fight_CheckWeaknesses( void )
{
    static btlFile_t    file;
    static btlUnit_t    unit;
    static u8           seen[KINDS];
    const screenFade_t  fade = screenFade;
    const s32           gain = forceGain;
    int                 allKinds = 0, bossCount = 0, wrong = 0, nulled = 0, i, j, k;
    int                 having[9] = { 0 }, bosses[9] = { 0 }, elements[8] = { 0 };

    memset( seen, 0, sizeof( seen ) );
    for ( i = 0; i < GROUPS; i++ ) {
        if ( !Disc_ReadPart( GROUPS_FILE, i * GROUP_BYTES + GROUP_START, &file, sizeof( file ) ) ) {
            return 0;
        }
        for ( j = 0; j < file.groupCount; j++ ) {
            btlMonster_t *def = &file.groups[j].monster;

            for ( k = 0; k < 2; k++ ) {             // 1: under Eraser
                int element, count = 0, weak;

                memset( &unit, 0, sizeof( unit ) );
                unit.def = def;
                unit.cmd = &unit.cmds[0];
                if ( k == 1 ) {
                    Btl_SetBit( &unit, unit.stateBits, UST_ERASER );
                }
                Btl_SetupElements( &unit, 1 );
                weak = Enemies_WeakTo( &unit ) << 1;
                for ( element = 0; element < 8; element++ ) {
                    int isDouble;

                    unit.hitElements = 1 << element;
                    isDouble = Btl_SetupElements( &unit, 7 ) == 0x20;
                    wrong += isDouble != ( weak >> element & 1 );
                    count += isDouble;
                    elements[element] += isDouble && !k && !seen[def->name];
                }
                if ( k == 1 ) {
                    nulled += count == 0;
                } else if ( !seen[def->name] ) {
                    having[count]++;
                    bosses[count] += ( def->flags & MONF_BOSS ) != 0;
                    bossCount += ( def->flags & MONF_BOSS ) != 0;
                    allKinds++;
                }
            }
            nulled--;
            seen[def->name] = 1;
        }
    }
    screenFade = fade;
    forceGain = gain;
    Log_Always( "weaknesses: %d kinds, %d of them bosses; %d without one, %d with one, %d with more; of the bosses %d, %d, %d", allKinds, bossCount,
                having[0], having[1], allKinds - having[0] - having[1], bosses[0], bosses[1], bossCount - bosses[0] - bosses[1] );
    Log_Always( "weaknesses: evil %d, holy %d, thunder %d, wind %d, fire %d, water %d, earth %d, none of these %d; %d wrong; under Eraser %d still have one",
                elements[1], elements[2], elements[3], elements[4], elements[5], elements[6], elements[7], elements[0], wrong, -nulled );
    return !wrong && !nulled;
}
