// menu_window.c -- the window system: panels, windows, menu sprites, primitive pools and the text
// box (boundary evidence in reports/units.md)
// Starts at file offset 0x41554 of WILDARMS.EXE, formerly 41554.c; the file name is invented (R7).

// guess: decision T, the definition of Menu_AddWindow did not see menu_window.h's s16 prototype
#define FUNC_80056510_UNPROTOTYPED   // see Menu_AddWindow (BUG, R25)

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

s32 textBoxCount = 0;
s32 textReturnDepth = 0;
s32 loadReturnDepth = 0;

u_long *drawOt;
menuPanel_t *drawPanel;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 panelPrimCount;
s32 spriteX;
s32 spriteY;
s32 windowX;
s32 windowY;
s16 windowStackDepth;
s16 glyphVramX;
s16 glyphVramY;
s16 glyphH;
s16 glyphStepX;
s16 glyphStepY;
s16 glyphW;
s16 textLineH;
menuTextDelay_t typeSpeed;
s32 textWait;
SPRT *nextTextSprt;
SPRT *nextSprt;
DR_MODE *nextTPage;
menuCursorPrims_t *nextCursor;
SPRT *nextSemiSprt;
DR_MODE *nextSemiTPage;

/*
================
Menu_InitTextBox

Sets up the text box textBox: empties the box list, places its two panels and its glyph
primitives.
================
*/
void Menu_InitTextBox( void )
{
    textBoxCount = 0;
    runFlags &= ~RUNF_TEXTBOX;
    Menu_AddPanel( &textBox.panel, 0, &textPanelRects[0], PANELF_CLIP );
    Menu_AddPanel( &textBox.choicePanel, 0, &textPanelRects[3], 0 );
    Menu_SetupTextBox( &textBox, textBoxPrims, textColour | 0x300, 3 );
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
        glyphH = 16;
        glyphVramX = 320;
        glyphVramY = 288;
        glyphStepX = 0;
        glyphStepY = 16;
    } else {
        glyphH = 12;
        glyphVramY = 500;
        glyphVramX = 0;
        glyphStepX = 64;
        glyphStepY = 0;
    }
    glyphW = ( color & 0x80 ) ? glyphH : 8;
    textLineH = 16;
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

    box->glyphRect.x = glyphVramX;
    box->glyphRect.y = glyphVramY;
    box->glyphRect.w = 4;
    box->glyphRect.h = glyphH;
    for ( i = first; i < last; i++ ) {
        line = &box->lines[i];
        for ( j = 0; j < 2; j++ ) {
            prim = line->prims[j];
            mode = &prim->mode;
            prim->sprt.u0 = ( glyphVramX + i * glyphStepX ) % 64 * 4;
            prim->sprt.v0 = ( glyphVramY + i * glyphStepY ) % 256;
            prim->sprt.h = glyphH;
            SetDrawMode( mode, 0, 0,
                         GetTPage( 0, 1, glyphVramX + i * glyphStepX, glyphVramY + i * glyphStepY ),
                         &noTexWindow );
        }
    }
    memset( glyphBuf, 0, glyphH * 8 );
    memset( glyphShadow, 0, glyphH * 9 );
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
    box->lastLine = 0;
    box->scrolled = 0;
    box->skipLines = 0;
    box->scrollY = 0;
    box->dropped = 0;
    for ( i = 0; i < box->lineCount; i++ ) {
        line = &box->lines[i];
        line->text = str;
        line->pos = 0;
        line->glyphs = 0;
        line->endW = 0;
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
        textBoxList[textBoxCount++] = box;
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
    runFlags |= RUNF_TEXTBOX;
    Menu_StartText( box, str, color, ( rect->h - 16 ) / 16 );
    box->open = 1;
    box->state = TEXTBOX_TYPING;
    box->choice = 0;
    box->prompt = 0;
    box->iconW = 0;
    textReturnDepth = 0;
    typeSpeed.rate = 0;
    typeSpeed.count = 0;
    textWait = 0;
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
    box->iconW = 0;
    runFlags &= ~RUNF_TEXTBOX;
}

/*
================
Menu_EndText

Ends the text of box, as a button or an answer does: state TEXTBOX_DONE, no prompt, and
iconW negated (invented name, R7)
================
*/
void Menu_EndText( menuTextBox_t *box )
{
    box->state = TEXTBOX_DONE;
    box->promptTime = 0;
    box->prompt = 0;
    box->iconW = -box->iconW;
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

    glyph = Menu_RenderGlyph( c, glyphBuf, box->color );
    box->glyphRect.x = glyphVramX + col % box->lineCount * glyphStepX
                       + line->glyphs * ( glyphW / 4 );
    box->glyphRect.y = glyphVramY + col % box->lineCount * glyphStepY;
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
argument, a number or a name (pushing the rest of the line on textReturns). Returns -1 when the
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
        Snd_Play( n );
        break;
    case 17:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        box->color = ( box->color & 0xFF00 ) | n;
        break;
    case 13:
        if ( box->scrollY != 0 ) {
            box->scrollY += textLineH / 8 * frameStep;
            if ( box->scrollY > textLineH ) {
                box->scrollY = textLineH;
            }
        } else if ( box->lastLine + 1 - box->dropped - box->scrolled >= box->lineCount ) {
            box->scrollY = textLineH / 8 * frameStep;
        }
        if ( !( box->scrollY & ( textLineH - 1 ) ) ) {
            box->lastLine++;
            if ( box->lastLine - box->dropped - box->scrolled >= box->lineCount ) {
                box->scrolled++;
            }
            line->endW = line->glyphs * glyphW + 1;
            str = TEXT_POS( line ) + 1;
            line = &box->lines[( col + 1 ) % box->lineCount];
            line->text = str;
            line->pos = 0;
            line->glyphs = 0;
            line->endW = 0;
        }
        box->skipLines = 0;
        break;
    case 15:
        if ( box->scrollY != 0 ) {
            box->scrollY += textLineH / 8 * frameStep;
            if ( box->scrollY > textLineH ) {
                box->scrollY = textLineH;
            }
        } else {
            box->scrollY = textLineH / 8 * frameStep;
        }
        if ( !( box->scrollY & ( textLineH - 1 ) ) ) {
            // RULE-EXCEPTION: R30, retail computes the top line in the loop index (a local of
            // its own moves 13 words)
            i = ( box->scrolled + box->dropped ) % box->lineCount;
            line = &box->lines[i % box->lineCount];
            line->pos = 0;
            line->glyphs = 0;
            line->endW = 1;
            box->dropped++;
            line = &box->lines[col % box->lineCount];
            line->pos++;
        }
        box->skipLines = 0;
        break;
    case 12:
        str = TEXT_POS( line ) + 1;
        box->lastLine = 0;
        box->scrolled = 0;
        box->skipLines = 0;
        box->scrollY = 0;
        box->dropped = 0;
        for ( i = 0; i < box->lineCount; i++ ) {
            box->lines[i].text = str;
            box->lines[i].pos = 0;
            box->lines[i].glyphs = 0;
            box->lines[i].endW = 0;
        }
        ret = -1;
        break;
    case 16:
        if ( Sys_GetPadActions() & 0x380000 ) {
            line->pos++;
            box->prompt = 0;
            if ( *TEXT_POS( line ) == '\0' && textReturnDepth == 0 ) {
                box->state = TEXTBOX_DONE;
                box->iconW = -box->iconW;
            }
        } else {
            if ( box->prompt == 0 ) {
                box->promptTime = 0;
            }
            box->prompt = 1;
        }
        break;
    case 21:
        typeSpeed.rate = TEXT_POS( line )[1] - '0';
        typeSpeed.rate = typeSpeed.rate * 10 + TEXT_POS( line )[2] - '0';
        typeSpeed.count = typeSpeed.rate;
        line->pos += 3;
        break;
    case 22:
        if ( textWait != 0 ) {
            textWait -= frameStep;
            if ( textWait <= 0 ) {
                line->pos += 3;
                box->prompt = 0;
                textWait = 0;
                if ( *TEXT_POS( line ) == '\0' && textReturnDepth == 0 ) {
                    box->state = TEXTBOX_DONE;
                    box->iconW = -box->iconW;
                }
            }
        } else {
            textWait = TEXT_POS( line )[1] - '0';
            textWait = textWait * 10 + TEXT_POS( line )[2] - '0';
            if ( textWait == 0 ) {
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
        if ( textReturnDepth != 0 ) {
            textReturnDepth--;
            line->text = textReturns[textReturnDepth];
            line->pos = 0;
            break;
        }
        if ( code == 0 ) {
            box->prompt = 2;
        } else if ( code == 23 || code == 27 ) {
            box->state = TEXTBOX_DONE;
        } else if ( box->state == TEXTBOX_TYPING ) {
            if ( code == 0 ) {
                box->state = TEXTBOX_ENDED;
            } else {
                box->state = TEXT_POS( line )[1] - '0' + TEXTBOX_ASK_FIRST;
            }
        }
        if ( box->state != TEXTBOX_ASK_FIRST && box->state != TEXTBOX_ASK_SECOND
             && ( Sys_GetPadActions() & 0x380000 ) ) {
            Menu_EndText( box );
        }
        break;
    case 1:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        if ( textReturnDepth >= 20 ) {
            textReturnDepth--;
        }
        textReturns[textReturnDepth++] = TEXT_POS( line );
        line->text = scriptBlock.vars[n].str;
        line->pos = 0;
        break;
    case 2:
    case 3:
    case 4:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        if ( textReturnDepth >= 20 ) {
            textReturnDepth--;
        }
        textReturns[textReturnDepth++] = TEXT_POS( line );
        line->text = numberText;
        line->pos = 0;
        if ( code == 2 ) {
            // RULE-EXCEPTION: R30, retail keeps the number text in str's register (a num local
            // moves 19 words)
            str = Sys_IntToStr( scriptBlock.vars[n].n, 10 );
        }
        if ( code == 3 ) {
            str = Sys_UIntToStr( scriptBlock.vars[n].n, 10 );
        }
        if ( code == 4 ) {
            str = Sys_UIntToStr( scriptBlock.vars[n].n, 16 );
        }
        for ( i = 0; *str != '\0'; i++ ) {
            numberText[i] = *str++;
        }
        numberText[i] = '\0';
        break;
    case 5:
    case 6:
    case 7:
    case 10:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        if ( textReturnDepth >= 20 ) {
            textReturnDepth--;
        }
        textReturns[textReturnDepth++] = TEXT_POS( line );
        line->pos = 0;
        if ( code == 5 ) {
            if ( n >= 4 ) {
                line->text = charNames[gameState.party.ids[0]];
            } else {
                line->text = charNames[n];
            }
        }
        if ( code == 6 ) {
            line->text = itemNames[scriptBlock.vars[n].n]->name;
        }
        if ( code == 7 ) {
            line->text = spellNames[scriptBlock.vars[n].n] + 1;
        }
        if ( code == 10 ) {
            line->text = toolNames[scriptBlock.vars[n].n];
        }
        break;
    case 8:
    case 9:
    case 11:
        n = TEXT_POS( line )[1] - '0';
        line->pos += 2;
        if ( code == 8 ) {
            box->icon = scriptBlock.vars[n].n;
            box->iconW = 14;
        }
        if ( code == 9 ) {
            box->icon = scriptBlock.vars[n].n + 0x100;
            box->iconW = 14;
        }
        if ( code == 11 ) {
            box->icon = scriptBlock.vars[n].n + 0x200;
            box->iconW = 18;
        }
        break;
    }
    return ret;
}

/*
================
Menu_TypeText

Types the open text boxes on: each frame every line shown so far gets its next character, a
printable one once typeSpeed.count passes typeSpeed.rate, a control code through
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

    if ( !( runFlags & RUNF_TEXTBOX ) ) {
        return;
    }
    for ( i = 0; i < textBoxCount; i++ ) {
        box = textBoxList[i];
        if ( box->open == 0 ) {
            continue;
        }
        if ( box->panel.state < PANEL_OPEN || box->panel.state > PANEL_FADE_OUT ) {
            continue;
        }
        for ( n = 0; ; n++ ) {
            lines = box->lastLine + 1;
            if ( lines > box->lineCount ) {
                lines = box->lineCount;
            }
            if ( n >= lines ) {
                break;
            }
            col = ( n + box->scrolled + box->dropped ) % box->lineCount;
            line = &box->lines[col % box->lineCount];
            if ( box->skipLines != 0 ) {
                box->skipLines--;
                continue;
            }
            box->skipLines = 0;
            if ( line->endW != 0 ) {
                continue;
            }
            if ( Menu_ReadChar( (u8 *)TEXT_POS( line ), &len, &code ) ) {
                typeSpeed.count += frameStep;
                if ( typeSpeed.rate < typeSpeed.count ) {
                    typeSpeed.count = 0;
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
        box->scrollY &= textLineH - 1;
    }
}

/*
================
Menu_DrawTextBoxes

Draws the text boxes into ot (buffer buf): the play time panel when the map shows it, then each
open box's lines (glyph sprites placed by the scroll and the box's panel), its icon (iconW),
its prompt cursor (prompt) and its panel, then the two-line panel of textBox (choice) and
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
    if ( !( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) )
         && fldMap.timerStep != 0
         && ( mapChange | startState ) == 0 ) {
        textSpacing.advance = 8;
        hours = fldMap.timer / 3600;
        minutes = fldMap.timer / 60 % 60;
        Menu_SetDrawTarget( ot, &infoPanel );
        if ( fldMap.timerScript != 0 ) {
            Menu_Printf( 12, 10, textColour, 0, "%02d:%02d", hours, minutes );
        } else {
            Menu_Printf( 12, 10, textColour, 0, "%02d:%02d.%d", hours, minutes,
                         fldMap.timer % 60 / 6 );
        }
        Menu_SetTPage( 0x3C0, 0x100 );
        Menu_DrawPanel( &infoPanel, ot, buf, 1 );
    }
    if ( !( runFlags & RUNF_TEXTBOX ) ) {
        return;
    }
    for ( i = 0; i < textBoxCount; i++ ) {
        box = textBoxList[i];
        if ( box->open == 0 ) {
            continue;
        }
        panel = &box->panel;
        if ( box->panel.state >= PANEL_OPEN && box->panel.state <= PANEL_FADE_OUT ) {
            for ( n = 0, y = 0; ; y += 16, n++ ) {
                lines = box->lastLine + 1;
                if ( lines > box->lineCount ) {
                    lines = box->lineCount;
                }
                if ( n >= lines ) {
                    break;
                }
                line = &box->lines[( n + box->scrolled + box->dropped ) % box->lineCount
                                   % box->lineCount];
                if ( line->glyphs == 0 ) {
                    continue;
                }
                prim = line->prims[buf];
                mode = &prim->mode;
                prim->sprt.w = ( line->endW != 0 ) ? line->endW - 1 : line->glyphs * glyphW;
                prim->sprt.x0 = box->panel.rect.x + gameSettings.screenX + 10
                                + ABS( textBox.iconW );
                prim->sprt.y0 = box->panel.rect.y + gameSettings.screenY + 8
                               + ( ( prim->sprt.h != 16 ) ? 2 : 0 ) + y - box->scrollY;
                if ( line->endW == 0 ) {
                    row = n;
                    width = line->glyphs * glyphW;
                }
                SetSemiTrans( &prim->sprt, panel->state != PANEL_OPEN );
                prim->sprt.r0 = prim->sprt.g0 = prim->sprt.b0 = panel->bright;
                AddPrim( ot, &prim->sprt );
                AddPrim( ot, mode );
            }
            if ( width < 0 ) {
                width = line->glyphs * glyphW;
            }
            if ( row < 0 ) {
                lines = box->lastLine + 1;
                if ( lines > box->lineCount ) {
                    lines = box->lineCount;
                }
                row = lines - 1;
            }
            if ( textBox.iconW != 0 ) {
                Menu_SetDrawTarget( ot, panel );
                if ( textBox.icon >= 0x200 ) {
                    Menu_DrawSprtFade( 10, 8, 16, 16, textBox.icon * 16, 0x68, 0x3F0,
                                       textBox.icon + 0x100 );
                    Menu_SetTPage( 0x380, 0x100 );
                } else {
                    if ( textBox.icon >= 0x100 ) {
                        if ( textBox.icon / 16 & 1 ) {
                            id = 0x107;
                            pal = 11;
                        } else {
                            id = 0x106;
                            pal = 1;
                        }
                    } else {
                        id = textBox.icon;
                        pal = itemNames[id]->palette;
                    }
                    Menu_DrawSprtFade( 10, 10, 12, 12, id % 20 * 12, id / 20 * 12, pal * 16,
                                       0x1F3 );
                    Menu_SetTPage( 0x340, 0x100 );
                }
            }
            if ( textBox.prompt != 0 ) {
                Menu_SetDrawTarget( ot - 1, panel );
                if ( textBox.prompt == 1 ) {
                    textBox.promptTime += frameStep;
                    if ( !( textBox.promptTime & 0x10 ) ) {
                        top = ( box->panel.flags & PANELF_NO_BODY ) ? ( row + 1 ) * 16 + 10
                                                                    : panel->rect.h - 8;
                        Menu_DrawSprt( panel->rect.w / 2 - 6, top, 12, 12, 0x24, 0xB4, 0x30, 0x1F3 );
                    }
                    Menu_SetTPage( 0x340, 0x100 );
                } else {
                    if ( box->state == TEXTBOX_TYPING && !( runFlags & RUNF_SCREEN ) ) {
                        Menu_DrawSprt( ( box->panel.flags & PANELF_NO_BODY )
                                           ? ABS( textBox.iconW ) + 10 + width
                                           : panel->rect.w - 18,
                                       ( box->panel.flags & PANELF_NO_BODY ) ? row * 16 + 10 : panel->rect.h - 20,
                                       10, 12,
                                       ( ( textBox.promptTime += frameStep ) >> 3 & 7 ) * 10 + 0xB0,
                                       0x2C, 0x3D0, 0x109 );
                    }
                    Menu_SetTPage( 0x380, 0x100 );
                }
            }
        }
        Menu_DrawPanel( panel, ot, buf, 1 );
    }
    if ( textBox.choice != 0 && textBox.choicePanel.state < PANEL_CLOSED ) {
        Menu_SetDrawTarget( ot, &textBox.choicePanel );
        Menu_DrawSemiSprt( 10, 10, 255, glyphH, ( glyphVramX + glyphStepX * 3 ) % 64,
                           ( glyphVramY + glyphStepY * 3 ) % 256, 0x3C0, 0x10F );
        Menu_SetSemiTPage( glyphVramX + glyphStepX * 3, glyphVramY + glyphStepY * 3 );
        // the second line's u is that of row 3 too (row 4's is glyphStepX * 4)
        Menu_DrawSemiSprt( 10, 26, 255, glyphH, ( glyphVramX + glyphStepX * 3 ) % 64,
                           ( glyphVramY + glyphStepY * 4 ) % 256, 0x3C0, 0x10F );
        Menu_SetSemiTPage( glyphVramX + glyphStepX * 4, glyphVramY + glyphStepY * 4 );
        if ( textBox.choice < 3 ) {
            Menu_DrawCursor( 8, ( textBox.choice - 1 ) * 16 | 10, textBox.choiceW, glyphH, 2 );
        }
        Menu_DrawPanel( &textBox.choicePanel, ot, buf, 1 );
        if ( showGella != 0 && infoPanel.state < PANEL_CLOSED ) {
            Menu_SetDrawTarget( ot, &infoPanel );
            textSpacing.advance = 8;
            Menu_Printf( 16, 10, textColour, 0, "%7ld", gameState.gella );
            Menu_SetTPage( 0x3C0, 0x100 );
            Menu_DrawSprt( 0x4C, 13, 24, 8, 0x90, 0x20, 0x3C0, 0x107 );
            Menu_SetTPage( 0x380, 0x100 );
            Menu_DrawPanel( &infoPanel, ot, buf, 1 );
        }
    }
}

u8 fontIndex = 0;
s32 panelCount = 0;
s32 spriteCount = 0;
s16 windowCount = 0;
s32 textSprtCount = 0;
s32 sprtCount = 0;
s32 tpageCount = 0;
s32 cursorCount = 0;
s32 semiSprtCount = 0;
s32 semiTPageCount = 0;

/*
================
Menu_DrawTextLines

Draws the two lines of scriptBlock at text rows 3 and 4 (in VRAM) and returns the wider width.
================
*/
s32 Menu_DrawTextLines( s32 flags )
{
    s32 w3;
    s32 w4;

    flags |= 0x40;
    w3 = Menu_DrawText( scriptBlock.vars[10].text, glyphVramX + glyphStepX * 3,
                        glyphVramY + glyphStepY * 3, 32, 0, flags );
    w4 = Menu_DrawText( scriptBlock.vars[11].text, glyphVramX + glyphStepX * 4,
                        glyphVramY + glyphStepY * 4, 32, 0, flags );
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
    Gfx_QueueVram( flags << 4 | VRAMQ_TEXT, x, y, max, stop, str ? str : emptyText );
    for ( i = 0; i < max; i++ ) {
        printable = Menu_ReadChar( str, &len, &code );
        if ( *str ) {
            str += len;
        }
        if ( printable ) {
            width += glyphW;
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
            width += strlen( charNames[len] );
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
    loadReturnDepth = 0;
    rect.x = x;
    rect.y = y;
    rect.w = 4;
    rect.h = glyphH;
    for ( ; i < max; i++ ) {
        n = Menu_ReadChar( str, &len, &code );
        if ( *str ) {
            str += len;
        }
        if ( !n ) {
            switch ( code ) {
            case 0:
                if ( loadReturnDepth != 0 ) {
                    str = loadReturns[--loadReturnDepth];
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
                rect.y += textLineH;
                continue;
            case 17:
                len = *str++ - '0';
                i--;
                flags = ( flags & 0xFF00 ) | len;
                continue;
            case 1:
                len = *str++ - '0';
                if ( loadReturnDepth >= 4 ) {
                    loadReturnDepth--;
                }
                loadReturns[loadReturnDepth] = str;
                str = (u8 *)( scriptBlock.vars + len )->str;
                loadReturnDepth++;
                i--;
                continue;
            case 2:
            case 3:
            case 4:
                len = *str++ - '0';
                if ( loadReturnDepth >= 4 ) {
                    loadReturnDepth--;
                }
                loadReturns[loadReturnDepth++] = str;
                str = (u8 *)numberText;
                if ( code == 2 ) {
                    num = Sys_IntToStr( ( scriptBlock.vars + len )->n, 10 );
                }
                if ( code == 3 ) {
                    num = Sys_UIntToStr( ( scriptBlock.vars + len )->n, 10 );
                }
                if ( code == 4 ) {
                    num = Sys_UIntToStr( ( scriptBlock.vars + len )->n, 16 );
                }
                // RULE-EXCEPTION: R30, retail counts the copy in the register of the
                // Menu_ReadChar result (a j of its own moves 8 words)
                for ( n = 0; *num != '\0'; n++ ) {
                    numberText[n] = *num++;
                }
                numberText[n] = '\0';
                i--;
                continue;
            case 5:
                len = *str++ - '0';
                if ( loadReturnDepth >= 4 ) {
                    loadReturnDepth--;
                }
                i--;
                loadReturns[loadReturnDepth++] = str;
                str = (u8 *)charNames[len];
                continue;
            }
        }
        if ( i <= max ) {
            LoadImage( &rect, Menu_RenderGlyph( code, glyphBuf, flags ) );
            if ( flags & 0x40 ) {
                DrawSync( 0 );
            }
            rect.x += glyphW / 4;
            if ( !end ) {
                width += glyphW;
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
glyphShadow. Returns buf.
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
    fg = textPalette[color & 0xF] & 0xF;
    sh = ( textPalette[color & 0xF] & 0xF0 ) >> 4;
    last = ( color & 0x80 ) ? 15 : 11;
    glyph = Menu_GetGlyph( c );
    shade = (u8 *)glyphShadow;
    if ( color & 0x200 ) {
        shade += 8;
    }
    for ( i = 0; i < glyphH * 9 / 4; i++ ) {
        buf[i] = 0;
        glyphShadow[i] = 0;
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
            if ( glyphW == 8 ) {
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
fontIndex of fontGlyphs.
================
*/
u8 *Menu_GetGlyph( u16 c )
{
    u8 *font;
    u8 *glyph;

    if ( glyphH == 16 ) {
        glyph = (u8 *)Krom2RawAdd( c );
    } else {
        font = fontGlyphs[fontIndex];
        glyph = font + ( c - ' ' ) * 16;
    }
    return glyph;
}

/*
================
Menu_ClearPanelPrims

Per frame: Menu_DrawPanel starts again at the first of the frame's primitive records (invented
name, R7)
================
*/
void Menu_ClearPanelPrims( void )
{
    panelPrimCount = 0;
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

    panelCount = 0;
    panelPrimCount = 0;
    for ( i = 0; i < 2; i++ ) {
        for ( j = 0; j < 12; j++ ) {
            rec = &panelPrims[i][j];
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
the layout framePlaces (negative offsets and sizes count from the far edge), the background tile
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
    Gfx_ClipToScreen( &area );
    SetDrawArea( &rec->area, &area );
    sprt = rec->frame;
    for ( i = 0; i < 9; i++, sprt++ ) {
        sprt->x0 = ( ( framePlaces[i].x >= 0 ) ? rect->x + framePlaces[i].x
                                              : rect->x + rect->w + framePlaces[i].x )
                   + gameSettings.screenX;
        sprt->y0 = ( ( framePlaces[i].y >= 0 ) ? rect->y + framePlaces[i].y
                                              : rect->y + rect->h + framePlaces[i].y )
                   + gameSettings.screenY;
        sprt->w = ( framePlaces[i].w < 0 ) ? rect->w + framePlaces[i].w : framePlaces[i].w;
        sprt->h = ( framePlaces[i].h < 0 ) ? rect->h + framePlaces[i].h : framePlaces[i].h;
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

Adds the panel to the panel list panelList and places it.
================
*/
void Menu_AddPanel( menuPanel_t *panel, s32 arg1, RECT *rect, s32 flags )
{
    // Decision Q: two RECTs, the 0x10 bytes of retail's 0x28 frame that nothing reads; EU (cdk)
    // keeps the same 0x10 (make eucheck: source), and US and EU are exact with it.
    // R36: declared, unused (RECT x 2, EU-confirmed)
    RECT rects[2];

    panelList[panelCount++] = panel;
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
    if ( runFlags & RUNF_MENU ) {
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
    panel->bright = ( panel->bright + frameStep * 16 <= 0x80 ) ? panel->bright + frameStep * 16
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
    // R36: frameStep is unsigned, so the clamp at 0 compares unsigned and is always true (> 0
    // does not match); retail keeps only the test's volatile load. The test below clamps
    panel->bright = ( panel->bright - frameStep * 16 >= 0 ) ? panel->bright - frameStep * 16 : 0;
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

    for ( i = 0; i < panelCount; i++ ) {
        if ( panelList[i]->state < PANEL_CLOSED ) {
            panelStateHandlers[panelList[i]->state]( panelList[i] );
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
    rec = &panelPrims[buf][panelPrimCount++];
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
                sprt->clut = panelStyles[style].clut;
                AddPrim( ot, sprt );
                tw.x = frameTwRects[i].x + panelStyles[style].twX;
                tw.y = frameTwRects[i].y + panelStyles[style].twY;
                tw.w = frameTwRects[i].w;
                tw.h = frameTwRects[i].h;
                SetTexWindow( win, &tw );
                AddPrim( ot, win );
            }
            SetDrawMode( &rec->styleMode, 0, 0, panelStyles[style].tpage, NULL );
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
    spriteCount = 0;
    spriteY = 0;
    spriteX = 0;
}

/*
================
Menu_GetSprite
================
*/
menuSprite_t *Menu_GetSprite( s32 i )
{
    return spriteList[i];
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
    sprite->x = x - spriteX;
    sprite->y = y - spriteY;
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
        spriteList[spriteCount] = sprite;
        spriteOrder[spriteCount] = spriteCount;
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
        spriteCount++;
    }
}

/*
================
Menu_UnhoverSprite
================
*/
void Menu_UnhoverSprite( s32 i )
{
    spriteList[i]->flags &= ~SPRF_HOVER;
}

/*
================
Menu_HitSprite

Finds the first shown sprite whose box holds x, y and marks it SPRF_HOVER, clearing the
mark on all others. Returns that sprite's index + 1 and keeps x, y relative to it in
spriteX, spriteY; 0 when none.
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
    for ( i = 0; i < spriteCount; i++ ) {
        idx = spriteOrder[i];
        sprite = spriteList[idx];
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
        sprite = spriteList[hit - 1];
        spriteX = ABS( x - sprite->x );
        spriteY = ABS( y - sprite->y );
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

    if ( runFlags & RUNF_SCREEN ) {
        return;
    }
    for ( i = 0; i < spriteCount; i++ ) {
        if ( spriteList[spriteOrder[i]]->flags & SPRF_RAISE ) {
            spriteList[spriteOrder[i]]->flags &= ~SPRF_RAISE;
            id = spriteOrder[i];
            j = i;
            while ( j > 0 ) {
                spriteOrder[j] = spriteOrder[j - 1];
                j--;
            }
            spriteOrder[j] = id;
        }
        if ( spriteList[spriteOrder[i]]->flags & SPRF_HOVER ) {
            j = i;
            id = spriteOrder[i];
            while ( j > 0 ) {
                spriteOrder[j] = spriteOrder[j - 1];
                j--;
            }
            spriteOrder[j] = id;
        }
    }
    for ( i = 0; i < spriteCount; i++ ) {
        // RULE-EXCEPTION: R30, retail loads the sprite index into j's register (an id of its own
        // moves 7 words)
        j = spriteOrder[i];
        sprite = spriteList[j];
        if ( sprite == NULL ) {
            continue;
        }
        if ( sprite->flags & SPRF_FADE ) {
            STEP_DOWN( sprite->bright[0], sprite->bright[1], frameStep * 8 );
            STEP_UP( sprite->bright[0], sprite->bright[1], frameStep * 8 );
        }
        if ( sprite->flags & SPRF_GROW_W ) {
            STEP_DOWN( sprite->w, 16, frameStep );
            STEP_UP( sprite->w, 16, frameStep );
        }
        if ( sprite->flags & SPRF_GROW_H ) {
            STEP_DOWN( sprite->h, 16, frameStep );
            STEP_UP( sprite->h, 16, frameStep );
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/menu_window", Menu_DrawSprites);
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

    if ( runFlags & RUNF_NO_WINDOWS ) {
        return;
    }
    for ( i = 0; i < spriteCount; i++ ) {
        sprite = spriteList[spriteOrder[i]];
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
    mode = &spriteTw[buf];
    SetTexWindow( mode, &noTexWindow );
    AddPrim( ot, mode );
    for ( i = 0; i < spriteCount; i++ ) {
        sprite = spriteList[spriteOrder[i]];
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
    windowCount = 0;
    windowStackDepth = 0;
}

/*
================
Menu_AddWindow

Adds the window to the window list, places its panel and sends it WINMSG_SETUP. Returns
the window's index in the list.

BUG: the callers' prototype (menu_window.h) has an s16 flags and this definition an int, out of
sight of it: the callers (menu_main Menu_InitMainMenu, btl_menu Btl_InitMenu) sign-extend flags to a
short, and the body passes it on to Menu_AddPanel without extending it again.
guess: decision T. The other source with the same bytes in US and EU is an s32 prototype with
(s16)( unk_8 | 0x8 ) at the four calls; four casts nobody needed read less like the original.
================
*/
// RULE-EXCEPTION: R25, a definition that does not match its callers' prototype (see above)
s32 Menu_AddWindow( menuWindow_t *win, s32 (*fn)(), RECT *rect, s32 flags )
{
    windowList[windowCount] = win;
    windowOrder[windowCount] = windowCount;
    Menu_AddPanel( &win->panel, 0, rect, flags );
    win->flags = 0;
    win->mode = 0;
    win->top = 0;
    win->cursor[1] = 0;
    win->cursor[0] = 0;
    win->dispatch = fn;
    fn( 0, win );
    return windowCount++;
}

/*
================
Menu_UnhoverWindow
================
*/
void Menu_UnhoverWindow( s32 i )
{
    windowList[i]->flags &= ~WINF_HOVER;
}

/*
================
Menu_MoveWindow
================
*/
void Menu_MoveWindow( s32 i, s32 x, s32 y )
{
    menuWindow_t *win;

    win = windowList[i];
    win->panel.rect.x = x - windowX;
    win->panel.rect.y = y - windowY;
}

/*
================
Menu_HitWindow

Finds the first shown, unclosed window whose box holds x, y and marks it hovered
(WINF_HOVER), clearing the mark on all others. Returns minus (that window's index + 1) and keeps
x, y relative to it in windowX, windowY; 0 when none.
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
    for ( i = 0; i < windowCount; i++ ) {
        id = windowOrder[i];
        win = windowList[id];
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
        win = windowList[hit - 1];
        windowX = ABS( x - win->panel.rect.x );
        windowY = ABS( y - win->panel.rect.y );
    }
    return -hit;
}

/*
================
Menu_SortWindows

Reorders the window list windowOrder: windows with WINF_FOCUS move to the front, in their
order, and the first window with WINF_HOVER moves to the very front.
================
*/
void Menu_SortWindows( void )
{
    s32 front;
    s32 i;
    s32 j;
    s32 id;

    if ( runFlags & RUNF_SCREEN ) {
        return;
    }
    if ( runFlags & RUNF_MENU ) {
        front = 0;
        for ( i = 0; i < windowCount; i++ ) {
            if ( windowList[windowOrder[i]]->flags & WINF_FOCUS ) {
                j = i;
                id = windowOrder[i];
                while ( j > front ) {
                    windowOrder[j] = windowOrder[j - 1];
                    j--;
                }
                windowOrder[j] = id;
                front = i + 1;
            }
        }
        for ( i = 0; i < windowCount; i++ ) {
            if ( windowList[windowOrder[i]]->flags & WINF_HOVER ) {
                j = i;
                id = windowOrder[i];
                while ( j > 0 ) {
                    windowOrder[j] = windowOrder[j - 1];
                    j--;
                }
                windowOrder[j] = id;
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

    if ( runFlags & RUNF_NO_WINDOWS ) {
        return;
    }
    if ( runFlags & RUNF_MENU ) {
        if ( menuHelp->shown > 0 ) {
            Menu_DrawHelp( ot, arg1 );
        }
        savedSp = SetSp( 0x1F8003C0 );
        for ( i = 0; i < windowCount; i++ ) {
            win = windowList[windowOrder[i]];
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
        SetSp( savedSp );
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

    for ( i = 0; i < windowCount; i++ ) {
        win = windowList[i];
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
    return windowList[windowOrder[0]]->panel.rect.x;
}

/*
================
Menu_FrontWindowY
================
*/
s32 Menu_FrontWindowY( void )
{
    return windowList[windowOrder[0]]->panel.rect.y;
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

    cursorSounds = CURSND_MOVE | CURSND_PICK | CURSND_CANCEL;
    for ( i = 0; i < 2; i++ ) {
        sprt = textSprtPool[i];
        for ( j = 0; j < 500; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = sprtPool[i];
        for ( j = 0; j < 100; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 0 );
            sprt++;
        }
        sprt = fadeSprts[i];
        for ( j = 0; j < 1; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = tpagePool[i];
        for ( j = 0; j < 30; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &noTexWindow );
            mode++;
        }
        frame = cursorPool[i];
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
            SetDrawMode( &frame->boxMode, 0, 0, GetTPage( 0, 1, 832, 496 ), &noTexWindow );
        }
        sprt = semiSprtPool[i];
        for ( j = 0; j < 2; j++ ) {
            SetSprt( sprt );
            SetShadeTex( sprt, 0 );
            SetSemiTrans( sprt, 1 );
            sprt++;
        }
        mode = semiTPagePool[i];
        for ( j = 0; j < 2; j++ ) {
            SetDrawMode( mode, 0, 0, 0, &noTexWindow );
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
    textSprtCount = 0;
    sprtCount = 0;
    tpageCount = 0;
    cursorCount = 0;
    semiSprtCount = 0;
    semiTPageCount = 0;
    nextTextSprt = textSprtPool[displayState.buffer];
    nextSprt = sprtPool[displayState.buffer];
    nextTPage = tpagePool[displayState.buffer];
    nextCursor = cursorPool[displayState.buffer];
    nextSemiSprt = semiSprtPool[displayState.buffer];
    nextSemiTPage = semiTPagePool[displayState.buffer];
}

/*
================
Menu_OpenHelp

Opens the message panel of menuHelp on text at x, y, w, h; with show set, draws the text
right away.
================
*/
void Menu_OpenHelp( char *text, s32 show, s32 x, s32 y, s32 w, s32 h, s32 flags )
{
    RECT rect;

    menuHelp->shown = 1;
    menuHelp->text = text;
    if ( show ) {
        Menu_DrawText( (u8 *)text, 0, 500, 30, 0, textColour | 0x300 );
    }
    setRECT( &rect, x, y, w, h );
    Menu_OpenPanel( &menuHelp->panel, &rect, flags );
}

/*
================
Menu_CloseHelp
================
*/
void Menu_CloseHelp( void )
{
    menuHelp->shown = -1;
    Menu_ClosePanel( &menuHelp->panel );
}

/*
================
Menu_IsHelpClosed
================
*/
s32 Menu_IsHelpClosed( void )
{
    return Menu_IsPanelClosed( &menuHelp->panel );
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
    sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
    sprt->x0 = gameSettings.screenX + ( drawPanel->rect.x + x );
    sprt->y0 = gameSettings.screenY + ( drawPanel->rect.y + y );
    sprt->u0 = u;
    sprt->v0 = v;
    sprt->w = w;
    sprt->h = h;
    sprt->clut = GetClut( clutX, clutY );
    AddPrim( drawOt, sprt++ );
    return sprt;
}

/*
================
Menu_DrawSprt

Draws a sprite from the sprite pool nextSprt.
================
*/
void Menu_DrawSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    SPRT *next;

    next = Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, nextSprt );
    sprtCount += next - nextSprt;
    nextSprt = next;
}

/*
================
Menu_DrawSprtFade

Draws a sprite; a panel that is fading uses this frame's single sprite fadeSprts instead of
the pool.
================
*/
void Menu_DrawSprtFade( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    if ( drawPanel->bright == 0x80 ) {
        Menu_DrawSprt( x, y, w, h, u, v, clutX, clutY );
    } else {
        Menu_SetSprt( x, y, w, h, u, v, clutX, clutY, fadeSprts[displayState.buffer] );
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

    mode = nextTPage;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &noTexWindow );
    AddPrim( drawOt, mode );
    mode++;
    tpageCount += mode - nextTPage;
    nextTPage = mode;
}

/*
================
Menu_DrawCursor

Draws a w x h window frame at x, y in the current panel from the frame pool nextCursor: flag 1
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

    panel = drawPanel;
    frame = nextCursor;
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
        AddPrim( drawOt, &frame->lines[2] );
        frame->lines[3].x0 = frame->lines[3].x1 = x1;
        frame->lines[3].x2 = left;
        frame->lines[3].y0 = top;
        frame->lines[3].y1 = frame->lines[3].y2 = y1;
        AddPrim( drawOt, &frame->lines[3] );
        AddPrim( drawOt, &frame->sprtMode );
        setXY0( &frame->box, left, top );
        setWH( &frame->box, w + 2, h + 2 );
        AddPrim( drawOt, &frame->box );
        AddPrim( drawOt, &frame->boxMode );
        flags = 0;
    }
    if ( flags & 2 ) {
        frame->lines[0].x0 = frame->lines[0].x1 = x0;
        frame->lines[0].x2 = right;
        frame->lines[0].y0 = bottom;
        frame->lines[0].y1 = frame->lines[0].y2 = y0;
        AddPrim( drawOt, &frame->lines[0] );
        frame->lines[1].x0 = frame->lines[1].x1 = right;
        frame->lines[1].x2 = x0;
        frame->lines[1].y0 = y0;
        frame->lines[1].y1 = frame->lines[1].y2 = bottom;
        AddPrim( drawOt, &frame->lines[1] );
        frame->sprt.clut = GetClut( 960, 256 );
        setXY0( &frame->sprt, x0, y0 );
        setWH( &frame->sprt, w, h );
        AddPrim( drawOt, &frame->sprt );
        AddPrim( drawOt, &frame->sprtMode );
    }
    frame++;
    cursorCount += frame - nextCursor;
    nextCursor = frame;
}

INCLUDE_ASM("asm/main/nonmatchings/menu_window", Menu_Printf);
#ifdef NON_MATCHING
// not exact (draft, 20 words, all from two linked 2.7.2 artefacts): retail's frame is 8 bytes
// larger (unread; make why: artefact, cdk frames agree) and it copies textSpacing.advance into a
// pseudo of its own ($a1, in the bgez delay slot) that both arms take step from. Lane 101: c as
// s32 (retail's signed % 32 and / 32, range tests without masking) and the colour assignment
// first in the body closed the rest (110 -> 20 words). Tried for the copy/slot: step = width
// first, a width local (s16, s32), ( step = ... ) < 0, ?: and abs() before the test,
// while ( ( c = *p++ ) != 0 ), setRGB0. Open.
/*
================
Menu_Printf

Prints fmt at x, y in the current panel from the text sprite pool nextTextSprt, in palette
colour of the font CLUTs, textSpacing pixels per character (negative: double-byte characters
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

    clut = getClut( 960, fontClutRows[colour] + 256 );
    p = (u8 *)printfText;
    va_start( args, fmt );
    Sys_VSprintf( (char *)p, fmt, args );
    sprt = nextTextSprt;
    x0 = gameSettings.screenX + ( drawPanel->rect.x + x );
    y0 = gameSettings.screenY + ( drawPanel->rect.y + y );
    step = textSpacing.advance;
    if ( step < 0 ) {
        step = -step;
        while ( *p ) {
            c = *p++;
            if ( ( c >= 0x81 && c < 0xA0 ) || ( c >= 0xE0 && c < 0xFD ) ) {
                p++;
                c = '*';
            }
            sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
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
            addPrim( drawOt, sprt );
            sprt++;
        }
    } else {
        while ( *p ) {
            c = *p++;
            sprt->r0 = sprt->g0 = sprt->b0 = drawPanel->bright;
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
            addPrim( drawOt, sprt );
            sprt++;
        }
    }
    textSprtCount += sprt - nextTextSprt;
    nextTextSprt = sprt;
}
#endif

/*
================
Menu_DrawScrollMark
================
*/
void Menu_DrawScrollMark( s32 y )
{
    Menu_DrawSprt( drawPanel->rect.w - 11, y, 12, 12, 24, 180, 96, 499 );
    Menu_SetTPage( 832, 256 );
}

/*
================
Menu_SetDrawTarget
================
*/
void Menu_SetDrawTarget( u_long *ot, menuPanel_t *panel )
{
    drawOt = ot;
    drawPanel = panel;
}

/*
================
Menu_DrawSemiSprt

Menu_SetSprt on the sprite pool nextSemiSprt.
================
*/
void Menu_DrawSemiSprt( s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 clutX, s32 clutY )
{
    menuPanel_t *panel;
    SPRT *sprt;
    u_long *ot;

    panel = drawPanel;
    sprt = nextSemiSprt;
    ot = drawOt;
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
    semiSprtCount += sprt - nextSemiSprt;
    nextSemiSprt = sprt;
}

/*
================
Menu_SetSemiTPage

Menu_SetTPage on the draw mode pool nextSemiTPage.
================
*/
void Menu_SetSemiTPage( s32 x, s32 y )
{
    DR_MODE *mode;
    u_long *ot;

    mode = nextSemiTPage;
    ot = drawOt;
    SetDrawMode( mode, 0, 0, GetTPage( 0, 1, x, y ), &noTexWindow );
    AddPrim( ot, mode );
    mode++;
    semiTPageCount += mode - nextSemiTPage;
    nextSemiTPage = mode;
}

/*
================
Menu_DrawHelp
================
*/
void Menu_DrawHelp( u_long *ot, s32 arg1 )
{
    Menu_SetDrawTarget( ot, &menuHelp->panel );
    Menu_DrawSprt( 16, 10, 240, 12, 0, 244, 960, 271 );
    Menu_SetTPage( 0, 500 );
    Menu_DrawPanel( &menuHelp->panel, ot, arg1, 0 );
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
