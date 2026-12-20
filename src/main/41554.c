// 41554.c -- the window system: panels, windows, menu sprites, primitive pools and the text box
// (placeholder unit name, R7; boundary evidence in reports/units.md)

// guess: decision T, the definition of Menu_AddWindow did not see menu_window.h's s16 prototype
#define FUNC_80056510_UNPROTOTYPED   // see Menu_AddWindow (BUG, R25)

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

s32 D_800D2644 = 0;
s32 D_800D2648 = 0;
s32 D_800D264C = 0;

u_long *D_800D29D8;
menuPanel_t *D_800D29DC;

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
menuTextDelay_t D_800D2E38;
s32 D_800D2E44;
SPRT *D_800D2DB4;
SPRT *D_800D2DA4;
DR_MODE *D_800D2D84;
menuCursorPrims_t *D_800D2DAC;
SPRT *D_800D2DBC;
DR_MODE *D_800D2DC8;

/*
================
Menu_InitTextBox

Sets up the text box D_8012CC18: empties the box list, places its two panels and its glyph
primitives.
================
*/
void Menu_InitTextBox( void )
{
    D_800D2644 = 0;
    D_800D2C50 &= ~1;
    Menu_AddPanel( &D_8012CC18.panel, 0, &D_800C85A4[0], PANELF_CLIP );
    Menu_AddPanel( &D_8012CC18.unk_20, 0, &D_800C85A4[3], 0 );
    Menu_SetupTextBox( &D_8012CC18, D_800DFD00, D_800D2558 | 0x300, 3 );
}

/*
================
Menu_SetGlyphLayout

Selects the glyph layout in VRAM for the text colour: bit 0x80 picks the 16-line font.
================
*/
void Menu_SetGlyphLayout( s32 color )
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
Menu_ResetGlyphs

Points the glyph sprites of lines first..last-1 at their VRAM rows, and clears the glyph
buffers.
================
*/
void Menu_ResetGlyphs( menuTextBox_t *box, s32 first, s32 last )
{
    menuTextLine_t *line;
    menuGlyphPrim_t *prim;
    DR_MODE *mode;
    s32 i;
    s32 j;

    box->glyphRect.x = D_800D2EE2;
    box->glyphRect.y = D_800D2EE4;
    box->glyphRect.w = 4;
    box->glyphRect.h = D_800D2F82;
    for ( i = first; i < last; i++ ) {
        line = &box->lines[i];
        for ( j = 0; j < 2; j++ ) {
            prim = line->prims[j];
            mode = &prim->mode;
            prim->sprt.u0 = ( D_800D2EE2 + i * D_800D2EC6 ) % 64 * 4;
            prim->sprt.v0 = ( D_800D2EE4 + i * D_800D2ED8 ) % 256;
            prim->sprt.h = D_800D2F82;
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
Menu_StartText

Starts every line of the box (at most 5) on str.
================
*/
void Menu_StartText( menuTextBox_t *box, char *str, s32 color, s32 lines )
{
    menuTextLine_t *line;
    s32 i;

    box->color = color;
    if ( lines > 5 ) {
        lines = 5;
    }
    box->lineCount = lines;
    box->unk_A4 = 0;
    box->unk_A6 = 0;
    box->unk_A8 = 0;
    box->unk_AA = 0;
    box->unk_B8 = 0;
    for ( i = 0; i < box->lineCount; i++ ) {
        line = &box->lines[i];
        line->text = str;
        line->pos = 0;
        line->glyphs = 0;
        line->unk_8 = 0;
    }
}

/*
================
Menu_SetupTextBox

Sets up the glyph sprites of the box; with prims given, adds the box to the box list and gives
each line two of them (one per frame buffer).
================
*/
void Menu_SetupTextBox( menuTextBox_t *box, menuGlyphPrim_t *prims, s32 color, s32 lines )
{
    menuTextLine_t *line;
    menuGlyphPrim_t *prim;
    s32 i;
    s32 j;

    if ( prims ) {
        D_8012CB50[D_800D2644++] = box;
    }
    Menu_StartText( box, NULL, color, lines );
    box->open = 0;
    for ( i = 0; i < 5; i++ ) {
        line = &box->lines[i];
        for ( j = 0; j < 2; j++ ) {
            if ( prims ) {
                line->prims[j] = &prims[j];
            }
            prim = line->prims[j];
            SetSprt( &prim->sprt );
            SetSemiTrans( &prim->sprt, 0 );
            SetShadeTex( &prim->sprt, 0 );
            prim->sprt.clut = GetClut( 960, 271 );
        }
        prims += 2;
    }
}

/*
================
Menu_OpenTextBox

Opens the text box on str, with as many lines as rect is high (16 pixels each).
================
*/
void Menu_OpenTextBox( menuTextBox_t *box, char *str, RECT *rect, s32 color )
{
    D_800D2C50 |= 1;
    Menu_StartText( box, str, color, ( rect->h - 16 ) / 16 );
    box->open = 1;
    box->unk_9E = 0;
    box->unk_B0 = 0;
    box->unk_B4 = 0;
    box->unk_AC = 0;
    D_800D2648 = 0;
    D_800D2E38.rate = 0;
    D_800D2E38.count = 0;
    D_800D2E44 = 0;
    Menu_SetGlyphLayout( color );
    Menu_ResetGlyphs( box, 0, 5 );
}

/*
================
Menu_CloseTextBox

Closes the text box.
================
*/
void Menu_CloseTextBox( menuTextBox_t *box )
{
    box->lines[0].text = NULL;
    box->open = 0;
    box->unk_AC = 0;
    D_800D2C50 &= ~1;
}

/*
================
func_800526B0
================
*/
void func_800526B0( menuTextBox_t *box )
{
    box->unk_9E = 4;
    box->unk_B6 = 0;
    box->unk_B4 = 0;
    box->unk_AC = -box->unk_AC;
}

/*
================
Menu_LoadGlyph

Renders glyph c and loads it into the VRAM row of column col, after the line's glyphs so far;
advances the line by step.
================
*/
s32 Menu_LoadGlyph( menuTextBox_t *box, menuTextLine_t *line, u16 c, s32 col, s32 step )
{
    u_long *glyph;

    glyph = Menu_RenderGlyph( c, D_800DFF58, box->color );
    box->glyphRect.x = D_800D2EE2 + col % box->lineCount * D_800D2EC6
                       + line->glyphs * ( D_800D2F94 / 4 );
    box->glyphRect.y = D_800D2EE4 + col % box->lineCount * D_800D2ED8;
    LoadImage( &box->glyphRect, glyph );
    line->glyphs++;
    line->pos += step;
    return 0;
}

/*
================
Menu_RunTextCode

Runs control code code of line (in column col of the box): colours, line breaks and scrolling,
waits (for a button or a time), the end of the text, and the codes that insert a message
argument, a number or a name (pushing the rest of the line on D_801064E8). Returns -1 when the
box restarts from the top, else 0.
================
*/
s32 Menu_RunTextCode( menuTextBox_t *box, menuTextLine_t *line, u16 code, s32 col )
{
    char *str;
    s32 ret;
    s32 n;
    s32 i;

    ret = 0;
    switch ( code ) {
    case 25:
        box->color ^= 0x200;
        line->pos++;
        break;
    case 24:
        box->color ^= 0x100;
        line->pos++;
        break;
    case 18:
        n = 0;
        for ( i = 1; i < 4; i++ ) {
            n = n * 10 + ( TEXT_POS( line )[i] - '0' );
        }
        line->pos += 4;
        func_800641E0( n );
        break;
    case 17:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        box->color = ( box->color & 0xFF00 ) | n;
        break;
    case 13:
        if ( box->unk_AA != 0 ) {
            box->unk_AA += D_800D2F98 / 8 * D_800D300C;
            if ( box->unk_AA > D_800D2F98 ) {
                box->unk_AA = D_800D2F98;
            }
        } else if ( box->unk_A4 + 1 - box->unk_B8 - box->unk_A6 >= box->lineCount ) {
            box->unk_AA = D_800D2F98 / 8 * D_800D300C;
        }
        if ( !( box->unk_AA & ( D_800D2F98 - 1 ) ) ) {
            box->unk_A4++;
            if ( box->unk_A4 - box->unk_B8 - box->unk_A6 >= box->lineCount ) {
                box->unk_A6++;
            }
            line->unk_8 = line->glyphs * D_800D2F94 + 1;
            str = TEXT_POS( line ) + 1;
            line = &box->lines[( col + 1 ) % box->lineCount];
            line->text = str;
            line->pos = 0;
            line->glyphs = 0;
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
            i = ( box->unk_A6 + box->unk_B8 ) % box->lineCount;
            line = &box->lines[i % box->lineCount];
            line->pos = 0;
            line->glyphs = 0;
            line->unk_8 = 1;
            box->unk_B8++;
            line = &box->lines[col % box->lineCount];
            line->pos++;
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
        for ( i = 0; i < box->lineCount; i++ ) {
            box->lines[i].text = str;
            box->lines[i].pos = 0;
            box->lines[i].glyphs = 0;
            box->lines[i].unk_8 = 0;
        }
        ret = -1;
        break;
    case 16:
        if ( func_80026520() & 0x380000 ) {
            line->pos++;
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
        D_800D2E38.rate = TEXT_POS( line )[1] - '0';
        D_800D2E38.rate = D_800D2E38.rate * 10 + TEXT_POS( line )[2] - '0';
        D_800D2E38.count = D_800D2E38.rate;
        line->pos += 3;
        break;
    case 22:
        if ( D_800D2E44 != 0 ) {
            D_800D2E44 -= D_800D300C;
            if ( D_800D2E44 <= 0 ) {
                line->pos += 3;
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
                line->pos += 3;
            }
        }
        break;
    case 14:
    case 20:
        box->color &= ~0x80;
        Menu_SetGlyphLayout( box->color );
        Menu_ResetGlyphs( box, line - box->lines, line - box->lines + 1 );
        line->pos++;
        break;
    case 0:
    case 23:
    case 26:
    case 27:
        if ( D_800D2648 != 0 ) {
            D_800D2648--;
            line->text = D_801064E8[D_800D2648];
            line->pos = 0;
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
        line->pos += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->text = D_8010DFB8.unk_0[n].str;
        line->pos = 0;
        break;
    case 2:
    case 3:
    case 4:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->text = D_8012F310;
        line->pos = 0;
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
        line->pos += 2;
        if ( D_800D2648 >= 20 ) {
            D_800D2648--;
        }
        D_801064E8[D_800D2648++] = TEXT_POS( line );
        line->pos = 0;
        if ( code == 5 ) {
            if ( n >= 4 ) {
                line->text = D_80011ABC[gameState.party.ids[0]];
            } else {
                line->text = D_80011ABC[n];
            }
        }
        if ( code == 6 ) {
            line->text = D_80011C3C[D_8010DFB8.unk_0[n].n]->unk_1;
        }
        if ( code == 7 ) {
            line->text = D_80016524[D_8010DFB8.unk_0[n].n] + 1;
        }
        if ( code == 10 ) {
            line->text = D_80017FD0[D_8010DFB8.unk_0[n].n];
        }
        break;
    case 8:
    case 9:
    case 11:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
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
Menu_TypeText

Types the open text boxes on: each frame every line shown so far gets its next character, a
printable one once D_800D2E38.unk_4 passes the delay D_800D2E38.unk_0, a control code through
Menu_RunTextCode.
================
*/
void Menu_TypeText( void )
{
    menuTextBox_t *box;
    menuTextLine_t *line;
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
        if ( box->open == 0 ) {
            continue;
        }
        if ( box->panel.state < PANEL_OPEN || box->panel.state > PANEL_FADE_OUT ) {
            continue;
        }
        for ( n = 0; ; n++ ) {
            lines = box->unk_A4 + 1;
            if ( lines > box->lineCount ) {
                lines = box->lineCount;
            }
            if ( n >= lines ) {
                break;
            }
            col = ( n + box->unk_A6 + box->unk_B8 ) % box->lineCount;
            line = &box->lines[col % box->lineCount];
            if ( box->unk_A8 != 0 ) {
                box->unk_A8--;
                continue;
            }
            box->unk_A8 = 0;
            if ( line->unk_8 != 0 ) {
                continue;
            }
            if ( Menu_ReadChar( (u8 *)TEXT_POS( line ), &len, &code ) ) {
                D_800D2E38.count += D_800D300C;
                if ( D_800D2E38.rate < D_800D2E38.count ) {
                    D_800D2E38.count = 0;
                    if ( Menu_LoadGlyph( box, line, code, col, len ) ) {
                        break;
                    }
                }
            } else {
                // RULE-EXCEPTION: R30, retail stores the result in the box index
                i = Menu_RunTextCode( box, line, code, col );
                if ( i == -1 ) {
                    break;
                }
            }
        }
        box->unk_AA &= D_800D2F98 - 1;
    }
}

/*
================
Menu_DrawTextBoxes

Draws the text boxes into ot (buffer buf): the play time panel when the map shows it, then each
open box's lines (glyph sprites placed by the scroll and the box's panel), its icon (unk_AC),
its prompt cursor (unk_B4) and its panel, then the two-line panel of D_8012CC18 (unk_B0) and
the money panel.
================
*/
void Menu_DrawTextBoxes( u_long *ot, s32 buf )
{
    menuTextBox_t *box;
    menuPanel_t *panel;
    menuTextLine_t *line;
    menuGlyphPrim_t *prim;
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
        minutes = D_8012D108.unk_58 / 60 % 60;
        Menu_SetDrawTarget( ot, &D_80117A18 );
        if ( D_8012D108.unk_56 != 0 ) {
            Menu_Printf( 12, 10, D_800D2558, 0, "%02d:%02d", hours, minutes );
        } else {
            Menu_Printf( 12, 10, D_800D2558, 0, "%02d:%02d.%d", hours, minutes,
                         D_8012D108.unk_58 % 60 / 6 );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawPanel( &D_80117A18, ot, buf, 1 );
    }
    if ( !( D_800D2C50 & 1 ) ) {
        return;
    }
    for ( i = 0; i < D_800D2644; i++ ) {
        box = D_8012CB50[i];
        if ( box->open == 0 ) {
            continue;
        }
        panel = &box->panel;
        if ( box->panel.state >= PANEL_OPEN && box->panel.state <= PANEL_FADE_OUT ) {
            for ( n = 0, y = 0; ; y += 16, n++ ) {
                lines = box->unk_A4 + 1;
                if ( lines > box->lineCount ) {
                    lines = box->lineCount;
                }
                if ( n >= lines ) {
                    break;
                }
                line = &box->lines[( n + box->unk_A6 + box->unk_B8 ) % box->lineCount
                                   % box->lineCount];
                if ( line->glyphs == 0 ) {
                    continue;
                }
                prim = line->prims[buf];
                mode = &prim->mode;
                prim->sprt.w = ( line->unk_8 != 0 ) ? line->unk_8 - 1 : line->glyphs * D_800D2F94;
                prim->sprt.x0 = box->panel.rect.x + gameSettings.screenX + 10
                                + ABS( D_8012CC18.unk_AC );
                prim->sprt.y0 = box->panel.rect.y + gameSettings.screenY + 8
                               + ( ( prim->sprt.h != 16 ) ? 2 : 0 ) + y - box->unk_AA;
                if ( line->unk_8 == 0 ) {
                    row = n;
                    width = line->glyphs * D_800D2F94;
                }
                SetSemiTrans( &prim->sprt, panel->state != PANEL_OPEN );
                prim->sprt.r0 = prim->sprt.g0 = prim->sprt.b0 = panel->bright;
                AddPrim( ot, &prim->sprt );
                AddPrim( ot, mode );
            }
            if ( width < 0 ) {
                width = line->glyphs * D_800D2F94;
            }
            if ( row < 0 ) {
                lines = box->unk_A4 + 1;
                if ( lines > box->lineCount ) {
                    lines = box->lineCount;
                }
                row = lines - 1;
            }
            if ( D_8012CC18.unk_AC != 0 ) {
                Menu_SetDrawTarget( ot, panel );
                if ( D_8012CC18.unk_AE >= 0x200 ) {
                    Menu_DrawSprtFade( 10, 8, 16, 16, D_8012CC18.unk_AE * 16, 0x68, 0x3F0, D_8012CC18.unk_AE + 0x100 );
                    Menu_SetTPage( 0x380, 0x100 );
                } else {
                    if ( D_8012CC18.unk_AE >= 0x100 ) {
                        if ( D_8012CC18.unk_AE / 16 & 1 ) {
                            id = 0x107;
                            pal = 11;
                        } else {
                            id = 0x106;
                            pal = 1;
                        }
                    } else {
                        id = D_8012CC18.unk_AE;
                        pal = D_80011C3C[id]->unk_0;
                    }
                    Menu_DrawSprtFade( 10, 10, 12, 12, id % 20 * 12, id / 20 * 12, pal * 16,
                                       0x1F3 );
                    Menu_SetTPage( 0x340, 0x100 );
                }
            }
            if ( D_8012CC18.unk_B4 != 0 ) {
                Menu_SetDrawTarget( ot - 1, panel );
                if ( D_8012CC18.unk_B4 == 1 ) {
                    D_8012CC18.unk_B6 += D_800D300C;
                    if ( !( D_8012CC18.unk_B6 & 0x10 ) ) {
                        top = ( box->panel.flags & PANELF_NO_BODY ) ? ( row + 1 ) * 16 + 10
                                                                    : panel->rect.h - 8;
                        Menu_DrawSprt( panel->rect.w / 2 - 6, top, 12, 12, 0x24, 0xB4, 0x30, 0x1F3 );
                    }
                    Menu_SetTPage( 0x340, 0x100 );
                } else {
                    if ( box->unk_9E == 0 && !( D_800D2C50 & 0x20000000 ) ) {
                        Menu_DrawSprt( ( box->panel.flags & PANELF_NO_BODY ) ? ABS( D_8012CC18.unk_AC ) + 10 + width
                                                                : panel->rect.w - 18,
                                       ( box->panel.flags & PANELF_NO_BODY ) ? row * 16 + 10 : panel->rect.h - 20,
                                       10, 12, ( ( D_8012CC18.unk_B6 += D_800D300C ) >> 3 & 7 ) * 10 + 0xB0,
                                       0x2C, 0x3D0, 0x109 );
                    }
                    Menu_SetTPage( 0x380, 0x100 );
                }
            }
        }
        Menu_DrawPanel( panel, ot, buf, 1 );
    }
    if ( D_8012CC18.unk_B0 != 0 && D_8012CC18.unk_20.state < PANEL_CLOSED ) {
        Menu_SetDrawTarget( ot, &D_8012CC18.unk_20 );
        Menu_DrawSemiSprt( 10, 10, 255, D_800D2F82, ( D_800D2EE2 + D_800D2EC6 * 3 ) % 64,
                           ( D_800D2EE4 + D_800D2ED8 * 3 ) % 256, 0x3C0, 0x10F );
        Menu_SetSemiTPage( D_800D2EE2 + D_800D2EC6 * 3, D_800D2EE4 + D_800D2ED8 * 3 );
        // the second line's u is that of row 3 too (row 4's is D_800D2EC6 * 4)
        Menu_DrawSemiSprt( 10, 26, 255, D_800D2F82, ( D_800D2EE2 + D_800D2EC6 * 3 ) % 64,
                           ( D_800D2EE4 + D_800D2ED8 * 4 ) % 256, 0x3C0, 0x10F );
        Menu_SetSemiTPage( D_800D2EE2 + D_800D2EC6 * 4, D_800D2EE4 + D_800D2ED8 * 4 );
        if ( D_8012CC18.unk_B0 < 3 ) {
            Menu_DrawCursor( 8, ( D_8012CC18.unk_B0 - 1 ) * 16 | 10, D_8012CC18.unk_B2, D_800D2F82, 2 );
        }
        Menu_DrawPanel( &D_8012CC18.unk_20, ot, buf, 1 );
        if ( D_8010E154 != 0 && D_80117A18.state < PANEL_CLOSED ) {
            Menu_SetDrawTarget( ot, &D_80117A18 );
            D_800D2554.unk_0 = 8;
            Menu_Printf( 16, 10, D_800D2558, 0, "%7ld", gameState.gella );
            Menu_SetTPage( 0x3C0, 0x100 );
            Menu_DrawSprt( 0x4C, 13, 24, 8, 0x90, 0x20, 0x3C0, 0x107 );
            Menu_SetTPage( 0x380, 0x100 );
            Menu_DrawPanel( &D_80117A18, ot, buf, 1 );
        }
    }
}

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
    w3 = Menu_DrawText( D_8010DFB8.unk_0[10].text, D_800D2EE2 + D_800D2EC6 * 3, D_800D2EE4 + D_800D2ED8 * 3,
                        32, 0, flags );
    w4 = Menu_DrawText( D_8010DFB8.unk_0[11].text, D_800D2EE2 + D_800D2EC6 * 4, D_800D2EE4 + D_800D2ED8 * 4,
                        32, 0, flags );
    return ( w3 > w4 ) ? w3 : w4;
}

/*
================
Menu_DrawText

Draws up to max characters of str at x, y, through Menu_LoadText when flags has 0x40. Skips
the control codes 0x11 and 1..4 with their arguments and widens code 5 by a character name.
Returns the width drawn.
================
*/
s32 Menu_DrawText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    s32 width;
    s32 i;
    s32 printable;
    s32 len;
    u16 code;

    width = 0;
    if ( flags & 0x40 ) {
        DrawSync( 0 );
        return Menu_LoadText( str, x, y, max, stop, flags );
    }
    Menu_SetGlyphLayout( flags );
    // the arms differ in type (u8 * and char *): retail builds the pointer in one register,
    // which GCC does only for such a mixed conditional
    func_8002EF54( flags << 4 | 3, x, y, max, stop, str ? str : D_800D2564 );
    for ( i = 0; i < max; i++ ) {
        printable = Menu_ReadChar( str, &len, &code );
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

/*
================
Menu_LoadText

Draws up to max characters of str into VRAM at x, y, one glyph at a time (LoadImage). Control
codes: 0 ends the string (or returns from an inserted one; with stop set it ends the drawing,
else it draws a space), 13 starts a new line, 17 sets the colour, 1..4 insert message argument
n (a string, a decimal, an unsigned decimal or a hex number) and 5 the name of character n.
Returns the width drawn.
================
*/
s32 Menu_LoadText( u8 *str, s32 x, s32 y, s32 max, s32 stop, s32 flags )
{
    RECT    rect;
    s32     len;
    u16     code;
    s32     width;
    s32     end;
    s32     n;
    s32     i;
    char    *num;

    end = 0;
    i = 0;
    width = 0;
    Menu_SetGlyphLayout( flags );
    D_800D264C = 0;
    rect.x = x;
    rect.y = y;
    rect.w = 4;
    rect.h = D_800D2F82;
    for ( ; i < max; i++ ) {
        n = Menu_ReadChar( str, &len, &code );
        if ( *str ) {
            str += len;
        }
        if ( !n ) {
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
                str = (u8 *)( D_8010DFB8.unk_0 + len )->str;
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
                D_8010EB10[D_800D264C++] = str;
                str = (u8 *)D_8012F310;
                if ( code == 2 ) {
                    num = func_80064330( ( D_8010DFB8.unk_0 + len )->n, 10 );
                }
                if ( code == 3 ) {
                    num = func_800643BC( ( D_8010DFB8.unk_0 + len )->n, 10 );
                }
                if ( code == 4 ) {
                    num = func_800643BC( ( D_8010DFB8.unk_0 + len )->n, 16 );
                }
                // RULE-EXCEPTION: R30, retail counts the copy in the register of the
                // Menu_ReadChar result (a j of its own moves 8 words)
                for ( n = 0; *num != '\0'; n++ ) {
                    D_8012F310[n] = *num++;
                }
                D_8012F310[n] = '\0';
                i--;
                continue;
            case 5:
                len = *str++ - '0';
                if ( D_800D264C >= 4 ) {
                    D_800D264C--;
                }
                i--;
                D_8010EB10[D_800D264C++] = str;
                str = (u8 *)D_80011ABC[len];
                continue;
            }
        }
        if ( i <= max ) {
            LoadImage( &rect, Menu_RenderGlyph( code, D_800DFF58, flags ) );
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

/*
================
Menu_RenderGlyph

Renders glyph c into buf as 4-bit pixels in the palette entry of colour (bits 0-3), 16 rows wide
for the 16-line font (bit 0x80), with the drop shadow of bits 8 and 9 through the second buffer
D_800DFE98. Returns buf.
================
*/
u_long *Menu_RenderGlyph( u16 c, u_long *buf, s16 color )
{
    u8 *glyph;
    u8 *dst;
    u8 *shade;
    s16 dx;
    s16 dy;
    s16 fg;
    s16 sh;
    s16 last;
    u16 bits;
    s16 i;
    s16 j;

    dx = (u16)color >> 8 & 1;
    dy = (u16)color >> 9 & 1;
    fg = D_800C75AC[color & 0xF] & 0xF;
    sh = ( D_800C75AC[color & 0xF] & 0xF0 ) >> 4;
    last = ( color & 0x80 ) ? 15 : 11;
    glyph = Menu_GetGlyph( c );
    shade = (u8 *)D_800DFE98;
    if ( color & 0x200 ) {
        shade += 8;
    }
    for ( i = 0; i < D_800D2F82 * 9 / 4; i++ ) {
        buf[i] = 0;
        D_800DFE98[i] = 0;
    }
    if ( glyph != (u8 *)-1 ) {
        dst = (u8 *)buf;
        for ( i = 0; i < last + 1; i++ ) {
            bits = *glyph << 8;
            if ( color & 0x80 ) {
                bits |= *++glyph;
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
                    *dst |= *( shade - dy * 8 - dx );
                    if ( dx && dy ) {
                        *dst |= *( shade - dx );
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
    }
    return buf;
}

/*
================
Menu_ReadChar

Reads one character of str into *code: a Shift-JIS pair (len 2; the brackets and the ideographic
space map to ASCII, others to '=' in the 8-wide font) or one byte (len 1; '=' above 0x7F).
Returns 0 for a control character.
================
*/
s32 Menu_ReadChar( u8 *str, s32 *len, u16 *code )
{
    s32 printable;
    u32 c;

    printable = 0;
    *len = 1;
    c = *str++;
    *code = c;
    if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
        *code = c << 8 | *str;
        switch ( *code ) {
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

/*
================
Menu_GetGlyph

Returns the bitmap of character c: from the kanji ROM in the 16-line font, else from font
D_800D2655 of D_8001F110.
================
*/
u8 *Menu_GetGlyph( u16 c )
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

/*
================
Menu_InitPanelPrims

Empties the panel list and sets up the panel primitive records of both frame buffers.
================
*/
void Menu_InitPanelPrims( void )
{
    menuPanelPrims_t *rec;
    SPRT *sprt;
    POLY_G4 *edge;
    // the texture window of the records set up here (Menu_DrawPanel fills it)
    // R36: declared, unused; Menu_DrawPanel uses it at sp+0x18
    RECT tw;
    s32 i;
    s32 j;
    s32 k;

    D_800D2658 = 0;
    D_800D2D64 = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 12; j++ ) {
            rec = &D_800D30B0[i][j];
            sprt = rec->frame;
            for ( k = 0; k < 9; k++, sprt++ ) {
                SetSprt( sprt );
                SetSemiTrans( sprt, 0 );
                SetShadeTex( sprt, 0 );
                setUV0( sprt, 0, 0 );
            }
            SetTile( &rec->bg );
            setSemiTrans( &rec->bg, 1 );
            SetDrawMode( &rec->bgMode, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
            edge = rec->edges;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r0 = edge->g0 = edge->b0 = edge->r1 = edge->g1 = edge->b1 = edge->r3 = edge->g3 =
                edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r1 = edge->g1 = edge->b1 = edge->r3 = edge->g3 = edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r0 = edge->g0 = edge->b0 = edge->r2 = edge->g2 = edge->b2 = edge->r3 = edge->g3 =
                edge->b3 = 0;
            edge++;
            SetPolyG4( edge );
            SetSemiTrans( edge, 1 );
            edge->r2 = edge->g2 = edge->b2 = edge->r3 = edge->g3 = edge->b3 = 0;
            SetDrawMode( &rec->edgeMode, 0, 0, GetTPage( 0, 2, 0, 0 ), NULL );
        }
    }
}

/*
================
Menu_PlacePanelPrims

Places the primitives of rec on the panel rect (shifted by the screen offset of gameSettings):
the draw area inside the frame (lower by buf times gameSettings.screenH), the nine frame sprites by
the layout D_800C8774 (negative offsets and sizes count from the far edge), the background tile
and the four shaded edges.
================
*/
void Menu_PlacePanelPrims( menuPanelPrims_t *rec, RECT *rect, s32 buf )
{
    RECT area;
    SPRT *sprt;
    s32 i;

    area.x = rect->x + 8 + gameSettings.screenX;
    area.y = rect->y + 8 + buf * gameSettings.screenH + gameSettings.screenY;
    area.w = rect->w - 16;
    area.h = rect->h;
    func_8002E8C0( &area );
    SetDrawArea( &rec->area, &area );
    sprt = rec->frame;
    for ( i = 0; i < 9; i++, sprt++ ) {
        sprt->x0 = ( ( D_800C8774[i].x >= 0 ) ? rect->x + D_800C8774[i].x
                                              : rect->x + rect->w + D_800C8774[i].x )
                   + gameSettings.screenX;
        sprt->y0 = ( ( D_800C8774[i].y >= 0 ) ? rect->y + D_800C8774[i].y
                                              : rect->y + rect->h + D_800C8774[i].y )
                   + gameSettings.screenY;
        sprt->w = ( D_800C8774[i].w < 0 ) ? rect->w + D_800C8774[i].w : D_800C8774[i].w;
        sprt->h = ( D_800C8774[i].h < 0 ) ? rect->h + D_800C8774[i].h : D_800C8774[i].h;
    }
    rec->bg.x0 = rect->x + gameSettings.screenX;
    rec->bg.y0 = rect->y + gameSettings.screenY;
    rec->bg.w = rect->w;
    rec->bg.h = rect->h;
    setXY4( &rec->edges[0],
            rect->x + rect->w + gameSettings.screenX, rect->y + 8 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 8 + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 16 + gameSettings.screenY );
    setXY4( &rec->edges[1],
            rect->x + rect->w + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX, rect->y + 16 + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX,
            rect->y + rect->h + 8 + gameSettings.screenY );
    setXY4( &rec->edges[2],
            rect->x + 8 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 8 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY );
    setXY4( &rec->edges[3],
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + rect->w + gameSettings.screenX, rect->y + rect->h + gameSettings.screenY,
            rect->x + 16 + gameSettings.screenX, rect->y + rect->h + 8 + gameSettings.screenY,
            rect->x + rect->w + 8 + gameSettings.screenX,
            rect->y + rect->h + 8 + gameSettings.screenY );
}

/*
================
Menu_SetPanelRect

Places the panel at rect.
================
*/
void Menu_SetPanelRect( menuPanel_t *panel, RECT *rect )
{
    panel->rect.x = rect->x;
    panel->rect.y = rect->y;
    panel->rect.w = rect->w;
    panel->rect.h = rect->h;
}

/*
================
Menu_SetPanelBright
================
*/
void Menu_SetPanelBright( menuPanel_t *panel, s16 bright )
{
    panel->bright = bright;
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
Menu_SetupPanel

Places the panel at rect with the given flags; without PANELF_START_OPEN it starts closed.
================
*/
void Menu_SetupPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    if ( !( flags & PANELF_START_OPEN ) ) {
        panel->state = PANEL_CLOSED;
    } else {
        flags &= ~PANELF_START_OPEN;
    }
    panel->flags = flags;
    Menu_SetPanelRect( panel, rect );
    Menu_SetPanelBright( panel, 0x80 );
}

/*
================
Menu_AddPanel

Adds the panel to the panel list D_8012CF20 and places it.
================
*/
void Menu_AddPanel( menuPanel_t *panel, s32 arg1, RECT *rect, s32 flags )
{
    // Decision Q: two RECTs, the 0x10 bytes of retail's 0x28 frame that nothing reads; EU (cdk)
    // keeps the same 0x10 (make eucheck: source), and US and EU are exact with it.
    // R36: declared, unused (RECT x 2, EU-confirmed)
    RECT rects[2];

    D_8012CF20[D_800D2658++] = panel;
    Menu_SetupPanel( panel, rect, flags );
}

/*
================
Menu_ConfigPanel

Places the panel when rect is given; otherwise only sets its flags.
================
*/
void Menu_ConfigPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    if ( rect ) {
        Menu_SetupPanel( panel, rect, flags );
    } else {
        panel->flags = flags;
    }
}

/*
================
Menu_OpenPanel
================
*/
void Menu_OpenPanel( menuPanel_t *panel, RECT *rect, s32 flags )
{
    Menu_ConfigPanel( panel, rect, flags );
    if ( panel->state != PANEL_OPEN ) {
        panel->state = ( ( panel->flags & PANELF_HIDDEN ) == PANELF_HIDDEN ) ? PANEL_OPEN
                                                                             : PANEL_OPENING;
    }
    if ( D_800D2C50 & 4 ) {
        panel->state = PANEL_OPEN;
    }
}

/*
================
Menu_ClosePanel

Starts closing the panel (PANEL_CLOSING), unless it is closed already.
================
*/
void Menu_ClosePanel( menuPanel_t *panel )
{
    if ( panel->state != PANEL_CLOSED ) {
        panel->state = PANEL_CLOSING;
    }
}

/*
================
Menu_IsPanelClosed
================
*/
s32 Menu_IsPanelClosed( menuPanel_t *panel )
{
    return panel->state == PANEL_CLOSED;
}

/*
================
Menu_PanelOpening

PANEL_OPENING: opens the panel, at once with PANELF_INSTANT.
================
*/
void Menu_PanelOpening( menuPanel_t *panel )
{
    if ( panel->flags & PANELF_INSTANT ) {
        panel->bright = 0x80;
        Menu_PanelOpen( panel );
    } else {
        panel->bright = 0;
        panel->state++;
    }
}

/*
================
Menu_PanelFadeIn

PANEL_FADE_IN: fades the panel in.
================
*/
void Menu_PanelFadeIn( menuPanel_t *panel )
{
    panel->bright = ( panel->bright + D_800D300C * 16 <= 0x80 ) ? panel->bright + D_800D300C * 16
                                                              : 0x80;
    if ( panel->bright >= 0x80 ) {
        panel->bright = 0x80;
        panel->state++;
    }
}

/*
================
Menu_PanelOpen

PANEL_OPEN.
================
*/
void Menu_PanelOpen( menuPanel_t *panel )
{
    panel->state = PANEL_OPEN;
}

/*
================
Menu_PanelClosing

PANEL_CLOSING: closes the panel, at once with PANELF_INSTANT.
================
*/
void Menu_PanelClosing( menuPanel_t *panel )
{
    if ( panel->flags & PANELF_INSTANT ) {
        panel->bright = 0;
        Menu_PanelClosed( panel );
    } else {
        panel->bright = 0x80;
        panel->state++;
    }
}

/*
================
Menu_PanelFadeOut

PANEL_FADE_OUT: fades the panel out.
================
*/
void Menu_PanelFadeOut( menuPanel_t *panel )
{
    // R36: D_800D300C is unsigned, so the clamp at 0 compares unsigned and is always true (> 0
    // does not match); retail keeps only the test's volatile load. The test below clamps
    panel->bright = ( panel->bright - D_800D300C * 16 >= 0 ) ? panel->bright - D_800D300C * 16 : 0;
    if ( panel->bright <= 0 ) {
        panel->bright = 0;
        panel->state++;
    }
}

/*
================
Menu_PanelClosed

PANEL_CLOSED.
================
*/
void Menu_PanelClosed( menuPanel_t *panel )
{
    panel->bright = 0;
    panel->state = PANEL_CLOSED;
}

/*
================
Menu_StepPanels

Steps every panel of the panel list through its state handler (states 1..5; a closed panel,
state 6, rests).
================
*/
void Menu_StepPanels( void )
{
    s32 i;

    for ( i = 0; i < D_800D2658; i++ ) {
        if ( D_8012CF20[i]->state < PANEL_CLOSED ) {
            D_800C87D4[D_8012CF20[i]->state]( D_8012CF20[i] );
        }
    }
}

/*
================
Menu_DrawPanel

Draws the panel into ot from its next primitive record of frame buffer buf: the nine frame
sprites in its style (flags bits 14-15) unless flag 1 or 0x44, the background (dimmed by flag
0x40 or 0x04), and unless flag 2 the gradient edges at ot[depth]. An open plain panel is
opaque; every other one semi-transparent.
================
*/
void Menu_DrawPanel( menuPanel_t *panel, u_long *ot, s32 buf, s32 depth )
{
    menuPanelPrims_t *rec;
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
    semi = !( panel->state == PANEL_OPEN && !( panel->flags & PANELF_BG_DIM ) );
    rec = &D_800D30B0[buf][D_800D2D64++];
    Menu_PlacePanelPrims( rec, &panel->rect, buf );
    if ( panel->state < PANEL_CLOSED && ( panel->flags & PANELF_CLIP ) ) {
        AddPrim( ot, &rec->area );
    }
    if ( !( panel->flags & PANELF_NO_BODY ) ) {
        style = panel->flags >> PANELF_STYLE_SHIFT & 3;
        if ( !( panel->flags & PANELF_BG_DIM ) ) {
            sprt = rec->frame;
            win = rec->frameTw;
            for ( i = 0; i < 9; i++, sprt++, win++ ) {
                sprt->r0 = sprt->g0 = sprt->b0 = panel->bright;
                SetSemiTrans( sprt, semi );
                sprt->clut = D_800C87BC[style].clut;
                AddPrim( ot, sprt );
                tw.x = D_800C872C[i].x + D_800C87BC[style].twX;
                tw.y = D_800C872C[i].y + D_800C87BC[style].twY;
                tw.w = D_800C872C[i].w;
                tw.h = D_800C872C[i].h;
                SetTexWindow( win, &tw );
                AddPrim( ot, win );
            }
            SetDrawMode( &rec->styleMode, 0, 0, D_800C87BC[style].tpage, NULL );
            AddPrim( ot, &rec->styleMode );
        }
        if ( semi ) {
            tile = &rec->bg;
            if ( panel->flags & PANELF_BG_HALF ) {
                tile->r0 = tile->g0 = tile->b0 = panel->bright / 2;
            } else if ( panel->flags & PANELF_BG_THIRD ) {
                tile->r0 = tile->g0 = tile->b0 = panel->bright / 3;
            } else {
                tile->r0 = tile->g0 = tile->b0 = panel->bright;
            }
            AddPrim( ot, tile );
            AddPrim( ot, &rec->bgMode );
        }
    }
    if ( !( panel->flags & PANELF_NO_SHADOW ) ) {
        edge = rec->edges;
        edge->r2 = edge->g2 = edge->b2 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->bright;
        edge->r2 = edge->g2 = edge->b2 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r1 = edge->g1 = edge->b1 = panel->bright;
        AddPrim( edgeOt, edge++ );
        edge->r0 = edge->g0 = edge->b0 = panel->bright;
        edge->r1 = edge->g1 = edge->b1 = panel->bright;
        AddPrim( edgeOt, edge );
        AddPrim( edgeOt, &rec->edgeMode );
    }
}

/*
================
Menu_ClearSprites
================
*/
void Menu_ClearSprites( void )
{
    D_800D265C = 0;
    D_800D2CB8 = 0;
    D_800D2CB0 = 0;
}

/*
================
Menu_GetSprite
================
*/
menuSprite_t *Menu_GetSprite( s32 i )
{
    return D_8012F2C0[i];
}

/*
================
Menu_SetSpriteUV
================
*/
void Menu_SetSpriteUV( menuSprite_t *sprite, s32 u, s32 v )
{
    sprite->u = u;
    sprite->v = v;
}

/*
================
Menu_SetSpritePos
================
*/
void Menu_SetSpritePos( menuSprite_t *sprite, s32 x, s32 y )
{
    sprite->x = x - D_800D2CB0;
    sprite->y = y - D_800D2CB8;
}

/*
================
Menu_SetSpriteSize
================
*/
void Menu_SetSpriteSize( menuSprite_t *sprite, s32 w, s32 h )
{
    sprite->w = w;
    sprite->h = h;
}

/*
================
Menu_SetSpriteBright
================
*/
void Menu_SetSpriteBright( menuSprite_t *sprite, s32 bright, s32 idx )
{
    sprite->bright[idx] = bright;
}

/*
================
Menu_ShowSprite
================
*/
void Menu_ShowSprite( menuSprite_t *sprite, s32 on )
{
    if ( on ) {
        sprite->flags |= SPRF_SHOWN | SPRF_FADE;
    } else {
        sprite->flags &= ~( SPRF_SHOWN | SPRF_FADE );
    }
    if ( sprite->flags & SPRF_SHOWN ) {
        Menu_SetSpriteBright( sprite, 0xFF, 0 );
    }
}

/*
================
Menu_AddSprite

Adds the sprite to the sprite list and sets it up at pos with the 16x16 icon at tex (u, v, then
the CLUT's x, y): per frame buffer a textured quad and a grey shade.
================
*/
void Menu_AddSprite( menuSprite_t *sprite, menuSpritePrims_t *prims, s16 *pos, s16 *tex )
{
    menuSpriteFrame_t *prim;
    s32 i;

    if ( prims ) {
        D_8012F2C0[D_800D265C] = sprite;
        D_8012F340[D_800D265C] = D_800D265C;
        sprite->flags = SPRF_SHADOW;
        Menu_SetSpritePos( sprite, pos[0], pos[1] );
        Menu_SetSpriteSize( sprite, 16, 16 );
        Menu_SetSpriteUV( sprite, tex[0], tex[1] );
        sprite->bright[1] = 0x80;
        sprite->bright[0] = 0x80;
        for ( i = 0; i < 2; i++ ) {
            sprite->prims[i] = &prims->frame[i];
            SetPolyFT4( &prims->frame[i].icon );
            SetSemiTrans( &prims->frame[i].icon, 0 );
            SetShadeTex( &prims->frame[i].icon, 0 );
            prims->frame[i].icon.clut = GetClut( tex[2], tex[3] );
            prims->frame[i].icon.tpage = GetTPage( 0, 1, 896, 256 );
            prim = sprite->prims[i];
            SetPolyF4( &prim->shadow );
            SetSemiTrans( &prim->shadow, 1 );
            SetShadeTex( &prim->shadow, 1 );
            setRGB0( &prim->shadow, 0x20, 0x20, 0x20 );
        }
        D_800D265C++;
    }
}

/*
================
Menu_UnhoverSprite
================
*/
void Menu_UnhoverSprite( s32 i )
{
    D_8012F2C0[i]->flags &= ~SPRF_HOVER;
}

/*
================
Menu_HitSprite

Finds the first shown sprite whose box holds x, y and marks it SPRF_HOVER, clearing the
mark on all others. Returns that sprite's index + 1 and keeps x, y relative to it in
D_800D2CB0, D_800D2CB8; 0 when none.
================
*/
s32 Menu_HitSprite( s32 x, s32 y )
{
    menuSprite_t *sprite;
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
        halfW = sprite->w / 2;
        dx = ABS( x - ( sprite->x + halfW ) );
        halfH = sprite->h / 2;
        dy = ABS( y - ( sprite->y + halfH ) );
        if ( ( sprite->flags & SPRF_SHOWN ) && dx < halfW && dy < halfH ) {
            if ( !hit ) {
                hit = idx + 1;
                sprite->flags |= SPRF_HOVER;
            } else {
                sprite->flags &= ~SPRF_HOVER;
            }
        } else {
            sprite->flags &= ~SPRF_HOVER;
        }
    }
    if ( hit ) {
        sprite = D_8012F2C0[hit - 1];
        D_800D2CB0 = ABS( x - sprite->x );
        D_800D2CB8 = ABS( y - sprite->y );
    }
    return hit;
}

/*
================
Menu_StepSprites

Steps the sprites: a raised (SPRF_RAISE) or hovered (SPRF_HOVER) sprite moves to the front of the
sprite order; a fading one (SPRF_FADE) moves its brightness toward its target, a growing one
(SPRF_GROW_W, SPRF_GROW_H) its width and height toward 16.
================
*/
void Menu_StepSprites( void )
{
    menuSprite_t *sprite;
    s32 i;
    s32 j;
    s32 id;

    if ( D_800D2C50 & 0x20000000 ) {
        return;
    }
    for ( i = 0; i < D_800D265C; i++ ) {
        if ( D_8012F2C0[D_8012F340[i]]->flags & SPRF_RAISE ) {
            D_8012F2C0[D_8012F340[i]]->flags &= ~SPRF_RAISE;
            id = D_8012F340[i];
            j = i;
            while ( j > 0 ) {
                D_8012F340[j] = D_8012F340[j - 1];
                j--;
            }
            D_8012F340[j] = id;
        }
        if ( D_8012F2C0[D_8012F340[i]]->flags & SPRF_HOVER ) {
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
        if ( sprite->flags & SPRF_FADE ) {
            STEP_DOWN( sprite->bright[0], sprite->bright[1], D_800D300C * 8 );
            STEP_UP( sprite->bright[0], sprite->bright[1], D_800D300C * 8 );
        }
        if ( sprite->flags & SPRF_GROW_W ) {
            STEP_DOWN( sprite->w, 16, D_800D300C );
            STEP_UP( sprite->w, 16, D_800D300C );
        }
        if ( sprite->flags & SPRF_GROW_H ) {
            STEP_DOWN( sprite->h, 16, D_800D300C );
            STEP_UP( sprite->h, 16, D_800D300C );
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/41554", Menu_DrawSprites);
#ifdef NON_MATCHING
// not exact (draft, 32 words): registers only. global-alloc takes dx (prio 8627) before du
// (8571), so dx gets $a1 and du $a2; retail has du $a1, dx $a2 in both loops. The permuter
// (decl, 15 min) only gets closer with a fake do-while round du = 15 (more loop-depth weight
// for du); du placement, ?:, du--, u8 widths and setUVWH tried. Open.
// Lane 70 (make why): du (8 refs / 28, 8571) and dy (8380) fix dx's window: dx needs a live length
// of 103..105 (now 102; 22 refs). x3 of the shade written gameSettings.screenX + ( ... + 3 ) gives
// 105 and retail's du/dx/dy registers (27 words), but changes x3's own code (7 words); dy/dx
// order, prim after dy, dv = 16 earlier (moves du to 35) do not. Independent of that: loop 2's
// head temporaries (prim's address $a0, the unk_4/unk_6 loads) differ in local-alloc (19 words)
// Lane 102: EU (cdk) also gives du its register before dx (du $a1, dy $a2, dx $a3), so the order
// is source. dv = 16 before the dx test: worse (du's life 35); dx/dy declared per loop body
// (separate pseudos for the shade loop): worse (45)
/*
================
Menu_DrawSprites

Draws the shown sprites (SPRF_SHOWN) into ot from their primitives of frame buffer buf: the
icons (unless SPRF_NO_ICON, semi-transparent with SPRF_SEMI), sized around their centre, then
the texture window, then the shadows (SPRF_SHADOW), a layer deeper unless hovered.
================
*/
void Menu_DrawSprites( u_long *ot, s32 buf )
{
    menuSprite_t *sprite;
    menuSpriteFrame_t *prim;
    POLY_FT4 *poly;
    DR_MODE *mode;
    u_long *shadeOt;
    s32 i;
    s32 dx;
    s32 dy;
    s32 du;
    s32 dv;
    s32 layer;

    if ( D_800D2C50 & 0x200 ) {
        return;
    }
    for ( i = 0; i < D_800D265C; i++ ) {
        sprite = D_8012F2C0[D_8012F340[i]];
        if ( sprite == NULL ) {
            continue;
        }
        if ( !( sprite->flags & SPRF_SHOWN ) ) {
            continue;
        }
        if ( sprite->flags & SPRF_NO_ICON ) {
            continue;
        }
        prim = sprite->prims[buf];
        poly = &prim->icon;
        SetSemiTrans( poly, sprite->flags >> 2 & 1 );     // SPRF_SEMI
        du = 16;
        dx = ( sprite->w - 16 ) / 2;
        dy = ( sprite->h - 16 ) / 2;
        poly->x0 = gameSettings.screenX + ( sprite->x - dx );
        poly->y0 = gameSettings.screenY + ( sprite->y - dy );
        poly->x1 = gameSettings.screenX + ( sprite->w + ( sprite->x - dx ) );
        poly->y1 = gameSettings.screenY + ( sprite->y - dy );
        poly->x2 = gameSettings.screenX + ( sprite->x - dx );
        poly->y2 = gameSettings.screenY + ( sprite->h + ( sprite->y - dy ) );
        poly->x3 = gameSettings.screenX + ( sprite->w + ( sprite->x - dx ) );
        poly->y3 = gameSettings.screenY + ( sprite->h + ( sprite->y - dy ) );
        if ( dx ) {
            du = 15;
        }
        dv = 16;
        if ( dy ) {
            dv = 15;
        }
        poly->u0 = sprite->u;
        poly->v0 = sprite->v;
        poly->u1 = sprite->u + du;
        poly->v1 = sprite->v;
        poly->u2 = sprite->u;
        poly->v2 = sprite->v + dv;
        poly->u3 = sprite->u + du;
        poly->v3 = sprite->v + dv;
        poly->r0 = poly->g0 = poly->b0 = sprite->bright[0];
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
        if ( !( sprite->flags & SPRF_SHOWN ) ) {
            continue;
        }
        if ( !( sprite->flags & SPRF_SHADOW ) ) {
            continue;
        }
        prim = sprite->prims[buf];
        dx = ( sprite->w - 16 ) / 2;
        dy = ( sprite->h - 16 ) / 2;
        prim->shadow.x0 = sprite->x - dx + 3 + gameSettings.screenX;
        prim->shadow.y0 = sprite->y - dy + 2 + gameSettings.screenY;
        prim->shadow.x1 = sprite->w + ( sprite->x - dx ) + 3 + gameSettings.screenX;
        prim->shadow.y1 = sprite->y - dy + 2 + gameSettings.screenY;
        prim->shadow.x2 = sprite->x - dx + 3 + gameSettings.screenX;
        prim->shadow.y2 = sprite->h + ( sprite->y - dy ) + 2 + gameSettings.screenY;
        prim->shadow.x3 = sprite->w + ( sprite->x - dx ) + 3 + gameSettings.screenX;
        prim->shadow.y3 = sprite->h + ( sprite->y - dy ) + 2 + gameSettings.screenY;
        layer = !( sprite->flags & SPRF_HOVER );
        shadeOt = &ot[layer];
        AddPrim( shadeOt, &prim->shadow );
        SetDrawMode( &prim->shadowMode, 1, 0, GetTPage( 0, 0, 0, 0 ), NULL );
        AddPrim( shadeOt, &prim->shadowMode );
    }
}
#endif

/*
================
Menu_ClearWindows

Empties the window list and the window stack.
================
*/
void Menu_ClearWindows( void )
{
    D_800D2660 = 0;
    D_800D2F60 = 0;
}

/*
================
Menu_AddWindow

Adds the window to the window list, places its panel and sends it WINMSG_SETUP. Returns
the window's index in the list.

BUG: the callers' prototype (menu_window.h) has an s16 flags and this definition an int, out of
sight of it: the callers (472B0 Menu_InitMainMenu, 7EDCC func_80090A9C) sign-extend flags to a
short, and the body passes it on to Menu_AddPanel without extending it again.
guess: decision T. The other source with the same bytes in US and EU is an s32 prototype with
(s16)( unk_8 | 0x8 ) at the four calls; four casts nobody needed read less like the original.
================
*/
// RULE-EXCEPTION: R25, a definition that does not match its callers' prototype (see above)
s32 Menu_AddWindow( menuWindow_t *win, s32 (*fn)(), RECT *rect, s32 flags )
{
    D_8012F978[D_800D2660] = win;
    D_8012FA18[D_800D2660] = D_800D2660;
    Menu_AddPanel( &win->panel, 0, rect, flags );
    win->flags = 0;
    win->mode = 0;
    win->top = 0;
    win->cursor[1] = 0;
    win->cursor[0] = 0;
    win->dispatch = fn;
    fn( 0, win );
    return D_800D2660++;
}

/*
================
Menu_UnhoverWindow
================
*/
void Menu_UnhoverWindow( s32 i )
{
    D_8012F978[i]->flags &= ~WINF_HOVER;
}

/*
================
Menu_MoveWindow
================
*/
void Menu_MoveWindow( s32 i, s32 x, s32 y )
{
    menuWindow_t *win;

    win = D_8012F978[i];
    win->panel.rect.x = x - D_800D2CF0;
    win->panel.rect.y = y - D_800D2CFC;
}

/*
================
Menu_HitWindow

Finds the first shown, unclosed window whose box holds x, y and marks it hovered
(WINF_HOVER), clearing the mark on all others. Returns minus (that window's index + 1) and keeps
x, y relative to it in D_800D2CF0, D_800D2CFC; 0 when none.
================
*/
s32 Menu_HitWindow( s32 x, s32 y )
{
    menuWindow_t *win;
    s32 hit;
    s32 i;
    s32 id;
    s32 dx;
    s32 dy;

    hit = 0;
    for ( i = 0; i < D_800D2660; i++ ) {
        id = D_8012FA18[i];
        win = D_8012F978[id];
        dx = ABS( x - ( win->panel.rect.x + win->panel.rect.w / 2 ) );
        dy = ABS( y - ( win->panel.rect.y + win->panel.rect.h / 2 ) );
        if ( win->flags & WINF_SHOWN ) {
            if ( !Menu_IsPanelClosed( &win->panel ) && dx < win->panel.rect.w / 2
                 && dy < win->panel.rect.h / 2 && !hit ) {
                hit = id + 1;
                win->flags |= WINF_HOVER;
            } else {
                win->flags &= ~WINF_HOVER;
            }
        } else {
            win->flags &= ~WINF_HOVER;
        }
    }
    if ( hit ) {
        win = D_8012F978[hit - 1];
        D_800D2CF0 = ABS( x - win->panel.rect.x );
        D_800D2CFC = ABS( y - win->panel.rect.y );
    }
    return -hit;
}

/*
================
Menu_SortWindows

Reorders the window list D_8012FA18: windows with WINF_FOCUS move to the front, in their
order, and the first window with WINF_HOVER moves to the very front.
================
*/
void Menu_SortWindows( void )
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
            if ( D_8012F978[D_8012FA18[i]]->flags & WINF_FOCUS ) {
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
            if ( D_8012F978[D_8012FA18[i]]->flags & WINF_HOVER ) {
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
Menu_DrawWindows

Draws the windows in list order, on the scratchpad stack: each shown window (WINF_SHOWN)
gets WINMSG_DRAW and WINMSG_DRAW_PANELS with the OT. An open window without WINF_FOCUS dims to
0x60.
================
*/
void Menu_DrawWindows( u_long *ot, s32 arg1 )
{
    menuWindow_t *win;
    s32 i;

    if ( D_800D2C50 & 0x200 ) {
        return;
    }
    if ( D_800D2C50 & 4 ) {
        if ( D_800D2C64->shown > 0 ) {
            Menu_DrawHelp( ot, arg1 );
        }
        D_800D2F04 = SetSp( 0x1F8003C0 );
        for ( i = 0; i < D_800D2660; i++ ) {
            win = D_8012F978[D_8012FA18[i]];
            if ( win->flags & WINF_SHOWN ) {
                if ( win->panel.state == PANEL_OPEN ) {
                    if ( win->flags & WINF_FOCUS ) {
                        win->panel.bright = 0x80;
                    } else {
                        win->panel.bright -= 8;
                        if ( win->panel.bright < 0x60 ) {
                            win->panel.bright = 0x60;
                        }
                    }
                }
                win->dispatch( WINMSG_DRAW, win, ot, arg1 );
                win->dispatch( WINMSG_DRAW_PANELS, win, ot, arg1 );
            }
        }
        SetSp( D_800D2F04 );
    }
}

/*
================
Menu_WindowCovers

Returns 1 when an open window (WINF_SHOWN, PANEL_OPEN) holds the box x0, y0 to x1, y1.
================
*/
s32 Menu_WindowCovers( s32 x0, s32 y0, s32 x1, s32 y1 )
{
    menuWindow_t *win;
    s32 i;

    for ( i = 0; i < D_800D2660; i++ ) {
        win = D_8012F978[i];
        if ( ( win->flags & WINF_SHOWN ) && win->panel.state == PANEL_OPEN
             && win->panel.rect.x <= x0 && x1 <= win->panel.rect.x + win->panel.rect.w
             && win->panel.rect.y <= y0 && y1 <= win->panel.rect.y + win->panel.rect.h ) {
            return 1;
        }
    }
    return 0;
}

/*
================
Menu_FrontWindowX
================
*/
s32 Menu_FrontWindowX( void )
{
    return D_8012F978[D_8012FA18[0]]->panel.rect.x;
}

/*
================
Menu_FrontWindowY
================
*/
s32 Menu_FrontWindowY( void )
{
    return D_8012F978[D_8012FA18[0]]->panel.rect.y;
}

/*
================
Menu_InitPrimPools

Sets up the primitive pools of both frame buffers: the sprites, the draw modes and the window
frames (white and dark border lines, the frame sprite, a grey semi-transparent background).
================
*/
void Menu_InitPrimPools( void )
{
    menuCursorPrims_t *frame;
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
        frame = D_800DBFE8[i];
        for ( j = 0; j < 4; j++, frame++ ) {
            SetLineF3( &frame->lines[0] );
            SetShadeTex( &frame->lines[0], 0 );
            SetSemiTrans( &frame->lines[0], 1 );
            frame->lines[0].r0 = frame->lines[0].g0 = frame->lines[0].b0 = 0x80;
            SetLineF3( &frame->lines[1] );
            SetShadeTex( &frame->lines[1], 0 );
            SetSemiTrans( &frame->lines[1], 1 );
            frame->lines[1].r0 = frame->lines[1].g0 = frame->lines[1].b0 = 0x10;
            SetLineF3( &frame->lines[2] );
            SetShadeTex( &frame->lines[2], 0 );
            SetSemiTrans( &frame->lines[2], 1 );
            frame->lines[2].r0 = frame->lines[2].g0 = frame->lines[2].b0 = 0x80;
            SetLineF3( &frame->lines[3] );
            SetShadeTex( &frame->lines[3], 0 );
            SetSemiTrans( &frame->lines[3], 1 );
            frame->lines[3].r0 = frame->lines[3].g0 = frame->lines[3].b0 = 0x10;
            SetSprt( &frame->sprt );
            SetShadeTex( &frame->sprt, 0 );
            SetSemiTrans( &frame->sprt, 0 );
            frame->sprt.r0 = frame->sprt.g0 = frame->sprt.b0 = 0x80;
            frame->sprt.u0 = 0;
            frame->sprt.v0 = 0;
            setRECT( &tw, 0, 208, 32, 16 );
            SetDrawMode( &frame->sprtMode, 0, 0, GetTPage( 0, 0, 832, 496 ), &tw );
            SetTile( &frame->box );
            SetShadeTex( &frame->box, 0 );
            SetSemiTrans( &frame->box, 1 );
            frame->box.r0 = frame->box.g0 = frame->box.b0 = 0x2F;
            SetDrawMode( &frame->boxMode, 0, 0, GetTPage( 0, 1, 832, 496 ), &D_800D2548 );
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

/*
================
Menu_BeginFrame

Starts a frame: rewinds the primitive pools to this frame buffer's half and clears their counts.
================
*/
void Menu_BeginFrame( void )
{
    D_800D2664 = 0;
    D_800D2668 = 0;
    D_800D266C = 0;
    D_800D2670 = 0;
    D_800D2674 = 0;
    D_800D2678 = 0;
    D_800D2DB4 = D_800D5F30[D_80104F00.unk_8];
    D_800D2DA4 = D_800DAD50[D_80104F00.unk_8];
    D_800D2D84 = D_800DBD18[D_80104F00.unk_8];
    D_800D2DAC = D_800DBFE8[D_80104F00.unk_8];
    D_800D2DBC = D_800DC4C8[D_80104F00.unk_8];
    D_800D2DC8 = D_800DC518[D_80104F00.unk_8];
}

/*
================
Menu_OpenHelp

Opens the message panel of D_800D2C64 on text at x, y, w, h; with show set, draws the text
right away.
================
*/
void Menu_OpenHelp( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    RECT rect;

    D_800D2C64->shown = 1;
    D_800D2C64->text = text;
    if ( show ) {
        Menu_DrawText( (u8 *)text, 0, 500, 30, 0, D_800D2558 | 0x300 );
    }
    setRECT( &rect, x, y, w, h );
    Menu_OpenPanel( &D_800D2C64->panel, &rect, flags );
}

/*
================
Menu_CloseHelp
================
*/
void Menu_CloseHelp( void )
{
    D_800D2C64->shown = -1;
    Menu_ClosePanel( &D_800D2C64->panel );
}

/*
================
Menu_IsHelpClosed
================
*/
s32 Menu_IsHelpClosed( void )
{
    return Menu_IsPanelClosed( &D_800D2C64->panel );
}

/*
================
Menu_SetSprt

Sets up sprt as a w x h sprite at x, y in the current panel, in the panel's brightness, and adds
it to the current OT. Returns the next sprite.
================
*/
SPRT *Menu_SetSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY, SPRT *sprt )
{
    sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->bright;
    sprt->x0 = gameSettings.screenX + ( D_800D29DC->rect.x + x );
    sprt->y0 = gameSettings.screenY + ( D_800D29DC->rect.y + y );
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
Menu_DrawSprt

Draws a sprite from the sprite pool D_800D2DA4.
================
*/
void Menu_DrawSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    SPRT *next;

    next = Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, D_800D2DA4 );
    D_800D2668 += next - D_800D2DA4;
    D_800D2DA4 = next;
}

/*
================
Menu_DrawSprtFade

Draws a sprite; a panel that is fading uses this frame's single sprite D_800DBCF0 instead of
the pool.
================
*/
void Menu_DrawSprtFade( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    if ( D_800D29DC->bright == 0x80 ) {
        Menu_DrawSprt( x, y, w, h, u, v, clutX, clutY );
    } else {
        Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, D_800DBCF0[D_80104F00.unk_8] );
    }
}

/*
================
Menu_SetTPage

Adds a draw mode with the texture page at VRAM x, y to the current OT.
================
*/
void Menu_SetTPage( s32 x, s32 y )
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
Menu_DrawCursor

Draws a w x h window frame at x, y in the current panel from the frame pool D_800D2DAC: flag 1
(or flags of 1000 and up) a shaded box with a raised border one pixel out, else flag 2 an
inset border with the frame sprite.
================
*/
void Menu_DrawCursor( s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    menuPanel_t *panel;
    menuCursorPrims_t *frame;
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
    x0 = gameSettings.screenX + ( panel->rect.x + x );
    y0 = gameSettings.screenY + ( panel->rect.y + y );
    x1 = x0 + w;
    y1 = y0 + h;
    right = x1 - 1;
    bottom = y1 - 1;
    if ( flags >= 1000 || ( flags & 1 ) ) {
        left = x0 - 1;
        top = y0 - 1;
        frame->lines[2].x0 = frame->lines[2].x1 = left;
        frame->lines[2].x2 = x1;
        frame->lines[2].y0 = y1;
        frame->lines[2].y1 = frame->lines[2].y2 = top;
        AddPrim( D_800D29D8, &frame->lines[2] );
        frame->lines[3].x0 = frame->lines[3].x1 = x1;
        frame->lines[3].x2 = left;
        frame->lines[3].y0 = top;
        frame->lines[3].y1 = frame->lines[3].y2 = y1;
        AddPrim( D_800D29D8, &frame->lines[3] );
        AddPrim( D_800D29D8, &frame->sprtMode );
        setXY0( &frame->box, left, top );
        setWH( &frame->box, w + 2, h + 2 );
        AddPrim( D_800D29D8, &frame->box );
        AddPrim( D_800D29D8, &frame->boxMode );
        flags = 0;
    }
    if ( flags & 2 ) {
        frame->lines[0].x0 = frame->lines[0].x1 = x0;
        frame->lines[0].x2 = right;
        frame->lines[0].y0 = bottom;
        frame->lines[0].y1 = frame->lines[0].y2 = y0;
        AddPrim( D_800D29D8, &frame->lines[0] );
        frame->lines[1].x0 = frame->lines[1].x1 = right;
        frame->lines[1].x2 = x0;
        frame->lines[1].y0 = y0;
        frame->lines[1].y1 = frame->lines[1].y2 = bottom;
        AddPrim( D_800D29D8, &frame->lines[1] );
        frame->sprt.clut = GetClut( 960, 256 );
        setXY0( &frame->sprt, x0, y0 );
        setWH( &frame->sprt, w, h );
        AddPrim( D_800D29D8, &frame->sprt );
        AddPrim( D_800D29D8, &frame->sprtMode );
    }
    frame++;
    D_800D2670 += frame - D_800D2DAC;
    D_800D2DAC = frame;
}

INCLUDE_ASM("asm/main/nonmatchings/41554", Menu_Printf);
#ifdef NON_MATCHING
// not exact (draft, 20 words, all from two linked 2.7.2 artefacts): retail's frame is 8 bytes
// larger (unread; make why: artefact, cdk frames agree) and it copies D_800D2554.unk_0 into a
// pseudo of its own ($a1, in the bgez delay slot) that both arms take step from. Lane 101: c as
// s32 (retail's signed % 32 and / 32, range tests without masking) and the colour assignment
// first in the body closed the rest (110 -> 20 words). Tried for the copy/slot: step = width
// first, a width local (s16, s32), ( step = ... ) < 0, ?: and abs() before the test,
// while ( ( c = *p++ ) != 0 ), setRGB0. Open.
/*
================
Menu_Printf

Prints fmt at x, y in the current panel from the text sprite pool D_800D2DB4, in palette
colour of the font CLUTs, D_800D2554 pixels per character (negative: double-byte characters
show as '*'). With digits set, the digits and ' ', '/', '%' come from the small digit font.
================
*/
void Menu_Printf( s32 x, s32 y, s32 colour, s32 digits, char *fmt, ... )
{
    va_list args;
    SPRT *sprt;
    u8 *p;
    s32 c;
    s32 step;
    s16 x0;
    s16 y0;
    u16 clut;

    clut = getClut( 960, D_800C75C8[colour] + 256 );
    p = (u8 *)D_8012D2B0;
    va_start( args, fmt );
    func_8006440C( (char *)p, fmt, args );
    sprt = D_800D2DB4;
    x0 = gameSettings.screenX + ( D_800D29DC->rect.x + x );
    y0 = gameSettings.screenY + ( D_800D29DC->rect.y + y );
    step = D_800D2554.unk_0;
    if ( step < 0 ) {
        step = -step;
        while ( *p ) {
            c = *p++;
            if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
                p++;
                c = '*';
            }
            sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->bright;
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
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
        while ( *p ) {
            c = *p++;
            sprt->r0 = sprt->g0 = sprt->b0 = D_800D29DC->bright;
            sprt->x0 = x0;
            x0 += step;
            sprt->clut = clut;
            sprt->y0 = y0;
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
Menu_DrawScrollMark
================
*/
void Menu_DrawScrollMark( s32 y )
{
    Menu_DrawSprt( D_800D29DC->rect.w - 11, y, 12, 12, 24, 180, 96, 499 );
    Menu_SetTPage( 832, 256 );
}

/*
================
Menu_SetDrawTarget
================
*/
void Menu_SetDrawTarget( u_long *ot, menuPanel_t *panel )
{
    D_800D29D8 = ot;
    D_800D29DC = panel;
}

/*
================
Menu_DrawSemiSprt

Menu_SetSprt on the sprite pool D_800D2DBC.
================
*/
void Menu_DrawSemiSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    menuPanel_t *panel;
    SPRT *sprt;
    u_long *ot;

    panel = D_800D29DC;
    sprt = D_800D2DBC;
    ot = D_800D29D8;
    sprt->r0 = sprt->g0 = sprt->b0 = panel->bright;
    sprt->x0 = gameSettings.screenX + ( panel->rect.x + x );
    sprt->y0 = gameSettings.screenY + ( panel->rect.y + y );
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
Menu_SetSemiTPage

Menu_SetTPage on the draw mode pool D_800D2DC8.
================
*/
void Menu_SetSemiTPage( s32 x, s32 y )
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
Menu_DrawHelp
================
*/
void Menu_DrawHelp( u_long *ot, s32 arg1 )
{
    Menu_SetDrawTarget( ot, &D_800D2C64->panel );
    Menu_DrawSprt( 16, 10, 240, 12, 0, 244, 960, 271 );
    Menu_SetTPage( 0, 500 );
    Menu_DrawPanel( &D_800D2C64->panel, ot, arg1, 0 );
}

/*
================
Menu_AddPanels

Adds count panels to the panel list, placed at rects relative to base.
================
*/
void Menu_AddPanels( menuPanel_t *base, menuPanel_t *panels, RECT *rects, s32 flags, s32 count )
{
    RECT rect;

    while ( --count >= 0 ) {
        rect.x = rects[count].x + base->rect.x;
        rect.y = rects[count].y + base->rect.y;
        rect.w = rects[count].w;
        rect.h = rects[count].h;
        Menu_AddPanel( &panels[count], 0, &rect, flags );
    }
}

/*
================
Menu_OpenWindow

Opens the window's count panels, then the window itself, each with its own flags.
================
*/
void Menu_OpenWindow( menuWindow_t *win, menuPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        Menu_OpenPanel( &panels[count], NULL, panels[count].flags );
    }
    Menu_OpenPanel( &win->panel, NULL, win->panel.flags );
}

/*
================
Menu_CloseWindow

Closes the window's count panels, then the window itself.
================
*/
void Menu_CloseWindow( menuWindow_t *win, menuPanel_t *panels, s32 count )
{
    while ( --count >= 0 ) {
        Menu_ClosePanel( &panels[count] );
    }
    Menu_ClosePanel( &win->panel );
}
