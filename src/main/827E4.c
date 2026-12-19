// 827E4.c -- purpose open (placeholder unit name, R7): one window (boundary evidence in
// reports/units.md)

#include "common.h"
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 D_800D2E68;

/*
================
func_80093404

Window handler 1 (open)
================
*/
void func_80093404( menuWindow_t *win )
{
    win->unk_20 = 0;
    if ( win->unk_1C & 0x100 ) {
        win->unk_20 = 900;
        win->unk_22 = 0;
        win->unk_24[0] = D_800D2C58->unk_2;
    }
    if ( win->unk_1C & 0x200 ) {
        win->unk_20 = 902;
        win->unk_22 = 0;
        win->unk_24[1] = 0;
    }
    func_80057DEC( win, D_800D2B08_panels, 0 );
}

/*
================
func_80093480

Window handler 2 (release): releases the window (no panels)
================
*/
void func_80093480( menuWindow_t *win )
{
    func_80057E68( win, D_800D2B08_panels, 0 );
}

/*
================
func_800934A8

Window handler 3 (update): modes 900/901 pick a party slot, 902/903 pick a second one
================
*/
s32 func_800934A8( menuWindow_t *win )
{
    UnkCtx_80071C48 *ctx;
    s32 id;
    s32 result;

    D_800D2F28 = 1;
    id = D_80134BD8.unk_0[D_800D2C58->unk_2];
    ctx = D_800D2DB8;
    D_800D2C50 |= 0x02000000;
    result = 0;
    switch ( win->unk_20 ) {
    case 900:
        D_800D2C58->unk_2 = win->unk_24[0];
        switch ( func_80057FF0( win, D_800D2E68, 3, 1, 0 ) ) {
        case 1:
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            switch ( win->unk_28 ) {
            case 3:
                result = 0x40003;
                break;
            case 4:
                result = 0x40004;
                break;
            case 6:
                result = 0x40006;
                break;
            case 7:
                result = 0x40007;
                break;
            default:
                result = 0x80000;
                break;
            }
            if ( result != 0 ) {
                win->unk_20 = 901;
            }
            break;
        case 2:
            D_800D2F28 = 0;
            win->unk_20 = 0;
            D_800D2C50 &= ~0x02000000;
            result = 0x10000;
            break;
        case 3:
            break;
        }
        break;
    case 901:
        win->unk_20 = 900;
        break;
    case 902:
        D_800D2C58->unk_4 = win->unk_24[1];
        switch ( func_80057FF0( win, D_800D2E68, 3, 1, 1 ) ) {
        case 1:
            D_800D2F28 = 0;
            win->unk_20 = 903;
            D_800D2C50 &= ~0x02000000;
            result = 0x280000;
            switch ( win->unk_28 ) {
            case 10:
                if ( id == 2 && ctx->unk_25E8->unk_1C[2].unk_F9 == 4 && !( win->unk_1C & 0x1000 ) ) {
                    result = 0x41203;
                    func_8007F12C( win, D_800D2C58->unk_2, 1 );
                } else {
                    func_8007F12C( win, D_800D2C58->unk_2, 0 );
                }
                break;
            case 1:
            case 3:
                if ( D_800D2F08 == 1 ) {
                    func_8007F12C( win, D_800D2C58->unk_2, 1 );
                } else {
                    func_8007F12C( win, D_800D2C58->unk_2, 0 );
                }
                break;
            }
            break;
        case 2:
            result = 0x10000;
            D_800D2F28 = 0;
            D_800D2C50 &= ~0x02000000;
            D_800D2C58->unk_4 = -1;
            win->unk_20 = 0;
            if ( win->unk_28 == 10 && ( win->unk_1C & 0x1000 ) ) {
                win->unk_20 = 903;
                result = 0x11000;
            }
            break;
        case 3:
            break;
        }
        break;
    case 903:
        win->unk_20 = 902;
        break;
    }
    return result;
}

/*
================
func_80093834

Window handler 4 (draw): per party member the name (coloured by func_80045FEC) and the two
value pairs coloured by func_8004600C, the cursor box of modes 900-902 and the cursor sprites
over the members it points at
================
*/
// R36: no return value; falls off the end as retail does (implicit int: retail leaves the
// delay slots of the two unk_20 tests empty because $v0 is live at the exit; decision A)
s32 func_80093834( menuWindow_t *win, u_long *ot )
{
    menuPanel_t      *panel;
    unkCharacter_t  *ch;
    s32             id;
    s32             i;
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); the window functions use RECTs.
    // R36: declared, unused
    RECT            rect;

    panel = &win->unk_0;
    if ( panel->state != PANEL_OPEN ) {
        return;
    }
    func_80057ADC( ot, panel );
    if ( !( win->unk_1C & 0x40000000 ) && D_800D2C58->unk_2 >= 0 ) {
        win->unk_24[0] = D_800D2C58->unk_2;
    }
    for ( i = 0; i < D_800D2E68; i++ ) {
        func_80057310( 8, i * 21 + 20, 16, 8, 40, 0, 0x3C0, 0x107 );
        func_80057310( 48, i * 21 + 20, 16, 8, 40, 8, 0x3C0, 0x107 );
    }
    func_80057424( 0x380, 0x100 );
    for ( i = 0; i < D_800D2E68; i++ ) {
        id = D_80134BD8.unk_0[i];
        D_800D2554.unk_0 = -8;
        ch = &D_80133DD8.unk_14[id];
        func_80057704( 12, i * 21 + 7, func_80045FEC( ch ), 0, "%8s", D_80011ABC[id] );
        D_800D2554.unk_0 = 6;
        func_80057704( 24, i * 21 + 20, func_8004600C( ch->unk_4, ch->unk_6 ), 1, "%4d",
                       ch->unk_4 );
        func_80057704( 64, i * 21 + 20, func_8004600C( ch->unk_8, ch->unk_A ), 1, "%4d",
                       ch->unk_8 );
    }
    func_80057424( 0x3C0, 0x100 );
    if ( win->unk_20 != 0 ) {
        if ( win->unk_20 == 900 ) {
            if ( win->unk_1C & 0x400 ) {
                func_800574CC( 8, 8, 80, D_800D2E68 * 21, 2 );
            } else {
                func_800574CC( 8, win->unk_24[0] * 21 + 8, 80, 21, 2 );
            }
        }
        if ( win->unk_20 == 901 ) {
            func_800574CC( 8, win->unk_24[0] * 21 + 8, 80, 21, 9000 );
        }
        if ( win->unk_20 == 902 ) {
            if ( win->unk_1C & 0x400 ) {
                func_800574CC( 8, 8, 80, D_800D2E68 * 21, 2 );
            } else {
                func_800574CC( 8, win->unk_24[1] * 21 + 8, 80, 21, 2 );
            }
        }
    }
    if ( win->unk_20 != 0 ) {
        if ( win->unk_20 == 900 ) {
            if ( win->unk_1C & 0x400 ) {
                for ( i = 0; i < D_800D2E68; i++ ) {
                    func_8007E088( ot, panel, D_80134BD8.unk_0[i], 0 );
                }
            } else {
                func_8007E088( ot, panel, D_80134BD8.unk_0[win->unk_24[0]], 0 );
            }
        }
        if ( win->unk_20 == 901 ) {
            func_8007E088( ot, panel, D_80134BD8.unk_0[win->unk_24[0]], 0 );
        }
        if ( win->unk_20 == 902 ) {
            if ( win->unk_1C & 0x400 ) {
                for ( i = 0; i < D_800D2E68; i++ ) {
                    func_8007E088( ot, panel, D_80134BD8.unk_0[i], 0 );
                }
            } else {
                func_8007E088( ot, panel, D_80134BD8.unk_0[win->unk_24[1]], 0 );
            }
        }
        func_80057424( 0x380, 0x100 );
    }
}

RECT D_800CA470_rects[] = {};
menuWindowHandler_t D_800CA470[6] = {
    func_800584F8,
    func_80093404,
    func_80093480,
    func_800934A8,
    func_80093834,
    func_8005852C
};

/*
================
func_80093D4C

Window message dispatcher: runs handler msg of D_800CA470 (no panels, no rects)
================
*/
void func_80093D4C( s32 msg, menuWindow_t *win, s32 arg2, s32 arg3 )
{
    D_800CA470[msg]( win, arg2, arg3, D_800D2B08_panels, D_800CA470_rects, 0, 1 );
}
