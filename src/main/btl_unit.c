// btl_unit.c -- the battle's messages and numbers, the battle menu's picks, a unit's stats,
// elements, state timers and Force gauge, the hits it takes, the steps over every unit
// Starts at file offset 0x6C9EC of WILDARMS.EXE, formerly 6C9EC.c; the file name is invented (R7).

#define D_800C9468_AS_ARRAY     /* decision R: see btl_unit.h */
#include "common.h"
#include <rand.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

// BUG: the four state bits 11..14, declared as a larger object of unknown size (decision R):
// func_8007F42C ends its loop at a register (the list + 4), which GCC 2.7 does only for an
// object that is not small data, and EU builds the address through a temporary as for one; the
// 4 bytes lie in .data, not .sdata. US and EU exact with this view; which object it is is open
extern u8   D_800C9468[];       // RULE-EXCEPTION: R2, decision R


s32 nextHitByGroup;                 /* .sbss: this unit reaches them through $gp */
s32 nextHitBySlot;
s16 partySize;                      /* .sbss common */

/* ===== Messages ===== */

/*
================
Btl_PrintMessage

Lays out btlMessageText in the message box (Menu_DrawText; invented name, R7). The callers pass
the message id as a second argument that the body never reads
================
*/
void Btl_PrintMessage( btlBox_t *box, s32 arg1 )
{
    box->textW = Menu_DrawText( btlMessageText, 0x100, 500, 31, 0, textColour | 0x340 );
}

/*
================
Btl_ShowMessage

Puts battle message id (BTL_MSG_*) in the message box btlMsgBox (invented name, R7), built in
btlMessageText by the id's kind (btlMessageKinds): btlMessages[id] alone; a character's name
(group GROUP_PARTY: for a party of two or more the next message) or a monster group's before it;
an item's name (itemNames, also kept in the box); a party skill's (skillNameTables: the ARM, Fast
Draw or spell names by slot); an enemy skill's with the monster's and the character's names; a
Force command's (forceNames); or a name of elementNames spliced in. arg3 and arg4 are the message
arguments of scriptBlock, arg5 goes to the box's flags (BOXF_*)
================
*/
// RULE-EXCEPTION: R25, a definition without a prototype (see btl_unit.h): the callers pass six or
// seven arguments, and retail reads arg5 as a halfword
void Btl_ShowMessage( id, group, slot, arg3, arg4, arg5 )
    s32 id;
    s32 group;
    s32 slot;
    s32 arg3;
    s32 arg4;
    u16 arg5;
{
    btlBox_t *box;
    btlCtx_t *ctx;
    char            **names;
    s32             len;
    s32             n;

    box = &btlMsgBox;
    names = skillNameTables[slot];
    box->state = 1;
    box->timer = 40;
    scriptBlock.vars[0].n = arg3;
    box->flags = arg5;
    scriptBlock.vars[1].n = arg4;
    ctx = btlCtx;
    switch ( btlMessageKinds[id] ) {
    case 0:
    case 2:
    case 3:
        strcpy( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        break;
    case 1:
    case 9:
        if ( group == 4 ) {
            strcpy( btlMessageText, charNames[slot] );
            if ( btlMessageKinds[id] == 1 && partySize >= 2 ) {
                id++;
            }
            strcat( btlMessageText, btlMessages[id] );
            Btl_PrintMessage( box, id );
        } else {
            strcpy( btlMessageText, monsterNames[ctx->groups.group[group].name] );
            strcat( btlMessageText, btlMessages[id] );
            Btl_PrintMessage( box, id );
        }
        break;
    case 4:
        scriptBlock.vars[0].str = itemNames[slot]->name;
        strcpy( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        box->icon = slot;
        box->flags |= BOXF_ICON;
        break;
    case 5:
        strcpy( btlMessageText, names[arg3] + 1 );
        strcat( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        break;
    case 6:
        scriptBlock.vars[0].str = monsterNames[ctx->groups.group[group].name];
        scriptBlock.vars[1].str = charNames[slot];
        strcpy( btlMessageText, enemySkillNames[arg3] + 1 );
        Btl_PrintMessage( box, id );
        break;
    case 7:
        scriptBlock.vars[0].str = forceNames[slot * 4 + arg3];
        strcpy( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        break;
    case 8:
        strcpy( btlMessageText, btlMessages[id] );
        len = strlen( btlMessageText );
        for ( n = 7; n > 0; n-- ) {
            if ( elementNames[0][arg3 + 1][n] != ' ' ) {
                break;
            }
        }
        memcpy( &btlMessageText[len], elementNames[0][arg3 + 1], n + 1 );
        strcpy( &btlMessageText[len + n + 1], btlMessages[id + 1] );
        Btl_PrintMessage( box, id );
        break;
    case 10:
        strcpy( btlMessageText, guardianNames[arg3] + 1 );
        Btl_PrintMessage( box, id );
        break;
    case 16:
        strcpy( btlMessageText, btlMessages[id] );
        memcpy( &btlMessageText[10], elementNames[0][arg3], 7 );
        btlMessageText[17] = '\0';
        Btl_PrintMessage( box, id );
        break;
    }
}

/* ===== Numbers ===== */

/*
================
Btl_CountNums

The number records of the context in use (ctx->nums; invented name, R7)
================
*/
s32 Btl_CountNums( btlCtx_t *ctx )
{
    s32 i;
    s32 n;

    n = 0;
    for ( i = 0; i < 11; i++ ) {
        if ( ctx->nums[i].state ) {
            n++;
        }
    }
    return n;
}

/*
================
Btl_SetNumDigits

Sets the sprites of number record num (invented name, R7; obj is not read): "MISS!" in the 8 x
12 font for a negative value, else the value's digits in the 16 x 16 font, centred by its length
(> 10, > 100, > 1000), each turned a step further
================
*/
void Btl_SetNumDigits( btlNum_t *num, btlObj_t *obj, s32 value )
{
    u8 miss[6] = "MISS!";
    s32 left[4] = { 6, 12, 18, 24 };
    s32 count;
    s32 x;
    s32 y;
    // RULE-EXCEPTION: R30, retail keeps the character, the digit count and the last digit in one
    // register ($a1); three locals give other registers and a frame of 0x18 (retail 0x20)
    s32 ch;
    s32 n;
    // RULE-EXCEPTION: R30, retail keeps the miss index and the place in one register ($a3); two
    // locals swap it with the miss pointer's
    s32 i;

    if ( value < 0 ) {
        num->count = 0;
        x = -20;
        y = -6;
        for ( i = 0; i < 5; i++ ) {
            ch = miss[i];
            num->rects[i].u = ( ch % 32 ) * 8;
            num->rects[i].v = ( ch / 32 ) * 16;
            num->rects[i].w = 8;
            num->rects[i].h = 12;
            num->x[i] = x;
            x += 8;
            num->y[i] = y;
            num->count++;
        }
    } else {
        if ( value > 1000 ) {
            ch = 3;
        } else if ( value > 100 ) {
            ch = 2;
        } else {
            ch = value > 10;
        }
        n = 0;
        count = 0;
        num->count = 0;
        x = -left[ch];
        y = -8;
        for ( i = 1000; i >= 10; i /= 10, n++ ) {
            if ( value / i != 0 || count != 0 ) {
                num->rects[count].u = ( value / i ) * 16;
                num->rects[count].v = 0xC0;
                num->rects[count].w = 16;
                num->rects[count].h = 16;
                num->x[count] = x;
                x += 12;
                num->y[count] = y;
                num->turn[count] = -( n * 32 ) - 0x40;
                count++;
                value %= i;
                num->count++;
            }
        }
        ch = value % 10;
        ( num->rects + count )->v = 0xC0;
        ( num->rects + count )->w = 16;
        ( num->rects + count )->h = 16;
        ( num->rects + count )->u = ch * 16;
        num->x[count] = x;
        num->y[count] = y;
        num->turn[count] = -( n * 32 ) - 0x40;
        num->count++;
    }
}

s32 forceGain = 0;                  /* .sdata: after the initializer of Btl_SetNumDigits's miss */
u8 secondCmdMember = 0;

/*
================
Btl_ShowNum

Puts up a number (invented name, R7): takes a free number record of the context (none: nothing)
for kind: BTLNUM_TURN the turn counter (ctx->rounds, one or two digits after a 64 x 16 word, at
the settings' screen offset), BTLNUM_DAMAGE .. BTLNUM_MISS the hitAmount of the unit of group
and slot (without its sign for BTLNUM_DAMAGE and BTLNUM_HEAL) through Btl_SetNumDigits
================
*/
void Btl_ShowNum( s32 kind, s32 group, s32 slot )
{
    btlCtx_t *ctx;
    btlNum_t *num;
    s32 value;
    s32 id;
    s32 y;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < 11; i++ ) {
        if ( ctx->nums[i].state == 0 ) {
            break;
        }
    }
    if ( i == 11 ) {
        return;
    }
    num = &ctx->nums[i];
    num->state = 1;
    num->kind = kind;
    switch ( kind ) {
    case BTLNUM_TURN:
        num->rects[0].v = 0x80;
        num->rects[0].u = 0;
        num->rects[0].w = 0x40;
        num->rects[0].h = 16;
        y = gameSettings.screenY + 0x70;
        num->y[2] = y;
        num->y[1] = y;
        num->y[0] = y;
        if ( (u16)( ctx->rounds / 10 ) ) {
            s32 x = gameSettings.screenX;

            num->x[0] = x + 0x6E;
            num->rects[1].u = (u16)( ctx->rounds / 10 ) * 16;
            num->rects[1].v = 0xA0;
            num->rects[1].w = 16;
            num->rects[1].h = 16;
            num->x[1] = x + 0xB2;
            num->rects[2].u = (u16)( ctx->rounds % 10 ) * 16;
            num->rects[2].v = 0xA0;
            num->rects[2].w = 16;
            num->rects[2].h = 16;
            num->x[2] = x + 0xC2;
            num->count = 3;
        } else {
            s32 x = gameSettings.screenX;

            num->x[0] = x + 0x76;
            num->rects[1].u = (u16)( ctx->rounds % 10 ) * 16;
            num->rects[1].v = 0xA0;
            num->rects[1].w = 16;
            num->rects[1].h = 16;
            num->x[1] = x + 0xBA;
            num->count = 2;
        }
        num->grow = 0x100;
        num->frames = 32;
        break;
    case 1:
    case 2:
    case 3:
        break;
    case BTLNUM_DAMAGE:
    case BTLNUM_HEAL:
    case BTLNUM_MISS:
        value = ctx->groups.group[group].unit[slot].hitAmount;
        id = ctx->groups.group[group].unit[slot].objId;
        if ( ( num->kind == BTLNUM_DAMAGE || num->kind == BTLNUM_HEAL ) && value < 0 ) {
            value = -value;
        }
        num->objId = id;
        Btl_SetNumDigits( num, &btlObjs[id], value );
        num->frames = 32;
        num->grow = 0;
        break;
    }
}

/*
================
func_8007E064

Btl_ShowNum for kind with group and slot 0, which only BTLNUM_TURN can use; no caller
================
*/
void func_8007E064( s32 kind )
{
    Btl_ShowNum( kind, 0, 0 );
}

/* ===== The battle menu: targets, skills, items ===== */

/*
================
Btl_DrawTargetCursor

Draws the 16 x 16 cursor sprite of the battle menu's target pick (one of four frames by the
frame counter) above btlObjs record id's screen place, in the panel's coordinates (invented
name, R7; arg3 is not read: btl_monsterwin passes -1, btl_partywin 0)
================
*/
void Btl_DrawTargetCursor( u_long *ot, menuPanel_t *panel, s32 id, s32 arg3 )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    Menu_SetDrawTarget( ot, panel );
    Menu_DrawSprt( obj->screen.xy.vx - gameSettings.screenX - panel->rect.x - 8,
                   obj->screen.xy.vy - gameSettings.screenY - panel->rect.y - 32, 16, 16,
                   ( ( frameTimer.vsyncs * 4 ) & 0x30 ) + 0xA0, 0xA0, 0x3D0, 0x109 );
}

/*
================
Btl_ListMonsters

Lists every unit of the monster groups in use (ctx->groups.ids) for the battle menu's target
pick (invented name, R7): its group's place in ids in groups, its slot in slots; the first four
entries of each list start as 0xFF
================
*/
void Btl_ListMonsters( u8 *groups, u8 *slots, btlCtx_t *ctx )
{
    s32 group;
    s32 i;
    s32 j;
    s32 n;

    for ( i = 0; i < 4; i++ ) {
        slots[i] = 0xFF;
        groups[i] = 0xFF;
    }
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = ctx->groups.ids[i];
        j = 0;
        while ( j < ctx->groups.group[group].count ) {
            groups[n] = i;
            slots[n++] = j++;
        }
    }
}

/*
================
Btl_IsSkillUsable

Whether party member member's skill id can be used (invented name, R7): Rudy Game_IsArmUsable,
Jack Game_IsFastDrawUsable of id % 16, Cecilia Game_IsSpellUsable
================
*/
s32 Btl_IsSkillUsable( s32 id, s32 member )
{
    switch ( member ) {
    case 0:
        return Game_IsArmUsable( id );
    case 1:
        return Game_IsFastDrawUsable( id % 16 );
    case 2:
        return Game_IsSpellUsable( id );
    }
    // R36: no return for any other member; it falls off the end, as retail
}

/*
================
Btl_GetSkillTarget

The target kind of party member member's skill id (invented name, R7): Rudy Game_GetArmTarget,
Jack Game_GetFastDrawTarget of id % 16, Cecilia Game_GetSpellTarget
================
*/
s32 Btl_GetSkillTarget( s32 id, s32 member )
{
    switch ( member ) {
    case 0:
        return Game_GetArmTarget( id );
    case 1:
        return Game_GetFastDrawTarget( id % 16 );
    case 2:
        return Game_GetSpellTarget( id );
    }
    // R36: no return for any other member; it falls off the end, as retail
}

/*
================
Btl_CanAffordSkill

Whether party member member can pay for its skill (invented name, R7): Rudy the bullets left of
ARM index (Btl_GetArmBulletsLeft); Jack the cost of gameState.fastDraws[index], Cecilia that of
spell id, from the character's mp less what its pending second CMD_SKILL takes (as
Btl_GetMpLeft); never under UST_SILENCE or with flags 0x30 in the character's states. The ok flag
is a u8: as an int, GCC computes the sign test in its register instead of $v0. The unmasked
Btl_GetArmBulletsLeft result is settled: the call is undeclared (btl_armhit.h)
================
*/
s32 Btl_CanAffordSkill( s32 index, s32 id, s32 member )
{
    btlCtx_t *ctx;
    u8 ok;
    s32 n;

    ctx = btlCtx;
    switch ( member ) {
    case 0:
        // RULE-EXCEPTION: R25, undeclared: retail returns the u16 result unmasked
        // (btl_armhit.h)
        return Btl_GetArmBulletsLeft( index );
    case 1:
        if ( Btl_TestBit( ctx->party->unit[member].stateBits, UST_SILENCE ) ) {
            return 0;
        }
        n = gameState.chars[member].mp;
        if ( doubleAttackStep == 2
             && ( ctx->party->unit[member].cmds[1].kind & 0xF ) == CMD_SKILL ) {
            n -= gameState.fastDraws[ctx->party->unit[member].cmds[1].entry].cost;
        }
        ok = 0;
        if ( !( gameState.chars[member].states & 0x30 ) ) {
            ok = n - gameState.fastDraws[index].cost >= 0;
        }
        return ok;
    case 2:
        if ( Btl_TestBit( ctx->party->unit[member].stateBits, UST_SILENCE ) ) {
            return 0;
        }
        n = gameState.chars[member].mp;
        if ( dualCastPicked != 0 && ( ctx->party->unit[member].cmds[1].kind & 0xF ) == CMD_SKILL ) {
            n -= Game_GetSpellDef( ctx->party->unit[member].cmds[1].action )->cost;
        }
        ok = 0;
        if ( !( gameState.chars[member].states & 0x30 ) ) {
            ok = n - Game_GetSpellDef( id )->cost >= 0;
        }
        return ok;
    }
    // R36: no return for any other member; it falls off the end, as retail
}

/*
================
Btl_GetMpLeft

The mp of Jack or Cecilia (id) less what the member's pending second CMD_SKILL takes (invented
name, R7): for Jack (with doubleAttackStep 2) the cost of its gameState.fastDraws entry, for Cecilia
(with dualCastPicked set) that of its spell
================
*/
s32 Btl_GetMpLeft( s32 id )
{
    btlCtx_t *ctx;
    s32 n;

    ctx = btlCtx;
    switch ( id ) {
    case CHAR_JACK:
        n = gameState.chars[id].mp;
        if ( doubleAttackStep == 2 && ( ctx->party->unit[id].cmds[1].kind & 0xF ) == CMD_SKILL ) {
            n -= gameState.fastDraws[ctx->party->unit[id].cmds[1].entry].cost;
        }
        break;
    case CHAR_CECILIA:
        n = gameState.chars[id].mp;
        if ( dualCastPicked != 0 && ( ctx->party->unit[id].cmds[1].kind & 0xF ) == CMD_SKILL ) {
            n -= Game_GetSpellDef( ctx->party->unit[id].cmds[1].action )->cost;
        }
        break;
    }
    // BUG: n is not set for any other id (R36: retail returns whatever $s0 held)
    return n;
}

/*
================
Btl_GetItemCountLeft

The count of the item in entry list slot slot, less one for each CMD_ITEM for it that the party
members before the current one (menuState->slot) hold, when the item is used up (ITEMF_USED_UP of
itemDef_t.use) (invented name, R7); Jack's second command counts too, also for the current member
with doubleAttackStep 2
================
*/
s32 Btl_GetItemCountLeft( s32 slot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one command, the type of cmd.
    // R36: declared, unused
    btlCmd_t spare;
    btlCtx_t *ctx;
    itemDef_t *entry;
    btlCmd_t *cmd;
    s32 chr;
    s32 id;
    s32 n;
    s32 i;

    id = menuListIds[slot];
    n = menuListCounts[slot];
    ctx = btlCtx;
    entry = Game_GetItemDef( id );
    for ( i = 0; i < menuState->slot; i++ ) {
        chr = partyList.ids[i];
        cmd = ctx->party->unit[chr].cmds;
        if ( ( cmd[0].kind & 0xF ) == CMD_ITEM && id == cmd[0].action ) {
            n -= entry->use.half & ITEMF_USED_UP;
        }
        if ( chr == CHAR_JACK && ( cmd[1].kind & 0xF ) == CMD_ITEM && id == cmd[1].action ) {
            n -= entry->use.half & ITEMF_USED_UP;
        }
    }
    chr = partyList.ids[menuState->slot];
    if ( chr == CHAR_JACK && doubleAttackStep == 2
         && ( ctx->party->unit[CHAR_JACK].cmds[1].kind & 0xF ) == CMD_ITEM
         && id == ctx->party->unit[CHAR_JACK].cmds[1].action ) {
        n -= entry->use.half & ITEMF_USED_UP;
    }
    return n;
}

/*
================
Btl_ListRunes

Fills the entry list with the RUNE_COUNT Guardian runes (ITEM_FIRST_RUNE on), each counted in
menuListCounts: the ones held (items with a count in itemCounts) and the ones in the EQUIP_RUNE slot
of a party member
================
*/
void Btl_ListRunes( void )
{
    s32 i;
    s32 id;

    for ( i = 0; i < RUNE_COUNT; i++ ) {
        menuListIds[i] = i + ITEM_FIRST_RUNE;
        menuListCounts[i] = 0;
    }
    for ( i = 0; i < 0x100; i++ ) {
        id = gameState.items[i];
        if ( id >= ITEM_FIRST_RUNE && id < ITEM_FIRST_RUNE + RUNE_COUNT
             && gameState.itemCounts[i] ) {
            menuListCounts[id - ITEM_FIRST_RUNE]++;
        }
    }
    for ( i = 0; i < partySize; i++ ) {
        id = gameState.chars[partyList.ids[i]].equip[EQUIP_RUNE];
        if ( id >= ITEM_FIRST_RUNE && id < ITEM_FIRST_RUNE + RUNE_COUNT ) {
            menuListCounts[id - ITEM_FIRST_RUNE]++;
        }
    }
    menuListLen = RUNE_COUNT;
}

/*
================
func_8007E92C

Empty
================
*/
void func_8007E92C( void )
{
}

/* ===== The battle menu: the picks ===== */

/*
================
Btl_CopyPartyList

Copies the party list partyList into the party group's ids (invented name, R7)
================
*/
void Btl_CopyPartyList( void )
{
    memcpy( btlCtx->groups.group[GROUP_PARTY].ids, &partyList, sizeof( partyList ) );
}

/*
================
Btl_PickRun

The battle menu's escape (the ring's icon 99; invented name, R7): Btl_ClearCmds for every party
member, then the party group's menuChoice becomes 2, which btl_state's Btl_StateInput takes for
running away
================
*/
void Btl_PickRun( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        Btl_ClearCmds( win, GROUP_PARTY, partyList.ids[i] );
    }
    ctx->party->menuChoice = 2;
}

/*
================
Btl_PickFight

The battle menu's fight (the ring's icon 50; invented name, R7): Btl_ClearCmds for every party
member; the party group's menuChoice becomes 0 and Btl_Reset( ctx, 2 ) runs
================
*/
void Btl_PickFight( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        Btl_ClearCmds( win, GROUP_PARTY, partyList.ids[i] );
    }
    ctx->party->menuChoice = 0;
    Btl_Reset( ctx, 2 );
}

/*
================
Btl_PickAttack

Gives the party member in slot CMD_ATTACK (invented name, R7): in its cmds[0] (+ CMD_SECOND with
which 2), or with which 0 in cmds[1]
================
*/
void Btl_PickAttack( menuWindow_t *win, s32 slot, s32 which )
{
    btlCtx_t *ctx;
    s32 id;

    ctx = btlCtx;
    id = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[id].cmds[0].kind = CMD_ATTACK;
        ctx->party->unit[id].cmds[0].action = 0;
        if ( which == 2 ) {
            ctx->party->unit[id].cmds[0].kind += CMD_SECOND;
        }
    } else {
        ctx->party->unit[id].cmds[1].kind = CMD_ATTACK;
        ctx->party->unit[id].cmds[1].action = 0;
    }
}

/*
================
Btl_PickDefend

Gives the party member in slot CMD_DEFEND (invented name, R7): in its cmds[0] (+ CMD_SECOND with
which 2), or with which 0 in cmds[1]
================
*/
void Btl_PickDefend( menuWindow_t *win, s32 slot, s32 which )
{
    btlCtx_t *ctx;
    s32 id;

    ctx = btlCtx;
    id = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[id].cmds[0].kind = CMD_DEFEND;
        ctx->party->unit[id].cmds[0].action = 0;
        if ( which == 2 ) {
            ctx->party->unit[id].cmds[0].kind += CMD_SECOND;
        }
    } else {
        ctx->party->unit[id].cmds[1].kind = CMD_DEFEND;
        ctx->party->unit[id].cmds[1].action = 0;
    }
}

/*
================
Btl_PickSkill

Gives the party member in slot CMD_SKILL with skill id, picked at place entry of its list
(invented name, R7): in its cmds[1] with kind 0, else cmds[0] (+ CMD_SECOND with kind 2)
================
*/
void Btl_PickSkill( menuWindow_t *win, s32 slot, s32 id, s32 entry, s32 kind )
{
    btlUnit_t *unit;
    s32 which;

    unit = &btlCtx->party->unit[partyList.ids[slot]];
    which = kind == 0;
    unit->cmds[which].kind = CMD_SKILL;
    unit->cmds[which].action = id;
    unit->cmds[which].entry = entry;
    unit->cmds[which].arg = 0;
    if ( kind == 2 ) {
        unit->cmds[which].kind += CMD_SECOND;
    }
}

/*
================
Btl_SetCmdArg

Sets arg of the party member's command cmds[0] (with which) or cmds[1] to id (btl_memberwin passes
its second cursor; invented name, R7)
================
*/
void Btl_SetCmdArg( menuWindow_t *win, s32 slot, s32 id, s32 which )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    i = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[i].cmds[0].arg = id;
    } else {
        ctx->party->unit[i].cmds[1].arg = id;
    }
}

/*
================
Btl_PickItem

Gives the party member in slot CMD_ITEM with item id, picked at place entry of the item list,
against group (invented name, R7): in cmds[0] (+ CMD_SECOND with which 2) with which set, else in
cmds[1]; cmds[0] has no target slot for the party or no group (-1)
================
*/
void Btl_PickItem( menuWindow_t *win, s32 slot, s32 id, s32 entry, s32 which, s32 group )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    i = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[i].cmds[0].kind = CMD_ITEM;
        ctx->party->unit[i].cmds[0].action = id;
        ctx->party->unit[i].cmds[0].entry = entry;
        ctx->party->unit[i].cmds[0].targetGroup = group;
        if ( which == 2 ) {
            ctx->party->unit[i].cmds[0].kind += CMD_SECOND;
        }
    } else {
        ctx->party->unit[i].cmds[1].kind = CMD_ITEM;
        ctx->party->unit[i].cmds[1].action = id;
        ctx->party->unit[i].cmds[1].entry = entry;
        ctx->party->unit[i].cmds[1].targetGroup = group;
    }
    if ( group == GROUP_PARTY || group == -1 ) {
        ctx->party->unit[i].cmds[0].targetSlot = -1;
    }
}

/*
================
Btl_PickGuardian

Gives the party member in slot CMD_GUARDIAN for rune id (invented name, R7): kind 0 or 1 in that
command, kind 2 as CMD_SECOND + CMD_GUARDIAN and kind 3 with id + 0x15 in cmds[0]; cmds[0] then
has no target
================
*/
void Btl_PickGuardian( menuWindow_t *win, s32 slot, s32 id, s32 kind )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    i = partyList.ids[slot];
    switch ( kind ) {
    case 0:
    case 1:
        ctx->party->unit[i].cmds[kind].kind = CMD_GUARDIAN;
        ctx->party->unit[i].cmds[kind].action = id;
        break;
    case 2:
        ctx->party->unit[i].cmds[0].kind = CMD_SECOND + CMD_GUARDIAN;
        ctx->party->unit[i].cmds[0].action = id;
        break;
    case 3:
        ctx->party->unit[i].cmds[0].kind = CMD_GUARDIAN;
        ctx->party->unit[i].cmds[0].action = id + 0x15;
        break;
    }
    ctx->party->unit[i].cmds[0].targetGroup = -1;
    ctx->party->unit[i].cmds[0].targetSlot = -1;
}

/*
================
Btl_CountDefends

Counts into the party unit id's defends its CMD_DEFEND commands (invented name, R7): cmds[0] by
its low four bits, cmds[1] whole; under UST_PROTECTOR it is 1
================
*/
void Btl_CountDefends( btlCtx_t *ctx, s32 id )
{
    btlUnit_t *unit;

    unit = &ctx->party->unit[id];
    unit->defends = 0;
    if ( Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
        unit->defends++;
    } else {
        if ( ( unit->cmds[0].kind & 0xF ) == CMD_DEFEND ) {
            unit->defends++;
        }
        if ( unit->cmds[1].kind == CMD_DEFEND ) {
            unit->defends++;
        }
    }
}

/*
================
Btl_CountMemberDefends

Btl_CountDefends for the character in party slot i (invented name, R7; win is not read)
================
*/
void Btl_CountMemberDefends( menuWindow_t *win, s32 i )
{
    Btl_CountDefends( btlCtx, partyList.ids[i] );
}

/*
================
Btl_PickMonsterTarget

Aims the party member's command (cmds[1] with arg4, else cmds[0]) by the window's second cursor
(invented name, R7): at no unit with WINF_SELECT_ALL, at every unit of the group it picks with
window flag 0x800, else at the unit it picks in groups and slots (Btl_ListMonsters' lists)
================
*/
void Btl_PickMonsterTarget( menuWindow_t *win, u8 *groups, u8 *slots, s32 slot, s32 arg4 )
{
    btlCtx_t *ctx;
    s32 which;
    s32 group;
    s32 id;

    ctx = btlCtx;
    id = partyList.ids[slot];
    which = arg4 != 0;
    if ( win->flags & WINF_SELECT_ALL ) {
        ctx->party->unit[id].cmds[which].targetGroup = -1;
        ctx->party->unit[id].cmds[which].targetSlot = -1;
    } else if ( win->flags & 0x800 ) {
        group = ctx->groups.ids[win->cursor[1]];
        ctx->party->unit[id].cmds[which].targetGroup = group;
        ctx->party->unit[id].cmds[which].targetSlot = -1;
    } else {
        group = ctx->groups.ids[groups[win->cursor[1]]];
        ctx->party->unit[id].cmds[which].targetGroup = group;
        ctx->party->unit[id].cmds[which].targetSlot =
            ctx->groups.group[group].ids[slots[win->cursor[1]]];
    }
}

/*
================
Btl_PickPartyTarget

Aims the party member's command (cmds[1] with arg2, else cmds[0]) at the party (invented name,
R7): at every member with WINF_SELECT_ALL, else at the one of the window's second cursor
================
*/
void Btl_PickPartyTarget( menuWindow_t *win, s32 slot, s32 arg2 )
{
    btlCtx_t *ctx;
    s32 which;
    s32 id;

    id = partyList.ids[slot];
    which = arg2 != 0;
    ctx = btlCtx;
    ctx->party->unit[id].cmds[which].targetGroup = GROUP_PARTY;
    if ( win->flags & WINF_SELECT_ALL ) {
        ctx->party->unit[id].cmds[which].targetSlot = -1;
    } else {
        ctx->party->unit[id].cmds[which].targetSlot = partyList.ids[win->cursor[1]];
    }
}

/*
================
Btl_SwapOrderPlace

Swaps the orderPlace of the party member in slot with that of the first member whose orderPlace
is value (Btl_SwapShorts; invented name, R7)
================
*/
void Btl_SwapOrderPlace( s32 slot, s32 value )
{
    btlCtx_t *ctx;
    btlUnit_t *unit;
    s32 id;
    s32 i;

    ctx = btlCtx;
    id = partyList.ids[slot];
    unit = &ctx->party->unit[id];
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        if ( value == ctx->party->unit[id].orderPlace ) {
            Btl_SwapShorts( &unit->orderPlace, &ctx->party->unit[id].orderPlace );
            return;
        }
    }
}

/*
================
Btl_NextOrderPlace

Steps value by dir, wrapping within the party size, until it is the orderPlace of a party member
from slot on; value as it is when slot is the party size (invented name, R7; no caller)
================
*/
s32 Btl_NextOrderPlace( s32 slot, s32 value, s32 dir )
{
    btlCtx_t *ctx;
    s32 used[3];
    s32 n;
    s32 i;

    ctx = btlCtx;
    if ( slot == partySize ) {
        return value;
    }
    n = 0;
    for ( i = slot; i < partySize; i++, n++ ) {
        used[n] = ctx->party->unit[partyList.ids[i]].orderPlace;
    }
    for ( ;; ) {
        value += dir;
        if ( value == partySize ) {
            value = 0;
        } else if ( value < 0 ) {
            value = partySize - 1;
        }
        for ( i = 0; i < n; i++ ) {
            if ( value == used[i] ) {
                return value;
            }
        }
    }
}

/*
================
Btl_FindReadyMember

From party slot slot on, down with dir < 0 or else up, the first slot whose member can take a
command (Btl_CanTakeCmd, kind 0); -1 for none or a slot out of range (invented name, R7)
================
*/
s32 Btl_FindReadyMember( menuWindow_t *win, s32 slot, s32 dir )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    if ( slot >= 0 && slot < partySize ) {
        i = slot;
        // RULE-EXCEPTION: R14, a for or while loop walks partyList with a pointer; retail
        // indexes it each pass, which GCC 2.7 keeps only for a loop made with goto
    next:
        if ( Btl_CanTakeCmd( ctx, GROUP_PARTY, partyList.ids[i], 0 ) ) {
            return i;
        }
        if ( dir < 0 ) {
            if ( --i >= 0 ) {
                goto next;
            }
        } else if ( ++i < partySize ) {
            goto next;
        }
    }
    return -1;
}

/* ===== Stats ===== */

/*
================
func_8007F42C

flags as the second byte of a state bit array (bits 8..15): the bits of D_800C9468 (11..14:
UST_HYPER, UST_SHIELD, 13, UST_QUICK, the first four boostStates) whose value in the unit is not
negative are cleared (Btl_ClearBit); the flags left. No caller. D_800C9468 is declared as a
larger object: see the top of the unit (decision R)
================
*/
u8 func_8007F42C( btlUnit_t *unit, u8 flags )
{
    u8 bits[2];
    s32 i;

    bits[1] = flags;
    for ( i = 0; i < 4; i++ ) {
        if ( Btl_TestBit( bits, D_800C9468[i] ) && unit->stateValues[D_800C9468[i]] >= 0 ) {
            Btl_ClearBit( unit, bits, D_800C9468[i] );
        }
    }
    return bits[1];
}

/*
================
Btl_PickConfusedSpot

For a unit whose attack goes astray (flag 0x2: btl_party sets it under UST_CONFUSION): the move goes
to one of the eight confusedSpots at random, mirrored in vz for a party unit (invented name, R7)
================
*/
void Btl_PickConfusedSpot( btlCtx_t *ctx, btlUnit_t *unit, btlMove_t *move )
{
    if ( unit->flags & 0x2 ) {
        move->pos = confusedSpots[rand() % 8];
        if ( unit->chr != NULL ) {
            move->pos.vz = -move->pos.vz;
        }
    }
}

/*
================
Btl_LoadMonsterStats

Copies the six stats of the unit's monster kind (def) into its baseStats; its STAT_LUCK becomes
2 (invented name, R7)
================
*/
void Btl_LoadMonsterStats( btlUnit_t *unit )
{
    unit->baseStats[STAT_ATTACK] = unit->def->attack;
    unit->baseStats[STAT_SORCERY] = unit->def->sorcery;
    unit->baseStats[STAT_DEFENCE] = unit->def->defence;
    unit->baseStats[STAT_RESPONSE] = unit->def->response;
    unit->baseStats[STAT_PARRY] = unit->def->parry;
    unit->baseStats[STAT_RESISTANCE] = unit->def->resistance;
    unit->baseStats[STAT_LUCK] = 2;
}

/*
================
Btl_SetupStats

Sets up the unit's stats by mode (invented name, R7): 0 fills baseStats and stats (a party unit
from its character through Game_CalcStats and statTotals[0], a monster from its def), 1 does
mode 0 and then Btl_ApplyStateStats, 2 clears stats
================
*/
void Btl_SetupStats( btlUnit_t *unit, s32 mode )
{
    s32 i;

    if ( unit->chr != NULL ) {
        switch ( mode ) {
        case 0:
            Btl_SetupStats( unit, 2 );
            Game_CalcStats( unit->chr, -1, -1 );
            for ( i = 0; i < 9; i++ ) {
                unit->stats[i] = unit->baseStats[i] = statTotals[0][i];
            }
            break;
        case 2:
            memset( unit->stats, 0, sizeof( unit->stats ) );
            break;
        case 1:
            Btl_SetupStats( unit, 0 );
            Btl_ApplyStateStats( unit );
            break;
        }
    } else {
        switch ( mode ) {
        case 0:
            Btl_SetupStats( unit, 2 );
            Btl_LoadMonsterStats( unit );
            for ( i = 0; i < 9; i++ ) {
                unit->stats[i] = unit->baseStats[i];
            }
            break;
        case 2:
            memset( unit->stats, 0, sizeof( unit->stats ) );
            break;
        case 1:
            Btl_SetupStats( unit, 0 );
            Btl_ApplyStateStats( unit );
            break;
        }
    }
}

/*
================
Btl_ApplyStateStats

Applies the unit's states to the stats in use (invented name, R7), each through Btl_AddPercent
within 9990 (990 for STAT_PARRY): the boostStates by their values (Jack under FORCE_SONIC_VISION
gets the sonicVisionBoosts on top, also without the state), UST_RAGE to attack, sorcery and
response, UST_AIR_SCREEN adds to parry, UST_FLASH clears it, UST_BANISH quarters five stats,
state 0x22 and UST_PROTECTOR double defence (UST_PROTECTOR also resistance and parry); a
CMD_DEFEND adds 50 percent to defence, resistance and parry
================
*/
void Btl_ApplyStateStats( btlUnit_t *unit )
{
    s32 n;
    s32 i;

    for ( i = 0; i < 5; i++ ) {
        if ( Btl_TestBit( unit->stateBits, boostStates[i] ) ) {
            n = unit->stateValues[boostStates[i]];
            if ( unit->slot == CHAR_JACK && unit->force == FORCE_SONIC_VISION ) {
                n += sonicVisionBoosts[i];
            }
            Btl_AddPercent( &unit->stats[boostStats[i]], n, 9990 );
        } else if ( unit->slot == CHAR_JACK && unit->force == FORCE_SONIC_VISION ) {
            Btl_AddPercent( &unit->stats[boostStats[i]], sonicVisionBoosts[i], 9990 );
        }
    }
    if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
        Btl_AddPercent( &unit->stats[STAT_ATTACK], unit->stateValues[UST_RAGE], 9990 );
        Btl_AddPercent( &unit->stats[STAT_SORCERY], unit->stateValues[UST_RAGE], 9990 );
        Btl_AddPercent( &unit->stats[STAT_RESPONSE], unit->stateValues[UST_RAGE], 9990 );
    }
    if ( Btl_TestBit( unit->stateBits, UST_AIR_SCREEN ) ) {
        unit->stats[STAT_PARRY] += unit->stateValues[UST_AIR_SCREEN];
        if ( unit->stats[STAT_PARRY] > 990 ) {
            unit->stats[STAT_PARRY] = 990;
        }
    }
    if ( Btl_TestBit( unit->stateBits, UST_FLASH ) ) {
        unit->stats[STAT_PARRY] = 0;
    }
    if ( Btl_TestBit( unit->stateBits, UST_BANISH ) ) {
        unit->stats[STAT_ATTACK] /= 4;
        unit->stats[STAT_DEFENCE] /= 4;
        unit->stats[STAT_SORCERY] /= 4;
        unit->stats[STAT_RESPONSE] /= 4;
        unit->stats[STAT_RESISTANCE] /= 4;
    }
    if ( Btl_TestBit( unit->stateBits, 0x22 ) ) {
        Btl_AddPercent( &unit->stats[STAT_DEFENCE], 100, 9990 );
    }
    if ( Btl_TestBit( unit->stateBits, UST_PROTECTOR ) ) {
        Btl_AddPercent( &unit->stats[STAT_DEFENCE], 100, 9990 );
        Btl_AddPercent( &unit->stats[STAT_RESISTANCE], 100, 9990 );
        Btl_AddPercent( &unit->stats[STAT_PARRY], 100, 990 );
        return;
    }
    // a loop over the first command alone (retail keeps it)
    for ( i = 0; i < 1; i++ ) {
        if ( ( unit->cmds[i].kind & 0xF ) == CMD_DEFEND ) {
            Btl_AddPercent( &unit->stats[STAT_DEFENCE], 50, 9990 );
            Btl_AddPercent( &unit->stats[STAT_RESISTANCE], 50, 9990 );
            Btl_AddPercent( &unit->stats[STAT_PARRY], 50, 990 );
        }
    }
}

/*
================
Btl_RefreshUnits

Runs Btl_SetupStats and Btl_SetupElements with flag on every party unit (and Btl_ResetAbilities)
and on every unit of the monster groups in use (invented name, R7)
================
*/
void Btl_RefreshUnits( s32 flag )
{
    btlCtx_t *ctx;
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 id;             // the unit's index in its group's unit, in both loops
    s32 i;
    s32 j;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        id = partyList.ids[i];
        unit = &ctx->party->unit[id];
        Btl_SetupStats( unit, flag );
        Btl_SetupElements( unit, flag );
        Btl_ResetAbilities( unit, flag );
    }
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < group->count; j++ ) {
            id = group->ids[j];
            unit = &group->unit[id];
            Btl_SetupStats( unit, flag );
            Btl_SetupElements( unit, flag );
        }
    }
}

/*
================
Btl_ApplyTurnStates

The party's states as a turn starts (Btl_StateTurn; invented name, R7): UST_RAGE (not under
UST_DISEASE) and ABIL_REGEN_HP each restore a tenth of the character's maxHp (UST_RAGE's value
grows by 10, to 10000); ABIL_REGEN_MP gives one mp up to maxMp; UST_POISON takes 10 percent (not
below 1) with the screen flash. Each change is shown (Btl_ShowNum); the battle's state value 5
is cleared without BST_GELLA_COIN
================
*/
void Btl_ApplyTurnStates( void )
{
    btlCtx_t *ctx;
    btlUnit_t *unit;
    s32 before;
    s32 gain;
    s32 id;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        gain = 0;
        id = partyList.ids[i];
        unit = &ctx->party->unit[id];
        if ( Btl_TestBit( unit->stateBits, UST_RAGE ) ) {
            if ( !Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
                before = unit->hp;
                unit->chr->hp += unit->chr->maxHp / 10;
                if ( unit->chr->hp > unit->chr->maxHp ) {
                    unit->chr->hp = unit->chr->maxHp;
                }
                Btl_LoadHp( unit );
                gain = unit->hp - before;
            }
            unit->stateValues[UST_RAGE] += 10;
            if ( unit->stateValues[UST_RAGE] > 10000 ) {
                unit->stateValues[UST_RAGE] = 10000;
            }
        }
        if ( unit->hp != 0 ) {
            if ( Btl_TestBit( unit->abilities, ABIL_REGEN_HP )
                 && !Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
                before = unit->hp;
                unit->chr->hp += unit->chr->maxHp / 10;
                if ( unit->chr->hp > unit->chr->maxHp ) {
                    unit->chr->hp = unit->chr->maxHp;
                }
                Btl_LoadHp( unit );
                gain += unit->hp - before;
            }
            if ( gain != 0 ) {
                unit->hitAmount = gain;
                Btl_ShowNum( BTLNUM_HEAL, GROUP_PARTY, id );
                unit->hitAmount = 0;
            }
            if ( Btl_TestBit( unit->abilities, ABIL_REGEN_MP ) && unit->mp < unit->maxMp ) {
                unit->mp++;
                Btl_SaveMp( unit );
                unit->hitAmount = 1;
                Btl_ShowNum( BTLNUM_HEAL, GROUP_PARTY, id );
                unit->hitAmount = 0;
            }
        }
        if ( Btl_TestBit( unit->stateBits, UST_POISON ) ) {
            before = unit->hp;
            Btl_AddPercent( &unit->chr->hp, -10, unit->chr->maxHp );
            if ( unit->chr->hp <= 0 ) {
                unit->chr->hp = 1;
            }
            Btl_LoadHp( unit );
            unit->hitAmount = before - unit->hp;
            if ( unit->hitAmount != 0 ) {
                Gfx_SetFade( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                Btl_ShowNum( BTLNUM_DAMAGE, GROUP_PARTY, id );
                unit->hitAmount = 0;
            }
        }
    }
    if ( !Btl_TestBit( ctx->states.bits, BST_GELLA_COIN ) ) {
        ctx->states.values[5] = 0;
    }
}

/* ===== States and elements ===== */

/*
================
Btl_ResistsState

Whether the unit is closed to state mode (0..9; invented name, R7): any mode under
UST_LOCK_STATE; with ABIL_NO_AILMENTS modes 2, 3, 4, 8 and 9; else mode's own bit of abilities
for modes below 8, ability 0x1A for 8 and ABIL_NO_FATAL for 9
================
*/
s32 Btl_ResistsState( btlUnit_t *unit, s32 mode )
{
    if ( Btl_TestBit( unit->stateBits, UST_LOCK_STATE ) ) {
        if ( mode == 0 || mode == 1 || mode == 2 || mode == 3 || mode == 4 || mode == 5
             || mode == 6 || mode == 7 || mode == 8 || mode == 9 ) {
            return 1;
        }
    }
    if ( Btl_TestBit( unit->abilities, ABIL_NO_AILMENTS ) ) {
        if ( mode == 8 || mode == 3 || mode == 4 || mode == 2 || mode == 9 ) {
            return 1;
        }
    }
    if ( mode < 8 && Btl_TestBit( unit->abilities, mode ) ) {
        return 1;
    }
    if ( mode == 8 && Btl_TestBit( unit->abilities, ABIL_NO_SLEEP ) ) {
        return 1;
    }
    if ( mode == 9 && Btl_TestBit( unit->abilities, ABIL_NO_FATAL ) ) {
        return 1;
    }
    return 0;
}

/*
================
Btl_LoadElements

Ors into the unit's attackElements..nullElements those of a party unit's equipment (use.byte[1] and
weakElements..nullElements of each itemDefs entry), or else of its monster kind (attackElements..;
invented name, R7)
================
*/
void Btl_LoadElements( btlUnit_t *unit )
{
    s32 id;
    s32 i;

    if ( unit->chr != NULL ) {
        for ( i = 0; i < 5; i++ ) {
            id = unit->chr->equip[i];
            if ( id >= 0 ) {
                unit->attackElements |= itemDefs[id].use.byte[1];
                unit->weakElements |= itemDefs[id].weakElements;
                unit->resistElements |= itemDefs[id].resistElements;
                unit->absorbElements |= itemDefs[id].absorbElements;
                unit->nullElements |= itemDefs[id].nullElements;
            }
        }
    } else {
        // the loop of the equipment case, kept around one record: each pass ors the same bytes
        for ( i = 0; i < 5; i++ ) {
            unit->attackElements |= unit->def->attackElements;
            unit->weakElements |= unit->def->weakElements;
            unit->resistElements |= unit->def->resistElements;
            unit->absorbElements |= unit->def->absorbElements;
            unit->nullElements |= unit->def->nullElements;
        }
    }
}

/*
================
Btl_ElementFactor

The unit's answer to the elements of hitElements (invented name, R7), by weakElements ..
absorbElements, each with Btl_GainForce (kinds 14, 13, 11, 12) and a white or green flash for
weakElements and absorbElements: the factor in sixteenths, 0x10 for none or that of the last one
met: 0x20, 8, 0 or -0x10
================
*/
s32 Btl_ElementFactor( btlUnit_t *unit )
{
    s32 n;

    n = 0x10;
    if ( unit->hitElements & unit->weakElements ) {
        Gfx_SetFade( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
        Btl_GainForce( unit, 14 );
        n = 0x20;
    }
    if ( unit->hitElements & unit->resistElements ) {
        Btl_GainForce( unit, 13 );
        n = 8;
    }
    if ( unit->hitElements & unit->nullElements ) {
        Btl_GainForce( unit, 11 );
        n = 0;
    }
    if ( unit->hitElements & unit->absorbElements ) {
        Gfx_SetFade( 0, 0xFF, 0, 0, 0, 0, 1, -8 );
        Btl_GainForce( unit, 12 );
        n = -0x10;
    }
    return n;
}

/*
================
Btl_SetupElements

By mode (invented name, R7): 0 clears attackElements..nullElements and loads them
(Btl_LoadElements), 1 runs mode 0 and Btl_ApplyStateElements, 7 gives Btl_ElementFactor's
result; 0 otherwise. The same for party units and monsters
================
*/
s32 Btl_SetupElements( btlUnit_t *unit, s32 mode )
{
    s32 result;

    result = 0;
    // the two branches are the same in retail too (its code jumps from one into the other)
    if ( unit->chr != NULL ) {
        switch ( mode ) {
        case 0:
            unit->nullElements = 0;
            unit->absorbElements = 0;
            unit->resistElements = 0;
            unit->weakElements = 0;
            unit->attackElements = 0;
            Btl_LoadElements( unit );
            break;
        case 1:
            Btl_SetupElements( unit, 0 );
            Btl_ApplyStateElements( unit );
            break;
        case 7:
            result = Btl_ElementFactor( unit );
            break;
        }
    } else {
        switch ( mode ) {
        case 0:
            unit->nullElements = 0;
            unit->absorbElements = 0;
            unit->resistElements = 0;
            unit->weakElements = 0;
            unit->attackElements = 0;
            Btl_LoadElements( unit );
            break;
        case 1:
            Btl_SetupElements( unit, 0 );
            Btl_ApplyStateElements( unit );
            break;
        case 7:
            result = Btl_ElementFactor( unit );
            break;
        }
    }
    return result;
}

/*
================
Btl_ApplyStateElements

Sets the unit's elements from its states (invented name, R7): UST_DARK_BLOW makes attackElements
2, UST_LIGHT_BLOW 4, UST_ERASER clears all five; for a party unit, the battle's state 1 adds the
low byte of its value to resistElements, and states 0x2E and 0x2F set resistElements and
nullElements to 0xFF
================
*/
s32 Btl_ApplyStateElements( btlUnit_t *unit )
{
    btlCtx_t *ctx;
    u8 *bits;

    ctx = btlCtx;
    bits = ctx->states.bits;
    if ( Btl_TestBit( unit->stateBits, UST_DARK_BLOW ) ) {
        unit->attackElements = 2;
    }
    if ( Btl_TestBit( unit->stateBits, UST_LIGHT_BLOW ) ) {
        unit->attackElements = 4;
    }
    if ( Btl_TestBit( unit->stateBits, UST_ERASER ) ) {
        unit->nullElements = 0;
        unit->absorbElements = 0;
        unit->resistElements = 0;
        unit->weakElements = 0;
        unit->attackElements = 0;
    }
    if ( unit->chr != NULL ) {
        if ( Btl_TestBit( bits, 1 ) ) {
            unit->resistElements |= ctx->states.values[1];
        }
        if ( Btl_TestBit( unit->stateBits, 0x2E ) ) {
            unit->resistElements = 0xFF;
        }
        if ( Btl_TestBit( unit->stateBits, 0x2F ) ) {
            unit->nullElements = 0xFF;
        }
    }
    // R36: no return; it falls off the end, as retail (which keeps $v0 live to the exit)
}

/*
================
Btl_AddPercent

Adds percent percent to *value (100 + percent of it), kept within 0..max (invented name, R7)
================
*/
void Btl_AddPercent( s16 *value, s16 percent, s32 max )
{
    s32 n;

    n = *value;
    n = n * ( percent + 100 ) / 100;
    if ( n > max ) {
        n = max;
    }
    if ( n < 0 ) {
        n = 0;
    }
    *value = n;
}

/* ===== State timers ===== */

/*
================
Btl_StepUnitStates

Steps the timer of each of the unit's timedStates (Btl_StepUnitState), then Btl_SetStateTint
(invented name, R7)
================
*/
void Btl_StepUnitStates( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 i;

    for ( i = 0; timedStates[i] >= 0; i++ ) {
        if ( Btl_TestBit( unit->stateBits, timedStates[i] ) ) {
            Btl_StepUnitState( unit, timedStates[i] );
        }
    }
    Btl_SetStateTint( ctx, unit );
}

/*
================
Btl_StepBattleStates

Steps the timer of each of the battle's timedBattleStates that the state record has
(Btl_StepBattleState; invented name, R7)
================
*/
void Btl_StepBattleStates( btlStates_t *state )
{
    s32 i;

    for ( i = 0; timedBattleStates[i] >= 0; i++ ) {
        if ( Btl_TestBit( state->bits, timedBattleStates[i] ) ) {
            Btl_StepBattleState( state, timedBattleStates[i] );
        }
    }
}

/*
================
Btl_StepUnitState

Steps the timer of the unit's state bit (invented name, R7): counter 100 keeps it; a negative
counter turns into its complement; else the state ends at a chance of stateEndChances[counter]
in 0x200 (counter and value cleared, Btl_SetStateTint for a party unit; UST_PRISON also resets
the model's scale to the unit's, half of it in y under UST_BANISH), or the counter counts down
================
*/
void Btl_StepUnitState( btlUnit_t *unit, s32 bit )
{
    btlObj_t *obj;
    s32 n;

    n = unit->stateTimers[bit];
    if ( n == 100 ) {
        return;
    }
    if ( n < 0 ) {
        unit->stateTimers[bit] = ~n;
    } else if ( Btl_Chance( 0x200, stateEndChances[n] ) ) {
        Btl_ClearBit( unit, unit->stateBits, bit );
        unit->stateTimers[bit] = 0;
        unit->stateValues[bit] = 0;
        if ( unit->chr != NULL ) {
            Btl_SetStateTint( btlCtx, unit );
        }
        if ( bit == UST_PRISON ) {
            obj = &btlObjs[unit->objId];
            obj->view.scale.vx = obj->view.scale.vy = obj->view.scale.vz = unit->scale;
            if ( Btl_TestBit( unit->stateBits, UST_BANISH ) ) {
                obj->view.scale.vy = unit->scale / 2;
            }
        }
    } else {
        unit->stateTimers[bit]--;
    }
}

/*
================
Btl_StepBattleState

Steps the timer of the battle's state bit (invented name, R7): a negative counter turns into its
complement; else the state ends at a chance of stateEndChances[counter] in 0x200 (bit, counter
and value cleared), or the counter counts down
================
*/
void Btl_StepBattleState( btlStates_t *state, s32 bit )
{
    s32 n;

    n = state->timers[bit];
    if ( n < 0 ) {
        state->timers[bit] = ~n;
    } else if ( Btl_Chance( 0x200, stateEndChances[n] ) ) {
        Btl_ClearBit( NULL, state->bits, bit );
        state->timers[bit] = 0;
        state->values[bit] = 0;
    } else {
        state->timers[bit]--;
    }
}

/*
================
Btl_StepAllStates

Steps the state timers of every unit (UNITS_STEP_STATES) and of the battle
(Btl_StepBattleStates; invented name, R7)
================
*/
void Btl_StepAllStates( void )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Btl_ForEachUnit( ctx, UNITS_STEP_STATES );
    Btl_StepBattleStates( &ctx->states );
}

/*
================
Btl_EndHide

Ends the unit's UST_HIDE (its counter and value cleared) and shows its model again (flag 0x2:
OBJF_HIDDEN), then Btl_SetupStats of mode 1 and Btl_SetStateTint (invented name, R7)
================
*/
void Btl_EndHide( btlUnit_t *unit, btlObj_t *obj )
{
    Btl_ClearBit( unit, unit->stateBits, UST_HIDE );
    unit->stateTimers[UST_HIDE] = 0;
    unit->stateValues[UST_HIDE] = 0;
    obj->flags &= ~0x2;
    Btl_SetupStats( unit, 1 );
    Btl_SetStateTint( btlCtx, unit );
}

/*
================
Btl_WakeUp

Ends the unit's UST_SLEEP with its counter and value (invented name, R7)
================
*/
void Btl_WakeUp( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearBit( unit, unit->stateBits, UST_SLEEP );
    unit->stateTimers[UST_SLEEP] = 0;
    unit->stateValues[UST_SLEEP] = 0;
}

/* ===== The Force gauge ===== */

/*
================
Btl_GainForce

Raises the unit's Force gauge by forceGains[kind] (GAUGE_GAIN through forceGain; invented name,
R7). The kinds by their callers: 0 a CMD_ATTACK starts, 1 a failed escape, 2 an attack done
(Btl_PartyAttack), 3 an item used, 4 a skill run, 5 a hit taken, 7 a dodge, 8 a new turn
(Btl_ReadyParty) and a critical hit, 11..14 a null, absorbed, resisted or weak element
(Btl_ElementFactor)
================
*/
void Btl_GainForce( btlUnit_t *unit, s32 kind )
{
    forceGain = forceGains[kind];
    Btl_UpdateGauge( unit, GAUGE_GAIN );
}

/*
================
Btl_UpdateGauge

The unit's Force gauge (0..100) and its forceLevel (0..4, one per 25) by kind (GAUGE_*; invented
name, R7): GAUGE_LOAD from the party slot's gameState.forces gauge, GAUGE_RESET from 0,
GAUGE_CLEAR_FORCE clears force and forceCost, GAUGE_PAY takes forceCost off (a unit without a
def), GAUGE_LEVEL sets the level (and returns the gauge), GAUGE_GAIN adds forceGain (double for
a CMD_DEFEND or with ABIL_FORCE_UP) to a party unit that is not out (UST_DOWN and state 0xF) and
returns it; a new level shows the status panel, level 4 also tests UST_HIDE, clears the states
of Btl_ClearStates 8 and starts the unit's effect
================
*/
s32 Btl_UpdateGauge( btlUnit_t *unit, s32 kind )
{
    btlCtx_t *ctx;
    s32 n;
    s32 level;

    n = 0;
    ctx = btlCtx;
    switch ( kind ) {
    case GAUGE_LOAD:
        unit->gauge = gameState.forces[unit->slot].gauge;
        Btl_UpdateGauge( unit, GAUGE_CLEAR_FORCE );
        Btl_UpdateGauge( unit, GAUGE_LEVEL );
        break;
    case GAUGE_CLEAR_FORCE:
        unit->force = 0;
        unit->forceCost = 0;
        break;
    case GAUGE_LEVEL:
        n = unit->gauge;
        unit->forceLevel = 0;
        if ( n >= 25 ) {
            unit->forceLevel = 1;
        }
        if ( n >= 50 ) {
            unit->forceLevel++;
        }
        if ( n >= 75 ) {
            unit->forceLevel++;
        }
        if ( n >= 100 ) {
            unit->forceLevel++;
        }
        break;
    case GAUGE_PAY:
        if ( unit->def == NULL ) {
            unit->gauge -= unit->forceCost;
            unit->forceCost = 0;
            Btl_UpdateGauge( unit, GAUGE_LEVEL );
        }
        break;
    case GAUGE_GAIN:
        if ( unit->group != GROUP_PARTY ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, UST_DOWN ) && Btl_TestBit( unit->stateBits, 0xF ) ) {
            break;
        }
        n = forceGain;
#ifdef PORT
        // PORT: a unit without a command yet: the console reads address 0, which is no CMD_DEFEND
        if ( ( unit->cmd != NULL && unit->cmd->kind == CMD_DEFEND )
             || Btl_TestBit( unit->abilities, ABIL_FORCE_UP ) ) {
#else
        if ( unit->cmd->kind == CMD_DEFEND || Btl_TestBit( unit->abilities, ABIL_FORCE_UP ) ) {
#endif
            n *= 2;
        }
        unit->gauge += n;
        if ( unit->gauge > 100 ) {
            unit->gauge = 100;
        }
        if ( unit->gauge < 0 ) {
            unit->gauge = 0;
        }
        level = unit->forceLevel;
        Btl_UpdateGauge( unit, GAUGE_LEVEL );
        if ( level < unit->forceLevel ) {
            Btl_ShowStatusPanel( unit->slot, 1 );
            if ( unit->forceLevel == 4 ) {
                // the test's result is dropped (as retail; setting the bit would be
                // Btl_SetBit)
                Btl_TestBit( unit->stateBits, UST_HIDE );
                Btl_ClearStates( unit, 8 );
                unit->chr->states = 0;
                Btl_StartUnitEffect( ctx, unit );
                Btl_SetStateTint( ctx, unit );
            }
        }
        break;
    case GAUGE_RESET:
        unit->gauge = 0;
        Btl_UpdateGauge( unit, GAUGE_CLEAR_FORCE );
        Btl_UpdateGauge( unit, GAUGE_LEVEL );
        break;
    }
    return n;
}

/*
================
Game_InitForces

Sets every party slot's Force record (gameState.forces) from the two bytes of startForce, which
fld_player loads with a new game (invented name, R7)
================
*/
void Game_InitForces( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        gameState.forces[i].known = startForce[0];
        gameState.forces[i].gauge = startForce[1];
    }
}

/* ===== Hits taken ===== */

/*
================
Btl_StartTakeHit

Puts the unit in UNITH_TAKE_HIT (step 0) (invented name, R7), unless it dodges (UNITH_DODGE) or
is down (UST_DOWN), or for a HITF_SPELL hit is under UST_SUCTION or has ABIL_ABSORB_MAGIC. The
hitter is nextHitByGroup, nextHitBySlot with HITF_BY_NEXT, else the context's group and slot.
HITF_DAMAGE counts the hit and clears hitAmount and flag 0x8, which it sets without; HITF_FLINCH
sets flag 0x100, which it clears without
================
*/
s32 Btl_StartTakeHit( btlCtx_t *ctx, btlUnit_t *unit, s32 flags )
{
    if ( unit->handler != UNITH_DODGE && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
        if ( !( flags & HITF_SPELL )
             || ( !Btl_TestBit( unit->stateBits, UST_SUCTION )
                  && !Btl_TestBit( unit->abilities, ABIL_ABSORB_MAGIC ) ) ) {
            unit->handler = UNITH_TAKE_HIT;
            unit->step = 0;
            if ( flags & HITF_BY_NEXT ) {
                unit->hitByGroup = nextHitByGroup;
                unit->hitBySlot = nextHitBySlot;
            } else {
                unit->hitByGroup = ctx->group;
                unit->hitBySlot = ctx->slot;
            }
            if ( flags & HITF_DAMAGE ) {
                unit->hits++;
                unit->hitAmount = 0;
                unit->flags &= ~0x8;
            } else {
                unit->flags |= 0x8;
            }
            if ( flags & HITF_FLINCH ) {
                unit->flags |= 0x100;
            } else {
                unit->flags &= ~0x100;
            }
        }
    }
    // R36: no return value; it falls off the end, as retail (an implicit int definition)
}

/*
================
Btl_StartTakeHits

Btl_StartTakeHit with flags for the unit of group and slot: every unit of the group with slot
-1, every unit of the monster groups in use with group -1 (invented name, R7)
================
*/
void Btl_StartTakeHits( btlCtx_t *ctx, s32 group, s32 slot, s32 flags )
{
    btlGroup_t *grp;
    s32 i;
    s32 j;

    if ( group == -1 ) {
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                Btl_StartTakeHit( ctx, &grp->unit[grp->ids[j]], flags );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        for ( j = 0; j < grp->count; j++ ) {
            Btl_StartTakeHit( ctx, &grp->unit[grp->ids[j]], flags );
        }
    } else {
        Btl_StartTakeHit( ctx, &ctx->groups.group[group].unit[slot], flags );
    }
}

/*
================
Btl_SpellHitTargets

Btl_StartTakeHits of a spell's hit with damage and the hit animation (invented name, R7)
================
*/
void Btl_SpellHitTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, HITF_FLINCH | HITF_SPELL | HITF_DAMAGE );
}

/*
================
Btl_SpellHitTargetsStill

Btl_StartTakeHits of a spell's hit with damage, without the hit animation (invented name, R7)
================
*/
void Btl_SpellHitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, HITF_SPELL | HITF_DAMAGE );
}

/*
================
Btl_HitTargets

Btl_StartTakeHits of a hit with damage and the hit animation (invented name, R7)
================
*/
void Btl_HitTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, HITF_FLINCH | HITF_DAMAGE );
}

/*
================
Btl_HitTargetsStill

Btl_StartTakeHits of a hit with damage, without the hit animation (invented name, R7)
================
*/
void Btl_HitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, HITF_DAMAGE );
}

/*
================
Btl_FlinchTargets

Btl_StartTakeHits of a hit without damage, with the hit animation (invented name, R7)
================
*/
void Btl_FlinchTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, HITF_FLINCH );
}

/*
================
Btl_FlinchTargetsBy

Btl_FlinchTargets with other as the hitter: its group and slot go through nextHitByGroup,
nextHitBySlot (HITF_BY_NEXT; invented name, R7)
================
*/
void Btl_FlinchTargetsBy( btlCtx_t *ctx, s32 group, s32 slot, btlUnit_t *other )
{
    s32 a;
    s32 b;

    a = other->group;
    b = other->slot;
    nextHitByGroup = a;
    nextHitBySlot = b;
    Btl_StartTakeHits( ctx, group, slot, HITF_FLINCH | HITF_BY_NEXT );
}

/*
================
Btl_TakeDamage

Takes the hitAmount of the unit of group and slot (when not negative) off unit's hp, not below 0
(invented name, R7); at 0 the unit is down: UST_DOWN, GAUGE_RESET, no defends, its model loses
flag 0x2 and Btl_SetStateTint runs: 1, else 0
================
*/
s32 Btl_TakeDamage( btlCtx_t *ctx, btlUnit_t *unit, s32 group, s32 slot )
{
    btlUnit_t *src;
    s32 damage;
    s32 left;

    src = &ctx->groups.group[group].unit[slot];
    damage = src->hitAmount;
    if ( damage >= 0 ) {
        left = unit->hp - damage;
        unit->hp = left;
        if ( left <= 0 ) {
            unit->hp = 0;
        }
        Btl_SaveHp( unit );
    }
    if ( damage < 0 || left > 0 ) {
        return 0;
    }
    Btl_SetBit( unit, unit->stateBits, UST_DOWN );
    Btl_UpdateGauge( unit, GAUGE_RESET );
    unit->defends = 0;
    Btl_GetUnitObj( unit )->flags &= ~0x2;
    Btl_SetStateTint( ctx, unit );
    return 1;
}

/* ===== Every unit ===== */

/*
================
Btl_ForEachUnit

Runs step mode (UNITS_*) over every unit: the party first (in partyList order), then the units
of the monster groups in use (invented name, R7). Returns what some modes count: UNITS_BUSY the
handlers in use, UNITS_COUNT_HELPLESS the monsters under UST_SLEEP or UST_NULLIFY,
UNITS_STEP_PARTY the party's moves still going, UNITS_STEP_MONSTERS the monsters',
UNITS_COUNT_BOSSES the monsters with flag 0x8000 of their def. UNITS_RUN notes in
secondCmdMember a party unit whose Force 4 ran its second command
================
*/
s32 Btl_ForEachUnit( btlCtx_t *ctx, s32 mode )
{
    btlObj_t *obj;
    btlUnit_t *unit;
    btlGroup_t *grp;
    s32 handler;
    s32 group;
    s32 count;
    s32 slot;
    s32 i;
    s32 j;
    s32 n;

    count = 0;
    for ( i = 0; i < partySize; i++ ) {
        slot = partyList.ids[i];
        unit = &ctx->party->unit[slot];
        ctx->slot = slot;
        obj = &btlObjs[unit->objId];
        switch ( mode ) {
        case UNITS_RUN:
            handler = unit->handler;
            Btl_RunPartyHandler( handler, ctx, unit );
            if ( handler != unit->handler && unit->step == 0 && unit->handler == 0
                 && unit->force == 4 && unit->cmd == &unit->cmds[1] ) {
                secondCmdMember = slot + 1;
            }
            break;
        case UNITS_BUSY:
            count += unit->handler;
            break;
        case UNITS_CLEAR_CMDS:
            Btl_ClearCmds( 0, GROUP_PARTY, slot );
            break;
        case UNITS_CANCEL_FORCE:
            Btl_CancelForce( 0, GROUP_PARTY, slot );
            break;
        case UNITS_CLEAR_FLAGS:
            unit->flags &= 0x4000;
            break;
        case UNITS_STEP_STATES:
            Btl_StepUnitStates( ctx, unit );
            break;
        case UNITS_STEP_PARTY:
            count = Btl_StepMove( &unit->move );
            break;
        case UNITS_COME_BACK:
            unit->flags |= 0x200;
            if ( Btl_IsStanding( unit ) ) {
                Gfx_TurnView( &obj->view, 0, 0x800, 0 );
                Btl_PlayAnim( ctx, unit->objId, 0, 4 );
            } else {
                Btl_PlayAnim( ctx, unit->objId, 4, 4 );
            }
            break;
        case UNITS_TURN_ROUND:
            if ( Btl_IsStanding( unit ) ) {
                Gfx_TurnView( &obj->view, 0, 0x800, 0 );
            }
            break;
        case UNITS_ANIM_FLAG:
            obj->anim.flags &= ~0x8;
            break;
        case UNITS_AUTO_CMDS:
            if ( Btl_IsStanding( unit ) && unit->chr->autoBattle != 0
                 && !( unit->flags & 0x200 ) ) {
                Btl_AutoTurn( ctx, unit );
            }
            break;
        case UNITS_MARK_DOWN:
            if ( Btl_IsStanding( unit ) ) {
                unit->flags &= ~0x200;
            } else {
                unit->flags |= 0x200;
            }
            break;
        case UNITS_COUNT_BOSSES:
            break;
        }
    }
    n = 0;
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = ctx->groups.ids[i];
        grp = &ctx->groups.group[group];
        ctx->group = group;
        for ( j = 0; j < grp->count; j++, n++ ) {
            slot = grp->ids[j];
            unit = &grp->unit[slot];
            ctx->slot = slot;
            obj = &btlObjs[unit->objId];
            switch ( mode ) {
            case UNITS_RUN:
                Btl_RunMonsterHandler( unit->handler, ctx, unit );
                break;
            case UNITS_BUSY:
                count += unit->handler;
                break;
            case UNITS_CLEAR_CMDS:
                Btl_ClearCmds( 0, group, slot );
                break;
            case UNITS_CANCEL_FORCE:
                Btl_CancelForce( 0, group, slot );
                break;
            case UNITS_CLEAR_FLAGS:
                unit->flags &= 0x4000;
                break;
            case UNITS_STEP_STATES:
                Btl_StepUnitStates( ctx, unit );
                break;
            case UNITS_COUNT_HELPLESS:
                if ( Btl_TestBit( unit->stateBits, UST_SLEEP )
                     || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
                    count++;
                }
                break;
            case UNITS_COME_BACK:
                Btl_SetMoveTo( &unit->move, &unit->home );
                unit->move.from = unit->move.to;
                unit->move.from.vz += 0x64000;
                unit->move.pos = unit->move.from;
                unit->move.left = -( n + 1 ) * 6;
                unit->move.frames = 16;
                unit->move.ease = 0;
            case UNITS_STEP_MONSTERS:
                if ( unit->move.left >= 0 ) {
                    count += Btl_StepMove( &unit->move );
                } else {
                    if ( ++unit->move.left == 0 ) {
                        unit->move.left = unit->move.frames;
                    }
                    count++;
                }
                break;
            case UNITS_ANIM_FLAG:
                obj->anim.flags &= ~0x8;
                break;
            case UNITS_COUNT_BOSSES:
                if ( unit->def->flags & MONF_BOSS ) {
                    count++;
                }
                break;
            }
        }
    }
    return count;
}

/* ===== Counters and spell costs ===== */

/*
================
Btl_TryCounter

Whether the unit hits back at its hitter (hitByGroup, hitBySlot; invented name, R7): never with
flag 0x1, when Btl_CanTakeCmd (kind 1) refuses the unit, or against a hitter whose command is
not CMD_ATTACK or CMD_ENEMY_ATTACK or that has flag 0x4. Else at a chance in 100 of
(stats[STAT_RESPONSE] + the level difference) / 10, counterLuckChances[stats[STAT_LUCK]],
UST_COUNTER_UP's value and forceLevelPcts[forceLevel], times 1.5 for a CMD_DEFEND
================
*/
s32 Btl_TryCounter( btlCtx_t *ctx, btlUnit_t *unit )
{
    btlUnit_t *target;
    s32 chance;

    if ( unit->flags & 0x1 ) {
        return 0;
    }
    if ( !Btl_CanTakeCmd( ctx, unit->group, unit->slot, 1 ) ) {
        return 0;
    }
    target = &ctx->groups.group[unit->hitByGroup].unit[unit->hitBySlot];
    if ( target->cmd->kind != CMD_ATTACK && target->cmd->kind != CMD_ENEMY_ATTACK ) {
        return 0;
    }
    if ( target->flags & 0x4 ) {
        return 0;
    }
    chance = ( unit->stats[STAT_RESPONSE] + ( unit->level - target->level ) ) / 10;
    chance += counterLuckChances[unit->stats[STAT_LUCK]];
    if ( Btl_TestBit( unit->stateBits, UST_COUNTER_UP ) ) {
        chance += unit->stateValues[UST_COUNTER_UP];
    }
    chance += forceLevelPcts[unit->forceLevel];
    if ( ( unit->cmd->kind & 0xF ) == CMD_DEFEND ) {
        chance = chance * 150 / 100;
    }
    return Btl_Chance( 100, chance ) != 0;
}

/*
================
Btl_PaySpell

Pays for the spell of the unit's command (spell 0x36 instead, once, under UST_RANDOMIZER;
invented name, R7): for a party unit through Game_PaySpell and Btl_LoadMp, unless it is Cecilia
under FORCE_MYSTIC; a monster takes its cost off its mp (not below 0)
================
*/
void Btl_PaySpell( btlCtx_t *ctx, btlUnit_t *unit )
{
    spellDef_t *entry;
    s32 id;

    id = unit->cmd->action;
    if ( Btl_TestBit( unit->stateBits, UST_RANDOMIZER ) ) {
        id = 0x36;
        Btl_ClearBit( unit, unit->stateBits, UST_RANDOMIZER );
    }
    entry = &spellDefs[id];
    if ( unit->group == GROUP_PARTY ) {
        if ( unit->force != FORCE_MYSTIC || unit->slot != CHAR_CECILIA ) {
            Game_PaySpell( entry );
            Btl_LoadMp( unit );
        }
    } else {
        unit->mp -= entry->cost;
        if ( unit->mp < 0 ) {
            unit->mp = 0;
        }
    }
}

/* ===== The monsters' animations ===== */

/*
================
Btl_GetMonsterAnim

The animation of the monster's command slot (its def's anims by the command's entry;
Btl_PlayAnim, btl_enemycmd; invented name, R7)
================
*/
s32 Btl_GetMonsterAnim( btlUnit_t *unit )
{
    s32 slot;

    slot = unit->cmd->entry;
    return unit->def->anims[slot];
}

/*
================
Btl_GetMonsterAnimFrames

The frame list of the monster's animation (Btl_GetMonsterAnim; invented name, R7): animations 1
and 3..5 the def's lists 0..3, NULL for the others
================
*/
u8 *Btl_GetMonsterAnimFrames( btlUnit_t *unit )
{
    s32 kind = Btl_GetMonsterAnim( unit );
    s32 lists[16] = { -1, 0, -1, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

    switch ( lists[kind] ) {
    case 0:
        return unit->def->animFrames[0];
    case 1:
        return unit->def->animFrames[1];
    case 2:
        return unit->def->animFrames[2];
    case 3:
        return unit->def->animFrames[3];
    case -1:
        return NULL;
    }
}

/*
================
Btl_GetMonsterMoveKind

How the monster moves for its animation (Btl_GetMonsterAnim; invented name, R7): a 2-bit field
of its def's moveKinds, bits 0-1 for animations 1 and 99, 2-3 for 3, 4-5 for 4, 6-7 for 5; 0 for
others. 0 moves up to the target (btl_monster's Btl_MonsterAim), 3 stays (btl_enemycmd)
================
*/
s32 Btl_GetMonsterMoveKind( btlUnit_t *unit )
{
    switch ( Btl_GetMonsterAnim( unit ) ) {
    case 1:
    case 99:
        return unit->def->moveKinds & 3;
    case 3:
        return ( unit->def->moveKinds >> 2 ) & 3;
    case 4:
        return ( unit->def->moveKinds >> 4 ) & 3;
    case 5:
        return unit->def->moveKinds >> 6;
    }
    return 0;
}

/*
================
Btl_GetMonsterCmdMoveKind

Btl_GetMonsterMoveKind, or 3 (stay) when the command's enemySkillDefs record has target kind
TARGETS_MANY (invented name, R7)
================
*/
s32 Btl_GetMonsterCmdMoveKind( btlUnit_t *unit )
{
    s32 n;

    switch ( Btl_GetMonsterAnim( unit ) ) {
    case 1:
    case 99:
        n = unit->def->moveKinds & 3;
        break;
    case 3:
        n = ( unit->def->moveKinds >> 2 ) & 3;
        break;
    case 4:
        n = ( unit->def->moveKinds >> 4 ) & 3;
        break;
    case 5:
        n = unit->def->moveKinds >> 6;
        break;
    default:
        n = 0;
        break;
    }
    if ( enemySkillDefs[unit->cmd->action].targets & TARGETS_MANY ) {
        n = 3;
    }
    return n;
}

/*
================
Btl_GetMonsterHitIndex

Which entry of Btl_GetMonsterAnimFrames' list is the frame the monster's hit lands at (invented
name, R7; btl_enemycmd's Btl_RunEnemySkill acts at the same ones): 0 for animations 3..5; else by
Btl_GetMonsterMoveKind 1 for 0, 2 for 1 or 2, 0 for 3
================
*/
s32 Btl_GetMonsterHitIndex( btlUnit_t *unit )
{
    switch ( Btl_GetMonsterAnim( unit ) ) {
    case 3:
    case 4:
    case 5:
        return 0;
    }
    switch ( Btl_GetMonsterMoveKind( unit ) ) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 2;
    case 3:
        return 0;
    }
    return 0;
}

/* ===== Spells: reflect, amount, absorb ===== */

/*
================
Btl_TryReflect

Under UST_REFLECT (cleared here) the target sends the spell back (invented name, R7): its
command becomes a CMD_SKILL in counterCmd with the acting unit's spell against the acting group
and slot, its amount (Btl_GetSpellAmount) split into entry (hundreds) and arg; the target
starts at UNITH_START with flag 0x40. Returns whether it reflected (the callers in btl_spellcmd drop
it)
================
*/
s32 Btl_TryReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    s32 n;
    s32 answered;

    answered = 0;
    if ( Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
        target->cmd = &target->counterCmd;
        target->counterCmd.kind = CMD_SKILL;
        target->cmd->action = unit->cmd->action;
        target->cmd->targetGroup = ctx->group;
        target->cmd->targetSlot = ctx->slot;
        n = Btl_GetSpellAmount( ctx, unit, 0 );
        answered = 1;
        target->cmd->entry = n / 100;
        target->cmd->arg = n % 100;
        target->step = 0;
        target->handler = UNITH_START;
        target->flags |= 0x40;
        Btl_ClearBit( target, target->stateBits, UST_REFLECT );
    }
    return answered;
}

/*
================
Btl_GetSpellAmount

The acting unit's spell amount against target (invented name, R7): with flag, a reflected spell
(the actor's flag 0x40) gives its command's entry * 100 + arg (and marks the target 0x80), and
flag 0x400 marks the target 0x800; otherwise the actor's stats[STAT_SORCERY] times the power of
its command's spellDefs entry
================
*/
s32 Btl_GetSpellAmount( btlCtx_t *ctx, btlUnit_t *target, s32 flag )
{
    btlUnit_t *unit;

    unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    if ( flag ) {
        if ( unit->flags & 0x40 ) {
            target->flags |= 0x80;
            return unit->cmd->entry * 100 + unit->cmd->arg;
        }
        if ( unit->flags & 0x400 ) {
            target->flags |= 0x800;
        }
    }
    return unit->stats[STAT_SORCERY] * spellDefs[unit->cmd->action].power;
}

/*
================
Btl_TryAbsorbMagic

Under UST_SUCTION or with ABIL_ABSORB_MAGIC the unit takes a spell in (invented name, R7):
Btl_StartAbsorbEffect on itself for UST_SUCTION, then Btl_SetObjAbsorbLight on its model; 1 when
it did, else 0 (Btl_StartTakeHit skips a HITF_SPELL hit for the same units)
================
*/
s32 Btl_TryAbsorbMagic( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 done;

    done = 0;
    if ( Btl_TestBit( unit->stateBits, UST_SUCTION )
         || Btl_TestBit( unit->abilities, ABIL_ABSORB_MAGIC ) ) {
        if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) ) {
            Btl_StartAbsorbEffect( ctx, unit, unit );
        }
        Btl_SetObjAbsorbLight( Btl_GetUnitObj( unit ) );
        done = 1;
    }
    return done;
}
