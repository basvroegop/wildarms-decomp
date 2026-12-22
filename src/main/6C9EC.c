// 6C9EC.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_800C9468_AS_ARRAY     /* decision R: see 6C9EC.h */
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


s32 nextHitByGroup;                     /* .sbss: this unit reaches them through $gp */
s32 nextHitBySlot;
s16 partySize;                      /* .sbss common */

/*
================
Btl_PrintMessage

Lays out the text in btlMessageText for the message box (the callers pass a second argument
that the body never reads)
================
*/
void Btl_PrintMessage( UnkStruct_80114CD0 *box, s32 arg1 )
{
    box->unk_28 = Menu_DrawText( btlMessageText, 0x100, 500, 31, 0, textColour | 0x340 );
}

/*
================
Btl_ShowMessage

Builds battle message id in btlMessageText for the message box D_80104C88 by the id's kind
(btlMessageKinds): the text alone, a character's or a group's name before it, names and arguments in
the message arguments of D_8010DFB8 (arg3, arg4 and by kind), or a name of D_80019E00 spliced in
================
*/
// RULE-EXCEPTION: R25, a definition without a prototype (see 6C9EC.h): the callers pass six or
// seven arguments, and retail reads arg5 as a halfword
void Btl_ShowMessage( id, group, slot, arg3, arg4, arg5 )
    s32 id;
    s32 group;
    s32 slot;
    s32 arg3;
    s32 arg4;
    u16 arg5;
{
    UnkStruct_80114CD0 *box;
    btlCtx_t *ctx;
    char            **names;
    s32             len;
    s32             n;

    box = &D_80104C88;
    names = D_800C75FC[slot];
    box->unk_0 = 1;
    box->unk_24 = 40;
    D_8010DFB8.unk_0[0].n = arg3;
    box->unk_2 = arg5;
    D_8010DFB8.unk_0[1].n = arg4;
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
        D_8010DFB8.unk_0[0].str = itemNames[slot]->name;
        strcpy( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        box->unk_3 = slot;
        box->unk_2 |= 0x4;
        break;
    case 5:
        strcpy( btlMessageText, names[arg3] + 1 );
        strcat( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        break;
    case 6:
        D_8010DFB8.unk_0[0].str = monsterNames[ctx->groups.group[group].name];
        D_8010DFB8.unk_0[1].str = charNames[slot];
        strcpy( btlMessageText, enemySkillNames[arg3] + 1 );
        Btl_PrintMessage( box, id );
        break;
    case 7:
        D_8010DFB8.unk_0[0].str = forceNames[slot * 4 + arg3];
        strcpy( btlMessageText, btlMessages[id] );
        Btl_PrintMessage( box, id );
        break;
    case 8:
        strcpy( btlMessageText, btlMessages[id] );
        len = strlen( btlMessageText );
        for ( n = 7; n > 0; n-- ) {
            if ( D_80019E00[0][arg3 + 1][n] != ' ' ) {
                break;
            }
        }
        memcpy( &btlMessageText[len], D_80019E00[0][arg3 + 1], n + 1 );
        strcpy( &btlMessageText[len + n + 1], btlMessages[id + 1] );
        Btl_PrintMessage( box, id );
        break;
    case 10:
        strcpy( btlMessageText, D_8001D7F8[arg3] + 1 );
        Btl_PrintMessage( box, id );
        break;
    case 16:
        strcpy( btlMessageText, btlMessages[id] );
        memcpy( &btlMessageText[10], D_80019E00[0][arg3], 7 );
        btlMessageText[17] = '\0';
        Btl_PrintMessage( box, id );
        break;
    }
}

/*
================
Btl_CountNums

The number of the context's unk_7120 records in use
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

Sets the sprites of number record num (obj is not read): "MISS!" in the 8 x 12 font for a
negative value, else the value's digits in the 16 x 16 font, centred by its length (> 10, > 100,
> 1000) and each a step further in unk_44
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

s32 forceGain = 0;                 /* .sdata: after the initializer of Btl_SetNumDigits's miss */
u8 secondCmdMember = 0;

/*
================
Btl_ShowNum

Takes a free number record of the context (none: nothing) for kind: 0 the turn counter
(ctx->rounds, one or two digits after a 64 x 16 word, at the settings' screen offset), 4..6 the
hitAmount of the unit of group and slot (kinds 4 and 5 without its sign) through Btl_SetNumDigits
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
    case 0:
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
    case 4:
    case 5:
    case 6:
        value = ctx->groups.group[group].unit[slot].hitAmount;
        id = ctx->groups.group[group].unit[slot].objId;
        if ( ( num->kind == 4 || num->kind == 5 ) && value < 0 ) {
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

Btl_ShowNum for kind with group and slot 0
================
*/
void func_8007E064( s32 kind )
{
    Btl_ShowNum( kind, 0, 0 );
}

/*
================
Btl_DrawTargetCursor

Draws the 16 x 16 cursor sprite (one of four frames by the frame counter) above unit record
id's screen place, in the panel's coordinates (arg3 is not read: 7EDCC passes -1, 827E4 0)
================
*/
void Btl_DrawTargetCursor( u_long *ot, menuPanel_t *panel, s32 id, s32 arg3 )
{
    btlObj_t *obj;

    obj = &btlObjs[id];
    Menu_SetDrawTarget( ot, panel );
    Menu_DrawSprt( obj->screen.xy.vx - gameSettings.screenX - panel->rect.x - 8,
                   obj->screen.xy.vy - gameSettings.screenY - panel->rect.y - 32, 16, 16,
                   ( ( D_801322B8.unk_0 * 4 ) & 0x30 ) + 0xA0, 0xA0, 0x3D0, 0x109 );
}

/*
================
Btl_ListMonsters

Lists every unit of the groups in ctx->groups.ids as a group (its place in unk_4) and a slot;
the four entries of each list start as 0xFF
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

By member (0..2): Game_IsArmUsable, Game_IsFastDrawUsable of id % 16, or Game_IsSpellUsable of id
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

By member (0..2): Game_GetArmTarget, Game_GetFastDrawTarget of id % 16, or Game_GetSpellTarget of id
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

Whether character member (1 or 2) can pay for entry index (member 1: gameState.fastDraws) or id
(member 2: Game_GetSpellDef) from its unk_8, less what its pending command of kind 3 takes (as
Btl_GetMpLeft); not while state bit 2 is set or with flags 0x30 in its unk_1. Member 0 gives
Btl_GetArmBulletsLeft( index ). The ok flag is a u8: as an int, GCC computes the sign test in its
register instead of $v0

The unmasked Btl_GetArmBulletsLeft result is settled: the call is undeclared (8CCB8.h)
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
        // RULE-EXCEPTION: R25, undeclared: retail returns the u16 result unmasked (8CCB8.h)
        return Btl_GetArmBulletsLeft( index );
    case 1:
        if ( Btl_TestBit( ctx->party->unit[member].stateBits, UST_SILENCE ) ) {
            return 0;
        }
        n = gameState.chars[member].mp;
        if ( D_800D2F08 == 2 && ( ctx->party->unit[member].cmds[1].kind & 0xF ) == 3 ) {
            n -= gameState.fastDraws[ctx->party->unit[member].cmds[1].unk_2].cost;
        }
        ok = 0;
        if ( !( gameState.chars[member].unk_1 & 0x30 ) ) {
            ok = n - gameState.fastDraws[index].cost >= 0;
        }
        return ok;
    case 2:
        if ( Btl_TestBit( ctx->party->unit[member].stateBits, UST_SILENCE ) ) {
            return 0;
        }
        n = gameState.chars[member].mp;
        if ( D_800D28BC != 0 && ( ctx->party->unit[member].cmds[1].kind & 0xF ) == 3 ) {
            n -= Game_GetSpellDef( ctx->party->unit[member].cmds[1].action )->cost;
        }
        ok = 0;
        if ( !( gameState.chars[member].unk_1 & 0x30 ) ) {
            ok = n - Game_GetSpellDef( id )->cost >= 0;
        }
        return ok;
    }
    // R36: no return for any other member; it falls off the end, as retail
}

/*
================
Btl_GetMpLeft

The mp of character 1 or 2 (id), less what the party member's pending command of kind 3
takes: for character 1 (with D_800D2F08 2) the cost of its gameState.fastDraws entry, for
character 2 (with D_800D28BC set) that of Game_GetSpellDef's entry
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
        if ( D_800D2F08 == 2 && ( ctx->party->unit[id].cmds[1].kind & 0xF ) == 3 ) {
            n -= gameState.fastDraws[ctx->party->unit[id].cmds[1].unk_2].cost;
        }
        break;
    case CHAR_CECILIA:
        n = gameState.chars[id].mp;
        if ( D_800D28BC != 0 && ( ctx->party->unit[id].cmds[1].kind & 0xF ) == 3 ) {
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

The count of entry list slot slot, less one for each command of kind 4 for its entry the party
members before the current one (menuState->unk_2) hold, when the entry is used up by use
(itemDefs flag 0x1 of unk_2); character 1's second command counts too, also for the current
member with D_800D2F08 2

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

    id = D_8010E6C0[slot];
    n = D_80104E00[slot];
    ctx = btlCtx;
    entry = Game_GetItemDef( id );
    for ( i = 0; i < menuState->slot; i++ ) {
        chr = partyList.ids[i];
        cmd = ctx->party->unit[chr].cmds;
        if ( ( cmd[0].kind & 0xF ) == 4 && id == cmd[0].action ) {
            n -= entry->unk_2.half & 1;
        }
        if ( chr == 1 && ( cmd[1].kind & 0xF ) == 4 && id == cmd[1].action ) {
            n -= entry->unk_2.half & 1;
        }
    }
    chr = partyList.ids[menuState->slot];
    if ( chr == 1 && D_800D2F08 == 2
         && ( ctx->party->unit[1].cmds[1].kind & 0xF ) == 4
         && id == ctx->party->unit[1].cmds[1].action ) {
        n -= entry->unk_2.half & 1;
    }
    return n;
}

/*
================
Btl_ListRunes

Fills the entry list with the RUNE_COUNT Guardian runes (ITEM_FIRST_RUNE on), each counted in
D_80104E00: the ones held (items with a count in itemCounts) and the ones in the EQUIP_RUNE slot of
a party member
================
*/
void Btl_ListRunes( void )
{
    s32 i;
    s32 id;

    for ( i = 0; i < RUNE_COUNT; i++ ) {
        D_8010E6C0[i] = i + ITEM_FIRST_RUNE;
        D_80104E00[i] = 0;
    }
    for ( i = 0; i < 0x100; i++ ) {
        id = gameState.items[i];
        if ( id >= ITEM_FIRST_RUNE && id < ITEM_FIRST_RUNE + RUNE_COUNT
             && gameState.itemCounts[i] ) {
            D_80104E00[id - ITEM_FIRST_RUNE]++;
        }
    }
    for ( i = 0; i < partySize; i++ ) {
        id = gameState.chars[partyList.ids[i]].equip[EQUIP_RUNE];
        if ( id >= ITEM_FIRST_RUNE && id < ITEM_FIRST_RUNE + RUNE_COUNT ) {
            D_80104E00[id - ITEM_FIRST_RUNE]++;
        }
    }
    D_800D2D5A = RUNE_COUNT;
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

/*
================
Btl_CopyPartyList

Copies the party list partyList into group 4's unk_C
================
*/
void Btl_CopyPartyList( void )
{
    memcpy( btlCtx->groups.group[GROUP_PARTY].ids, &partyList, sizeof( partyList ) );
}

/*
================
Btl_PickRun

Btl_ClearCmds( win, 4, ... ) for every party member, then the party group's unk_6 becomes 2
================
*/
void Btl_PickRun( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        Btl_ClearCmds( win, 4, partyList.ids[i] );
    }
    ctx->party->unk_6 = 2;
}

/*
================
Btl_PickFight

Btl_ClearCmds( win, 4, ... ) for every party member; the party group's unk_6 becomes 0 and
func_800689A4( ctx, 2 ) runs
================
*/
void Btl_PickFight( menuWindow_t *win )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    for ( i = 0; i < partySize; i++ ) {
        Btl_ClearCmds( win, 4, partyList.ids[i] );
    }
    ctx->party->unk_6 = 0;
    func_800689A4( ctx, 2 );
}

/*
================
Btl_PickAttack

Gives the party member in slot a command of kind 1 (+ 0x10 with which 2) in its unk_110[0],
or with which 0 in unk_110[1]
================
*/
void Btl_PickAttack( menuWindow_t *win, s32 slot, s32 which )
{
    btlCtx_t *ctx;
    s32 id;

    ctx = btlCtx;
    id = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[id].cmds[0].kind = 1;
        ctx->party->unit[id].cmds[0].action = 0;
        if ( which == 2 ) {
            ctx->party->unit[id].cmds[0].kind += 0x10;
        }
    } else {
        ctx->party->unit[id].cmds[1].kind = 1;
        ctx->party->unit[id].cmds[1].action = 0;
    }
}

/*
================
Btl_PickDefend

Gives the party member in slot a command of kind 2 (+ 0x10 with which 2) in its unk_110[0],
or with which 0 in unk_110[1]
================
*/
void Btl_PickDefend( menuWindow_t *win, s32 slot, s32 which )
{
    btlCtx_t *ctx;
    s32 id;

    ctx = btlCtx;
    id = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[id].cmds[0].kind = 2;
        ctx->party->unit[id].cmds[0].action = 0;
        if ( which == 2 ) {
            ctx->party->unit[id].cmds[0].kind += 0x10;
        }
    } else {
        ctx->party->unit[id].cmds[1].kind = 2;
        ctx->party->unit[id].cmds[1].action = 0;
    }
}

/*
================
Btl_PickSkill

Gives the party member in slot a command: kind 3 (+ 0x10 with kind 2) for id against target,
in its unk_110[1] with kind 0, else unk_110[0]
================
*/
void Btl_PickSkill( menuWindow_t *win, s32 slot, s32 id, s32 target, s32 kind )
{
    btlUnit_t *unit;
    s32 which;

    unit = &btlCtx->party->unit[partyList.ids[slot]];
    which = kind == 0;
    unit->cmds[which].kind = 3;
    unit->cmds[which].action = id;
    unit->cmds[which].unk_2 = target;
    unit->cmds[which].unk_3 = 0;
    if ( kind == 2 ) {
        unit->cmds[which].kind += 0x10;
    }
}

/*
================
func_8007EC70

Sets unk_3 of the party member's command unk_110[0] (with which) or unk_110[1] to id
================
*/
void func_8007EC70( menuWindow_t *win, s32 slot, s32 id, s32 which )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    i = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[i].cmds[0].unk_3 = id;
    } else {
        ctx->party->unit[i].cmds[1].unk_3 = id;
    }
}

/*
================
Btl_PickItem

Gives the party member in slot a command of kind 4 for id against target and group: in
unk_110[0] (+ 0x10 with which 2) with which set, else in unk_110[1]; unk_110[0] has no slot
for group 4 or -1
================
*/
void Btl_PickItem( menuWindow_t *win, s32 slot, s32 id, s32 target, s32 which, s32 group )
{
    btlCtx_t *ctx;
    s32 i;

    ctx = btlCtx;
    i = partyList.ids[slot];
    if ( which ) {
        ctx->party->unit[i].cmds[0].kind = 4;
        ctx->party->unit[i].cmds[0].action = id;
        ctx->party->unit[i].cmds[0].unk_2 = target;
        ctx->party->unit[i].cmds[0].targetGroup = group;
        if ( which == 2 ) {
            ctx->party->unit[i].cmds[0].kind += 0x10;
        }
    } else {
        ctx->party->unit[i].cmds[1].kind = 4;
        ctx->party->unit[i].cmds[1].action = id;
        ctx->party->unit[i].cmds[1].unk_2 = target;
        ctx->party->unit[i].cmds[1].targetGroup = group;
    }
    if ( group == 4 || group == -1 ) {
        ctx->party->unit[i].cmds[0].targetSlot = -1;
    }
}

/*
================
Btl_PickGuardian

Gives the party member in slot a command of kind 5 for id: kind 0 or 1 in that unk_110 entry,
kind 2 as kind 0x15 and kind 3 as id + 0x15 in unk_110[0]; unk_110[0] then has no target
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
        ctx->party->unit[i].cmds[kind].kind = 5;
        ctx->party->unit[i].cmds[kind].action = id;
        break;
    case 2:
        ctx->party->unit[i].cmds[0].kind = 0x15;
        ctx->party->unit[i].cmds[0].action = id;
        break;
    case 3:
        ctx->party->unit[i].cmds[0].kind = 5;
        ctx->party->unit[i].cmds[0].action = id + 0x15;
        break;
    }
    ctx->party->unit[i].cmds[0].targetGroup = -1;
    ctx->party->unit[i].cmds[0].targetSlot = -1;
}

/*
================
Btl_CountDefends

Counts into the party unit id's defends its commands of kind 2 (unk_110[0] by its low four
bits, unk_110[1] whole); with state bit 0x2B it is 1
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
        if ( ( unit->cmds[0].kind & 0xF ) == 2 ) {
            unit->defends++;
        }
        if ( unit->cmds[1].kind == 2 ) {
            unit->defends++;
        }
    }
}

/*
================
Btl_CountMemberDefends

Btl_CountDefends for the character in party slot i (win is not read)
================
*/
void Btl_CountMemberDefends( menuWindow_t *win, s32 i )
{
    Btl_CountDefends( btlCtx, partyList.ids[i] );
}

/*
================
Btl_PickMonsterTarget

Aims the party member's command (unk_110[1] with arg4, else unk_110[0]) by the window's second
cursor (unk_24[1]): at nothing with window flag 0x400, at every unit of the group it picks with
flag 0x800, else at the unit it picks in groups and slots (Btl_ListMonsters's lists)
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

Aims the party member's command (unk_110[1] with arg2, else unk_110[0]) at group 4: at every
member with window flag 0x400, else at the one of its second cursor (unk_24[1])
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
    ctx->party->unit[id].cmds[which].targetGroup = 4;
    if ( win->flags & WINF_SELECT_ALL ) {
        ctx->party->unit[id].cmds[which].targetSlot = -1;
    } else {
        ctx->party->unit[id].cmds[which].targetSlot = partyList.ids[win->cursor[1]];
    }
}

/*
================
Btl_SwapOrderPlace

Swaps the orderPlace of the party member in slot with that of the first member whose orderPlace is
value (func_8006C4FC)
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
            func_8006C4FC( &unit->orderPlace, &ctx->party->unit[id].orderPlace );
            return;
        }
    }
}

/*
================
Btl_NextOrderPlace

Steps value by dir, wrapping within the party size, until it is the orderPlace of a party member
from slot on; value as it is when slot is the party size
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

From party slot slot on, down with dir < 0 or else up, the first slot whose member passes
Btl_CanTakeCmd (group 4, kind 0); -1 for none or a slot out of range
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
        if ( Btl_CanTakeCmd( ctx, 4, partyList.ids[i], 0 ) ) {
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

/*
================
func_8007F42C

flags as the second byte of a state bit array (bits 8..15): the bits of D_800C9468 (11..14)
whose value in the unit is not negative are cleared (Btl_ClearBit); the flags left.
D_800C9468 is declared as a larger object: see the top of the unit (decision R)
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

For a unit with flag 0x2 in unk_100: the move's target becomes one of the eight of confusedSpots
at random, mirrored in vz for a unit with a unk_4 record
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

Copies six stats of the unit's unk_8 record into unk_CC[2..7]; baseStats[STAT_LUCK] becomes 2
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

Sets up the unit's stats by mode: 0 fills unk_CC and unk_DE (a party unit from its character
through Game_CalcStats and D_801064C0[0], another from its unk_8 record), 1 does mode 0 and then
Btl_ApplyStateStats, 2 clears unk_DE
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
                unit->stats[i] = unit->baseStats[i] = D_801064C0[0][i];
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

Applies the unit's state bits to the stats in use (unk_DE, by Btl_AddPercent within 9990, 990
for [7]): the boostStates bits by their values (character 1 with force 3 gets the sonicVisionBoosts
bonus even without the bit), bit 0x16 to [4], [2], [3], bit 0x18 adds to [7], bit 7 clears it,
bit 0x20 quarters [4], [5], [2], [3], [6], bits 0x22 and 0x2B add 100 percent; a command of
kind 2 adds 50 to [5], [6], [7]
================
*/
void Btl_ApplyStateStats( btlUnit_t *unit )
{
    s32 n;
    s32 i;

    for ( i = 0; i < 5; i++ ) {
        if ( Btl_TestBit( unit->stateBits, boostStates[i] ) ) {
            n = unit->stateValues[boostStates[i]];
            if ( unit->slot == 1 && unit->force == 3 ) {
                n += sonicVisionBoosts[i];
            }
            Btl_AddPercent( &unit->stats[boostStats[i]], n, 9990 );
        } else if ( unit->slot == 1 && unit->force == 3 ) {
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
        if ( ( unit->cmds[i].kind & 0xF ) == 2 ) {
            Btl_AddPercent( &unit->stats[STAT_DEFENCE], 50, 9990 );
            Btl_AddPercent( &unit->stats[STAT_RESISTANCE], 50, 9990 );
            Btl_AddPercent( &unit->stats[STAT_PARRY], 50, 990 );
        }
    }
}

/*
================
Btl_RefreshUnits

Runs Btl_SetupStats and Btl_SetupElements with flag on every party unit (and Btl_ResetAbilities) and on
every unit of the groups in ctx->groups.ids

================
*/
void Btl_RefreshUnits( s32 flag )
{
    btlCtx_t *ctx;
    btlGroup_t *group;
    btlUnit_t *unit;
    s32 id;             // the unit's index in its group's unk_1C, in both loops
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

The party's state effects at a turn's end: state bit 0x16 (not with bit 1) and bit 9 of abilities
each restore a tenth of the character's maxHp (bit 0x16's value grows by 10, to 10000); bit
0x10 of abilities raises unk_14 by one up to unk_18; state bit 0 takes 10 percent (not below 1)
with the screen flash. Each change is shown (Btl_ShowNum); the battle's state value 5 is
cleared without its bit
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
            if ( Btl_TestBit( unit->abilities, 9 ) && !Btl_TestBit( unit->stateBits, UST_DISEASE ) ) {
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
                Btl_ShowNum( 5, 4, id );
                unit->hitAmount = 0;
            }
            if ( Btl_TestBit( unit->abilities, 0x10 ) && unit->mp < unit->maxMp ) {
                unit->mp++;
                Btl_SaveMp( unit );
                unit->hitAmount = 1;
                Btl_ShowNum( 5, 4, id );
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
                func_8002DC34( 0x60, 0, 0, 0, 0, 0, 1, -16 );
                Btl_ShowNum( 4, 4, id );
                unit->hitAmount = 0;
            }
        }
    }
    if ( !Btl_TestBit( ctx->states.bits, BST_GELLA_COIN ) ) {
        ctx->states.values[5] = 0;
    }
}

/*
================
Btl_ResistsState

Whether the unit is closed to mode (0..9): any mode with state bit 0x1F; with bit 8 of abilities
modes 2, 3, 4, 8 and 9; else mode's own bit of abilities for modes below 8, bit 0x1A for 8 and
bit 0xB for 9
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
    if ( Btl_TestBit( unit->abilities, 8 ) ) {
        if ( mode == 8 || mode == 3 || mode == 4 || mode == 2 || mode == 9 ) {
            return 1;
        }
    }
    if ( mode < 8 && Btl_TestBit( unit->abilities, mode ) ) {
        return 1;
    }
    if ( mode == 8 && Btl_TestBit( unit->abilities, 0x1A ) ) {
        return 1;
    }
    if ( mode == 9 && Btl_TestBit( unit->abilities, 0xB ) ) {
        return 1;
    }
    return 0;
}

/*
================
Btl_LoadElements

Ors into the unit's attackElements..nullElements the status masks of a party unit's equipment (byte[1] of
unk_2 and unk_4..unk_7 of each itemDefs entry), or else of its unk_8 record (unk_59)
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
                unit->attackElements |= itemDefs[id].unk_2.byte[1];
                unit->weakElements |= itemDefs[id].unk_4;
                unit->resistElements |= itemDefs[id].unk_5;
                unit->absorbElements |= itemDefs[id].unk_6;
                unit->nullElements |= itemDefs[id].unk_7;
            }
        }
    } else {
        // the loop of the equipment case, kept around one record: each pass ors the same bytes
        for ( i = 0; i < 5; i++ ) {
            unit->attackElements |= unit->def->unk_59[0];
            unit->weakElements |= unit->def->unk_59[1];
            unit->resistElements |= unit->def->unk_59[2];
            unit->absorbElements |= unit->def->unk_59[3];
            unit->nullElements |= unit->def->unk_59[4];
        }
    }
}

/*
================
Btl_ElementFactor

The unit's reaction to the elements of hitElements, by weakElements..nullElements (Btl_GainForce of kinds
14, 13, 11, 12, with a white or green flash for weakElements and absorbElements); the result is 0x10 for none
or that of the last one met: 0x20, 8, 0 or -0x10
================
*/
s32 Btl_ElementFactor( btlUnit_t *unit )
{
    s32 n;

    n = 0x10;
    if ( unit->hitElements & unit->weakElements ) {
        func_8002DC34( 0xFF, 0xFF, 0xFF, 0, 0, 0, 1, -8 );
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
        func_8002DC34( 0, 0xFF, 0, 0, 0, 0, 1, -8 );
        Btl_GainForce( unit, 12 );
        n = -0x10;
    }
    return n;
}

/*
================
Btl_SetupElements

By mode: 0 clears attackElements..nullElements and runs Btl_LoadElements, 1 runs mode 0 and Btl_ApplyStateElements, 7
gives Btl_ElementFactor's result; 0 otherwise. The same for units with and without a unk_4 record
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

Sets the unit's attackElements..nullElements from its state bits: 0x14 makes attackElements 2, 0x15 makes it 4,
0x2A clears all five; for a unit with a unk_4 record, the battle's state bit 1 adds the low
byte of its value to resistElements, and bits 0x2E and 0x2F set resistElements and nullElements to 0xFF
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

Scales *value by percent (100 + percent of it), kept within 0..max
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

/*
================
Btl_StepUnitStates

Runs Btl_StepUnitState for each state bit of the timedStates list (ended by a negative one) the unit
has, then Btl_SetStateTint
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

Runs Btl_StepBattleState for each state bit of the timedBattleStates list (ended by a negative one) that the
state record has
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

Btl_StepBattleState for one of the unit's state bits: counter 100 keeps it; a negative counter turns
into its complement; else the bit ends at a chance of stateEndChances[counter] in 0x200 (counter and
value cleared, Btl_SetStateTint for a party unit; bit 0x19 also resets the model's scale to
scale, half of it in y with state bit 0x20), or the counter counts down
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
        if ( bit == 0x19 ) {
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

Steps state bit bit's counter: a negative one turns into its complement; else the bit ends at
a chance of stateEndChances[counter] in 0x200 (bit, counter and value cleared), or the counter
counts down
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

Btl_ForEachUnit of 4 on the battle context, then the steps of its state bits (Btl_StepBattleStates)
================
*/
void Btl_StepAllStates( void )
{
    btlCtx_t *ctx;

    ctx = btlCtx;
    Btl_ForEachUnit( ctx, 4 );
    Btl_StepBattleStates( &ctx->states );
}

/*
================
Btl_EndHide

Clears the unit's state bit 0x12 with its counter and value and the record's flag 0x2, then
Btl_SetupStats of mode 1 and Btl_SetStateTint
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

Clears the unit's state bit 8 with its counter and value
================
*/
void Btl_WakeUp( btlCtx_t *ctx, btlUnit_t *unit )
{
    Btl_ClearBit( unit, unit->stateBits, UST_SLEEP );
    unit->stateTimers[UST_SLEEP] = 0;
    unit->stateValues[UST_SLEEP] = 0;
}

/*
================
Btl_GainForce

Btl_UpdateGauge of kind 4, with forceGain from forceGains[arg1]
================
*/
void Btl_GainForce( btlUnit_t *unit, s32 arg1 )
{
    forceGain = forceGains[arg1];
    Btl_UpdateGauge( unit, 4 );
}

/*
================
Btl_UpdateGauge

The unit's gauge unk_FC (0..100) and its level forceLevel (0..4, one per 25) by kind: 0 starts it
from the party slot's gameState.unk_414 entry, 99 from 0, 2 clears force and forceCost, 3 takes
forceCost off it (a unit without unk_8 record), 5 sets the level (and returns the gauge), 4 adds
forceGain (double for a command of kind 2 or bit 0xA of abilities) to a party unit that is not
out (state bits 9 and 0xF) and returns it; a new level runs Btl_ShowStatusPanel, level 4 also
state bit 0x12's test, counter 8 and Btl_StartUnitEffect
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
    case 0:
        unit->gauge = gameState.unk_414[unit->slot].gauge;
        Btl_UpdateGauge( unit, 2 );
        Btl_UpdateGauge( unit, 5 );
        break;
    case 2:
        unit->force = 0;
        unit->forceCost = 0;
        break;
    case 5:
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
    case 3:
        if ( unit->def == NULL ) {
            unit->gauge -= unit->forceCost;
            unit->forceCost = 0;
            Btl_UpdateGauge( unit, 5 );
        }
        break;
    case 4:
        if ( unit->group != GROUP_PARTY ) {
            break;
        }
        if ( Btl_TestBit( unit->stateBits, UST_DOWN ) && Btl_TestBit( unit->stateBits, 0xF ) ) {
            break;
        }
        n = forceGain;
        if ( unit->cmd->kind == 2 || Btl_TestBit( unit->abilities, 0xA ) ) {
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
        Btl_UpdateGauge( unit, 5 );
        if ( level < unit->forceLevel ) {
            Btl_ShowStatusPanel( unit->slot, 1 );
            if ( unit->forceLevel == 4 ) {
                // the test's result is dropped (as retail; setting the bit would be
                // Btl_SetBit)
                Btl_TestBit( unit->stateBits, UST_HIDE );
                Btl_ClearStates( unit, 8 );
                unit->chr->unk_1 = 0;
                Btl_StartUnitEffect( ctx, unit );
                Btl_SetStateTint( ctx, unit );
            }
        }
        break;
    case 99:
        unit->gauge = 0;
        Btl_UpdateGauge( unit, 2 );
        Btl_UpdateGauge( unit, 5 );
        break;
    }
    return n;
}

/*
================
Game_InitForces

Sets every party slot's gameState.unk_414 entry to the two bytes of D_800D2CAC
================
*/
void Game_InitForces( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        gameState.unk_414[i].unk_0 = D_800D2CAC[0];
        gameState.unk_414[i].gauge = D_800D2CAC[1];
    }
}

/*
================
Btl_StartTakeHit

Puts the unit in handler 5 (step 0), unless it is in handler 8 or has state bit 9 (or, with
flag 0x2, state bit 0x11 or bit 0xE of abilities); it targets nextHitByGroup, nextHitBySlot with flag
0x4, else the context's group and unit. Flag 0x1 counts unk_152 up, clears unk_154 and unk_100
flag 0x8, which it sets without; flag 0x8 sets unk_100 flag 0x100, which it clears without
================
*/
s32 Btl_StartTakeHit( btlCtx_t *ctx, btlUnit_t *unit, s32 flags )
{
    if ( unit->handler != 8 && !Btl_TestBit( unit->stateBits, UST_DOWN ) ) {
        if ( !( flags & 0x2 )
             || ( !Btl_TestBit( unit->stateBits, UST_SUCTION )
                  && !Btl_TestBit( unit->abilities, ABIL_ABSORB_MAGIC ) ) ) {
            unit->handler = 5;
            unit->step = 0;
            if ( flags & 0x4 ) {
                unit->hitByGroup = nextHitByGroup;
                unit->hitBySlot = nextHitBySlot;
            } else {
                unit->hitByGroup = ctx->group;
                unit->hitBySlot = ctx->slot;
            }
            if ( flags & 0x1 ) {
                unit->hits++;
                unit->hitAmount = 0;
                unit->flags &= ~0x8;
            } else {
                unit->flags |= 0x8;
            }
            if ( flags & 0x8 ) {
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

Btl_StartTakeHit with kind for the unit of group and slot: every unit of the group with slot -1,
every unit of the groups in ctx->groups.ids with group -1
================
*/
void Btl_StartTakeHits( btlCtx_t *ctx, s32 group, s32 slot, s32 kind )
{
    btlGroup_t *grp;
    s32 i;
    s32 j;

    if ( group == -1 ) {
        for ( i = 0; i < ctx->groups.count; i++ ) {
            grp = &ctx->groups.group[ctx->groups.ids[i]];
            for ( j = 0; j < grp->count; j++ ) {
                Btl_StartTakeHit( ctx, &grp->unit[grp->ids[j]], kind );
            }
        }
    } else if ( slot == -1 ) {
        grp = &ctx->groups.group[group];
        for ( j = 0; j < grp->count; j++ ) {
            Btl_StartTakeHit( ctx, &grp->unit[grp->ids[j]], kind );
        }
    } else {
        Btl_StartTakeHit( ctx, &ctx->groups.group[group].unit[slot], kind );
    }
}

/*
================
Btl_SpellHitTargets

Btl_StartTakeHits of kind 11
================
*/
void Btl_SpellHitTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, 11 );
}

/*
================
Btl_SpellHitTargetsStill

Btl_StartTakeHits of kind 3
================
*/
void Btl_SpellHitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, 3 );
}

/*
================
Btl_HitTargets

Btl_StartTakeHits of kind 9
================
*/
void Btl_HitTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, 9 );
}

/*
================
Btl_HitTargetsStill

Btl_StartTakeHits of kind 1
================
*/
void Btl_HitTargetsStill( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, 1 );
}

/*
================
Btl_FlinchTargets

Btl_StartTakeHits of kind 8
================
*/
void Btl_FlinchTargets( btlCtx_t *ctx, s32 group, s32 slot )
{
    Btl_StartTakeHits( ctx, group, slot, 8 );
}

/*
================
Btl_FlinchTargetsBy

Btl_StartTakeHits of kind 12, with other's group and slot (unk_2, unk_0) as the place it reads
(nextHitByGroup, nextHitBySlot: the unit's unk_12C, unk_12E, Btl_StartTakeHit)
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
    Btl_StartTakeHits( ctx, group, slot, 12 );
}

/*
================
Btl_TakeDamage

Takes the hitAmount of the unit of group and slot (when not negative) off unit's unk_C, not below
0; at 0 the unit gets state bit 9 and Btl_UpdateGauge kind 99, its model loses flag 0x2 and
Btl_SetStateTint runs: 1, else 0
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
    Btl_UpdateGauge( unit, 99 );
    unit->defends = 0;
    Btl_GetUnitObj( unit )->flags &= ~0x2;
    Btl_SetStateTint( ctx, unit );
    return 1;
}

/*
================
Btl_ForEachUnit

Runs step mode over every unit: the party first (group 4, in party order), then the units of the
groups in use. Returns what some modes count (1: the handlers in use, 5: the units with state
bit 8 or 3, 6: the party's moves still running, 8: the moves of the others, 14: the units with
stat flag 0x8000)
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
        case 0:
            handler = unit->handler;
            Btl_RunPartyHandler( handler, ctx, unit );
            if ( handler != unit->handler && unit->step == 0 && unit->handler == 0
                 && unit->force == 4 && unit->cmd == &unit->cmds[1] ) {
                secondCmdMember = slot + 1;
            }
            break;
        case 1:
            count += unit->handler;
            break;
        case 2:
            Btl_ClearCmds( 0, 4, slot );
            break;
        case 3:
            Btl_CancelForce( 0, 4, slot );
            break;
        case 10:
            unit->flags &= 0x4000;
            break;
        case 4:
            Btl_StepUnitStates( ctx, unit );
            break;
        case 6:
            count = Btl_StepMove( &unit->move );
            break;
        case 7:
            unit->flags |= 0x200;
            if ( Btl_IsStanding( unit ) ) {
                Gfx_TurnView( &obj->view, 0, 0x800, 0 );
                Btl_PlayAnim( ctx, unit->objId, 0, 4 );
            } else {
                Btl_PlayAnim( ctx, unit->objId, 4, 4 );
            }
            break;
        case 9:
            if ( Btl_IsStanding( unit ) ) {
                Gfx_TurnView( &obj->view, 0, 0x800, 0 );
            }
            break;
        case 11:
            obj->anim.flags &= ~0x8;
            break;
        case 12:
            if ( Btl_IsStanding( unit ) && unit->chr->autoBattle != 0 && !( unit->flags & 0x200 ) ) {
                func_800995E0( ctx, unit );
            }
            break;
        case 13:
            if ( Btl_IsStanding( unit ) ) {
                unit->flags &= ~0x200;
            } else {
                unit->flags |= 0x200;
            }
            break;
        case 14:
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
            case 0:
                Btl_RunMonsterHandler( unit->handler, ctx, unit );
                break;
            case 1:
                count += unit->handler;
                break;
            case 2:
                Btl_ClearCmds( 0, group, slot );
                break;
            case 3:
                Btl_CancelForce( 0, group, slot );
                break;
            case 10:
                unit->flags &= 0x4000;
                break;
            case 4:
                Btl_StepUnitStates( ctx, unit );
                break;
            case 5:
                if ( Btl_TestBit( unit->stateBits, UST_SLEEP ) || Btl_TestBit( unit->stateBits, UST_NULLIFY ) ) {
                    count++;
                }
                break;
            case 7:
                Btl_SetMoveTo( &unit->move, &unit->home );
                unit->move.from = unit->move.to;
                unit->move.from.vz += 0x64000;
                unit->move.pos = unit->move.from;
                unit->move.left = -( n + 1 ) * 6;
                unit->move.frames = 16;
                unit->move.ease = 0;
            case 8:
                if ( unit->move.left >= 0 ) {
                    count += Btl_StepMove( &unit->move );
                } else {
                    if ( ++unit->move.left == 0 ) {
                        unit->move.left = unit->move.frames;
                    }
                    count++;
                }
                break;
            case 11:
                obj->anim.flags &= ~0x8;
                break;
            case 14:
                if ( unit->def->unk_88 & 0x8000 ) {
                    count++;
                }
                break;
            }
        }
    }
    return count;
}

/*
================
Btl_TryCounter

Whether the unit's move against the target of its hitByGroup, hitBySlot succeeds: never with unk_100
flag 0x1, when Btl_CanTakeCmd (kind 1) refuses the unit, or against a target whose command is
not 1 or 0xFF or that has unk_100 flag 0x4. Else at a chance in 100 of (stats[STAT_RESPONSE] + the unk_1C
difference) / 10, counterLuckChances[stats[STAT_LUCK]], state bit 0x1C's value and D_8001D7EA[forceLevel], times
1.5 for a command of kind 2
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
    if ( target->cmd->kind != 1 && target->cmd->kind != 0xFF ) {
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
    chance += D_8001D7EA[unit->forceLevel];
    if ( ( unit->cmd->kind & 0xF ) == 2 ) {
        chance = chance * 150 / 100;
    }
    return Btl_Chance( 100, chance ) != 0;
}

/*
================
Btl_PaySpell

Uses up the spellDefs entry of the unit's command (entry 0x36 instead, once, with state bit
0x29): for unit kind 4 through Game_PaySpell and Btl_LoadMp, unless it is a kind-2 unit with
force 1; otherwise by taking its unk_1 off the unit's unk_14 (not below 0)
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
        if ( unit->force != 1 || unit->slot != 2 ) {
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

/*
================
Btl_GetMonsterAnim

The byte of the unit's unk_8 record for its command's unk_2
================
*/
s32 Btl_GetMonsterAnim( btlUnit_t *unit )
{
    s32 slot;

    slot = unit->cmd->unk_2;
    return unit->def->unk_8[slot];
}

/*
================
Btl_GetMonsterAnimFrames

The frame list of the unit's unk_8 record for its command slot's kind (Btl_GetMonsterAnim): kinds
1 and 3..5 the lists 0..3, NULL for the others
================
*/
u8 *Btl_GetMonsterAnimFrames( btlUnit_t *unit )
{
    s32 kind = Btl_GetMonsterAnim( unit );
    s32 lists[16] = { -1, 0, -1, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

    switch ( lists[kind] ) {
    case 0:
        return unit->def->unk_2C[0];
    case 1:
        return unit->def->unk_2C[1];
    case 2:
        return unit->def->unk_2C[2];
    case 3:
        return unit->def->unk_2C[3];
    case -1:
        return NULL;
    }
}

/*
================
Btl_GetMonsterMoveKind

A 2-bit field of the unit's unk_8 record's byte at 0x8B, by its command slot's kind
(Btl_GetMonsterAnim): bits 0-1 for kinds 1 and 99, 2-3 for 3, 4-5 for 4, 6-7 for 5; 0 for others
================
*/
s32 Btl_GetMonsterMoveKind( btlUnit_t *unit )
{
    switch ( Btl_GetMonsterAnim( unit ) ) {
    case 1:
    case 99:
        return unit->def->unk_8B & 3;
    case 3:
        return ( unit->def->unk_8B >> 2 ) & 3;
    case 4:
        return ( unit->def->unk_8B >> 4 ) & 3;
    case 5:
        return unit->def->unk_8B >> 6;
    }
    return 0;
}

/*
================
Btl_GetMonsterCmdMoveKind

Btl_GetMonsterMoveKind's 2-bit field for the unit's command slot kind (0 for other kinds), or 3 when
the command's enemySkillDefs record has target kind bits 0, 1 or 3 (bits 0, 1, 3 of unk_2_2)
================
*/
s32 Btl_GetMonsterCmdMoveKind( btlUnit_t *unit )
{
    s32 n;

    switch ( Btl_GetMonsterAnim( unit ) ) {
    case 1:
    case 99:
        n = unit->def->unk_8B & 3;
        break;
    case 3:
        n = ( unit->def->unk_8B >> 2 ) & 3;
        break;
    case 4:
        n = ( unit->def->unk_8B >> 4 ) & 3;
        break;
    case 5:
        n = unit->def->unk_8B >> 6;
        break;
    default:
        n = 0;
        break;
    }
    if ( enemySkillDefs[unit->cmd->action].unk_2_2 & 0xB ) {
        n = 3;
    }
    return n;
}

/*
================
func_80081BA0

0 when Btl_GetMonsterAnim gives 3..5; else by the 2-bit field of Btl_GetMonsterMoveKind: 1 for 0, 2 for 1 or
2, 0 for 3
================
*/
s32 func_80081BA0( btlUnit_t *unit )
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

/*
================
Btl_TryReflect

With state bit 0x17 (cleared here), the target answers: its command becomes a kind-3 command
in unk_120 with the acting unit's entry against the acting group and slot, its amount split
into unk_2 (hundreds) and unk_3; the target's handler 1 starts and it gets flag 0x40. Returns
whether the target answered (the callers in 7762C drop it)
================
*/
s32 Btl_TryReflect( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target )
{
    s32 n;
    s32 answered;

    answered = 0;
    if ( Btl_TestBit( target->stateBits, UST_REFLECT ) ) {
        target->cmd = &target->counterCmd;
        target->counterCmd.kind = 3;
        target->cmd->action = unit->cmd->action;
        target->cmd->targetGroup = ctx->group;
        target->cmd->targetSlot = ctx->slot;
        n = Btl_GetSpellAmount( ctx, unit, 0 );
        answered = 1;
        target->cmd->unk_2 = n / 100;
        target->cmd->unk_3 = n % 100;
        target->step = 0;
        target->handler = 1;
        target->flags |= 0x40;
        Btl_ClearBit( target, target->stateBits, UST_REFLECT );
    }
    return answered;
}

/*
================
Btl_GetSpellAmount

The acting unit's amount against target: with flag, a unit with flag 0x40 gives its command's
unk_2 * 100 + unk_3 (and marks the target 0x80), and one with 0x400 marks the target 0x800;
otherwise its stats[STAT_SORCERY] times the unk_4 of its command's spellDefs entry
================
*/
s32 Btl_GetSpellAmount( btlCtx_t *ctx, btlUnit_t *target, s32 flag )
{
    btlUnit_t *unit;

    unit = &ctx->groups.group[ctx->group].unit[ctx->slot];
    if ( flag ) {
        if ( unit->flags & 0x40 ) {
            target->flags |= 0x80;
            return unit->cmd->unk_2 * 100 + unit->cmd->unk_3;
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

With state bit 0x11 or bit 0xE of abilities, the unit acts: Btl_StartAbsorbEffect on itself for bit 0x11,
then Btl_SetObjAbsorbLight on its model; 1 when it acted, else 0
================
*/
s32 Btl_TryAbsorbMagic( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32 done;

    done = 0;
    if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) || Btl_TestBit( unit->abilities, ABIL_ABSORB_MAGIC ) ) {
        if ( Btl_TestBit( unit->stateBits, UST_SUCTION ) ) {
            Btl_StartAbsorbEffect( ctx, unit, unit );
        }
        Btl_SetObjAbsorbLight( Btl_GetUnitObj( unit ) );
        done = 1;
    }
    return done;
}
