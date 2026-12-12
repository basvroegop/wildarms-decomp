// 4A38C.c -- purpose open (placeholder unit name, R7): main menu windows split off 48D0C by their
// own copies of "%2d" and "%3d" (boundary evidence in reports/units.md)

#define FUNC_800AB9D0_UNPROTOTYPED  // func_8005CBB8 (R25, decision A)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;
s32 D_800D2F4C;
s32 D_800D2E80;
s32 D_800D2E94;

/*
================
func_8005AFAC

Returns 0 if entry id is currently unavailable, else 1
================
*/
s32 func_8005AFAC( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case 0x14:
        if ( D_800D2FB4 == 0 ) {
            ok = 0;
        }
        break;
    case 0xF2:
        if ( !( D_800D2FB4 & 1 ) || D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
func_8005B028

Window handler 1 (open)
================
*/
void func_8005B028( unkWindow_t *win )
{
    win->unk_20 = 100;
    win->unk_22 = D_800D2C58->unk_A;
    win->unk_24[0] = D_800D2C58->unk_C;
    func_80057DEC( win, D_800D29E0_panels, 0 );
    func_80045B58( win );
    D_800D2F88 = D_800D2E80 = ( win->unk_0.unk_8.h - 16 ) / 12 * 2;
}

/*
================
func_8005B0B8

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005B0B8( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005B0E0

Window handler 3 (update): the D_8010E6C0 list. Mode 100 picks an entry, mode 101 picks a
second one: the same entry is used, another one swaps the two in D_80133DD8.unk_174/unk_274
================
*/
s32 func_8005B0E0( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    s32 b;
    s32 id;
    s32 n;
    u8 idB;
    u8 countB;
    char *text;

    refresh = 0;
    D_800D2C58->unk_A = win->unk_22;
    cursor = -1;
    D_800D2C58->unk_C = win->unk_24[0];
    changed = 0;
    D_800D2C58->unk_8 = D_8010E6C0[win->unk_24[0]];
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
            win->unk_20 = 101;
            D_800D2C88 = 1;
            win->unk_24[1] = win->unk_24[0];
            break;
        case 2:
            win->unk_20 = 103;
            result = 0x40002;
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
                if ( D_80104E00[win->unk_24[0]] != 0 && func_80047048( id = D_8010E6C0[win->unk_24[0]] ) != 0
                     && func_8005AFAC( id ) != 0 ) {
                    if ( id == 25 || id == 26 ) {
                        n = func_8003050C( id - 25 );
                        if ( n != 0 ) {
                            result = 0x68003;
                            D_800D2C88 = 1;
                            D_800D2C58->unk_2 = n - 1;
                        } else {
                            D_800D2C88 = 3;
                        }
                    } else if ( func_80047090( id ) != 0 ) {
                        D_800D2C88 = 1;
                        result = 0x40200;
                        if ( func_80047090( id ) & 8 ) {
                            result = 0x40600;
                        }
                    } else {
                        result = 0x280000;
                    }
                } else {
                    D_800D2C88 = 3;
                }
            } else {
                D_800D2C88 = 1;
                win->unk_20 = 100;
                b = win->unk_24[1];
                idB = D_80133DD8.unk_174[b];
                countB = D_80133DD8.unk_274[b];
                D_80133DD8.unk_174[b] = D_80133DD8.unk_174[win->unk_24[0]];
                D_80133DD8.unk_274[win->unk_24[1]] = D_80133DD8.unk_274[win->unk_24[0]];
                D_80133DD8.unk_174[win->unk_24[0]] = idB;
                D_80133DD8.unk_274[win->unk_24[0]] = countB;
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
    return result;
}

/*
================
func_8005B55C

Returns value, halved when entry index of D_8010E6C0 is unavailable
================
*/
s32 func_8005B55C( s32 index, s32 value )
{
    s32 id;

    id = D_8010E6C0[index];
    if ( D_800D2C50 & 0x40000000 ) {
        if ( func_8007E640( index ) == 0 || func_800950E4( id ) == 0 ) {
            value /= 2;
            return value;
        }
    } else {
        if ( func_80047048( id ) == 0 || func_8005AFAC( id ) == 0 ) {
            value /= 2;
            return value;
        }
    }
    return value;
}

/*
================
func_8005B5F8

Window handler 4 (draw): two columns of D_8010E6C0 entries from row unk_22 with icon, count and
name, the scroll bar and the cursors
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with the cursor's x because $v0 is live at the exit; decision A)
s32 func_8005B5F8( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 shade;
    s32 height;
    s32 i;
    s32 slot;
    s32 id;     // RULE-EXCEPTION: R30, also the count and the cursor's y: retail keeps the
                // three in one pseudo (a count local of its own moves a register)
    s32 w;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        if ( win->unk_20 < 103 ) {
            height = ( D_800D2F88 - 2 ) / 2 * 12;
            func_80057A7C( ( win->unk_20 == 100 ? win->unk_24[0] : win->unk_24[1] ) * height
                           / ( D_800D2D5A - 1 ) + 12 );
        }
        for ( i = 0; i < D_800D2F88; i++ ) {
            slot = i + win->unk_22;
            if ( D_80104E00[slot] != 0 && slot < 256 ) {
                id = D_8010E6C0[slot];
                panel->unk_6 = func_8005B55C( slot, shade );
                func_80057310( ( ( i % 2 ) << 7 ) | 12, i / 2 * 12 + 12, 12, 12, id % 20 * 12,
                               id / 20 * 12, D_80011C3C[id]->unk_0 * 16, 0x1F3 );
            }
        }
        // R36 guess: retail counts on to D_800D2E80 here with an empty body (code compiled out)
        for ( ; i < D_800D2E80; i++ ) {
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = 8;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 256 ) {
                panel->unk_6 = func_8005B55C( i + win->unk_22, shade );
                if ( D_800D2C50 & 0x40000000 ) {
                    id = func_8007E640( i + win->unk_22 );
                } else {
                    id = D_80104E00[i + win->unk_22];
                }
                func_80057704( ( ( i % 2 ) << 7 ) | 116, i / 2 * 12 + 13, D_800D2558, 0, "%2d", id );
            }
        }
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 256 ) {
                id = D_8010E6C0[i + win->unk_22];
                panel->unk_6 = func_8005B55C( i + win->unk_22, shade );
                func_80057704( ( ( i % 2 ) << 7 ) | 24, i / 2 * 12 + 13, D_800D2558, 0,
                               D_80011C3C[id]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        // RULE-EXCEPTION: R30, i and id are the cursor's x and y from here: retail keeps them in
        // the loop index's and the entry id's registers
        i = ( ( ( win->unk_24[0] - win->unk_22 ) % 2 ) << 7 ) + 10;
        id = ( win->unk_24[0] - win->unk_22 ) / 2 * 12 + 12;
        w = 124;
        if ( win->unk_20 == 100 ) {
            func_800574CC( i, id, w, 12, 2 );
        }
        if ( win->unk_20 == 101 ) {
            if ( win->unk_24[0] >= win->unk_22 && win->unk_24[0] < win->unk_22 + D_800D2E80 ) {
                func_800574CC( i, id, w, 12, 1 );
            }
            i = ( ( ( win->unk_24[1] - win->unk_22 ) % 2 ) << 7 ) + 10;
            id = ( win->unk_24[1] - win->unk_22 ) / 2 * 12 + 12;
            func_800574CC( i, id, w, 12, 2 );
        }
        if ( win->unk_20 == 102 ) {
            func_800574CC( i, id, w, 12, 1 );
        }
    }
}

RECT D_800C8960_rects[] = {};
unkWindowHandler_t D_800C8960[6] = {
    func_800584F8,
    func_8005B028,
    func_8005B0B8,
    func_8005B0E0,
    func_8005B5F8,
    func_8005852C
};

/*
================
func_8005BB6C

Window message dispatcher: runs handler msg of D_800C8960 (no panels, no rects)
================
*/
void func_8005BB6C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8960[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8960_rects, 0, 2 );
}

/*
================
func_8005BBC8

Window handler 1 (open)
================
*/
void func_8005BBC8( unkWindow_t *win )
{
    win->unk_20 = 5;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005BC00

Window handler 2 (release): releases the window (no panels)
================
*/
void func_8005BC00( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8005BC28

Window handler 3 (update): runs the cursor and shows the help line of the entry under it
================
*/
s32 func_8005BC28( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;

    cursor = -1;
    changed = 0;
    result = 0;
    if ( win->unk_20 == 5 ) {
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, 2, 2, 1, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            D_800D2C88 = 1;
            result = 0x20000;
            if ( win->unk_24[0] != 0 ) {
                func_80045D3C();
                func_80045E74();
                func_80045DC8();
                func_80045B58( win );
                win->unk_24[0] = 0;
            }
            break;
        case 2:
            result = 0x100000;
            break;
        }
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80017EF4[cursor], changed, 24, 190, 272, 32, 8 );
        return result;
    }
    func_80057208();
    return result;
}

/*
================
func_8005BDA8

Window handler 4 (draw): the two entries of D_80017D70 with their icons, and the cursor
================
*/
void func_8005BDA8( unkWindow_t *win, u_long *ot )
{
    s32 i;

    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        for ( i = 0; i < 2; i++ ) {
            func_80057310( 10, i * 20 + 16, 12, 12, D_80017D70[i]->unk_0 * 12,
                           D_80017D70[i]->unk_1 * 12, D_80017D70[i]->unk_2 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        for ( i = 0; i < 2; i++ ) {
            func_80057704( 22, i * 20 + 17, D_800D2558, 0, D_80017D70[i]->unk_3 );
        }
        func_80057424( 0x3C0, 0x100 );
        func_800574CC( 8, win->unk_24[0] * 20 + 16, 90, 12, 2 );
    }
}

RECT D_800C8978_rects[] = {};
unkWindowHandler_t D_800C8978[6] = {
    func_800584F8,
    func_8005BBC8,
    func_8005BC00,
    func_8005BC28,
    func_8005BDA8,
    func_8005852C
};

/*
================
func_8005BF18

Window message dispatcher: runs handler msg of D_800C8978 (no panels, no rects)
================
*/
void func_8005BF18( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C8978[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8978_rects, 0, 2 );
}

/*
================
func_8005BF74

Returns 0 if entry id is currently unavailable, else 1
================
*/
s32 func_8005BF74( s32 id )
{
    s32 ok;

    ok = 1;
    switch ( id ) {
    case 0x0E:
        if ( D_8012D108.unk_28->unk_10 == 0 ) {
            ok = 0;
        }
        if ( func_80058A08() == 0 ) {
            ok = 0;
        }
        if ( D_80133DD8.unk_410->unk_60.unk_0 != 0 ) {
            ok = 0;
        }
        break;
    case 0x23:
        if ( D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    case 0x2F:
        if ( D_800D2FB4 == 0 || D_80133DD8.unk_410->unk_12 != 0 ) {
            ok = 0;
        }
        break;
    }
    return ok;
}

/*
================
func_8005C054

Empty in retail; func_8005C130 calls it with a character id and a row
================
*/
void func_8005C054( s32 id, s32 arg1 )
{
}

/*
================
func_8005C05C
================
*/
s32 func_8005C05C( unkWindow_t *win )
{
    s32 pos;

    if ( D_800D2C50 & 0x40000000 ) {
        if ( win->unk_20 == 200 ) {
            pos = win->unk_24[0];
        } else {
            pos = win->unk_24[1];
        }
        if ( pos < win->unk_22 || pos >= win->unk_22 + D_800D2E94 ) {
            win->unk_22 = pos & ~1;
        }
        if ( win->unk_1C & 0x8000 ) {
            return 0;
        }
        return D_80134BD8.unk_0[D_800D2C58->unk_2];
    }
    return D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
}

#ifdef NON_MATCHING
/*
================
func_8005C130

Window handler 1 (open)
================
*/
void func_8005C130( unkWindow_t *win )
{
    s32 scale;
    s16 mode;

    if ( func_8005C05C( win ) != 0 ) {
        scale = 2;
    } else {
        scale = 1;
    }
    mode = 200;
    if ( win->unk_1C & 0x8000 ) {
        mode = 201;
    }
    win->unk_20 = mode;
    win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    win->unk_24[0] = win->unk_24[1] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    func_80057DEC( win, D_800DC908, 2 );
    func_80045954( win, D_800D2C58->unk_2 );
    D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
    func_8005C054( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], win->unk_24[0] );
}
#else
// Not matched (schedule; closes with a header change). Retail saves s1 in the first jal slot, so
// scale = 1 lands in the beqz slot. sched1 here gives the func_8005C05C call the top priority,
// because it births $v0 and $v0 is set only once in the function (sched.c birthing_insn_p:
// reg_n_sets == 1). Any second $v0 set ends that: all five permuter families reach exact only
// by giving func_8005C054, func_80045954 or func_80057DEC a return value (ignored here). With
// any one of them non-void in main.h, this draft matches and the other 143 C functions still
// match. Which callee returns a value is open: none of their bodies or asm callers shows it.
// Rechecked under the ruling of 2026-11-27 (implicit int accepted where proven): still open.
// func_8005C054 is empty, func_80057DEC ends in a call, func_80045954 (asm) leaves $v0 a scratch
// value, and no asm caller (func_8005C2A0, func_80095BF4) reads $v0 after any of them.
INCLUDE_ASM("asm/main/nonmatchings/4A38C", func_8005C130);
#endif

/*
================
func_8005C278

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005C278( unkWindow_t *win )
{
    func_80057E68( win, D_800DC908, 2 );
}

#ifdef NON_MATCHING
/*
================
func_8005C2A0

Window handler 3 (update): the list of the current character (D_8010E6C0 view). Mode 200 picks
an entry, mode 201 picks a second one: the same entry is used, another one swaps the two in
the character's list in D_80133DD8
================
*/
s32 func_8005C2A0( unkWindow_t *win )
{
    unkGame_t *game;
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 row;
    s32 result;
    s32 list;
    s32 scale;
    s32 prev;
    s32 id;
    s32 entry;
    char **texts;
    char *text;
    union {
        unkList0_t  e0;
        unkList1_t  e1;
        u8          e2;
    } tmp;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    game = &D_80133DD8;
    refresh = 0;
    cursor = -1;
    changed = 0;
    row = -1;
    result = 0;
    if ( win->unk_1C & 0x8000 ) {
        win->unk_24[0] = win->unk_24[1];
    }
    list = func_8005C05C( win );
    scale = 1;
    if ( list != 0 ) {
        scale = 2;
    }
    D_800D2C58->unk_14[list] = win->unk_22;
    D_800D2C58->unk_1A[list] = win->unk_24[0];
    D_800D2C58->unk_E[list] = D_8010E6C0[win->unk_24[0]];
    switch ( win->unk_20 ) {
    case 200:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / scale, scale, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            win->unk_20 = 201;
            D_800D2C88 = 1;
            win->unk_24[1] = win->unk_24[0];
            break;
        case 2:
            win->unk_20 = 200;
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            win->unk_24[0] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            scale = 1;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_22 = D_800D2C58->unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            win->unk_24[0] = D_800D2C58->unk_1A[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
            scale = 1;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] != 0 ) {
                scale = 2;
            }
            refresh = 1;
            D_800D2F88 = D_800D2E94 = ( win->unk_0.unk_8.h - 48 ) / 12 * scale;
            break;
        }
        row = win->unk_24[0];
        break;
    case 201:
        prev = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88 / scale, scale, 1 ) ) {
        case -1:
            cursor = win->unk_24[1];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( win->unk_24[0] == win->unk_24[1] || ( win->unk_1C & 0x8000 ) ) {
                if ( win->unk_1C & 0x8000 ) {
                    if ( D_8010E6C0[win->unk_24[0]] != 0xFF ) {
                        win->unk_20 = 203;
                        result = 0x80000;
                    } else {
                        D_800D2C88 = 3;
                    }
                } else {
                    win->unk_20 = 202;
                    id = D_8010E6C0[win->unk_24[0]];
                    if ( id != 0xFF && list == 2 && func_80047F74( id ) != 0 && func_80047F00( id ) != 0
                         && func_8005BF74( id ) != 0 ) {
                        D_800D2C88 = 1;
                        if ( func_80047F48( id ) != 0 ) {
                            result = 0x40200;
                            if ( func_80047F48( id ) & 8 ) {
                                result = 0x40600;
                            }
                        } else {
                            result = 0x280000;
                            if ( id == 0x2F ) {
                                result = 0xA04000C;
                            }
                        }
                    } else {
                        D_800D2C88 = 3;
                    }
                }
            } else {
                D_800D2C88 = 1;
                win->unk_20 = 200;
                switch ( list ) {
                case 0:
                    tmp.e0 = game->unk_374[win->unk_24[1]];
                    game->unk_374[win->unk_24[1]] = game->unk_374[win->unk_24[0]];
                    game->unk_374[win->unk_24[0]] = tmp.e0;
                    break;
                case 1:
                    tmp.e1 = game->unk_3A4[win->unk_24[1]];
                    game->unk_3A4[win->unk_24[1]] = game->unk_3A4[win->unk_24[0]];
                    game->unk_3A4[win->unk_24[0]] = tmp.e1;
                    break;
                case 2:
                    tmp.e2 = game->unk_3C4[win->unk_24[1]];
                    game->unk_3C4[win->unk_24[1]] = game->unk_3C4[win->unk_24[0]];
                    game->unk_3C4[win->unk_24[0]] = tmp.e2;
                    break;
                }
                refresh = 1;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 2:
            if ( win->unk_1C & 0x8000 ) {
                win->unk_20 = 200;
                result = 0x60001;
            } else {
                win->unk_20 = 200;
                win->unk_24[0] = win->unk_24[1];
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
        row = win->unk_24[1];
        break;
    case 202:
        row = win->unk_24[1];
        win->unk_20 = 200;
        break;
    case 203:
        refresh = 1;
        row = win->unk_24[1];
        win->unk_20 = 201;
        break;
    }
    if ( refresh ) {
        func_80045954( win, D_800D2C58->unk_2 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        D_800D2F4C = 1;
        entry = D_8010E6C0[cursor];
        texts = D_800C7608[list];
        if ( entry != 0xFF ) {
            text = texts[entry];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        func_80057208();
    } else {
        D_800D2F4C = 0;
        func_8005C054( list, row );
    }
    return result;
}
#else
// Not matched (schedule only: 7 words in the one-byte swap of case 2; the frame matches with the
// RECT above). Retail reads unk_24[0] ahead of the tmp store, which sched.c only allows when that
// store is not a struct/union MEM (true_dependence: MEM_IN_STRUCT_P); `*(u8 *)&tmp` there gives
// retail's schedule (a cast-pun, not source). Retail also adds index + base for unk_3C4 (ours
// base + index); D_80133DD8.unk_3C4 instead of game-> is worse. Open: the case-2 spelling.
// Lane 45: permuter control (15 min): only fake states (do/while, a changed swap) at 585-660.
// Lane near-55 (make why): a schedule, not registers. Block-scoped temps per case (no union) keep
// the frame (2.7 shares the slot at 0x20), but a u8 (or u8[1]) tmp in case 2 goes to a register
// (s0/s1 swap, 116 words); retail's byte is a stack scalar outside any struct: still open
INCLUDE_ASM("asm/main/nonmatchings/4A38C", func_8005C2A0);
#endif

/*
================
func_8005CA40

Returns value, halved when entry index of D_8010E6C0 is unavailable to the current character
================
*/
s32 func_8005CA40( unkWindow_t *win, s32 index, s32 value )
{
    s32 id;
    s32 member;
    s32 ok;
    s32 result;

    id = D_8010E6C0[index];
    if ( D_800D2C50 & 0x40000000 ) {
        if ( win->unk_1C & 0x8000 ) {
            member = 0;
        } else {
            member = D_80134BD8.unk_0[D_800D2C58->unk_2];
        }
        ok = 1;
        if ( !( win->unk_1C & 0x8000 ) ) {
            ok = func_8007E220( id, member );
            if ( ok != 0 && func_8007E340( index, id, member ) == 0 ) {
                ok = 0;
            }
        }
    } else {
        ok = 1;
        if ( !( win->unk_1C & 0x8000 ) ) {
            ok = 0;
            if ( D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2] == 2 ) {
                ok = func_80047F00( id );
                if ( ok != 0 ) {
                    if ( func_80047F74( id ) == 0 ) {
                        ok = 0;
                    }
                    if ( func_8005BF74( id ) == 0 ) {
                        ok = 0;
                    }
                }
            }
        }
    }
    result = value;
    if ( ok == 0 ) {
        result /= 2;
    }
    return result;
}

#ifdef NON_MATCHING
/*
================
func_8005CBB8

Window handler 4 (draw): the list of the current character (D_8010E6C0 view), one or two
columns of icon and name from row unk_22 (list 0 also the bars and the two values of each
entry), the scroll bar, the cursors, and the help line or the count of the entry under the
cursor
================
*/
void func_8005CBB8( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    s32 split;
    s32 list;
    char **names;
    char *name;
    s32 scale;
    s32 height;
    s32 shade;
    s32 i;
    s32 slot;
    s32 id;
    s32 icon;
    s32 row;    // RULE-EXCEPTION: R30, also the icon's CLUT column in the first loop: retail
                // keeps both in one register (s3); a CLUT local of its own moves row to s0
    s32 y;
    s32 w;
    char *text;
    s32 left;
    s32 top;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    split = 144;
    if ( D_800D2C50 & 0x40000000 ) {
        split = 80;
    }
    D_800C8990[1].y = split;
    D_800C8990[0].h = split;
    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        list = func_8005C05C( win );
        names = D_800C75FC[list];
        scale = 1;
        if ( list != 0 ) {
            scale = 2;
        }
        if ( D_800D2F88 < D_800D2D5A ) {
            height = ( D_800D2F88 - scale ) / scale * 12;
            func_80057A7C( ( win->unk_20 == 200 ? win->unk_24[0] : win->unk_24[1] ) * height
                           / ( D_800D2D5A - 1 ) + 12 );
        }
        shade = panel->unk_6;
        for ( i = 0; i < D_800D2F88; i++ ) {
            slot = i + win->unk_22;
            if ( D_8010E6C0[slot] != 0xFF && slot < 64 ) {
                switch ( list ) {
                case 0:
                    icon = 0x104;
                    row = 2;
                    break;
                case 1:
                    icon = 0x105;
                    row = 0;
                    break;
                case 2:
                    if ( ( D_8010E6C0[slot] >> 4 ) & 1 ) {
                        icon = 0x107;
                        row = 11;
                    } else {
                        icon = 0x106;
                        row = 1;
                    }
                    break;
                }
                panel->unk_6 = func_8005CA40( win, i + win->unk_22, shade );
                func_80057310( i % scale * 112 | 12, i / scale * 12 + 12, 12, 12, icon % 20 * 12,
                               icon / 20 * 12, row * 16, 0x1F3 );
            }
        }
        // R36 guess: retail counts on to D_800D2E94 here with an empty body (code compiled out)
        for ( ; i < D_800D2E94; i++ ) {
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2F88; i++ ) {
            id = D_8010E6C0[i + win->unk_22];
            if ( id != 0xFF && i + win->unk_22 < 64 ) {
                panel->unk_6 = func_8005CA40( win, i + win->unk_22, shade );
                D_800D2554.unk_0 = -7;
                name = names[id];
                func_80057704( i % scale * 112 + 24, i / scale * 12 + 13, D_800D2558, 0, "%10s",
                               name + 1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        if ( list == 0 ) {
            for ( i = 0; i < D_800D2F88; i++ ) {
                if ( D_8010E6C0[i + win->unk_22] != 0xFF && i + win->unk_22 < 64 ) {
                    panel->unk_6 = func_8005CA40( win, i + win->unk_22, shade );
                    func_80057310( 132, i * 12 + 14, 24, 8, 144, 0, 0x3C0, 0x107 );
                    func_80057310( 184, i * 12 + 14, 24, 8, 112, 48, 0x3C0, 0x107 );
                }
            }
            func_80057424( 0x380, 0x100 );
            D_800D2554.unk_0 = 6;
            for ( i = 0; i < D_800D2F88; i++ ) {
                if ( D_8010E6C0[i + win->unk_22] != 0xFF && i + win->unk_22 < 64 ) {
                    panel->unk_6 = func_8005CA40( win, i + win->unk_22, shade );
                    // RULE-EXCEPTION: R25, undeclared: retail uses the s16 result unextended
                    // (97C70.h)
                    func_80057704( 156, i * 12 + 15, D_800D2558, 1, "%3d",
                                   func_800AB91C( i + win->unk_22 ) );
                    func_80057704( 208, i * 12 + 15, D_800D2558, 1, "%2d%%",
                                   func_800AB988( i + win->unk_22 ) );
                }
            }
            func_80057424( 0x3C0, 0x100 );
        }
        panel->unk_6 = shade;
        w = 220;
        if ( list != 0 ) {
            w = 108;
        }
        // RULE-EXCEPTION: R30, i is the cursor's x from here: retail keeps it in the loop index's
        // register (a local of its own swaps the x and y registers, here and in EU's build)
        i = ( win->unk_24[0] - win->unk_22 ) % scale * 112 + 10;
        y = ( win->unk_24[0] - win->unk_22 ) / scale * 12 + 12;
        if ( win->unk_20 == 200 ) {
            func_800574CC( i, y, w, 12, 2 );
        }
        if ( win->unk_20 == 201 ) {
            if ( D_800D2C50 & 0x40000000 ) {
                if ( win->unk_24[0] >= win->unk_22 && win->unk_24[0] < win->unk_22 + D_800D2E94
                     && ( win->unk_1C & 0x1000 ) ) {
                    func_800574CC( i, y, w, 12, D_8010E6C0[win->unk_24[0]] != 0xFF
                                   ? D_8010E6C0[win->unk_24[0]] + 2000 : 9000 );
                }
            } else if ( !( win->unk_1C & 0x8000 ) ) {
                if ( win->unk_24[0] >= win->unk_22 && win->unk_24[0] < win->unk_22 + D_800D2E94 ) {
                    func_800574CC( i, y, w, 12, 1 );
                }
            }
            i = ( win->unk_24[1] - win->unk_22 ) % scale * 112 + 10;
            y = ( win->unk_24[1] - win->unk_22 ) / scale * 12 + 12;
            func_800574CC( i, y, w, 12, 2 );
        }
        if ( win->unk_20 == 202 ) {
            func_800574CC( i, y, w, 12, 1 );
        }
        if ( D_800D2F4C != 0 ) {
            func_80057310( 16, 154, 240, 12, 0, 244, 0x3C0, 0x10F );
            func_80057424( 0, 0x1F4 );
        } else {
            if ( win->unk_20 == 200 ) {
                row = win->unk_24[0];
            } else {
                row = win->unk_24[1];
            }
            D_800D2554.unk_0 = -8;
            D_8010DFB8.unk_0[0].n = D_80104E00[row];
            if ( list != 0 ) {
                D_8010DFB8.unk_0[1].n = func_8007E554( list );
            } else {
                D_8010DFB8.unk_0[1].n = func_800AB9D0( row );
            }
            D_8010DFB8.unk_0[2].str = D_8010DFB8.unk_0[0].n >= 10 ? D_80017EFC[9] + 2 : D_80017EFC[9];
            if ( D_8010E6C0[row] != 0xFF ) {
                text = D_80017EFC[list + 6];
            } else {
                text = NULL;
            }
            if ( text != NULL ) {
                left = D_800C8990[1].x;
                top = D_800C8990[1].y + 10;
                func_80057704( left + 16, top, D_800D2558, 0, text );
                D_800D2554.unk_0 = 7;
                func_80057704( left + 160, top, D_800D2558, 0, "%3d/%d", D_8010DFB8.unk_0[0].n,
                               D_8010DFB8.unk_0[1].n );
                func_80057424( 0x3C0, 0x100 );
            }
        }
    }
}
#else
// Not matched (draft): registers only, 3 words. Loop 2 loads the entry straight into id's
// register where retail (and EU) test it in v1 and copy it to s1. Tried: id set before or inside
// the test, u8/s16 id, id also set in loop 1 (spills), id as icon or y, a slot local.
// Lane 45: id set in the body after a bare test, a continue, a second local copied in the body:
// unchanged (the load still goes straight to s1); permuter decl + temps (2 x 17 min): nothing.
// Lane near-55 (make why): id prio 8000 (#17); retail's v1 temp and id must not coalesce, but
// a bare test with id set first in the body still loads into s1 (temp and id share s1)

// interim: the .sdata literals of func_8005CBB8, named while it is still asm (its C will
// use them as string literals)
char D_800D269C[] = "%10s";
char D_800D26A4[] = "%3d";
char D_800D26A8[] = "%2d%%";
char D_800D26B0[] = "%3d/%d";

INCLUDE_ASM("asm/main/nonmatchings/4A38C", func_8005CBB8);
#endif

RECT D_800C8990[2] = {
    { 0, 0, 240, 144 },
    { 0, 144, 240, 32 }
};

unkWindowHandler_t D_800C89A0[6] = {
    func_800584F8,
    func_8005C130,
    func_8005C278,
    func_8005C2A0,
    func_8005CBB8,
    func_8005852C
};

/*
================
func_8005D59C

Window message dispatcher: runs handler msg of D_800C89A0
================
*/
void func_8005D59C( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89A0[msg]( win, arg2, arg3, D_800DC908, D_800C8990, 2, 2 );
}

/*
================
func_8005D5F8

Window handler 1 (open)
================
*/
void func_8005D5F8( unkWindow_t *win )
{
    win->unk_20 = 300;
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC938, 2 );
}

/*
================
func_8005D630

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005D630( unkWindow_t *win )
{
    func_80057E68( win, D_800DC938, 2 );
}

/*
================
func_8005D658

Window handler 3 (update): the five equipment slots of the current character; entry 5 fills the
slots other than 1 and 4 from D_8010E6C0, left/right step through the party

Its stack frame has bytes no instruction touches: GCC 2.7.2 gives a stack slot to every pseudo
that combine leaves dead (a folded slt or sign extension, or the address of a member of
D_80133DD8), so the frame records how the source was written
================
*/
s32 func_8005D658( unkWindow_t *win )
{
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    s32 id;
    char *text;

    cursor = -1;
    changed = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    result = 0;
    switch ( win->unk_20 ) {
    case 300:
        prev = win->unk_24[0];
        switch ( func_80057FF0( win, 6, 6, 1, 0 ) ) {
        case -1:
            cursor = win->unk_24[0];
            if ( prev != cursor || func_80057238() != 0 ) {
                changed = 1;
            }
            break;
        case 1:
            if ( ch->unk_1 & 0x10 ) {
                D_800D2C88 = 3;
            } else {
                D_800D2C88 = 1;
                if ( win->unk_24[0] == 5 ) {
                    for ( slot = 0; slot < 5; slot++ ) {
                        if ( slot != 1 && slot != 4 ) {
                            func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], slot );
                            func_80045E74();
                            while ( D_800D2D5A != 0 ) {
                                D_800D2D5A--;
                                if ( D_80104E00[D_800D2D5A] != 0 ) {
                                    id = D_8010E6C0[D_800D2D5A];
                                    if ( ch->unk_24[slot] < D_80133DD8.unk_174[id] ) {
                                        func_80046EE0( ch, slot, id );
                                    }
                                }
                            }
                        }
                    }
                    win->unk_24[0] = 5;
                } else {
                    result = 0x40005;
                    win->unk_20 = 301;
                    D_800D2C58->unk_6 = win->unk_24[0];
                }
            }
            break;
        case 2:
            win->unk_20 = 300;
            result = 0x20000;
            break;
        case 5:
            D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        case 6:
            D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
            win->unk_24[0] = 0;
            win->unk_22 = 0;
            break;
        }
        break;
    case 301:
        win->unk_20 = 300;
        break;
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( cursor == 5 || ch->unk_24[cursor] < 0 ) {
            text = D_80017EFC[cursor];
        } else {
            text = D_80012B18[ch->unk_24[cursor]];
        }
        func_8005715C( text, changed, 24, 190, 272, 32, 8 );
    } else {
        func_80057208();
    }
    return result;
}

/*
================
func_8005D9F4

Halves value when the current character has flag 0x10 set
================
*/
s32 func_8005D9F4( unkWindow_t *win, s32 value )
{
    if ( D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]].unk_1 & 0x10 ) {
        value /= 2;
    }
    return value;
}

/*
================
func_8005DA60

Window handler 4 (draw): the five equipment slots of the current character, their entries
from D_80011C3C, and the cursor
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail fills the last
// bne slot with li a0 because $v0 is live at the exit; decision A)
s32 func_8005DA60( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    unkCharacter_t *ch;
    s32 shade;
    s32 i;
    s32 y;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source), as in func_8005FE24 and
    // func_800602F8; the window functions use RECTs. R36: declared, unused
    RECT rect;

    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    panel = &win->unk_0;
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        shade = win->unk_0.unk_6;
        win->unk_0.unk_6 = func_8005D9F4( win, shade );
        for ( i = 0; i < 5; i++ ) {
            func_80057310( 8, i * 16 + 16, 32, 8, 80, i * 8, 0x3C0, 0x107 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057310( 38, i * 16 + 12, 12, 12, ch->unk_24[i] % 20 * 12, ch->unk_24[i] / 20 * 12,
                               D_80011C3C[ch->unk_24[i]]->unk_0 * 16, 0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        func_80057310( 36, 108, 72, 8, 176, 0, 0x3C0, 0x107 );
        func_80057424( 0x380, 0x100 );
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < 5; i++ ) {
            if ( ch->unk_24[i] >= 0 ) {
                func_80057704( 50, i * 16 + 13, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        panel->unk_6 = shade;
        if ( win->unk_24[0] != 5 ) {
            y = win->unk_24[0] * 16 + 12;
        } else {
            y = 106;
        }
        if ( win->unk_20 == 300 ) {
            func_800574CC( 8, y, 129, 12, 2 );
        }
        if ( win->unk_20 == 301 ) {
            func_800574CC( 8, y, 129, 12, 1 );
        }
    }
}

RECT D_800C89B8[2] = {
    { 0, 0, 144, 96 },
    { 0, 96, 144, 32 }
};

unkWindowHandler_t D_800C89C8[6] = {
    func_800584F8,
    func_8005D5F8,
    func_8005D630,
    func_8005D658,
    func_8005DA60,
    func_8005852C
};

/*
================
func_8005DDB0

Window message dispatcher: runs handler msg of D_800C89C8
================
*/
void func_8005DDB0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89C8[msg]( win, arg2, arg3, D_800DC938, D_800C89B8, 2, 2 );
}

/*
================
func_8005DE0C

Window handler 1 (open)
================
*/
void func_8005DE0C( unkWindow_t *win )
{
    win->unk_24[0] = 0;
    win->unk_22 = 0;
    func_80057DEC( win, D_800DC968, 2 );
    func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    D_800D2F88 = 14;
}

/*
================
func_8005DE80

Window handler 2 (release): releases the window and its 2 panels
================
*/
void func_8005DE80( unkWindow_t *win )
{
    func_80057E68( win, D_800DC968, 2 );
}

/*
================
func_8005DEA8

Window handler 3 (update): picks an entry of D_8010E6C0 for the current character and shows its
D_80012B18 text; left/right step through the party
================
*/
s32 func_8005DEA8( unkWindow_t *win )
{
    s32 refresh;
    s32 cursor;
    s32 changed;
    s32 result;
    s32 prev;
    unkCharacter_t *ch;
    s32 slot;
    char *text;

    refresh = 0;
    cursor = -1;
    changed = 0;
    result = 0;
    ch = &D_80133DD8.unk_14[D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2]];
    prev = win->unk_24[0];
    switch ( func_80057FF0( win, D_800D2D5A, D_800D2F88, 1, 0 ) ) {
    case -1:
        cursor = win->unk_24[0];
        if ( prev != cursor || func_80057238() != 0 ) {
            changed = 1;
        }
        break;
    case 1:
        slot = win->unk_24[0];
        D_800D2C88 = 1;
        func_80046EE0( ch, D_800D2C58->unk_6, D_80104E00[slot] != 0 ? D_8010E6C0[slot] : -1 );
        refresh = 1;
        // fall through
    case 2:
        result = 0x20000;
        break;
    case 5:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584A8( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    case 6:
        refresh = 1;
        D_800D2C58->unk_2 = func_800584E0( D_800D2C58->unk_2, D_800D2E68 );
        win->unk_24[0] = 0;
        win->unk_22 = 0;
        break;
    }
    if ( refresh ) {
        func_80045BC0( win, D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2], D_800D2C58->unk_6 );
    }
    if ( cursor >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        if ( D_80104E00[cursor] != 0 ) {
            text = D_80012B18[D_80133DD8.unk_174[D_8010E6C0[cursor]]];
        } else {
            text = NULL;
        }
        func_8005715C( text, changed, win->unk_0.unk_8.x,
                       win->unk_0.unk_8.y + win->unk_0.unk_8.h - 32, win->unk_0.unk_8.w, 32, 10 );
        D_800D2F88 = 12;
        if ( cursor - win->unk_22 >= 12 ) {
            win->unk_22++;
        }
    } else {
        func_80057208();
        D_800D2F88 = 14;
    }
    return result;
}

#ifdef NON_MATCHING
/*
================
func_8005E17C

Window handler 4 (draw): the status of the current character beside the D_8010E6C0 list. The
frame pieces, the face (func_80045F84, func_80045FB0), the state icons of unk_1, the icon of
equipment slot D_800D2C58->unk_6, the changed-stat markers of D_801064C0, the list icons from
row unk_22; then the name, level, the two value pairs coloured by func_8004600C, the stats with
the new values beside the changed ones, the slot's entry name, the character's D_800179EC text
(unk_1 clear), the counts and names of the list, and the cursors
================
*/
void func_8005E17C( unkWindow_t *win, u_long *ot )
{
    unkCharacter_t  *ch;
    s32             id;
    s32             i;
    s32             pose;
    s32             col;    // the n's first column in the n sheet, in 8-pixel units
    s32             n;
    s32             count;
    s32             y;      // the cursor's row, in pixels
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    id = D_80133DD8.unk_8.unk_0[D_800D2C58->unk_2];
    ch = &D_80133DD8.unk_14[id];
    if ( win->unk_0.unk_0 == 3 ) {
        func_80057ADC( ot, &win->unk_0 );
        if ( D_800D2F88 < D_800D2D5A ) {
            y = win->unk_24[0] * 12;
            func_80057A7C( y * ( D_800D2F88 - 1 ) / ( D_800D2D5A - 1 ) + 12 );
        }
        func_80046274( ch, D_800D2C58->unk_6, win->unk_24[0] );
        func_80057310( 14, 44, 16, 8, 40, 16, 0x3C0, 0x107 );
        func_80057310( 46, 21, 16, 8, 40, 0, 0x3C0, 0x107 );
        func_80057310( 46, 31, 16, 8, 40, 8, 0x3C0, 0x107 );
        func_80057310( 16, 60, 32, 8, 80, D_800D2C58->unk_6 * 8, 0x3C0, 0x107 );
        for ( i = 0; i < 4; i++ ) {
            func_80057310( 16, i * 10 + 92, 24, 8, 112, i * 8 + 8, 0x3C0, 0x107 );
        }
        for ( i = 0; i < 4; i++ ) {
            func_80057310( 16, i * 10 + 132, 24, 8, 144, i * 8, 0x3C0, 0x107 );
        }
        func_80057310( 16, 172, 24, 8, 56, 0, 0x3C0, 0x107 );
        func_80057424( 0x380, 0x100 );
        n = func_80045F84( id );
        pose = func_80045FB0( ch->unk_4, ch->unk_6, ch->unk_1 );
        col = n % 2 * 9;
        func_80057310( 16, 8, 24, 32, ( pose * 3 + col ) * 8, n / 2 * 32 + 192, n * 16,
                       0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        for ( i = 0; i < 8; i++ ) {
            if ( ch->unk_1 & ( 0x80 >> i ) ) {
                func_80057310( i * 8 + 52, 45, 8, 8, i * 8, 56, 0x3D0, 0x101 );
            }
        }
        func_80057424( 0x380, 0x100 );
        // RULE-EXCEPTION: R30, i is the equipment slot here and below: retail loads it into the
        // loop index's register (s3); a slot local of its own stays in v0
        i = D_800D2C58->unk_6;
        if ( ch->unk_24[i] >= 0 ) {
            func_80057310( 16, 68, 12, 12, ch->unk_24[i] % 20 * 12, ch->unk_24[i] / 20 * 12,
                           D_80011C3C[ch->unk_24[i]]->unk_0 * 16, 0x1F3 );
        }
        func_80057424( 0x340, 0x100 );
        for ( i = 0; i < 8; i++ ) {
            if ( D_801064C0[0][i] != D_801064C0[1][i] ) {
                func_80057310( 68, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
                               D_801064C0[0][i] > D_801064C0[1][i] ? 20 : 8, 0x3D0, 0x109 );
            }
        }
        if ( D_801064C0[0][i] != D_801064C0[1][i] ) {
            // the width of the condition word: a flat index into the 7-byte rows and a test at the
            // top (retail indexes row * 7 + n every pass and tests before the jump back)
            for ( n = 0; ; n++ ) {
                if ( D_80011B4C[0][D_801064C0[0][8] * 7 + n] == ' '
                     || D_80011B4C[0][D_801064C0[0][8] * 7 + n] == '\0' ) {
                    break;
                }
            }
            func_80057310( n * 8 + 48, i * 10 + 91, 8, 12, ( D_801322B8.unk_0 << 1 & 0x18 ) + 176,
                           D_801064C0[0][i] > D_801064C0[1][i] ? 20 : 8, 0x3D0, 0x109 );
        }
        func_80057424( 0x380, 0x100 );
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 64 ) {
                n = D_80133DD8.unk_174[D_8010E6C0[i + win->unk_22]];
                func_80057310( 140, i * 12 + 12, 12, 12, n % 20 * 12, n / 20 * 12,
                               D_80011C3C[n]->unk_0 * 16, 0x1F3 );
            }
        }
        func_80057424( 0x340, 0x100 );
        D_800D2554.unk_0 = -8;
        func_80057704( 52, 7, func_80045FEC( ch ), 0, "%8s", D_80011ABC[id] );
        D_800D2554.unk_0 = 8;
        func_80057704( 30, 42, D_800D2558, 0, "%2d", ch->unk_2 + 1 );
        D_800D2554.unk_0 = 6;
        func_80057704( 62, 19, func_8004600C( ch->unk_4, ch->unk_6 ), 0, "%4d/%4d", ch->unk_4,
                       ch->unk_6 );
        func_80057704( 62, 29, func_8004600C( ch->unk_8, ch->unk_A ), 0, "%4d/%4d", ch->unk_8,
                       ch->unk_A );
        D_800D2554.unk_0 = 7;
        for ( i = 0; i < 7; i++ ) {
            func_80057704( 40, i * 10 + 90, D_800D2558, 0, "%3d", D_801064C0[0][i] );
        }
        func_80057704( 40, 160, D_800D2558, 0, "%2d%%", D_801064C0[0][7] );
        func_80057704( 48, 170, D_800D2558, 0, D_80011B4C[D_801064C0[0][8]] );
        for ( i = 0; i < 7; i++ ) {
            if ( D_801064C0[0][i] > D_801064C0[1][i] ) {
                func_80057704( 80, i * 10 + 90, 7, 0, "%3d", D_801064C0[1][i] );
            } else if ( D_801064C0[0][i] < D_801064C0[1][i] ) {
                func_80057704( 80, i * 10 + 90, 3, 0, "%3d", D_801064C0[1][i] );
            }
        }
        if ( D_801064C0[0][7] > D_801064C0[1][7] ) {
            func_80057704( 80, 160, 7, 0, "%2d%%", D_801064C0[1][7] );
        } else if ( D_801064C0[0][7] < D_801064C0[1][7] ) {
            func_80057704( 80, 160, 3, 0, "%2d%%", D_801064C0[1][7] );
        }
        D_800D2554.unk_0 = -7;
        i = D_800D2C58->unk_6;
        if ( ch->unk_24[i] >= 0 ) {
            func_80057704( 32, 69, D_800D2558, 0, D_80011C3C[ch->unk_24[i]]->unk_1 );
        }
        if ( ch->unk_1 == 0 ) {
            func_80057704( 52, 42, D_800D2558, 0, D_800179EC[id * 6 + ch->unk_2E] );
        }
        D_800D2554.unk_0 = 8;
        for ( i = 0; i < D_800D2F88; i++ ) {
            count = D_80104E00[i + win->unk_22];
            if ( count != 0 && i + win->unk_22 < 64 ) {
                func_80057704( 244, i * 12 + 13, D_800D2558, 0, "%2d", count );
            }
        }
        D_800D2554.unk_0 = -7;
        for ( i = 0; i < D_800D2F88; i++ ) {
            if ( D_80104E00[i + win->unk_22] != 0 && i + win->unk_22 < 64 ) {
                n = D_80133DD8.unk_174[D_8010E6C0[i + win->unk_22]];
                func_80057704( 152, i * 12 + 13, D_800D2558, 0, D_80011C3C[n]->unk_1 );
            }
        }
        func_80057424( 0x3C0, 0x100 );
        func_800574CC( 138, ( win->unk_24[0] - win->unk_22 ) * 12 + 12, 124, 12, 2 );
        func_800574CC( 15, 60, 102, 21, 1 );
    }
}
#else
// Not matched (draft): byte-exact apart from string pooling. Its own "%2d" (0x800D26BC) pools
// with func_8005B5F8's "%2d" (0x800D2698) in this unit, which shifts its .sdata literals by 4
// (with B5F8's literal changed, make diff says MATCH). It becomes exact once the CBB8 | E17C cut
// (0x8005D5F8 or 0x8005DE0C, AGENTS.md section 6 item 3) puts it in a file without B5F8: both
// positions do. EU (cdk): frame 80 = 80, 36 words off.

// interim: the .sdata literals of func_8005E17C, named while it is still asm (its C will
// use them as string literals)
char D_800D26B8[] = "%8s";
char D_800D26BC[] = "%2d";
char D_800D26C0[] = "%4d/%4d";
char D_800D26C8[] = "%3d";
char D_800D26CC[] = "%2d%%";

INCLUDE_ASM("asm/main/nonmatchings/4A38C", func_8005E17C);
#endif

RECT D_800C89E0[2] = {
    { 0, 0, 128, 192 },
    { 128, 0, 144, 192 }
};

unkWindowHandler_t D_800C89F0[6] = {
    func_800584F8,
    func_8005DE0C,
    func_8005DE80,
    func_8005DEA8,
    func_8005E17C,
    func_8005852C
};

/*
================
func_8005EDE4

Window message dispatcher: runs handler msg of D_800C89F0
================
*/
void func_8005EDE4( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800C89F0[msg]( win, arg2, arg3, D_800DC968, D_800C89E0, 2, 2 );
}
