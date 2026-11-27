// 41554.c -- the window system: panels, windows, menu sprites, primitive pools and the text box
// (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

s32 D_800D2644 = 0;
s32 D_800D2648 = 0;
s32 D_800D264C = 0;
// interim: the literal of func_80053598, which is still asm; a literal again once it is C
char D_800D2650[] = "%7ld";
u8 D_800D2655 = 0;
s32 D_800D2658 = 0;
s32 D_800D265C = 0;
s16 D_800D2660 = 0;
s32 D_800D2664 = 0;
s32 D_800D2668 = 0;
s32 D_800D266C = 0;
s32 D_800D2670 = 0;
s32 D_800D2674 = 0;
s32 D_800D2678 = 0;

u_long *D_800D29D8;
unkPanel_t *D_800D29DC;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 D_800D2D64;
s32 D_800D2CB0;
s32 D_800D2CB8;
s32 D_800D2CF0;
s32 D_800D2CFC;
s16 D_800D2F60;
s16 D_800D2EE2;
s16 D_800D2EE4;
s16 D_800D2F82;
s16 D_800D2EC6;
s16 D_800D2ED8;
s16 D_800D2F94;
s16 D_800D2F98;
unkTextDelay_t D_800D2E38;
s32 D_800D2E44;
SPRT *D_800D2DB4;
SPRT *D_800D2DA4;
DR_MODE *D_800D2D84;
unkFramePrims_t *D_800D2DAC;
SPRT *D_800D2DBC;
DR_MODE *D_800D2DC8;

/*
================
func_80052174

Sets up the text box D_8012CC18: empties the box list, places its two panels and its glyph
primitives.
================
*/
void func_80052174( void )
{
    D_800D2644 = 0;
    D_800D2C50 &= ~1;
    func_8005529C( &D_8012CC18.unk_8, 0, &D_800C85A4[0], 0x20 );
    func_8005529C( &D_8012CC18.unk_20, 0, &D_800C85A4[3], 0 );
    func_800524C8( &D_8012CC18, D_800DFD00, D_800D2558 | 0x300, 3 );
}

/*
================
func_80052210

Selects the glyph layout in VRAM for the text colour: bit 0x80 picks the 16-line font.
================
*/
void func_80052210( s32 color )
{
    if ( color & 0x80 ) {
        D_800D2F82 = 16;
        D_800D2EE2 = 320;
        D_800D2EE4 = 288;
        D_800D2EC6 = 0;
        D_800D2ED8 = 16;
    } else {
        D_800D2F82 = 12;
        D_800D2EE4 = 500;
        D_800D2EE2 = 0;
        D_800D2EC6 = 64;
        D_800D2ED8 = 0;
    }
    D_800D2F94 = ( color & 0x80 ) ? D_800D2F82 : 8;
    D_800D2F98 = 16;
}

/*
================
func_80052288

Points the glyph sprites of lines first..last-1 at their VRAM rows, and clears the glyph
buffers.
================
*/
void func_80052288( UnkStruct_8012CC18 *box, s32 first, s32 last )
{
    unkTextLine_t *line;
    unkTextPrim_t *prim;
    DR_MODE *mode;
    s32 i;
    s32 j;

    box->unk_0.x = D_800D2EE2;
    box->unk_0.y = D_800D2EE4;
    box->unk_0.w = 4;
    box->unk_0.h = D_800D2F82;
    for ( i = first; i < last; i++ ) {
        line = &box->unk_38[i];
        for ( j = 0; j < 2; j++ ) {
            prim = line->unk_C[j];
            mode = &prim->unk_14;
            prim->unk_0.u0 = ( D_800D2EE2 + i * D_800D2EC6 ) % 64 * 4;
            prim->unk_0.v0 = ( D_800D2EE4 + i * D_800D2ED8 ) % 256;
            prim->unk_0.h = D_800D2F82;
            SetDrawMode( mode, 0, 0,
                         GetTPage( 0, 1, D_800D2EE2 + i * D_800D2EC6, D_800D2EE4 + i * D_800D2ED8 ),
                         &D_800D2548 );
        }
    }
    memset( D_800DFF58, 0, D_800D2F82 * 8 );
    memset( D_800DFE98, 0, D_800D2F82 * 9 );
}

/*
================
func_80052458

Starts every line of the box (at most 5) on str.
================
*/
void func_80052458( UnkStruct_8012CC18 *box, char *str, s32 color, s32 lines )
{
    unkTextLine_t *line;
    s32 i;

    box->unk_A0 = color;
    if ( lines > 5 ) {
        lines = 5;
    }
    box->unk_A2 = lines;
    box->unk_A4 = 0;
    box->unk_A6 = 0;
    box->unk_A8 = 0;
    box->unk_AA = 0;
    box->unk_B8 = 0;
    for ( i = 0; i < box->unk_A2; i++ ) {
        line = &box->unk_38[i];
        line->unk_0 = str;
        line->unk_4 = 0;
        line->unk_6 = 0;
        line->unk_8 = 0;
    }
}

/*
================
func_800524C8

Sets up the glyph sprites of the box; with prims given, adds the box to the box list and gives
each line two of them (one per frame buffer).
================
*/
void func_800524C8( UnkStruct_8012CC18 *box, unkTextPrim_t *prims, s32 color, s32 lines )
{
    unkTextLine_t *line;
    unkTextPrim_t *prim;
    s32 i;
    s32 j;

    if ( prims ) {
        D_8012CB50[D_800D2644++] = box;
    }
    func_80052458( box, NULL, color, lines );
    box->unk_9C = 0;
    for ( i = 0; i < 5; i++ ) {
        line = &box->unk_38[i];
        for ( j = 0; j < 2; j++ ) {
            if ( prims ) {
                line->unk_C[j] = &prims[j];
            }
            prim = line->unk_C[j];
            SetSprt( &prim->unk_0 );
            SetSemiTrans( &prim->unk_0, 0 );
            SetShadeTex( &prim->unk_0, 0 );
            prim->unk_0.clut = GetClut( 960, 271 );
        }
        prims += 2;
    }
}

/*
================
func_800525DC

Opens the text box on str, with as many lines as rect is high (16 pixels each).
================
*/
void func_800525DC( UnkStruct_8012CC18 *box, char *str, RECT *rect, s32 color )
{
    D_800D2C50 |= 1;
    func_80052458( box, str, color, ( rect->h - 16 ) / 16 );
    box->unk_9C = 1;
    box->unk_9E = 0;
    box->unk_B0 = 0;
    box->unk_B4 = 0;
    box->unk_AC = 0;
    D_800D2648 = 0;
    D_800D2E38.unk_0 = 0;
    D_800D2E38.unk_4 = 0;
    D_800D2E44 = 0;
    func_80052210( color );
    func_80052288( box, 0, 5 );
}

/*
================
func_80052684

Closes the text box.
================
*/
void func_80052684( UnkStruct_8012CC18 *box )
{
    box->unk_38[0].unk_0 = NULL;
    box->unk_9C = 0;
    box->unk_AC = 0;
    D_800D2C50 &= ~1;
}

/*
================
func_800526B0
================
*/
void func_800526B0( UnkStruct_8012CC18 *box )
{
    box->unk_9E = 4;
    box->unk_B6 = 0;
    box->unk_B4 = 0;
    box->unk_AC = -box->unk_AC;
}

/*
================
func_800526D0

Renders glyph c and loads it into the VRAM row of column col, after the line's glyphs so far;
advances the line by step.
================
*/
s32 func_800526D0( UnkStruct_8012CC18 *box, unkTextLine_t *line, u16 c, s32 col, s32 step )
{
    u_long *glyph;

    glyph = func_800546A4( c, D_800DFF58, box->unk_A0 );
    box->unk_0.x = D_800D2EE2 + col % box->unk_A2 * D_800D2EC6 + line->unk_6 * ( D_800D2F94 / 4 );
    box->unk_0.y = D_800D2EE4 + col % box->unk_A2 * D_800D2ED8;
    LoadImage( &box->unk_0, glyph );
    line->unk_6++;
    line->unk_4 += step;
    return 0;
}

/*
================
func_80052814

Runs control code code of line (in column col of the box): colours, line breaks and scrolling,
waits (for a button or a time), the end of the text, and the codes that insert a message
argument, a number or a name (pushing the rest of the line on D_801064E8). Returns -1 when the
box restarts from the top, else 0.
================
*/
s32 func_80052814( UnkStruct_8012CC18 *box, unkTextLine_t *line, u16 code, s32 col )
{
    char *str;
    s32 ret;
    s32 n;
    s32 i;

    ret = 0;
    switch ( code ) {
    case 25:
        box->unk_A0 ^= 0x200;
        line->unk_4++;
        break;
    case 24:
        box->unk_A0 ^= 0x100;
        line->unk_4++;
        break;
    case 18:
        n = 0;
        for ( i = 1; i < 4; i++ ) {
            n = n * 10 + ( TEXT_POS( line )[i] - '0' );
        }
        line->unk_4 += 4;
        func_800641E0( n );
        break;
    case 17:
        n = TEXT_POS( line )[1] - '0';
        line->unk_4 += 2;
        box->unk_A0 = ( box->unk_A0 & 0xFF00 ) | n;
        break;
    case 13:
        if ( box->unk_AA != 0 ) {
            box->unk_AA += D_800D2F98 / 8 * D_800D300C;
            if ( box->unk_AA > D_800D2F98 ) {
                box->unk_AA = D_800D2F98;
            }
        } else if ( box->unk_A4 + 1 - box->unk_B8 - box->unk_A6 >= box->unk_A2 ) {
            box->unk_AA = D_800D2F98 / 8 * D_800D300C;
        }
        if ( !( box->unk_AA & ( D_800D2F98 - 1 ) ) ) {
            box->unk_A4++;
            if ( box->unk_A4 - box->unk_B8 - box->unk_A6 >= box->unk_A2 ) {
                box->unk_A6++;
            }
            line->unk_8 = line->unk_6 * D_800D2F94 + 1;
            str = TEXT_POS( line ) + 1;
            line = &box->unk_38[( col + 1 ) % box->unk_A2];
            line->unk_0 = str;
            line->unk_4 = 0;
            line->unk_6 = 0;
            line->unk_8 = 0;
        }
        box->unk_A8 = 0;
        break;
    case 15:
        if ( box->unk_AA != 0 ) {
            box->unk_AA += D_800D2F98 / 8 * D_800D300C;
            if ( box->unk_AA > D_800D2F98 ) {
                box->unk_AA = D_800D2F98;
            }
        } else {
            box->unk_AA = D_800D2F98 / 8 * D_800D300C;
        }
        if ( !( box->unk_AA & ( D_800D2F98 - 1 ) ) ) {
            // RULE-EXCEPTION: R30, retail computes the top line in the loop index (a local of
            // its own moves 13 words)
            i = ( box->unk_A6 + box->unk_B8 ) % box->unk_A2;
            line = &box->unk_38[i % box->unk_A2];
            line->unk_4 = 0;
            line->unk_6 = 0;
            line->unk_8 = 1;
            box->unk_B8++;
            line = &box->unk_38[col % box->unk_A2];
            line->unk_4++;
        }
        box->unk_A8 = 0;
        break;
    case 12:
        str = TEXT_POS( line ) + 1;
        box->unk_A4 = 0;
        box->unk_A6 = 0;
        box->unk_A8 = 0;
        box->unk_AA = 0;
        box->unk_B8 = 0;
        for ( i = 0; i < box->unk_A2; i++ ) {
            box->unk_38[i].unk_0 = str;
            box->unk_38[i].unk_4 = 0;
            box->unk_38[i].unk_6 = 0;
            box->unk_38[i].unk_8 = 0;
        }
        ret = -1;
        break;
    case 16:
        if ( func_80026520() & 0x380000 ) {
            line->unk_4++;
            box->unk_B4 = 0;
            if ( *TEXT_POS( line ) == '\0' && D_800D2648 == 0 ) {
                box->unk_9E = 4;
                box->unk_AC = -box->unk_AC;
            }
        } else {
            if ( box->unk_B4 == 0 ) {
                box->unk_B6 = 0;
            }
            box->unk_B4 = 1;
        }
        break;
    case 21:
        D_800D2E38.unk_0 = TEXT_POS( line )[1] - '0';
        D_800D2E38.unk_0 = D_800D2E38.unk_0 * 10 + TEXT_POS( line )[2] - '0';
        D_800D2E38.unk_4 = D_800D2E38.unk_0;
        line->unk_4 += 3;
        break;
    case 22:
        if ( D_800D2E44 != 0 ) {
            D_800D2E44 -= D_800D300C;
            if ( D_800D2E44 <= 0 ) {
                line->unk_4 += 3;
                box->unk_B4 = 0;
                D_800D2E44 = 0;
                if ( *TEXT_POS( line ) == '\0' && D_800D2648 == 0 ) {
                    box->unk_9E = 4;
                    box->unk_AC = -box->unk_AC;
                }
            }
        } else {
            D_800D2E44 = TEXT_POS( line )[1] - '0';
            D_800D2E44 = D_800D2E44 * 10 + TEXT_POS( line )[2] - '0';
            if ( D_800D2E44 == 0 ) {
                line->unk_4 += 3;
            }
        }
        break;
    case 14:
    case 20:
        box->unk_A0 &= ~0x80;
        func_80052210( box->unk_A0 );
        func_80052288( box, line - box->unk_38, line - box->unk_38 + 1 );
        line->unk_4++;
        break;
    case 0:
    case 23:
    case 26:
    case 27:
        if ( D_800D2648 != 0 ) {
            D_800D2648--;
            line->unk_0 = D_801064E8[D_800D2648];
            line->unk_4 = 0;
            break;
        }
        if ( code == 0 ) {
            box->unk_B4 = 2;
        } else if ( code == 23 || code == 27 ) {
            box->unk_9E = 4;
        } else if ( box->unk_9E == 0 ) {
            if ( code == 0 ) {
                box->unk_9E = 1;
            } else {
                box->unk_9E = TEXT_POS( line )[1] - '0' + 2;
            }
        }
        if ( box->unk_9E != 2 && box->unk_9E != 3 && ( func_80026520() & 0x380000 ) ) {
            func_800526B0( box );
        }
        break;
    case 1:
        n = TEXT_POS( line )[1] - '0';
        line->unk_4 += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->unk_0 = D_8010DFB8.unk_0[n].str;
        line->unk_4 = 0;
        break;
    case 2:
    case 3:
    case 4:
        n = TEXT_POS( line )[1] - '0';
        line->unk_4 += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->unk_0 = D_8012F310;
        line->unk_4 = 0;
        if ( code == 2 ) {
            // RULE-EXCEPTION: R30, retail keeps the number text in str's register (a num local
            // moves 19 words)
            str = func_80064330( D_8010DFB8.unk_0[n].n, 10 );
        }
        if ( code == 3 ) {
            str = func_800643BC( D_8010DFB8.unk_0[n].n, 10 );
        }
        if ( code == 4 ) {
            str = func_800643BC( D_8010DFB8.unk_0[n].n, 16 );
        }
        for ( i = 0; *str != '\0'; i++ ) {
            D_8012F310[i] = *str++;
        }
        D_8012F310[i] = '\0';
        break;
    case 5:
    case 6:
    case 7:
    case 10:
        n = TEXT_POS( line )[1] - '0';
        line->unk_4 += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->unk_4 = 0;
        if ( code == 5 ) {
            if ( n >= 4 ) {
                line->unk_0 = D_80011ABC[D_80133DD8.unk_8.unk_0[0]];
            } else {
                line->unk_0 = D_80011ABC[n];
            }
        }
        if ( code == 6 ) {
            line->unk_0 = D_80011C3C[D_8010DFB8.unk_0[n].n]->unk_1;
        }
        if ( code == 7 ) {
            line->unk_0 = D_80016524[D_8010DFB8.unk_0[n].n] + 1;
        }
        if ( code == 10 ) {
            line->unk_0 = D_80017FD0[D_8010DFB8.unk_0[n].n];
        }
        break;
    case 8:
    case 9:
    case 11:
        n = TEXT_POS( line )[1] - '0';
        line->unk_4 += 2;
        if ( code == 8 ) {
            box->unk_AE = D_8010DFB8.unk_0[n].n;
            box->unk_AC = 14;
        }
        if ( code == 9 ) {
            box->unk_AE = D_8010DFB8.unk_0[n].n + 0x100;
            box->unk_AC = 14;
        }
        if ( code == 11 ) {
            box->unk_AE = D_8010DFB8.unk_0[n].n + 0x200;
            box->unk_AC = 18;
        }
        break;
    }
    return ret;
}

/*
================
func_80053358

Types the open text boxes on: each frame every line shown so far gets its next character, a
printable one once D_800D2E38.unk_4 passes the delay D_800D2E38.unk_0, a control code through
func_80052814.
================
*/
void func_80053358( void )
{
    UnkStruct_8012CC18 *box;
    unkTextLine_t *line;
    s32 i;
    s32 n;
    s32 lines;
    s32 col;
    s32 len;
    u16 code;

    if ( !( D_800D2C50 & 1 ) ) {
        return;
    }
    for ( i = 0; i < D_800D2644; i++ ) {
        box = D_8012CB50[i];
        if ( box->unk_9C == 0 ) {
            continue;
        }
        if ( box->unk_8.unk_0 < 3 || box->unk_8.unk_0 > 5 ) {
            continue;
        }
        for ( n = 0; ; n++ ) {
            lines = box->unk_A4 + 1;
            if ( lines > box->unk_A2 ) {
                lines = box->unk_A2;
            }
            if ( n >= lines ) {
                break;
            }
            col = ( n + box->unk_A6 + box->unk_B8 ) % box->unk_A2;
            line = &box->unk_38[col % box->unk_A2];
            if ( box->unk_A8 != 0 ) {
                box->unk_A8--;
                continue;
            }
            box->unk_A8 = 0;
            if ( line->unk_8 != 0 ) {
                continue;
            }
            if ( func_80054950( (u8 *)TEXT_POS( line ), &len, &code ) ) {
                D_800D2E38.unk_4 += D_800D300C;
                if ( D_800D2E38.unk_0 < D_800D2E38.unk_4 ) {
                    D_800D2E38.unk_4 = 0;
                    if ( func_800526D0( box, line, code, col, len ) ) {
                        break;
                    }
                }
            } else {
                // RULE-EXCEPTION: R30, retail stores the result in the box index
                i = func_80052814( box, line, code, col );
                if ( i == -1 ) {
                    break;
                }
            }
        }
        box->unk_AA &= D_800D2F98 - 1;
    }
}

INCLUDE_RODATA("asm/main/nonmatchings/41554", D_8001169C);

INCLUDE_RODATA("asm/main/nonmatchings/41554", D_800116A8);

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80053598);
#ifdef NON_MATCHING
// not exact (47 of 681 words): same size, frame, CFG, calls and stores; registers only (the
// play time: the /60 constant in $s1, not $s2; the glyph x0 and y0 sums group their terms
// differently; the icon id and palette swap $t1 and $v1; the cursor x adds width + 10 as one
// term in retail). Open
/*
================
func_80053598

Draws the text boxes into ot (buffer buf): the play time panel when the map shows it, then each
open box's lines (glyph sprites placed by the scroll and the box's panel), its icon (unk_AC),
its prompt cursor (unk_B4) and its panel, then the two-line panel of D_8012CC18 (unk_B0) and
the money panel.
================
*/
void func_80053598( u_long *ot, s32 buf )
{
    UnkStruct_8012CC18 *box;
    unkPanel_t *panel;
    unkTextLine_t *line;
    unkTextPrim_t *prim;
    DR_MODE *mode;
    s32 i;
    s32 n;
    s32 y;
    s32 top;
    s32 lines;
    s32 width;
    s32 row;
    s32 hours;
    s32 minutes;
    s32 id;
    s32 pal;

    width = -1;
    row = -1;
    if ( !( D_800D2C50 & 0x60000006 ) && D_8012D108.unk_54 != 0 && ( D_800D2C38 | D_800D2C7C ) == 0 ) {
        D_800D2554.unk_0 = 8;
        hours = D_8012D108.unk_58 / 3600;
        minutes = D_8012D108.unk_58 / 60 - hours * 60;
        func_80057ADC( ot, &D_80117A18 );
        if ( D_8012D108.unk_56 != 0 ) {
            func_80057704( 12, 10, D_800D2558, 0, "%02d:%02d", hours, minutes );
        } else {
            func_80057704( 12, 10, D_800D2558, 0, "%02d:%02d.%d", hours, minutes,
                           D_8012D108.unk_58 % 60 / 6 );
        }
        func_80057424( 0x3C0, 0x100 );
        func_800555A8( &D_80117A18, ot, buf, 1 );
    }
    if ( !( D_800D2C50 & 1 ) ) {
        return;
    }
    for ( i = 0; i < D_800D2644; i++ ) {
        box = D_8012CB50[i];
        if ( box->unk_9C == 0 ) {
            continue;
        }
        panel = &box->unk_8;
        if ( box->unk_8.unk_0 >= 3 && box->unk_8.unk_0 <= 5 ) {
            for ( n = 0, y = 0; ; y += 16, n++ ) {
                lines = box->unk_A4 + 1;
                if ( lines > box->unk_A2 ) {
                    lines = box->unk_A2;
                }
                if ( n >= lines ) {
                    break;
                }
                line = &box->unk_38[( n + box->unk_A6 + box->unk_B8 ) % box->unk_A2 % box->unk_A2];
                if ( line->unk_6 == 0 ) {
                    continue;
                }
                prim = line->unk_C[buf];
                mode = &prim->unk_14;
                prim->unk_0.w = ( line->unk_8 != 0 ) ? line->unk_8 - 1 : line->unk_6 * D_800D2F94;
                prim->unk_0.x0 = box->unk_8.unk_8.x + D_80134268.unk_8 + ABS( D_8012CC18.unk_AC ) + 10;
                prim->unk_0.y0 = box->unk_8.unk_8.y + D_80134268.unk_A + 8
                               + ( ( prim->unk_0.h != 16 ) ? y + 2 : y ) - box->unk_AA;
                if ( line->unk_8 == 0 ) {
                    row = n;
                    width = line->unk_6 * D_800D2F94;
                }
                SetSemiTrans( &prim->unk_0, panel->unk_0 != 3 );
                prim->unk_0.r0 = prim->unk_0.g0 = prim->unk_0.b0 = panel->unk_6;
                AddPrim( ot, &prim->unk_0 );
                AddPrim( ot, mode );
            }
            if ( width < 0 ) {
                width = line->unk_6 * D_800D2F94;
            }
            if ( row < 0 ) {
                lines = box->unk_A4 + 1;
                if ( lines > box->unk_A2 ) {
                    lines = box->unk_A2;
                }
                row = lines - 1;
            }
            if ( D_8012CC18.unk_AC != 0 ) {
                func_80057ADC( ot, panel );
                if ( D_8012CC18.unk_AE >= 0x200 ) {
                    func_80057394( 10, 8, 16, 16, D_8012CC18.unk_AE * 16, 0x68, 0x3F0, D_8012CC18.unk_AE + 0x100 );
                    func_80057424( 0x380, 0x100 );
                } else {
                    id = D_8012CC18.unk_AE;
                    if ( id >= 0x100 ) {
                        if ( id / 16 & 1 ) {
                            id = 0x107;
                            pal = 11;
                        } else {
                            id = 0x106;
                            pal = 1;
                        }
                    } else {
                        pal = D_80011C3C[id]->unk_0;
                    }
                    func_80057394( 10, 10, 12, 12, id % 20 * 12, id / 20 * 12, pal * 16, 0x1F3 );
                    func_80057424( 0x340, 0x100 );
                }
            }
            if ( D_8012CC18.unk_B4 != 0 ) {
                func_80057ADC( ot - 1, panel );
                if ( D_8012CC18.unk_B4 == 1 ) {
                    D_8012CC18.unk_B6 += D_800D300C;
                    if ( !( D_8012CC18.unk_B6 & 0x10 ) ) {
                        top = ( box->unk_8.unk_2 & 1 ) ? ( row + 1 ) * 16 + 10 : panel->unk_8.h - 8;
                        func_80057310( panel->unk_8.w / 2 - 6, top, 12, 12, 0x24, 0xB4, 0x30, 0x1F3 );
                    }
                    func_80057424( 0x340, 0x100 );
                } else {
                    if ( box->unk_9E == 0 && !( D_800D2C50 & 0x20000000 ) ) {
                        func_80057310( ( box->unk_8.unk_2 & 1 ) ? ABS( D_8012CC18.unk_AC ) + ( width + 10 )
                                                                : panel->unk_8.w - 18,
                                       ( box->unk_8.unk_2 & 1 ) ? row * 16 + 10 : panel->unk_8.h - 20,
                                       10, 12, ( ( D_8012CC18.unk_B6 += D_800D300C ) >> 3 & 7 ) * 10 + 0xB0,
                                       0x2C, 0x3D0, 0x109 );
                    }
                    func_80057424( 0x380, 0x100 );
                }
            }
        }
        func_800555A8( panel, ot, buf, 1 );
    }
    if ( D_8012CC18.unk_B0 != 0 && D_8012CC18.unk_20.unk_0 < 6 ) {
        func_80057ADC( ot, &D_8012CC18.unk_20 );
        func_80057AEC( 10, 10, 255, D_800D2F82, ( D_800D2EE2 + D_800D2EC6 * 3 ) % 64,
                       ( D_800D2EE4 + D_800D2ED8 * 3 ) % 256, 0x3C0, 0x10F );
        func_80057BDC( D_800D2EE2 + D_800D2EC6 * 3, D_800D2EE4 + D_800D2ED8 * 3 );
        // the second line's u is that of row 3 too (row 4's is D_800D2EC6 * 4)
        func_80057AEC( 10, 26, 255, D_800D2F82, ( D_800D2EE2 + D_800D2EC6 * 3 ) % 64,
                       ( D_800D2EE4 + D_800D2ED8 * 4 ) % 256, 0x3C0, 0x10F );
        func_80057BDC( D_800D2EE2 + D_800D2EC6 * 4, D_800D2EE4 + D_800D2ED8 * 4 );
        if ( D_8012CC18.unk_B0 < 3 ) {
            func_800574CC( 8, ( D_8012CC18.unk_B0 - 1 ) * 16 | 10, D_8012CC18.unk_B2, D_800D2F82, 2 );
        }
        func_800555A8( &D_8012CC18.unk_20, ot, buf, 1 );
        if ( D_8010E154 != 0 && D_80117A18.unk_0 < 6 ) {
            func_80057ADC( ot, &D_80117A18 );
            D_800D2554.unk_0 = 8;
            func_80057704( 16, 10, D_800D2558, 0, D_800D2650, D_80133DD8.unk_404 );
            func_80057424( 0x3C0, 0x100 );
            func_80057310( 0x4C, 13, 24, 8, 0x90, 0x20, 0x3C0, 0x107 );
            func_80057424( 0x380, 0x100 );
            func_800555A8( &D_80117A18, ot, buf, 1 );
        }
    }
}
#endif

/*
================
func_8005403C

Draws the two lines of D_8010DFB8 at text rows 3 and 4 (in VRAM) and returns the wider width.
================
*/
s32 func_8005403C( s32 flags )
{
    s32 w3;
    s32 w4;

    flags |= 0x40;
    w3 = func_800540F4( D_8010DFB8.unk_0[10].text, D_800D2EE2 + D_800D2EC6 * 3, D_800D2EE4 + D_800D2ED8 * 3,
                        32, 0, flags );
    w4 = func_800540F4( D_8010DFB8.unk_0[11].text, D_800D2EE2 + D_800D2EC6 * 4, D_800D2EE4 + D_800D2ED8 * 4,
                        32, 0, flags );
    return ( w3 > w4 ) ? w3 : w4;
}

/*
================
func_800540F4

Draws up to max characters of str at x, y, through func_800542C0 when flags has 0x40. Skips
the control codes 0x11 and 1..4 with their arguments and widens code 5 by a character name.
Returns the width drawn.
================
*/
s32 func_800540F4( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    s32 width;
    s32 i;
    s32 printable;
    s32 len;
    u16 code;

    width = 0;
    if ( flags & 0x40 ) {
        DrawSync( 0 );
        return func_800542C0( str, x, y, max, stop, flags );
    }
    func_80052210( flags );
    // the arms differ in type (u8 * and char *): retail builds the pointer in one register,
    // which GCC does only for such a mixed conditional
    func_8002EF54( flags << 4 | 3, x, y, max, stop, str ? str : D_800D2564 );
    for ( i = 0; i < max; i++ ) {
        printable = func_80054950( str, &len, &code );
        if ( *str ) {
            str += len;
        }
        if ( printable ) {
            width += D_800D2F94;
            continue;
        }
        if ( code == 0 && stop ) {
            break;
        }
        if ( code == 0x11 ) {
            str++;
            i--;
        }
        if ( code == 0x11 || code == 1 || code == 2 || code == 3 || code == 4 ) {
            str += 2;
            i--;
        }
        if ( code == 5 ) {
            // RULE-EXCEPTION: R30, retail stores the name index in len's stack slot
            len = str[1] - '0';
            str += 2;
            i--;
            width += strlen( D_80011ABC[len] );
        }
    }
    return width;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_800542C0);
#ifdef NON_MATCHING
// NON_MATCHING: same size, CFG, calls and stores; register allocation only. Retail hoists both
// &D_8010EB10 and &D_8010DFB8 into registers ($s6, $s0) and spills x to the stack (reloaded with
// lhu for rect.x); this hoists only &D_8010EB10 and keeps x in $fp. Open
/*
================
func_800542C0

Draws up to max characters of str into VRAM at x, y, one glyph at a time (LoadImage). Control
codes: 0 ends the string (or returns from an inserted one; with stop set it ends the drawing,
else it draws a space), 13 starts a new line, 17 sets the colour, 1..4 insert message argument
n (a string, a decimal, an unsigned decimal or a hex number) and 5 the name of character n.
Returns the width drawn.
================
*/
s32 func_800542C0( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    RECT    rect;
    s32     len;
    u16     code;
    s32     width;
    s32     end;
    s32     printable;
    s32     i;
    s32     j;
    char    *num;

    end = 0;
    i = 0;
    width = 0;
    func_80052210( flags );
    D_800D264C = 0;
    rect.x = x;
    rect.y = y;
    rect.w = 4;
    rect.h = D_800D2F82;
    for ( ; i < max; i++ ) {
        printable = func_80054950( str, &len, &code );
        if ( *str ) {
            str += len;
        }
        if ( !printable ) {
            switch ( code ) {
            case 0:
                if ( D_800D264C != 0 ) {
                    str = D_8010EB10[--D_800D264C];
                    i--;
                    continue;
                }
                end = 1;
                if ( stop ) {
                    i = max + 1;
                } else {
                    code = ' ';
                }
                break;
            case 13:
                rect.x = x;
                rect.y += D_800D2F98;
                continue;
            case 17:
                len = *str++ - '0';
                i--;
                flags = ( flags & 0xFF00 ) | len;
                continue;
            case 1:
                len = *str++ - '0';
                if ( D_800D264C >= 4 ) {
                    D_800D264C--;
                }
                D_8010EB10[D_800D264C] = str;
                str = (u8 *)D_8010DFB8.unk_0[len].str;
                D_800D264C++;
                i--;
                continue;
            case 2:
            case 3:
            case 4:
                len = *str++ - '0';
                if ( D_800D264C >= 4 ) {
                    D_800D264C--;
                }
                D_8010EB10[D_800D264C] = str;
                str = (u8 *)D_8012F310;
                D_800D264C++;
                if ( code == 2 ) {
                    num = func_80064330( D_8010DFB8.unk_0[len].n, 10 );
                }
                if ( code == 3 ) {
                    num = func_800643BC( D_8010DFB8.unk_0[len].n, 10 );
                }
                if ( code == 4 ) {
                    num = func_800643BC( D_8010DFB8.unk_0[len].n, 16 );
                }
                for ( j = 0; *num != '\0'; j++ ) {
                    D_8012F310[j] = *num++;
                }
                D_8012F310[j] = '\0';
                i--;
                continue;
            case 5:
                len = *str++ - '0';
                if ( D_800D264C >= 4 ) {
                    D_800D264C--;
                }
                i--;
                D_8010EB10[D_800D264C] = str;
                D_800D264C++;
                str = (u8 *)D_80011ABC[len];
                continue;
            }
        }
        if ( i <= max ) {
            LoadImage( &rect, func_800546A4( code, D_800DFF58, flags ) );
            if ( flags & 0x40 ) {
                DrawSync( 0 );
            }
            rect.x += D_800D2F94 / 4;
            if ( !end ) {
                width += D_800D2F94;
            }
        }
    }
    return width;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/41554", func_800546A4);
#ifdef NON_MATCHING
// not exact (draft): same calls and loop nest; retail keeps colour's 0x80 bit in its own
// register, copies fg and sh before the row loop and indexes the shade per pixel, and its
// register map differs throughout. Open.
/*
================
func_800546A4

Renders glyph c into buf as 4-bit pixels in the palette entry of colour (bits 0-3), 16 rows wide
for the 16-line font (bit 0x80), with the drop shadow of bits 8 and 9 through the second buffer
D_800DFE98. Returns buf.
================
*/
u_long *func_800546A4( u16 c, u_long *buf, s16 color )
{
    u8 *glyph;
    u8 *dst;
    u8 *shade;
    s32 dx;
    s32 dy;
    u32 pal;
    s32 fg;
    s32 sh;
    s32 last;
    u16 bits;
    s16 i;
    s16 j;

    dx = (u16)color >> 8 & 1;
    dy = (u16)color >> 9 & 1;
    pal = D_800C75AC[color & 0xF];
    fg = pal & 0xF;
    sh = ( pal & 0xF0 ) >> 4;
    last = ( color & 0x80 ) ? 15 : 11;
    glyph = func_80054A38( c );
    shade = (u8 *)D_800DFE98;
    if ( color & 0x200 ) {
        shade += 8;
    }
    for ( i = 0; i < D_800D2F82 * 9 / 4; i++ ) {
        buf[i] = 0;
        D_800DFE98[i] = 0;
    }
    if ( glyph == (u8 *)-1 ) {
        return buf;
    }
    dst = (u8 *)buf;
    for ( i = 0; i < last + 1; i++ ) {
        bits = *glyph << 8;
        if ( color & 0x80 ) {
            glyph++;
            bits = *glyph | glyph[-1] << 8;
        }
        if ( i == last ) {
            bits = 0;
        }
        for ( j = 0; j < 16; j++ ) {
            if ( bits >> ( 15 - j ) & 1 ) {
                *dst |= fg << 4;
                *shade |= sh << 4;
            } else {
                *dst &= fg;
                *shade &= sh;
            }
            if ( j & 1 ) {
                *dst |= shade[-dy * 8 - dx];
                if ( dx && dy ) {
                    *dst |= shade[-dx];
                }
                dst++;
                if ( dx ) {
                    *shade >>= 4;
                } else {
                    shade++;
                }
            } else {
                *dst >>= 4;
                if ( dx ) {
                    shade++;
                } else {
                    *shade >>= 4;
                }
            }
        }
        glyph++;
    }
    return buf;
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80054950);
#ifdef NON_MATCHING
// not exact: the Shift-JIS switch and its shared stores match with the pair in its own sjis;
// left: retail keeps c in $v1 and printable in $a3 (here swapped), copies the pair into c's
// register, and compares c unsigned without the u8 masks (u8 c gives the masks, s32/u32 c
// loses the copy). Register/schedule wall, open.
/*
================
func_80054950

Reads one character of str into *code: a Shift-JIS pair (len 2; the brackets and the ideographic
space map to ASCII, others to '=' in the 8-wide font) or one byte (len 1; '=' above 0x7F).
Returns 0 for a control character.
================
*/
s32 func_80054950( u8 *str, s32 *len, u16 *code )
{
    s32 printable;
    u8 c;
    s32 sjis;

    printable = 0;
    *len = 1;
    c = *str++;
    *code = c;
    if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
        sjis = c << 8 | *str;
        *code = sjis;
        switch ( sjis ) {
        case 0x8140:
            *code = ' ';
            break;
        case 0x8175:
            *code = '@';
            break;
        case 0x8177:
            *code = '~';
            break;
        case 0x8178:
            *code = '^';
            break;
        default:
            if ( D_800D2F94 == 8 ) {
                *code = '=';
            }
            break;
        }
        *len = 2;
        printable = 1;
    } else {
        if ( c >= 0x20 && c < 0x80 ) {
            printable = 1;
        }
        if ( c >= 0x80 ) {
            *code = '=';
            printable = 1;
        }
    }
    return printable;
}
#endif

/*
================
func_80054A38

Returns the bitmap of character c: from the kanji ROM in the 16-line font, else from font
D_800D2655 of D_8001F110.
================
*/
u8 *func_80054A38( u16 c )
{
    u8 *font;
    u8 *glyph;

    if ( D_800D2F82 == 16 ) {
        glyph = (u8 *)Krom2RawAdd( c );
    } else {
        font = D_8001F110[D_800D2655];
        glyph = font + ( c - ' ' ) * 16;
    }
    return glyph;
}

/*
================
func_80054A9C
================
*/
void func_80054A9C( void )
{
    D_800D2D64 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80054AA8);
#ifdef NON_MATCHING
// not exact: same calls, CFG and stores; retail's frame is 8 bytes larger (a phantom slot) and
// it keeps rec in $s0 and the primitive pointers in $s1 (here swapped). Index and pointer forms
// of the sprite loop, chained or macro UV stores and declaration order are flat or worse.
// Register wall, open.
/*
================
func_80054AA8

Empties the panel list and sets up the panel primitive records of both frame buffers.
================
*/
void func_80054AA8( void )
{
    unkPanelPrims_t *rec;
    SPRT *sprt;
    s32 i;
    s32 j;
    s32 k;

    D_800D2658 = 0;
    D_800D2D64 = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 12; j++ ) {
            rec = &D_800D30B0[i][j];
            sprt = rec->unk_C;
            for ( k = 0; k < 9; k++ ) {
                SetSprt( sprt );
                SetSemiTrans( sprt, 0 );
                SetShadeTex( sprt, 0 );
                sprt->u0 = 0;
                sprt->v0 = 0;
                sprt++;
            }
            SetTile( &rec->unk_1BC );
            setSemiTrans( &rec->unk_1BC, 1 );
            SetDrawMode( &rec->unk_1D8, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
            SetPolyG4( &rec->unk_12C[0] );
            SetSemiTrans( &rec->unk_12C[0], 1 );
            rec->unk_12C[0].r0 = rec->unk_12C[0].g0 = rec->unk_12C[0].b0 = rec->unk_12C[0].r1 =
                rec->unk_12C[0].g1 = rec->unk_12C[0].b1 = rec->unk_12C[0].r3 =
                rec->unk_12C[0].g3 = rec->unk_12C[0].b3 = 0;
            SetPolyG4( &rec->unk_12C[1] );
            SetSemiTrans( &rec->unk_12C[1], 1 );
            rec->unk_12C[1].r1 = rec->unk_12C[1].g1 = rec->unk_12C[1].b1 = rec->unk_12C[1].r3 =
                rec->unk_12C[1].g3 = rec->unk_12C[1].b3 = 0;
            SetPolyG4( &rec->unk_12C[2] );
            SetSemiTrans( &rec->unk_12C[2], 1 );
            rec->unk_12C[2].r0 = rec->unk_12C[2].g0 = rec->unk_12C[2].b0 = rec->unk_12C[2].r2 =
                rec->unk_12C[2].g2 = rec->unk_12C[2].b2 = rec->unk_12C[2].r3 =
                rec->unk_12C[2].g3 = rec->unk_12C[2].b3 = 0;
            SetPolyG4( &rec->unk_12C[3] );
            SetSemiTrans( &rec->unk_12C[3], 1 );
            rec->unk_12C[3].r2 = rec->unk_12C[3].g2 = rec->unk_12C[3].b2 = rec->unk_12C[3].r3 =
                rec->unk_12C[3].g3 = rec->unk_12C[3].b3 = 0;
            SetDrawMode( &rec->unk_1E4, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
        }
    }
}
#endif

/*
================
func_80054CD8

Places the primitives of rec on the panel rect (shifted by the screen offset of D_80134268):
the draw area inside the frame (lower by buf times D_80134268.unk_E), the nine frame sprites by
the layout D_800C8774 (negative offsets and sizes count from the far edge), the background tile
and the four shaded edges.
================
*/
void func_80054CD8( unkPanelPrims_t *rec, RECT *rect, s32 buf )
{
    RECT area;
    SPRT *sprt;
    s32 i;

    area.x = rect->x + 8 + D_80134268.unk_8;
    area.y = rect->y + 8 + buf * D_80134268.unk_E + D_80134268.unk_A;
    area.w = rect->w - 16;
    area.h = rect->h;
    func_8002E8C0( &area );
    SetDrawArea( &rec->unk_0, &area );
    sprt = rec->unk_C;
    for ( i = 0; i < 9; i++, sprt++ ) {
        sprt->x0 = ( ( D_800C8774[i].x >= 0 ) ? rect->x + D_800C8774[i].x
                                              : rect->x + rect->w + D_800C8774[i].x ) + D_80134268.unk_8;
        sprt->y0 = ( ( D_800C8774[i].y >= 0 ) ? rect->y + D_800C8774[i].y
                                              : rect->y + rect->h + D_800C8774[i].y ) + D_80134268.unk_A;
        sprt->w = ( D_800C8774[i].w < 0 ) ? rect->w + D_800C8774[i].w : D_800C8774[i].w;
        sprt->h = ( D_800C8774[i].h < 0 ) ? rect->h + D_800C8774[i].h : D_800C8774[i].h;
    }
    rec->unk_1BC.x0 = rect->x + D_80134268.unk_8;
    rec->unk_1BC.y0 = rect->y + D_80134268.unk_A;
    rec->unk_1BC.w = rect->w;
    rec->unk_1BC.h = rect->h;
    setXY4( &rec->unk_12C[0],
            rect->x + rect->w + D_80134268.unk_8, rect->y + 8 + D_80134268.unk_A,
            rect->x + rect->w + 8 + D_80134268.unk_8, rect->y + 8 + D_80134268.unk_A,
            rect->x + rect->w + D_80134268.unk_8, rect->y + 16 + D_80134268.unk_A,
            rect->x + rect->w + 8 + D_80134268.unk_8, rect->y + 16 + D_80134268.unk_A );
    setXY4( &rec->unk_12C[1],
            rect->x + rect->w + D_80134268.unk_8, rect->y + 16 + D_80134268.unk_A,
            rect->x + rect->w + 8 + D_80134268.unk_8, rect->y + 16 + D_80134268.unk_A,
            rect->x + rect->w + D_80134268.unk_8, rect->y + rect->h + D_80134268.unk_A,
            rect->x + rect->w + 8 + D_80134268.unk_8, rect->y + rect->h + 8 + D_80134268.unk_A );
    setXY4( &rec->unk_12C[2],
            rect->x + 8 + D_80134268.unk_8, rect->y + rect->h + D_80134268.unk_A,
            rect->x + 16 + D_80134268.unk_8, rect->y + rect->h + D_80134268.unk_A,
            rect->x + 8 + D_80134268.unk_8, rect->y + rect->h + 8 + D_80134268.unk_A,
            rect->x + 16 + D_80134268.unk_8, rect->y + rect->h + 8 + D_80134268.unk_A );
    setXY4( &rec->unk_12C[3],
            rect->x + 16 + D_80134268.unk_8, rect->y + rect->h + D_80134268.unk_A,
            rect->x + rect->w + D_80134268.unk_8, rect->y + rect->h + D_80134268.unk_A,
            rect->x + 16 + D_80134268.unk_8, rect->y + rect->h + 8 + D_80134268.unk_A,
            rect->x + rect->w + 8 + D_80134268.unk_8, rect->y + rect->h + 8 + D_80134268.unk_A );
}

/*
================
func_80055204

Places the panel at rect.
================
*/
void func_80055204( unkPanel_t *panel, RECT *rect )
{
    panel->unk_8.x = rect->x;
    panel->unk_8.y = rect->y;
    panel->unk_8.w = rect->w;
    panel->unk_8.h = rect->h;
}

/*
================
func_80055234
================
*/
void func_80055234( unkPanel_t *panel, s16 bright )
{
    panel->unk_6 = bright;
}

/*
================
func_8005523C

Empty in retail.
================
*/
void func_8005523C( void )
{
}

/*
================
func_80055244

Places the panel at rect with the given flags; without flag 0x10 it starts closed (state 6).
================
*/
void func_80055244( unkPanel_t *panel, RECT *rect, s32 flags )
{
    if ( !( flags & 0x10 ) ) {
        panel->unk_0 = 6;
    } else {
        flags &= ~0x10;
    }
    panel->unk_2 = flags;
    func_80055204( panel, rect );
    func_80055234( panel, 0x80 );
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_8005529C);
#ifdef NON_MATCHING
// not exact: retail's frame is 0x28, 16 bytes more than this body needs, with no stack access
// in them (a phantom frame; AGENTS.md "Checkerconventies"). Same instructions otherwise. An
// unused RECT, s16/s8 arg1, a split counter and the assignment inside the call are flat. Open.
/*
================
func_8005529C

Adds the panel to the panel list D_8012CF20 and places it.
================
*/
void func_8005529C( unkPanel_t *panel, s32 arg1, RECT *rect, s32 flags )
{
    D_8012CF20[D_800D2658++] = panel;
    func_80055244( panel, rect, flags );
}
#endif

/*
================
func_800552DC

Places the panel when rect is given; otherwise only sets its flags.
================
*/
void func_800552DC( unkPanel_t *panel, RECT *rect, s32 flags )
{
    if ( rect ) {
        func_80055244( panel, rect, flags );
    } else {
        panel->unk_2 = flags;
    }
}

/*
================
func_8005530C
================
*/
void func_8005530C( unkPanel_t *panel, RECT *rect, s32 flags )
{
    func_800552DC( panel, rect, flags );
    if ( panel->unk_0 != 3 ) {
        panel->unk_0 = ( ( panel->unk_2 & 3 ) == 3 ) ? 3 : 1;
    }
    if ( D_800D2C50 & 4 ) {
        panel->unk_0 = 3;
    }
}

/*
================
func_8005537C

Starts closing the panel (state 4), unless it is closed already.
================
*/
void func_8005537C( unkPanel_t *panel )
{
    if ( panel->unk_0 != 6 ) {
        panel->unk_0 = 4;
    }
}

/*
================
func_80055398
================
*/
s32 func_80055398( unkPanel_t *panel )
{
    return panel->unk_0 == 6;
}

/*
================
func_800553AC

Panel state 1: opens the panel, at once with flag 8.
================
*/
void func_800553AC( unkPanel_t *panel )
{
    if ( panel->unk_2 & 8 ) {
        panel->unk_6 = 0x80;
        func_8005546C( panel );
    } else {
        panel->unk_6 = 0;
        panel->unk_0++;
    }
}

/*
================
func_800553F8

Panel state 2: fades the panel in.
================
*/
void func_800553F8( unkPanel_t *panel )
{
    panel->unk_6 = ( panel->unk_6 + D_800D300C * 16 <= 0x80 ) ? panel->unk_6 + D_800D300C * 16
                                                              : 0x80;
    if ( panel->unk_6 >= 0x80 ) {
        panel->unk_6 = 0x80;
        panel->unk_0++;
    }
}

/*
================
func_8005546C

Panel state 3: open.
================
*/
void func_8005546C( unkPanel_t *panel )
{
    panel->unk_0 = 3;
}

/*
================
func_80055478

Panel state 4: closes the panel, at once with flag 8.
================
*/
void func_80055478( unkPanel_t *panel )
{
    if ( panel->unk_2 & 8 ) {
        panel->unk_6 = 0;
        func_80055508( panel );
    } else {
        panel->unk_6 = 0x80;
        panel->unk_0++;
    }
}

/*
================
func_800554C4

Panel state 5: fades the panel out.
================
*/
void func_800554C4( unkPanel_t *panel )
{
    // R36: D_800D300C is unsigned, so the clamp at 0 compares unsigned and is always true (> 0
    // does not match); retail keeps only the test's volatile load. The test below clamps
    panel->unk_6 = ( panel->unk_6 - D_800D300C * 16 >= 0 ) ? panel->unk_6 - D_800D300C * 16 : 0;
    if ( panel->unk_6 <= 0 ) {
        panel->unk_6 = 0;
        panel->unk_0++;
    }
}

/*
================
func_80055508

Panel state 6: closed.
================
*/
void func_80055508( unkPanel_t *panel )
{
    panel->unk_6 = 0;
    panel->unk_0 = 6;
}

/*
================
func_80055518

Steps every panel of the panel list through its state handler (states 1..5; a closed panel,
state 6, rests).
================
*/
void func_80055518( void )
{
    s32 i;

    for ( i = 0; i < D_800D2658; i++ ) {
        if ( D_8012CF20[i]->unk_0 < 6 ) {
            D_800C87D4[D_8012CF20[i]->unk_0]( D_8012CF20[i] );
        }
    }
}

/*
================
func_800555A8

Draws the panel into ot from its next primitive record of frame buffer buf: the nine frame
sprites in its style (flags bits 14-15) unless flag 1 or 0x44, the background (dimmed by flag
0x40 or 0x04), and unless flag 2 the gradient edges at ot[depth]. An open plain panel is
opaque; every other one semi-transparent.
================
*/
void func_800555A8( unkPanel_t *panel, u_long *ot, s32 buf, s32 depth )
{
    unkPanelPrims_t *rec;
    SPRT *sprt;
    DR_MODE *win;
    POLY_G4 *edge;
    TILE *tile;
    RECT tw;
    s32 semi;
    u_long *edgeOt;
    s32 style;
    s32 i;

    edgeOt = &ot[depth];
    semi = !( panel->unk_0 == 3 && !( panel->unk_2 & 0x44 ) );
    rec = &D_800D30B0[buf][D_800D2D64++];
    func_80054CD8( rec, &panel->unk_8, buf );
    if ( panel->unk_0 < 6 && ( panel->unk_2 & 0x20 ) ) {
        AddPrim( ot, &rec->unk_0 );
    }
    if ( !( panel->unk_2 & 1 ) ) {
        style = panel->unk_2 >> 14 & 3;
        if ( !( panel->unk_2 & 0x44 ) ) {
            sprt = rec->unk_C;
            win = rec->unk_C0;
            for ( i = 0; i < 9; i++, sprt++, win++ ) {
                sprt->r0 = sprt->g0 = sprt->b0 = panel->unk_6;
                SetSemiTrans( sprt, semi );
                sprt->clut = D_800C87BC[style].unk_2;
                AddPrim( ot, sprt );
                tw.x = D_800C872C[i].x + D_800C87BC[style].unk_4;
                tw.y = D_800C872C[i].y + D_800C87BC[style].unk_5;
                tw.w = D_800C872C[i].w;
                tw.h = D_800C872C[i].h;
                SetTexWindow( win, &tw );
                AddPrim( ot, win );
            }
            SetDrawMode( &rec->unk_1CC, 0, 0, D_800C87BC[style].unk_0, NULL );
            AddPrim( ot, &rec->unk_1CC );
        }
        if ( semi ) {
            tile = &rec->unk_1BC;
            if ( panel->unk_2 & 0x40 ) {
                tile->r0 = tile->g0 = tile->b0 = panel->unk_6 / 2;
            } else if ( panel->unk_2 & 4 ) {
                tile->r0 = tile->g0 = tile->b0 = panel->unk_6 / 3;
            } else {
                tile->r0 = tile->g0 = tile->b0 = panel->unk_6;
            }
            AddPrim( ot, tile );
            AddPrim( ot, &rec->unk_1D8 );
        }
    }
    if ( !( panel->unk_2 & 2 ) ) {
        edge = rec->unk_12C;
        edge->r2 = edge->g2 = edge->b2 = panel->unk_6;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->unk_6;
        edge->r2 = edge->g2 = edge->b2 = panel->unk_6;
        AddPrim( edgeOt, edge++ );
        edge->r1 = edge->g1 = edge->b1 = panel->unk_6;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->unk_6;
        edge->r1 = edge->g1 = edge->b1 = panel->unk_6;
        AddPrim( edgeOt, edge );
        AddPrim( edgeOt, &rec->unk_1E4 );
    }
}

/*
================
func_80055944
================
*/
void func_80055944( void )
{
    D_800D265C = 0;
    D_800D2CB8 = 0;
    D_800D2CB0 = 0;
}

/*
================
func_80055958
================
*/
UnkSprite_8012F4A8 *func_80055958( s32 i )
{
    return D_8012F2C0[i];
}

/*
================
func_80055970
================
*/
void func_80055970( UnkSprite_8012F4A8 *sprite, s32 u, s32 v )
{
    sprite->unk_18 = u;
    sprite->unk_19 = v;
}

/*
================
func_8005597C
================
*/
void func_8005597C( UnkSprite_8012F4A8 *sprite, s32 x, s32 y )
{
    sprite->unk_0 = x - D_800D2CB0;
    sprite->unk_2 = y - D_800D2CB8;
}

/*
================
func_80055998
================
*/
void func_80055998( UnkSprite_8012F4A8 *sprite, s32 w, s32 h )
{
    sprite->unk_4 = w;
    sprite->unk_6 = h;
}

/*
================
func_800559A4
================
*/
void func_800559A4( UnkSprite_8012F4A8 *sprite, s32 bright, s32 idx )
{
    sprite->unk_16[idx] = bright;
}

/*
================
func_800559B0
================
*/
void func_800559B0( UnkSprite_8012F4A8 *sprite, s32 on )
{
    if ( on ) {
        sprite->unk_10 |= 0x2001;
    } else {
        sprite->unk_10 &= ~0x2001;
    }
    if ( sprite->unk_10 & 1 ) {
        func_800559A4( sprite, 0xFF, 0 );
    }
}

/*
================
func_80055A04

Adds the sprite to the sprite list and sets it up at pos with the 16x16 icon at tex (u, v, then
the CLUT's x, y): per frame buffer a textured quad and a grey shade.
================
*/
void func_80055A04( UnkSprite_8012F4A8 *sprite, UnkPrims_800DC548 *prims, s16 *pos, s16 *tex )
{
    unkSpritePrim_t *prim;
    s32 i;

    if ( prims ) {
        D_8012F2C0[D_800D265C] = sprite;
        D_8012F340[D_800D265C] = D_800D265C;
        sprite->unk_10 = 8;
        func_8005597C( sprite, pos[0], pos[1] );
        func_80055998( sprite, 16, 16 );
        func_80055970( sprite, tex[0], tex[1] );
        sprite->unk_16[1] = 0x80;
        sprite->unk_16[0] = 0x80;
        for ( i = 0; i < 2; i++ ) {
            sprite->unk_8[i] = &prims->unk_0[i];
            SetPolyFT4( &prims->unk_0[i].unk_C );
            SetSemiTrans( &prims->unk_0[i].unk_C, 0 );
            SetShadeTex( &prims->unk_0[i].unk_C, 0 );
            prims->unk_0[i].unk_C.clut = GetClut( tex[2], tex[3] );
            prims->unk_0[i].unk_C.tpage = GetTPage( 0, 1, 896, 256 );
            prim = sprite->unk_8[i];
            SetPolyF4( &prim->unk_34 );
            SetSemiTrans( &prim->unk_34, 1 );
            SetShadeTex( &prim->unk_34, 1 );
            setRGB0( &prim->unk_34, 0x20, 0x20, 0x20 );
        }
        D_800D265C++;
    }
}

/*
================
func_80055B7C
================
*/
void func_80055B7C( s32 i )
{
    D_8012F2C0[i]->unk_10 &= ~0x8000;
}

/*
================
func_80055BA4

Finds the first shown sprite whose box holds x, y and marks it hovered (0x8000), clearing the
mark on all others. Returns that sprite's index + 1 and keeps x, y relative to it in
D_800D2CB0, D_800D2CB8; 0 when none.
================
*/
s32 func_80055BA4( s32 x, s32 y )
{
    UnkSprite_8012F4A8 *sprite;
    s32 hit;
    s32 i;
    s32 idx;
    s32 halfW;
    s32 halfH;
    s32 dx;
    s32 dy;

    hit = 0;
    for ( i = 0; i < D_800D265C; i++ ) {
        idx = D_8012F340[i];
        sprite = D_8012F2C0[idx];
        halfW = sprite->unk_4 / 2;
        dx = ABS( x - ( sprite->unk_0 + halfW ) );
        halfH = sprite->unk_6 / 2;
        dy = ABS( y - ( sprite->unk_2 + halfH ) );
        if ( ( sprite->unk_10 & 1 ) && dx < halfW && dy < halfH ) {
            if ( !hit ) {
                hit = idx + 1;
                sprite->unk_10 |= 0x8000;
            } else {
                sprite->unk_10 &= ~0x8000;
            }
        } else {
            sprite->unk_10 &= ~0x8000;
        }
    }
    if ( hit ) {
        sprite = D_8012F2C0[hit - 1];
        D_800D2CB0 = ABS( x - sprite->unk_0 );
        D_800D2CB8 = ABS( y - sprite->unk_2 );
    }
    return hit;
}

/*
================
func_80055D04

Steps the sprites: a raised (0x4000) or hovered (0x8000) sprite moves to the front of the
sprite order; a blinking one (0x2000) moves its brightness toward its target, a growing one
(0x1000, 0x800) its width and height toward 16.
================
*/
void func_80055D04( void )
{
    UnkSprite_8012F4A8 *sprite;
    s32 i;
    s32 j;
    s32 id;

    if ( D_800D2C50 & 0x20000000 ) {
        return;
    }
    for ( i = 0; i < D_800D265C; i++ ) {
        if ( D_8012F2C0[D_8012F340[i]]->unk_10 & 0x4000 ) {
            D_8012F2C0[D_8012F340[i]]->unk_10 &= ~0x4000;
            id = D_8012F340[i];
            j = i;
            while ( j > 0 ) {
                D_8012F340[j] = D_8012F340[j - 1];
                j--;
            }
            D_8012F340[j] = id;
        }
        if ( D_8012F2C0[D_8012F340[i]]->unk_10 & 0x8000 ) {
            j = i;
            id = D_8012F340[i];
            while ( j > 0 ) {
                D_8012F340[j] = D_8012F340[j - 1];
                j--;
            }
            D_8012F340[j] = id;
        }
    }
    for ( i = 0; i < D_800D265C; i++ ) {
        // RULE-EXCEPTION: R30, retail loads the sprite index into j's register (an id of its own
        // moves 7 words)
        j = D_8012F340[i];
        sprite = D_8012F2C0[j];
        if ( sprite == NULL ) {
            continue;
        }
        if ( sprite->unk_10 & 0x2000 ) {
            if ( sprite->unk_16[0] > sprite->unk_16[1] ) {
                if ( ( sprite->unk_16[0] -= D_800D300C * 8 ) < sprite->unk_16[1] ) {
                    sprite->unk_16[0] = sprite->unk_16[1];
                }
            }
            if ( sprite->unk_16[0] < sprite->unk_16[1] ) {
                if ( ( sprite->unk_16[0] += D_800D300C * 8 ) > sprite->unk_16[1] ) {
                    sprite->unk_16[0] = sprite->unk_16[1];
                }
            }
        }
        if ( sprite->unk_10 & 0x1000 ) {
            if ( sprite->unk_4 > 16 ) {
                if ( ( sprite->unk_4 -= D_800D300C ) < 16 ) {
                    sprite->unk_4 = 16;
                }
            }
            if ( sprite->unk_4 < 16 ) {
                if ( ( sprite->unk_4 += D_800D300C ) > 16 ) {
                    sprite->unk_4 = 16;
                }
            }
        }
        if ( sprite->unk_10 & 0x800 ) {
            if ( sprite->unk_6 > 16 ) {
                if ( ( sprite->unk_6 -= D_800D300C ) < 16 ) {
                    sprite->unk_6 = 16;
                }
            }
            if ( sprite->unk_6 < 16 ) {
                if ( ( sprite->unk_6 += D_800D300C ) > 16 ) {
                    sprite->unk_6 = 16;
                }
            }
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80056068);
#ifdef NON_MATCHING
// not exact (draft): the first loop matches but for the registers of du, dx, dy (retail
// $a1, $a2, $a3); in the second loop GCC regroups the + 3 / + 2 offsets differently and
// allocates the corner sums elsewhere. Open.
/*
================
func_80056068

Draws the shown sprites (flag 1) into ot from their primitives of frame buffer buf: the icons
(unless flag 2, semi-transparent with flag 4), sized around their centre, then the texture
window, then the shades of the sprites with flag 8, a layer deeper unless hovered.
================
*/
void func_80056068( u_long *ot, s32 buf )
{
    UnkSprite_8012F4A8 *sprite;
    unkSpritePrim_t *prim;
    POLY_FT4 *poly;
    DR_MODE *mode;
    u_long *shadeOt;
    s32 i;
    s32 dx;
    s32 dy;
    s32 du;
    s32 dv;

    if ( D_800D2C50 & 0x200 ) {
        return;
    }
    for ( i = 0; i < D_800D265C; i++ ) {
        sprite = D_8012F2C0[D_8012F340[i]];
        if ( sprite == NULL ) {
            continue;
        }
        if ( !( sprite->unk_10 & 1 ) ) {
            continue;
        }
        if ( sprite->unk_10 & 2 ) {
            continue;
        }
        prim = sprite->unk_8[buf];
        poly = &prim->unk_C;
        SetSemiTrans( poly, sprite->unk_10 >> 2 & 1 );
        du = 16;
        dx = ( sprite->unk_4 - 16 ) / 2;
        dy = ( sprite->unk_6 - 16 ) / 2;
        poly->x0 = D_80134268.unk_8 + ( sprite->unk_0 - dx );
        poly->y0 = D_80134268.unk_A + ( sprite->unk_2 - dy );
        poly->x1 = D_80134268.unk_8 + ( sprite->unk_4 + ( sprite->unk_0 - dx ) );
        poly->y1 = D_80134268.unk_A + ( sprite->unk_2 - dy );
        poly->x2 = D_80134268.unk_8 + ( sprite->unk_0 - dx );
        poly->y2 = D_80134268.unk_A + ( sprite->unk_6 + ( sprite->unk_2 - dy ) );
        poly->x3 = D_80134268.unk_8 + ( sprite->unk_4 + ( sprite->unk_0 - dx ) );
        poly->y3 = D_80134268.unk_A + ( sprite->unk_6 + ( sprite->unk_2 - dy ) );
        if ( dx ) {
            du = 15;
        }
        dv = 16;
        if ( dy ) {
            dv = 15;
        }
        poly->u0 = sprite->unk_18;
        poly->v0 = sprite->unk_19;
        poly->u1 = sprite->unk_18 + du;
        poly->v1 = sprite->unk_19;
        poly->u2 = sprite->unk_18;
        poly->v2 = sprite->unk_19 + dv;
        poly->u3 = sprite->unk_18 + du;
        poly->v3 = sprite->unk_19 + dv;
        poly->r0 = poly->g0 = poly->b0 = sprite->unk_16[0];
        AddPrim( ot, poly );
    }
    mode = &D_80134BC0[buf];
    SetTexWindow( mode, &D_800D2548 );
    AddPrim( ot, mode );
    for ( i = 0; i < D_800D265C; i++ ) {
        sprite = D_8012F2C0[D_8012F340[i]];
        if ( sprite == NULL ) {
            continue;
        }
        if ( !( sprite->unk_10 & 1 ) ) {
            continue;
        }
        if ( !( sprite->unk_10 & 8 ) ) {
            continue;
        }
        prim = sprite->unk_8[buf];
        dx = ( sprite->unk_4 - 16 ) / 2;
        dy = ( sprite->unk_6 - 16 ) / 2;
        prim->unk_34.x0 = sprite->unk_0 - dx + D_80134268.unk_8 + 3;
        prim->unk_34.y0 = sprite->unk_2 - dy + D_80134268.unk_A + 2;
        prim->unk_34.x1 = sprite->unk_4 + ( sprite->unk_0 - dx ) + D_80134268.unk_8 + 3;
        prim->unk_34.y1 = sprite->unk_2 - dy + D_80134268.unk_A + 2;
        prim->unk_34.x2 = sprite->unk_0 - dx + D_80134268.unk_8 + 3;
        prim->unk_34.y2 = sprite->unk_6 + ( sprite->unk_2 - dy ) + D_80134268.unk_A + 2;
        prim->unk_34.x3 = sprite->unk_4 + ( sprite->unk_0 - dx ) + D_80134268.unk_8 + 3;
        prim->unk_34.y3 = sprite->unk_6 + ( sprite->unk_2 - dy ) + D_80134268.unk_A + 2;
        shadeOt = &ot[!( sprite->unk_10 & 0x8000 )];
        AddPrim( shadeOt, &prim->unk_34 );
        SetDrawMode( &prim->unk_0, 1, 0, GetTPage( 0, 0, 0, 0 ), NULL );
        AddPrim( shadeOt, &prim->unk_0 );
    }
}
#endif

/*
================
func_80056500

Empties the window list and the window stack.
================
*/
void func_80056500( void )
{
    D_800D2660 = 0;
    D_800D2F60 = 0;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80056510);
#ifdef NON_MATCHING
// not exact, by one thing: retail's callers (472B0 func_80058610, 7EDCC func_80090A9C) sign-extend
// flags to a short, and this body passes it on to func_8005529C without extending it again, as if
// it were an int here. With s16 GCC extends it again (2 words); with s32 the callers lose their
// extension. Either the original definition (int) did not see the callers' prototype (short), or
// the callers cast to short: deferred (AGENTS.md "Uitgestelde besluiten").
/*
================
func_80056510

Adds the window to the window list, places its panel and sends it message 0 (set up). Returns
the window's index in the list.
================
*/
s32 func_80056510( unkWindow_t *win, s32 (*fn)(), RECT *rect, s16 flags )
{
    D_8012F978[D_800D2660] = win;
    D_8012FA18[D_800D2660] = D_800D2660;
    func_8005529C( &win->unk_0, 0, rect, flags );
    win->unk_1C = 0;
    win->unk_20 = 0;
    win->unk_22 = 0;
    win->unk_24[1] = 0;
    win->unk_24[0] = 0;
    win->unk_18 = fn;
    fn( 0, win );
    return D_800D2660++;
}
#endif

/*
================
func_800565A8
================
*/
void func_800565A8( s32 i )
{
    D_8012F978[i]->unk_1C &= ~0x20000000;
}

/*
================
func_800565D0
================
*/
void func_800565D0( s32 i, s32 x, s32 y )
{
    unkWindow_t *win;

    win = D_8012F978[i];
    win->unk_0.unk_8.x = x - D_800D2CF0;
    win->unk_0.unk_8.y = y - D_800D2CFC;
}

/*
================
func_800565FC

Finds the first shown, unclosed window whose box holds x, y and marks it hovered
(0x20000000), clearing the mark on all others. Returns minus (that window's index + 1) and keeps
x, y relative to it in D_800D2CF0, D_800D2CFC; 0 when none.
================
*/
s32 func_800565FC( s32 x, s32 y )
{
    unkWindow_t *win;
    s32 hit;
    s32 i;
    s32 id;
    s32 dx;
    s32 dy;

    hit = 0;
    for ( i = 0; i < D_800D2660; i++ ) {
        id = D_8012FA18[i];
        win = D_8012F978[id];
        dx = ABS( x - ( win->unk_0.unk_8.x + win->unk_0.unk_8.w / 2 ) );
        dy = ABS( y - ( win->unk_0.unk_8.y + win->unk_0.unk_8.h / 2 ) );
        if ( win->unk_1C & 0x80000000 ) {
            if ( !func_80055398( &win->unk_0 ) && dx < win->unk_0.unk_8.w / 2
                 && dy < win->unk_0.unk_8.h / 2 && !hit ) {
                hit = id + 1;
                win->unk_1C |= 0x20000000;
            } else {
                win->unk_1C &= ~0x20000000;
            }
        } else {
            win->unk_1C &= ~0x20000000;
        }
    }
    if ( hit ) {
        win = D_8012F978[hit - 1];
        D_800D2CF0 = ABS( x - win->unk_0.unk_8.x );
        D_800D2CFC = ABS( y - win->unk_0.unk_8.y );
    }
    return -hit;
}

/*
================
func_80056808

Reorders the window list D_8012FA18: windows with flag 0x40000000 move to the front, in their
order, and the first window with flag 0x20000000 moves to the very front.
================
*/
void func_80056808( void )
{
    s32 front;
    s32 i;
    s32 j;
    s32 id;

    if ( D_800D2C50 & 0x20000000 ) {
        return;
    }
    if ( D_800D2C50 & 4 ) {
        front = 0;
        for ( i = 0; i < D_800D2660; i++ ) {
            if ( D_8012F978[D_8012FA18[i]]->unk_1C & 0x40000000 ) {
                j = i;
                id = D_8012FA18[i];
                while ( j > front ) {
                    D_8012FA18[j] = D_8012FA18[j - 1];
                    j--;
                }
                D_8012FA18[j] = id;
                front = i + 1;
            }
        }
        for ( i = 0; i < D_800D2660; i++ ) {
            if ( D_8012F978[D_8012FA18[i]]->unk_1C & 0x20000000 ) {
                j = i;
                id = D_8012FA18[i];
                while ( j > 0 ) {
                    D_8012FA18[j] = D_8012FA18[j - 1];
                    j--;
                }
                D_8012FA18[j] = id;
                break;
            }
        }
    }
}

/*
================
func_80056990

Draws the windows in list order, on the scratchpad stack: each shown window (flag 0x80000000)
gets messages 4 and 5 with the OT. An open window without flag 0x40000000 dims to 0x60.
================
*/
void func_80056990( u_long *ot, s32 arg1 )
{
    unkWindow_t *win;
    s32 i;

    if ( D_800D2C50 & 0x200 ) {
        return;
    }
    if ( D_800D2C50 & 4 ) {
        if ( D_800D2C64->unk_0 > 0 ) {
            func_80057C90( ot, arg1 );
        }
        D_800D2F04 = SetSp( 0x1F8003C0 );
        for ( i = 0; i < D_800D2660; i++ ) {
            win = D_8012F978[D_8012FA18[i]];
            if ( win->unk_1C & 0x80000000 ) {
                if ( win->unk_0.unk_0 == 3 ) {
                    if ( win->unk_1C & 0x40000000 ) {
                        win->unk_0.unk_6 = 0x80;
                    } else {
                        win->unk_0.unk_6 -= 8;
                        if ( win->unk_0.unk_6 < 0x60 ) {
                            win->unk_0.unk_6 = 0x60;
                        }
                    }
                }
                win->unk_18( 4, win, ot, arg1 );
                win->unk_18( 5, win, ot, arg1 );
            }
        }
        SetSp( D_800D2F04 );
    }
}

/*
================
func_80056B0C

Returns 1 when an open window (flag 0x80000000, state 3) holds the box x0, y0 to x1, y1.
================
*/
s32 func_80056B0C( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    unkWindow_t *win;
    s32 i;

    for ( i = 0; i < D_800D2660; i++ ) {
        win = D_8012F978[i];
        if ( ( win->unk_1C & 0x80000000 ) && win->unk_0.unk_0 == 3
             && win->unk_0.unk_8.x <= x0 && x1 <= win->unk_0.unk_8.x + win->unk_0.unk_8.w
             && win->unk_0.unk_8.y <= y0 && y1 <= win->unk_0.unk_8.y + win->unk_0.unk_8.h ) {
            return 1;
        }
    }
    return 0;
}

/*
================
func_80056BE0
================
*/
s32 func_80056BE0( void )
{
    return D_8012F978[D_8012FA18[0]]->unk_0.unk_8.x;
}

/*
================
func_80056C0C
================
*/
s32 func_80056C0C( void )
{
    return D_8012F978[D_8012FA18[0]]->unk_0.unk_8.y;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80056C38);
#ifdef NON_MATCHING
// not exact (draft): same calls, loops and stores; retail's frame is 8 bytes larger and its
// loop pointers sit in other registers and stack slots (the per-pool offsets of i). Pointer
// loops close most of the index arithmetic. Register wall, open.
/*
================
func_80056C38

Sets up the primitive pools of both frame buffers: the sprites, the draw modes and the window
frames (white and dark border lines, the frame sprite, a grey semi-transparent background).
================
*/
void func_80056C38( void )
{
    unkFramePrims_t *frame;
    SPRT *sprt;
    DR_MODE *mode;
    RECT tw;
    s32 i;
    s32 j;

    D_800D2CB4 = 7;
    for ( i = 0; i < 2; i++ ) {
        sprt = D_800D5F30[i];
        for ( j = 0; j < 500; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = D_800DAD50[i];
        for ( j = 0; j < 100; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = D_800DBCF0[i];
        for ( j = 0; j < 1; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = D_800DBD18[i];
        for ( j = 0; j < 30; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &D_800D2548 );
            mode++;
        }
        for ( j = 0; j < 4; j++ ) {
            frame = &D_800DBFE8[i][j];
            SetLineF3( &frame->unk_0[0] );
            SetShadeTex( &frame->unk_0[0], 0 );
            SetSemiTrans( &frame->unk_0[0], 1 );
            frame->unk_0[0].r0 = frame->unk_0[0].g0 = frame->unk_0[0].b0 = 0x80;
            SetLineF3( &frame->unk_0[1] );
            SetShadeTex( &frame->unk_0[1], 0 );
            SetSemiTrans( &frame->unk_0[1], 1 );
            frame->unk_0[1].r0 = frame->unk_0[1].g0 = frame->unk_0[1].b0 = 0x10;
            SetLineF3( &frame->unk_0[2] );
            SetShadeTex( &frame->unk_0[2], 0 );
            SetSemiTrans( &frame->unk_0[2], 1 );
            frame->unk_0[2].r0 = frame->unk_0[2].g0 = frame->unk_0[2].b0 = 0x80;
            SetLineF3( &frame->unk_0[3] );
            SetShadeTex( &frame->unk_0[3], 0 );
            SetSemiTrans( &frame->unk_0[3], 1 );
            frame->unk_0[3].r0 = frame->unk_0[3].g0 = frame->unk_0[3].b0 = 0x10;
            SetSprt( &frame->unk_60 );
            SetShadeTex( &frame->unk_60, 0 );
            SetSemiTrans( &frame->unk_60, 0 );
            frame->unk_60.r0 = frame->unk_60.g0 = frame->unk_60.b0 = 0x80;
            frame->unk_60.u0 = 0;
            frame->unk_60.v0 = 0;
            setRECT( &tw, 0, 208, 32, 16 );
            SetDrawMode( &frame->unk_74, 0, 0, GetTPage( 0, 0, 832, 496 ), &tw );
            SetTile( &frame->unk_80 );
            SetShadeTex( &frame->unk_80, 0 );
            SetSemiTrans( &frame->unk_80, 1 );
            frame->unk_80.r0 = frame->unk_80.g0 = frame->unk_80.b0 = 0x2F;
            SetDrawMode( &frame->unk_90, 0, 0, GetTPage( 0, 1, 832, 496 ), &D_800D2548 );
        }
        sprt = D_800DC4C8[i];
        for ( j = 0; j < 2; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = D_800DC518[i];
        for ( j = 0; j < 2; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &D_800D2548 );
            mode++;
        }
    }
}
#endif

/*
================
func_8005708C

Starts a frame: rewinds the primitive pools to this frame buffer's half and clears their counts.
================
*/
void func_8005708C( void )
{
    D_800D2664 = 0;
    D_800D2668 = 0;
    D_800D266C = 0;
    D_800D2670 = 0;
    D_800D2674 = 0;
    D_800D2678 = 0;
    D_800D2DB4 = D_800D5F30[D_80104F08];
    D_800D2DA4 = D_800DAD50[D_80104F08];
    D_800D2D84 = D_800DBD18[D_80104F08];
    D_800D2DAC = D_800DBFE8[D_80104F08];
    D_800D2DBC = D_800DC4C8[D_80104F08];
    D_800D2DC8 = D_800DC518[D_80104F08];
}

/*
================
func_8005715C

Opens the message panel of D_800D2C64 on text at x, y, w, h; with show set, draws the text
right away.
================
*/
void func_8005715C( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    RECT rect;

    D_800D2C64->unk_0 = 1;
    D_800D2C64->unk_4 = text;
    if ( show ) {
        func_800540F4( (u8 *)text, 0, 500, 30, 0, D_800D2558 | 0x300 );
    }
    setRECT( &rect, x, y, w, h );
    func_8005530C( &D_800D2C64->unk_8, &rect, flags );
}

/*
================
func_80057208
================
*/
void func_80057208( void )
{
    D_800D2C64->unk_0 = -1;
    func_8005537C( &D_800D2C64->unk_8 );
}

/*
================
func_80057238
================
*/
s32 func_80057238( void )
{
    return func_80055398( &D_800D2C64->unk_8 );
}

/*
================
func_80057260

Sets up sprt as a w x h sprite at x, y in the current panel, in the panel's brightness, and adds
it to the current OT. Returns the next sprite.
================
*/
SPRT *func_80057260( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY, SPRT *sprt )
{
    sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->unk_6;
    sprt->x0 = D_80134268.unk_8 + ( D_800D29DC->unk_8.x + x );
    sprt->y0 = D_80134268.unk_A + ( D_800D29DC->unk_8.y + y );
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->clut = GetClut( clutX, clutY );
    AddPrim( D_800D29D8, sprt++ );
    return sprt;
}

/*
================
func_80057310

Draws a sprite from the sprite pool D_800D2DA4.
================
*/
void func_80057310( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    SPRT *next;

    next = func_80057260( x, y, w, h, u, v, clutX, clutY, D_800D2DA4 );
    D_800D2668 += next - D_800D2DA4;
    D_800D2DA4 = next;
}

/*
================
func_80057394

Draws a sprite; a panel that is fading uses this frame's single sprite D_800DBCF0 instead of
the pool.
================
*/
void func_80057394( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    if ( D_800D29DC->unk_6 == 0x80 ) {
        func_80057310( x, y, w, h, u, v, clutX, clutY );
    } else {
        func_80057260( x, y, w, h, u, v, clutX, clutY, D_800DBCF0[D_80104F08] );
    }
}

/*
================
func_80057424

Adds a draw mode with the texture page at VRAM x, y to the current OT.
================
*/
void func_80057424( s32 x, s32 y )
{
    DR_MODE *mode;

    mode = D_800D2D84;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &D_800D2548 );
    AddPrim( D_800D29D8, mode );
    mode++;
    D_800D266C += mode - D_800D2D84;
    D_800D2D84 = mode;
}

/*
================
func_800574CC

Draws a w x h window frame at x, y in the current panel from the frame pool D_800D2DAC: flag 1
(or flags of 1000 and up) a shaded box with a raised border one pixel out, else flag 2 an
inset border with the frame sprite.
================
*/
void func_800574CC( s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    unkPanel_t *panel;
    unkFramePrims_t *frame;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    panel = D_800D29DC;
    frame = D_800D2DAC;
    x0 = D_80134268.unk_8 + ( panel->unk_8.x + x );
    y0 = D_80134268.unk_A + ( panel->unk_8.y + y );
    x1 = x0 + w;
    y1 = y0 + h;
    right = x1 - 1;
    bottom = y1 - 1;
    if ( flags >= 1000 || ( flags & 1 ) ) {
        left = x0 - 1;
        top = y0 - 1;
        frame->unk_0[2].x0 = frame->unk_0[2].x1 = left;
        frame->unk_0[2].x2 = x1;
        frame->unk_0[2].y0 = y1;
        frame->unk_0[2].y1 = frame->unk_0[2].y2 = top;
        AddPrim( D_800D29D8, &frame->unk_0[2] );
        frame->unk_0[3].x0 = frame->unk_0[3].x1 = x1;
        frame->unk_0[3].x2 = left;
        frame->unk_0[3].y0 = top;
        frame->unk_0[3].y1 = frame->unk_0[3].y2 = y1;
        AddPrim( D_800D29D8, &frame->unk_0[3] );
        AddPrim( D_800D29D8, &frame->unk_74 );
        setXY0( &frame->unk_80, left, top );
        setWH( &frame->unk_80, w + 2, h + 2 );
        AddPrim( D_800D29D8, &frame->unk_80 );
        AddPrim( D_800D29D8, &frame->unk_90 );
        flags = 0;
    }
    if ( flags & 2 ) {
        frame->unk_0[0].x0 = frame->unk_0[0].x1 = x0;
        frame->unk_0[0].x2 = right;
        frame->unk_0[0].y0 = bottom;
        frame->unk_0[0].y1 = frame->unk_0[0].y2 = y0;
        AddPrim( D_800D29D8, &frame->unk_0[0] );
        frame->unk_0[1].x0 = frame->unk_0[1].x1 = right;
        frame->unk_0[1].x2 = x0;
        frame->unk_0[1].y0 = y0;
        frame->unk_0[1].y1 = frame->unk_0[1].y2 = bottom;
        AddPrim( D_800D29D8, &frame->unk_0[1] );
        frame->unk_60.clut = GetClut( 960, 256 );
        setXY0( &frame->unk_60, x0, y0 );
        setWH( &frame->unk_60, w, h );
        AddPrim( D_800D29D8, &frame->unk_60 );
        AddPrim( D_800D29D8, &frame->unk_74 );
    }
    frame++;
    D_800D2670 += frame - D_800D2DAC;
    D_800D2DAC = frame;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", func_80057704);
#ifdef NON_MATCHING
// not exact (draft): same calls, both loops and the inline addPrim; retail's frame is 8 bytes
// larger and it keeps x, y, the buffer in $s0, $s1, $s2 (here the buffer first). u8 c and the
// buffer pointer taken before the call close part of it. Register wall, open.
/*
================
func_80057704

Prints fmt at x, y in the current panel from the text sprite pool D_800D2DB4, in palette
colour of the font CLUTs, D_800D2554 pixels per character (negative: double-byte characters
show as '*'). With digits set, the digits and ' ', '/', '%' come from the small digit font.
================
*/
void func_80057704( s32 x, s32 y, s32 colour, s32 digits, char *fmt, ... )
{
    va_list args;
    SPRT *sprt;
    u8 *p;
    u8 c;
    s32 step;
    s16 x0;
    s16 y0;
    u16 clut;

    clut = getClut( 960, D_800C75C8[colour] + 256 );
    p = (u8 *)D_8012D2B0;
    va_start( args, fmt );
    func_8006440C( (char *)p, fmt, args );
    sprt = D_800D2DB4;
    x0 = D_80134268.unk_8 + ( D_800D29DC->unk_8.x + x );
    y0 = D_80134268.unk_A + ( D_800D29DC->unk_8.y + y );
    if ( D_800D2554.unk_0 < 0 ) {
        step = -D_800D2554.unk_0;
        while ( *p ) {
            c = *p++;
            if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
                p++;
                c = '*';
            }
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
            sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->unk_6;
            if ( digits && c != ' ' ) {
                if ( c == '/' ) {
                    c = ';';
                }
                if ( c == '%' ) {
                    c = ':';
                }
                sprt->u0 = ( c - '0' ) * 6 - 72;
                sprt->v0 = 144;
                sprt->w = 6;
                sprt->h = 8;
            } else {
                sprt->u0 = c % 32 * 8;
                sprt->v0 = c / 32 * 16;
                sprt->w = 8;
                sprt->h = 12;
            }
            addPrim( D_800D29D8, sprt );
            sprt++;
        }
    } else {
        step = D_800D2554.unk_0;
        while ( *p ) {
            c = *p++;
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
            sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->unk_6;
            if ( digits && c != ' ' ) {
                if ( c == '/' ) {
                    c = ';';
                }
                if ( c == '%' ) {
                    c = ':';
                }
                sprt->u0 = ( c - '0' ) * 6 - 72;
                sprt->v0 = 144;
                sprt->w = 6;
                sprt->h = 8;
            } else {
                sprt->u0 = c % 32 * 8;
                sprt->v0 = c / 32 * 16;
                sprt->w = 8;
                sprt->h = 12;
            }
            addPrim( D_800D29D8, sprt );
            sprt++;
        }
    }
    D_800D2664 += sprt - D_800D2DB4;
    D_800D2DB4 = sprt;
}
#endif

/*
================
func_80057A7C
================
*/
void func_80057A7C( s32 y )
{
    func_80057310( D_800D29DC->unk_8.w - 11, y, 12, 12, 24, 180, 96, 499 );
    func_80057424( 832, 256 );
}

/*
================
func_80057ADC
================
*/
void func_80057ADC( u_long *ot, unkPanel_t *panel )
{
    D_800D29D8 = ot;
    D_800D29DC = panel;
}

/*
================
func_80057AEC

func_80057260 on the sprite pool D_800D2DBC.
================
*/
void func_80057AEC( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    unkPanel_t *panel;
    SPRT *sprt;
    u_long *ot;

    panel = D_800D29DC;
    sprt = D_800D2DBC;
    ot = D_800D29D8;
    sprt->r0 = sprt->g0 = sprt->b0 = panel->unk_6;
    sprt->x0 = D_80134268.unk_8 + ( panel->unk_8.x + x );
    sprt->y0 = D_80134268.unk_A + ( panel->unk_8.y + y );
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->clut = GetClut( clutX, clutY );
    AddPrim( ot, sprt );
    sprt++;
    D_800D2674 += sprt - D_800D2DBC;
    D_800D2DBC = sprt;
}

/*
================
func_80057BDC

func_80057424 on the draw mode pool D_800D2DC8.
================
*/
void func_80057BDC( s32 x, s32 y )
{
    DR_MODE *mode;
    u_long *ot;

    mode = D_800D2DC8;
    ot = D_800D29D8;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &D_800D2548 );
    AddPrim( ot, mode );
    mode++;
    D_800D2678 += mode - D_800D2DC8;
    D_800D2DC8 = mode;
}

/*
================
func_80057C90
================
*/
void func_80057C90( u_long *ot, s32 arg1 )
{
    func_80057ADC( ot, &D_800D2C64->unk_8 );
    func_80057310( 16, 10, 240, 12, 0, 244, 960, 271 );
    func_80057424( 0, 500 );
    func_800555A8( &D_800D2C64->unk_8, ot, arg1, 0 );
}

/*
================
func_80057D28

Adds count panels to the panel list, placed at rects relative to base.
================
*/
void func_80057D28( unkPanel_t *base, unkPanel_t *panels, RECT *rects, s32 flags, s32 count )
{
    RECT rect;

    while ( --count >= 0 ) {
        rect.x = rects[count].x + base->unk_8.x;
        rect.y = rects[count].y + base->unk_8.y;
        rect.w = rects[count].w;
        rect.h = rects[count].h;
        func_8005529C( &panels[count], 0, &rect, flags );
    }
}

/*
================
func_80057DEC

Opens the window's count panels, then the window itself, each with its own flags.
================
*/
void func_80057DEC( unkWindow_t *win, unkPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        func_8005530C( &panels[count], NULL, panels[count].unk_2 );
    }
    func_8005530C( &win->unk_0, NULL, win->unk_0.unk_2 );
}

/*
================
func_80057E68

Closes the window's count panels, then the window itself.
================
*/
void func_80057E68( unkWindow_t *win, unkPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        func_8005537C( &panels[count] );
    }
    func_8005537C( &win->unk_0 );
}
