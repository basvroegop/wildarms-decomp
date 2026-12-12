// 83188.c -- purpose open (placeholder unit name, R7): menu windows split off 827E4 by their own
// copies of "%8s" and "%4d" (boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
s32 D_800D2E80;
s32 D_800D2E94;
s32 D_800D2EAC;
s32 D_800D2EC0;

// This unit's .sbss, reached through $gp
s32 D_800D2B08;     // party slots still to place (func_80093E68)
s32 D_800D2B0C;
s32 D_800D2B10;
u8  D_800D2B18;


/*
================
func_80093DA8

Window handler 1 (open): copies the party into D_800DD318 and clears the new order
================
*/
void func_80093DA8( unkWindow_t *win )
{
    s32 i;

    for ( i = 0; i < D_800D2E68; i++ ) {
        D_800DD318[i] = D_80134BD8.unk_0[i];
        D_800DD324[i] = -1;
    }
    win->unk_20 = 0;
    win->unk_22 = 0;
    D_800D2B08 = D_800D2E68;
    win->unk_24[0] = D_800D2C58->unk_2;
    func_80057DEC( win, D_800DD2E8, 2 );
}

/*
================
func_80093E40

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_80093E40( unkWindow_t *win )
{
    func_80057E68( win, D_800DD2E8, 2 );
}

/*
================
func_80093E68

Window handler 3 (update): the party order window. Steps 0-2 pick the member for each new slot
(D_800DD318 holds those left to pick, D_800DD324 the new order, D_800DD330 the cursor of each
step); step 3 confirms and reorders the party. Cancel takes back the last pick, or leaves the
window on step 0
================
*/
s32 func_80093E68( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 ret;
    s32 i;      // RULE-EXCEPTION: R30, the count of members up to the cursor (steps 0-2), then a
                // slot index: retail keeps both in $a3; a separate count moves it to another
                // register
    s32 j;
    s32 k;

    ret = 0;
    ctx = D_800D2DB8;
    D_800D2C50 &= ~0x8000000;
    switch ( func_80057FF0( win, D_800D2B08, D_800D2B08, 1, 0 ) ) {
    case 1:
        switch ( win->unk_20 ) {
        case 0:
        case 1:
        case 2:
            // j walks the slots, i counts the members left to place, up to the cursor
            i = -1;
            D_800DD330[win->unk_20] = win->unk_24[0];
            for ( j = 0; i != win->unk_24[0]; j++ ) {
                if ( D_800DD318[j] != -1 ) {
                    i++;
                }
            }
            D_800DD324[win->unk_20] = D_800DD318[j - 1];
            D_800DD318[j - 1] = -1;
            if ( --D_800D2B08 == 0 ) {
                D_800D2B0C = win->unk_20;
                win->unk_20 = 2;
                win->unk_24[0] = 0;
            } else if ( D_800D2B08 == win->unk_24[0] ) {
                win->unk_24[0] = D_800D2B08 - 1;
            }
            win->unk_20++;
            break;
        case 3:
            for ( i = 2; i >= 0; i-- ) {
                for ( j = 0; j < D_800D2E68; j++ ) {
                    if ( D_800DD324[i] >= 0 && D_800DD324[i] == D_80133DD8.unk_420[j] ) {
                        for ( k = j; k > 0; k-- ) {
                            D_80133DD8.unk_420[k] = D_80133DD8.unk_420[k - 1];
                        }
                        D_80133DD8.unk_420[k] = D_800DD324[i];
                        break;
                    }
                }
            }
            ret = 0x20000;
            func_80068108();
            D_80133DD8.unk_8 = D_80134BD8;
            func_8007E934();
            func_8006D420( ctx );
            D_800D2C50 |= 0x8000000;
            break;
        }
        break;
    case 2:
        switch ( win->unk_20 ) {
        case 0:
            ret = 0x20000;
            D_800D2C50 |= 0x8000000;
            break;
        case 1:
        case 2:
            D_800D2B08++;
            for ( i = 0; i < D_800D2E68; i++ ) {
                if ( D_80134BD8.unk_0[i] == D_800DD324[D_800D2E68 - D_800D2B08] ) {
                    D_800DD318[i] = D_80134BD8.unk_0[i];
                    break;
                }
            }
            D_800DD324[D_800D2E68 - D_800D2B08] = -1;
            win->unk_20--;
            win->unk_24[0] = D_800DD330[win->unk_20];
            break;
        case 3:
            D_800D2B08++;
            for ( i = 0; i < D_800D2E68; i++ ) {
                if ( D_80134BD8.unk_0[i] == D_800DD324[D_800D2E68 - D_800D2B08] ) {
                    D_800DD318[i] = D_80134BD8.unk_0[i];
                    break;
                }
            }
            D_800DD324[D_800D2E68 - D_800D2B08] = -1;
            win->unk_20 = D_800D2B0C;
            win->unk_24[0] = D_800DD330[win->unk_20];
            break;
        }
        break;
    case -1:
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return ret;
}

/*
================
func_800942A8

Window handler 4 (draw): the slot numbers, the party in its old order (or "OK?" in mode 3),
the new order so far, and the cursor. Each list row is at y = row * 16 + 10, like the slot
numbers: retail keeps that y in a register of its own (a reduced induction variable), so the
row is counted, not the y
================
*/
void func_800942A8( unkWindow_t *win, u_long *ot )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;
    s32 i;
    s32 row;    // rows drawn of the old order
    s32 id;

    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        D_800D2554.unk_0 = 8;
        for ( i = 0; i < D_800D2E68; i++ ) {
            func_80057704( 12, ( i << 4 ) | 10, D_800D2558, 0, "%d", i + 1 );
        }
        func_80057424( 0x3C0, 0x100 );
        D_800D2554.unk_0 = -8;
        if ( win->unk_20 != 3 ) {
            row = 0;
            for ( i = 0; i < D_800D2E68; i++ ) {
                id = D_800DD318[i];
                if ( id != -1 ) {
                    func_80057704( 112, row * 16 + 10, D_800D2558, 0, "%8s", D_80011ABC[id] );
                    row++;
                }
            }
        } else {
            D_800D2554.unk_0 = 8;
            func_80057704( 152, 42, D_800D2558, 0, "OK?" );
        }
        D_800D2554.unk_0 = -8;
        for ( i = 0; i < D_800D2E68; i++ ) {
            id = D_800DD324[i];
            if ( id == -1 ) {
                break;
            }
            func_80057704( 24, i * 16 + 10, D_800D2558, 0, "%8s", D_80011ABC[id] );
        }
        func_80057424( 0x3C0, 0x100 );
        if ( win->unk_20 != 3 ) {
            func_800574CC( 112, ( win->unk_24[0] << 4 ) | 10, 64, 12, 2 );
        } else {
            func_800574CC( 152, 42, 24, 12, 2 );
        }
    }
}

RECT D_800CA488[2] = {
    { 0, 0, 96, 64 },
    { 96, 0, 96, 64 }
};

unkWindowHandler_t D_800CA498[6] = {
    func_800584F8,
    func_80093DA8,
    func_80093E40,
    func_80093E68,
    func_800942A8,
    func_8005852C
};

/*
================
func_80094514

Window message dispatcher: runs handler msg of D_800CA498
================
*/
void func_80094514( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA498[msg]( win, arg2, arg3, D_800DD2E8, D_800CA488, 2, 2 );
}

/*
================
func_80094570

Prints the name of the character in party slot slot
================
*/
void func_80094570( s32 slot )
{
    s32 id;

    id = D_80134BD8.unk_0[slot];
    func_800540F4( D_80011ABC[id], 64, 500, 12, 0, func_80045FEC( &D_80133DD8.unk_14[id] ) | 0x300 );
}

/*
================
func_800945F4

Window handler 0 (set up): the four gouraud quads of D_800DD370 (the first of each pair
grey), then the panels at their rects
================
*/
void func_800945F4( unkPanel_t *base )
{
    POLY_G4 *p;
    s32 i;
    s32 j;

    for ( i = 0; i < 2; i++ ) {
        p = D_800DD370[i];
        for ( j = 0; j < 2; j++, p++ ) {
            SetPolyG4( p );
            SetSemiTrans( p, 0 );
            SetShadeTex( p, 0 );
            if ( j == 0 ) {
                setRGB0( p, 64, 64, 64 );
                setRGB1( p, 64, 64, 64 );
                setRGB2( p, 64, 64, 64 );
                setRGB3( p, 64, 64, 64 );
            }
        }
    }
    func_80057D28( base, D_800DD340, D_800CA4B0, 10, 2 );
}

/*
================
func_80094708

Window handler 1 (open)
================
*/
void func_80094708( unkWindow_t *win )
{
    s32 id;

    id = D_80134BD8.unk_0[D_800D2C58->unk_2];
    win->unk_20 = 500;
    D_800D2B10 = D_800D2DB8->unk_25E8->unk_1C[id].unk_150;
    func_80057DEC( win, D_800DD340, 2 );
    func_80094570( D_800D2C58->unk_2 );
}

/*
================
func_80094798

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_80094798( unkWindow_t *win )
{
    func_80057E68( win, D_800DD340, 2 );
}

/*
================
func_800947C0

Window handler 3 (update)
================
*/
s32 func_800947C0( unkWindow_t *win )
{
    D_800D2C50 &= ~0x08000000;
    D_800D2CB4 &= ~0x2;
    if ( win->unk_20 == 500 ) {
        switch ( func_80057FF0( win, 1, 1, 1, 0 ) ) {
        case 1:
        case 2:
            func_8007F1CC( D_800D2C58->unk_2, D_800D2B10 );
            break;
        case -1:
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
    }
    D_800D2CB4 |= 0x2;
    return 0;
}

// interim: the .sdata literals of func_8009488C, named while it is still asm
char D_800D28B4[] = "%4d";
char D_800D28B8[] = "/";

s32 D_800D28BC = 0;

INCLUDE_ASM("asm/main/nonmatchings/83188", func_8009488C);
#ifdef NON_MATCHING
/*
================
func_8009488C


Window handler 4 (draw): the current character's status panel: the gauge (two gouraud quads of
D_800DD370[buf], the part still to come and the whole), its level boxes, the state icons and the
two value pairs of ch
================
*/
// NON_MATCHING (lane 78, 334 of 504 words; 338 before): gx and gy give retail's oy + ( ry + 41 )
// (the sum formed first); left: x1 is ( x0 + 1 ) + q2 in retail, x0 + ( q2 + 1 ) here
void func_8009488C( unkWindow_t *win, u_long *ot, s32 buf )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;
    s32 id;
    unkCharacter_t *ch;
    s32 rx;
    s32 ry;
    s32 ox;
    s32 oy;
    s32 gx;      // the gauge's left edge (rx + 41)
    s32 gy;      // and top (ry + 41)
    UnkCtx_80071C48 *ctx;
    POLY_G4 *p;
    s32 level;  // RULE-EXCEPTION: R30, the gauge's filled part, then the gauge level: retail
                // keeps both in $s2
    s32 i;      // RULE-EXCEPTION: R30, the gauge, then the loop index: retail keeps both in $s0

    id = D_80134BD8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    ctx = D_800D2DB8;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        if ( D_800D2F28 != 0 ) {
            win->unk_0.unk_8.x = 640;
        } else {
            win->unk_0.unk_8.x = func_80090584( 7 );
        }
        func_80046274( ch, -1, -1 );
        rx = D_800CA4B0[0].x;
        ry = D_800CA4B0[0].y;
        ox = D_80134268.unk_8 + win->unk_0.unk_8.x;
        oy = D_80134268.unk_A + win->unk_0.unk_8.y;
        func_80057310( rx + 12, ry + 28, 16, 8, 40, 0, 960, 263 );
        func_80057310( rx + 92, ry + 28, 16, 8, 40, 8, 960, 263 );
        func_80057310( rx + 8, ry + 44, 32, 8, 112, 40, 960, 263 );
        func_80057424( 896, 256 );
        p = D_800DD370[buf];
        func_800808E0( &ctx->unk_25E8->unk_1C[id], 5 );
        i = ctx->unk_25E8->unk_1C[id].unk_FC;
        level = i - ctx->unk_25E8->unk_1C[id].unk_FB;
        if ( level < 0 ) {
            level = i;
        }
        if ( level != i ) {
            gx = rx + 41;
            gy = ry + 41;
            p->y0 = oy + gy;
            p->y1 = oy + gy;
            p->y2 = oy + gy + 10;
            p->y3 = oy + gy + 10;
            p->x0 = ox + level * 126 / 100 + gx;
            p->x2 = ox + level * 126 / 100 + gx;
            p->x1 = ox + level * 126 / 100 + gx + 1 + ( i - level ) * 126 / 100;
            p->x3 = ox + level * 126 / 100 + gx + 1 + ( i - level ) * 126 / 100;
            addPrim( ot, p );
        }
        p++;
        if ( i != 0 ) {
            setRGB0( p, 0, 0, i * 48 / 100 + 64 );
            setRGB1( p, 0, i * 191 / 100 + 64, i * 191 / 100 + 64 );
            setRGB2( p, 0, 0, i * 48 / 100 + 64 );
            setRGB3( p, 0, i * 191 / 100 + 64, i * 191 / 100 + 64 );
            p->x0 = ox + ( rx + 41 );
            p->y0 = oy + ( ry + 41 );
            p->x1 = ox + 41 + rx - ( level != i ? 1 : 0 ) + i * 126 / 100;
            p->y1 = oy + ( ry + 41 );
            p->x2 = ox + ( rx + 41 );
            p->y2 = oy + ( ry + 41 ) + 10;
            p->x3 = ox + 41 + rx - ( level != i ? 1 : 0 ) + i * 126 / 100;
            p->y3 = ry + oy + 51;
            addPrim( ot, p );
        }
        func_80057310( rx + 40, ry + 40, 128, 12, 0, 176, 976, 257 );
        level = ctx->unk_25E8->unk_1C[id].unk_FA;
        for ( i = 0; i < level; i++ ) {
            func_80057310( rx + 40 + i * 32, ry + 52, 32, 8, 128, 176, 992, 268 );
        }
        for ( i = level; i < 4; i++ ) {
            func_80057310( rx + 40 + i * 32, ry + 52, 32, 8, 128, 184, 992, 268 );
        }
        func_80057424( 896, 256 );
        func_80057310( rx + 8, ry + 10, 96, 12, 0, 244, 960, 271 );
        func_80057424( 64, 500 );
        for ( i = 0; i < 8; i++ ) {
            if ( ctx->unk_25E8->unk_1C[id].unk_1D[0] & ( 0x80 >> i ) ) {
                func_80057310( rx + 104 + i * 8, ry + 8, 8, 8, i * 8, 56, 976, 257 );
            }
        }
        func_80057424( 896, 256 );
        D_800D2554.unk_0 = 6;
        func_80057704( rx + 28, ry + 28, func_8004600C( ch->unk_4, ch->unk_6 ), 1, "%4d",
                       ch->unk_4 );
        D_800D2554.unk_0 = 8;
        func_80057704( rx + 52, ry + 28, func_8004600C( ch->unk_4, ch->unk_6 ), 1, "/" );
        D_800D2554.unk_0 = 6;
        func_80057704( rx + 60, ry + 28, func_8004600C( ch->unk_4, ch->unk_6 ), 1, "%4d",
                       ch->unk_6 );
        D_800D2554.unk_0 = 6;
        func_80057704( rx + 108, ry + 28, func_8004600C( ch->unk_8, ch->unk_A ), 1, "%4d",
                       ch->unk_8 );
        D_800D2554.unk_0 = 8;
        func_80057704( rx + 132, ry + 28, func_8004600C( ch->unk_8, ch->unk_A ), 1, "/" );
        D_800D2554.unk_0 = 6;
        func_80057704( rx + 140, ry + 28, func_8004600C( ch->unk_8, ch->unk_A ), 1, "%4d",
                       ch->unk_A );
        func_80057424( 960, 256 );
    }
}
#endif

RECT D_800CA4B0[2] = {
    { 0, 0, 176, 64 },
    { 640, 20, 80, 32 }
};

unkWindowHandler_t D_800CA4C0[6] = {
    func_800945F4,
    func_80094708,
    func_80094798,
    func_800947C0,
    func_8009488C,
    func_8005852C
};

/*
================
func_8009506C

Window message dispatcher: runs handler msg of D_800CA4C0
================
*/
void func_8009506C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA4C0[msg]( win, arg2, arg3, D_800DD340, D_800CA4B0, 2, 2 );
}

/*
================
func_800950C8

Entry id of D_800139CC
================
*/
UnkStruct_800139CC *func_800950C8( s32 id )
{
    return &D_800139CC[id];
}

/*
================
func_800950E4

Tests a flag of entry id: bit 0 of the pair chosen by D_800D2C50 bit 30, from unk_1C when the
current character is character 2 with unk_F9 set, else from unk_2
================
*/
s32 func_800950E4( s32 id )
{
    UnkCtx_80071C48 *ctx;
    u32 flags;

    ctx = D_800D2DB8;
    if ( D_80134BD8.unk_0[D_800D2C58->unk_2] == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 1 ) {
        flags = func_800950C8( id )->unk_1C.half >> 9;
        return ( D_800D2C50 & 0x40000000 ) ? flags & 1 : flags & 2;
    } else {
        flags = func_800950C8( id )->unk_2.half >> 1;
        return ( D_800D2C50 & 0x40000000 ) ? flags & 1 : flags & 2;
    }
}

/*
================
func_800951A8

A 5-bit field of entry id: from unk_1C when the current character is character 2 with unk_F9
set, else from unk_2
================
*/
s32 func_800951A8( s32 id )
{
    UnkCtx_80071C48 *ctx;

    ctx = D_800D2DB8;
    if ( D_80134BD8.unk_0[D_800D2C58->unk_2] == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 1 ) {
        return func_800950C8( id )->unk_1C.half >> 11;
    }
    return ( func_800950C8( id )->unk_2.half >> 3 ) & 0x1F;
}

/*
================
func_80095234

Window handler 1 (open)
================
*/
void func_80095234( unkWindow_t *win )
{
    win->unk_20 = 100;
    win->unk_22 = D_800D2C58->unk_A;
    win->unk_24[0] = D_800D2C58->unk_C;
    func_80057DEC( win, D_800D2B18_panels, 0 );
    func_80045B58( win );
    D_800D2F88 = D_800D2E80 = ( win->unk_0.unk_8.h - 16 ) / 12 * 2;
}

/*
================
func_800952C4

Window handler 2 (release): releases the window (no panels)
================
*/
void func_800952C4( unkWindow_t *win )
{
    func_80057E68( win, D_800D2B18_panels, 0 );
}

/*
================
func_800952EC

Window handler 3 (update): the D_8010E6C0 list. Mode 100 picks an entry, mode 101 picks a
second one: the same entry uses it on the current character (func_8007ECD4), another one swaps
the two entries
================
*/
s32 func_800952EC( unkWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 id;
    // RULE-EXCEPTION: R30, val holds func_800951A8's result and later the swapped entry id, kind
    // the use kind and later the swapped count: retail keeps each pair in one register ($a0,
    // $t0), which separate locals do not reproduce
    s32 kind;
    s32 val;
    char *text;

    refresh = 0;
    cursor = -1;
    ctx = D_800D2DB8;
    id = D_80134BD8.unk_0[D_800D2C58->unk_2];
    changed = 0;
    D_800D2C58->unk_A = win->unk_22;
    D_800D2C58->unk_C = win->unk_24[0];
    D_800D2C58->unk_8 = D_8010E6C0[win->unk_24[0]];
    D_800D2CB4 &= ~0x2;
    win->unk_0.unk_8.x = 24;
    result = 0;
    switch ( win->unk_20 ) {
    case 100:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / 2, 2, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            func_800641E0( 1 );
            win->unk_20 = 101;
            win->unk_24[1] = win->unk_24[0];
            break;
        case 2:
            result = 0x100000;
            if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 1 ) {
                result = 0x20000;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 101:
        prev = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / 2, 2, 1 ) ) {
        case -1:
            cursor = win->unk_24[1];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( win->unk_24[0] == win->unk_24[1] ) {
                win->unk_20 = 102;
                if ( func_8007E640( win->unk_24[0] ) != 0
                     && func_800950E4( D_8010E6C0[win->unk_24[0]] ) != 0 ) {
                    if ( D_8010E6C0[win->unk_24[0]] == 25 ) {
                        if ( func_8003050C( 0 ) != 0 ) {
                            func_800641E0( 1 );
                            result = 0x68003;
                            kind = -3;
                        } else {
                            func_800641E0( 3 );
                            kind = 0xFF;
                        }
                    } else {
                        func_800641E0( 1 );
                        val = func_800951A8( D_8010E6C0[win->unk_24[0]] );
                        if ( val != 0 ) {
                            result = 0x40200;
                            if ( val & 7 ) {
                                result = 0x40208;
                            }
                            if ( val & 0xA ) {
                                result |= 0x400;
                            } else if ( val & 1 ) {
                                result |= 0x800;
                            }
                            win->unk_0.unk_8.x = 640;
                            kind = 0;
                        } else {
                            result = 0x280000;
                            if ( D_8010E6C0[win->unk_24[0]] == 25 ) {
                                kind = -3;
                            } else if ( D_8010E6C0[win->unk_24[0]] == 71 ) {
                                kind = -1;
                            } else {
                                kind = 4;
                            }
                        }
                    }
                    if ( kind < 0xFF ) {
                        switch ( D_800D2F08 ) {
                        case 0:
                            func_8007ECD4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[0]],
                                           win->unk_24[1], 1, kind );
                            break;
                        case 1:
                            func_8007ECD4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[0]],
                                           win->unk_24[1], 0, kind );
                            break;
                        case 2:
                            func_8007ECD4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[0]],
                                           win->unk_24[1], 2, kind );
                            break;
                        }
                    }
                } else {
                    func_800641E0( 3 );
                }
            } else {
                func_800641E0( 1 );
                win->unk_20 = 100;
                val = D_80133DD8.unk_174[win->unk_24[1]];     // swap the two entries
                kind = D_80133DD8.unk_274[win->unk_24[1]];
                D_80133DD8.unk_174[win->unk_24[1]] = D_80133DD8.unk_174[win->unk_24[0]];
                D_80133DD8.unk_274[win->unk_24[1]] = D_80133DD8.unk_274[win->unk_24[0]];
                D_80133DD8.unk_174[win->unk_24[0]] = val;
                D_80133DD8.unk_274[win->unk_24[0]] = kind;
                refresh = 1;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 2:
            win->unk_20 = 100;
            win->unk_24[0] = win->unk_24[1];
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 102:
    case 103:
        win->unk_20 = 100;
        break;
    }
    if ( refresh ) {
        func_80045B58( win );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( D_80104E00[cursor] != 0 ) {
            text = D_80012B18[D_8010E6C0[cursor]];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        D_800D2F88 = D_800D2E80 - 4;
        if ( cursor - win->unk_22 >= D_800D2F88 ) {
            win->unk_22 += 2;
        }
    } else {
        func_80057208();
        D_800D2F88 = D_800D2E80;
    }
    D_800D2CB4 |= 0x2;
    return result;
}

/*
================
func_80095904

Sets panel->unk_6 to value, or to half of it unless slot is usable (func_8007E640) and its
entry passes func_800950E4; returns func_8007E640's result
================
*/
s32 func_80095904( s32 slot, s32 value, unkPanel_t *panel )
{
    s32 ok;

    ok = func_8007E640( slot );
    if ( ok != 0 && func_800950E4( D_8010E6C0[slot] ) != 0 ) {
        panel->unk_6 = value;
    } else {
        panel->unk_6 = value / 2;
    }
    return ok;
}

/*
================
func_8009598C

Window handler 4 (draw): draws with func_8005B5F8
================
*/
void func_8009598C( unkWindow_t *win, u_long *ot )
{
    func_8005B5F8( win, ot );
}

RECT D_800CA4D8_rects[] = {};
unkWindowHandler_t D_800CA4D8[6] = {
    func_800584F8,
    func_80095234,
    func_800952C4,
    func_800952EC,
    func_8009598C,
    func_8005852C
};

/*
================
func_800959AC

Window message dispatcher: runs handler msg of D_800CA4D8 (no panels, no rects)
================
*/
void func_800959AC( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA4D8[msg]( win, arg2, arg3, D_800D2B18_panels, D_800CA4D8_rects, 0, 2 );
}

/*
================
func_80095A08

Window handler 1 (open)
================
*/
void func_80095A08( unkWindow_t *win )
{
    s32 cols;

    if ( func_8005C05C( win ) != 0 ) {
        cols = 2;
    } else {
        cols = 1;
    }
    if ( win->unk_1C & 0x100 ) {
        win->unk_20 = 200;
        D_800D28BC = 0;
    } else {
        win->unk_20 = 201;
    }
    win->unk_22 = ( win->unk_1C & 0x8000 ) ? D_800D2C58->unk_14[0]
                                           : D_800D2C58->unk_14[D_80134BD8.unk_0[D_800D2C58->unk_2]];
    win->unk_24[1] = win->unk_24[0] = ( win->unk_1C & 0x8000 )
                                    ? D_800D2C58->unk_1A[0]
                                    : D_800D2C58->unk_1A[D_80134BD8.unk_0[D_800D2C58->unk_2]];
    func_80057DEC( win, D_800DD400, 2 );
    func_80045954( win, ( win->unk_1C & 0x8000 ) ? func_8003050C( 0 ) - 1 : D_800D2C58->unk_2 );
    D_800D2EC0 = -1;
    D_800D2EAC = -1;
    D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * cols;
}

/*
================
func_80095BCC

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_80095BCC( unkWindow_t *win )
{
    func_80057E68( win, D_800DD400, 2 );
}

/*
================
func_80095BF4

Window handler 3 (update): the list of character id's entries (D_8010E6C0), in one or two
columns. Mode 200 picks an entry and uses it (func_8007EBF4); with window flag 0x8000 mode 201
only picks the entry for func_8007EC70, else mode 201 picks the target of the entry

Byte-exact only with an unused local of 9 to 16 bytes. EU (cdk) keeps the same 0x10 (make
eucheck: source, gap 20 in US and EU). No sibling window function (83188, 827E4, 4F968, 515FC,
97C70) uses a 16-byte type, but they declare RECTs: an array of two (decision Q)
================
*/
s32 func_80095BF4( unkWindow_t *win )
{
    // decision Q: 2 RECTs, the family's type; EU (cdk) keeps the same 0x10 (make eucheck: source)
    RECT rects[2];  // R36: declared, unused (see above)
    UnkCtx_80071C48 *ctx;
    s32 refresh;    // set to 0 at entry and never again: retail zeroes $s7 after
                    // func_8005C05C and only tests it before func_80045954 (a dead test, as
                    // func_800952EC's flag, which its swap path does set)
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 id;
    s32 cols;
    s32 flags;
    char **texts;

    cursor = -1;
    changed = 0;
    result = 0;
    ctx = D_800D2DB8;
    win->unk_0.unk_8.x = 40;
    id = func_8005C05C( win );
    refresh = 0;
    if ( id != 0 ) {
        cols = 2;
    } else {
        cols = 1;
    }
    D_800D2C58->unk_14[id] = win->unk_22;
    D_800D2CB4 &= ~0x2;
    switch ( win->unk_20 ) {
    case 200:
        D_800D2C58->unk_1A[id] = win->unk_24[0];
        D_800D2C58->unk_E[id] = D_8010E6C0[win->unk_24[0]];
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / cols, cols, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( D_8010E6C0[win->unk_24[0]] != 0xFF
                 && func_8007E340( win->unk_24[0], D_800D2C58->unk_E[id], id ) != 0
                 && func_8007E220( D_800D2C58->unk_E[id], id ) != 0 ) {
                func_800641E0( 1 );
                win->unk_20 = 202;
                D_800D2B18 = flags = func_8007E2B0( D_800D2C58->unk_E[id], id );
                if ( flags != 0 ) {
                    result = 0x40200;
                    if ( flags & 7 ) {
                        result = 0x40208;
                    }
                    if ( flags & 0xA ) {
                        result |= 0x400;
                    } else if ( flags & 1 ) {
                        result |= 0x800;
                    }
                    win->unk_0.unk_8.x = 640;
                } else if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 4 ) {
                    win->unk_20 = 201;
                    win->unk_1C |= 0x1000;
                    win->unk_24[1] = win->unk_24[0];
                } else {
                    result = 0x280000;
                }
                // BUG: no kind: the callee reads its fifth argument from a stack slot this call
                // leaves as it was
                func_8007EBF4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[0]], 0 );
                D_800D28BC = 1;
                D_800D2EAC = -1;
            } else {
                func_800641E0( 3 );
            }
            break;
        case 2:
            win->unk_20 = 200;
            result = 0x20000;
            break;
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 201:
        D_800D2C58->unk_1A[id] = win->unk_24[1];
        D_800D2C58->unk_E[id] = D_8010E6C0[win->unk_24[1]];
        prev = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / cols, cols, 1 ) ) {
        case -1:
            cursor = win->unk_24[1];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( win->unk_1C & 0x8000 ) {
                if ( D_8010E6C0[win->unk_24[1]] != 0xFF ) {
                    func_800641E0( 1 );
                    switch ( D_800D2F08 ) {
                    case 0:
                        func_8007EC70( win, D_800D2C58->unk_2, win->unk_24[1], 1 );
                        break;
                    case 1:
                        func_8007EC70( win, D_800D2C58->unk_2, win->unk_24[1], 0 );
                        break;
                    case 2:
                        func_8007EC70( win, D_800D2C58->unk_2, win->unk_24[1], 2 );
                        break;
                    }
                    result = 0x280000;
                    win->unk_0.unk_8.x = 640;
                    win->unk_20 = 200;
                } else {
                    func_800641E0( 3 );
                }
            } else if ( D_8010E6C0[win->unk_24[1]] != 0xFF
                        && func_8007E340( win->unk_24[1], D_800D2C58->unk_E[id], id ) != 0
                        && func_8007E220( D_800D2C58->unk_E[id], id ) != 0 ) {
                func_800641E0( 1 );
                win->unk_20 = 203;
                flags = func_8007E2B0( D_800D2C58->unk_E[id], id );
                if ( flags != 0 ) {
                    result = 0x40200;
                    if ( flags & 7 ) {
                        result = 0x40208;
                    }
                    if ( flags & 0xA ) {
                        result |= 0x400;
                    } else if ( flags & 1 ) {
                        result |= 0x800;
                    }
                    win->unk_0.unk_8.x = 640;
                } else {
                    result = 0x280000;
                }
                switch ( D_800D2F08 ) {
                case 0:
                    if ( win->unk_1C & 0x1000 ) {
                        func_8007EBF4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[1]],
                                       win->unk_24[1], 2 );
                        if ( flags != 0 ) {
                            result |= 0x1000;
                        }
                    } else {
                        func_8007EBF4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[1]],
                                       win->unk_24[1], 1 );
                    }
                    break;
                case 1:
                    func_8007EBF4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[1]],
                                   win->unk_24[1], 0 );
                    break;
                case 2:
                    func_8007EBF4( win, D_800D2C58->unk_2, D_8010E6C0[win->unk_24[1]],
                                   win->unk_24[1], 2 );
                    break;
                }
                D_800D28BC = 0;
                D_800D2EAC = -1;
            } else {
                func_800641E0( 3 );
            }
            break;
        case 2:
            if ( win->unk_1C & 0x8000 ) {
                win->unk_1C &= ~0x8000;
                result = 0x60001;
            } else if ( win->unk_1C & 0x1000 ) {
                win->unk_20 = 200;
                if ( D_800D2B18 != 0 ) {
                    result = 0x10000;
                    win->unk_0.unk_8.x = 640;
                }
            } else {
                win->unk_20 = 201;
                result = 0x20000;
            }
            D_800D28BC = 0;
            D_800D2EAC = -1;
            break;
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        break;
    case 202:
        win->unk_20 = 200;
        break;
    case 203:
        win->unk_20 = 201;
        break;
    }
    if ( refresh ) {
        func_80045954( win, ( win->unk_1C & 0x8000 ) ? func_8003050C( 0 ) - 1 : D_800D2C58->unk_2 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        texts = D_800C7608[id];
        func_8005715C( D_8010E6C0[cursor] != 0xFF ? texts[D_8010E6C0[cursor]] : NULL, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
    } else {
        func_80057208();
    }
    D_800D2CB4 |= 0x2;
    return result;
}

/*
================
func_80096410

Window handler 4 (draw): draws with func_8005CBB8
================
*/
void func_80096410( unkWindow_t *win, u_long *ot )
{
    func_8005CBB8( win, ot );
}

RECT D_800CA4F0[2] = {
    { 0, 0, 240, 80 },
    { 0, 80, 240, 32 }
};

unkWindowHandler_t D_800CA500[6] = {
    func_800584F8,
    func_80095A08,
    func_80095BCC,
    func_80095BF4,
    func_80096410,
    func_8005852C
};

/*
================
func_80096430

Window message dispatcher: runs handler msg of D_800CA500
================
*/
void func_80096430( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA500[msg]( win, arg2, arg3, D_800DD400, D_800CA4F0, 2, 2 );
}
