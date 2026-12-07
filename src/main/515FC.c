// 515FC.c -- the Tools window (handlers D_800C8B14); placeholder unit name (R7; boundary
// evidence in reports/units.md)

#define D_800D2E0C_AS_FIELDS    /* decision N: see 472B0.h */
#include "common.h"
#include "main/main.h"

// BUG: this unit was compiled against a loose byte at D_800D2E0C + 6 (the low byte of the record's
// sound field unk_6), not the record (decision N in AGENTS.md): retail reads and writes it with
// lbu/sb, which no access to the s16 member gives
extern u8               D_800D2E12;     // RULE-EXCEPTION: R2, decision N (see above)

/*
================
func_8006210C

First callback of this unit's menu table (D_800C8B14).
================
*/
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page )
{
    char *str;

    win->unk_20 = page;
    win->unk_24[0] = D_80133DD8.unk_14[win->unk_20].unk_0;
    win->unk_24[1] = -1;
    func_80057DEC( win, D_800D29E0_panels, 0 );

    func_80050E4C( win->unk_20 + 500 );
    if ( func_80050E4C( win->unk_20 + 500 ) ) {
        str = D_80017FAC[1];
    } else {
        str = D_80018198[D_80133DD8.unk_434[win->unk_20]];
    }
    func_800540F4( str, 320, win->unk_20 * 16 + 288, 15, 0, 0x303 );
}

/*
================
func_800621F4
================
*/
void func_800621F4( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8006221C

Tools window input: with tools and func_8003050C, moves the cursor over the character's
(win->unk_20) four tools; picking one selects it (func_80030964) and shows its description
(D_80018054), keys 9..11 only select it. Without a picked tool the message closes
================
*/
s32 func_8006221C( unkWindow_t *win )
{
    unkCharacter_t  *ch;
    s32             n;
    s32             i;
    s32             tool;
    s32             show;

    tool = -1;
    show = 0;
    n = 0;
    ch = &D_80133DD8.unk_14[win->unk_20];
    for ( i = 0; i < 4; i++ ) {
        if ( ch->unk_2F[i] != 0xFF ) {
            n++;
        }
    }
    if ( n != 0 && func_8003050C( win->unk_20 ) ) {
        switch ( func_80057FF0( win, n, 1, n, 0 ) ) {
        case -1:
            func_80030964( win->unk_20, win->unk_24[0] );
            tool = ch->unk_2F[win->unk_24[0]];
            if ( win->unk_24[0] != win->unk_24[1] || func_80057238() ) {
                win->unk_24[1] = win->unk_24[0];
                show = 1;
            }
            break;
        case 9:
        case 10:
        case 11:
            func_80030964( win->unk_20, win->unk_24[0] );
            break;
        }
    }
    if ( tool >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80018054[tool], show, 24, 190, 0x110, 0x20, 8 );
        return 0;
    }
    func_80057208();
    return 0;
}

/*
================
func_800623DC

Draws the window of page win->unk_20 (a character id): with func_8003050C set, the selected
tool's name (D_80017FD0) and the character's four tools with the cursor, else a bar; then the
portrait, dimmed to a quarter by the func_80050E4C / func_8003050C tests.
================
*/
#ifdef NON_MATCHING
void func_800623DC( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    unkCharacter_t *chr;
    s32 count;
    s32 shade;
    s32 face;
    s32 i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT rect;

    panel = &win->unk_0;
    if ( panel->unk_0 == 3 ) {
        func_80057ADC( ot, panel );
        count = 0;
        chr = &D_80133DD8.unk_14[win->unk_20];
        for ( i = 0; i < 4; i++ ) {
            if ( chr->unk_2F[i] != 0xFF ) {
                count++;
            }
        }
        shade = panel->unk_6;
        if ( func_8003050C( win->unk_20 ) ) {
            func_80057310( 36, 12, 32, 8, 112, 0, 0x3C0, 0x107 );
            func_80057424( 0x380, 0x100 );
            if ( count ) {
                D_800D2554.unk_0 = -8;
                func_80057704( 68, 9, D_800D2558, 0, D_80017FD0[chr->unk_2F[win->unk_24[0]]] );
                func_80057424( 0x3C0, 0x100 );
            }
            for ( i = 0; i < 4; i++ ) {
                if ( chr->unk_2F[i] != 0xFF ) {
                    func_80057310( i * 24 + 40, 23, 16, 16, chr->unk_2F[i] * 16, 104, 0x3F0,
                                   chr->unk_2F[i] + 0x100 );
                }
            }
            func_80057424( 0x380, 0x100 );
            if ( count ) {
                if ( win->unk_1C & 0x40000000 ) {
                    func_800574CC( win->unk_24[0] * 24 + 36, 21, 23, 19, 2 );
                } else {
                    func_800574CC( win->unk_24[0] * 24 + 37, 22, 22, 18, 1 );
                }
            }
        } else {
            func_80057310( 12, 28, 120, 12, 0, win->unk_20 * 16 + 32, 0x3C0, 0x10F );
            func_80057424( 0x140, 0x100 );
            if ( win->unk_1C & 0x40000000 ) {
                func_800574CC( 8, 27, 128, 14, 2 );
            } else {
                func_800574CC( 8, 28, 128, 12, 1 );
            }
        }
        face = func_80045F84( win->unk_20 );
        if ( D_800D2E12 || func_80050E4C( 0x1F7 ) ) {
            if ( func_80050E4C( win->unk_20 + 500 ) ) {
                panel->unk_6 = shade / 4;
            } else {
                panel->unk_6 = shade;
            }
        } else if ( !func_8003050C( win->unk_20 ) ) {
            panel->unk_6 = shade / 4;
        } else {
            panel->unk_6 = shade;
        }
        func_80057310( 12, 8, 24, 32, face % 2 * 72, face / 2 * 32 + 192, face * 16, 0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        panel->unk_6 = shade;
    }
}
#else
// Not matched (6 words): with the RECT of B3 (EU keeps the same 8 bytes) the frame and the
// registers are retail's. Left: the two dimming paths join in one store of shade / 4 or shade
// (srl), where here each path stores. Tried (2026-12-03): a dim local with one ternary store, the
// dimming test as one ?: condition (both move registers); a permuter run found no exact state.
// (With D_800D2554 an aggregate, 10770.h, its store stays above the load of win->unk_24[0] as
// in retail.)
INCLUDE_ASM("asm/main/nonmatchings/515FC", func_800623DC);
#endif

RECT D_800C8B14_rects[] = {};
unkWindowHandler_t D_800C8B14[6] = {
    func_800584F8, func_8006210C, func_800621F4, func_8006221C, func_800623DC, func_8005852C,
};

/*
================
func_800627A0

Window message dispatcher: runs handler msg of D_800C8B14 (no panels, no rects)
================
*/
void func_800627A0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3, s32 page )
{
    D_800C8B14[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8B14_rects, 0, 2, page );
}
