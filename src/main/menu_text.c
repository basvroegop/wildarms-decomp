// menu_text.c -- the text box: its text codes, glyphs and drawing (invented names, R7; boundary
// evidence in reports/units.md)
// Starts at file offset 0x41554 of WILDARMS.EXE, formerly 41554.c, whose first part it was until
// lane 140 (the rest: menu_panel, menu_sprite, menu_window); the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include <memory.h>
#include <strings.h>
#include "main/main.h"

s32 textBoxCount = 0;
s32 textReturnDepth = 0;
s32 loadReturnDepth = 0;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s16 glyphVramX;
s16 glyphVramY;
s16 glyphH;
s16 glyphStepX;
s16 glyphStepY;
s16 glyphW;
s16 textLineH;
menuTextDelay_t typeSpeed;
s32 textWait;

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
#ifdef PORT
            // PORT: a box without a line yet leaves line unset for the width below; the console reads
            // whatever is there
            line = box->lines;
#endif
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
#ifdef PORT
    // PORT: a box is open for some frames before its text is set (Menu_SetupTextBox starts it with
    // NULL); the console reads its own low memory there. Taken as the end of a text
    if ( (u32)str < 0x10000 ) {
        *code = 0;
        return 0;
    }
#endif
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
