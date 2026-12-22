// menu_shop.c -- the shops' menu screens (btl_uppereffect's Menu_EnterScreen): buying, selling, the
// ARM upgrade, the Magic Guild and the ammunition (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x97C70 of WILDARMS.EXE, formerly 97C70.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

/* ===== The panels of the shops ===== */

// Panel placements, passed to Menu_AddPanel and Menu_OpenPanel; most screens rewrite them first.
// Each screen reuses the panels for its own parts (menu_shop.h)
RECT shopListRect = { 0, 0, 0, 0 };
RECT shopMoneyRect = { 0, 0, 0, 0 };
RECT shopEntryRect = { 0, 0, 0, 0 };
RECT shopHelpRect = { 16, 168, 288, 48 };
RECT shopAskRect = { 48, 116, 224, 32 };
RECT guildAskRect = { 48, 116, 224, 32 };

// the frames of the mark on what a member wears (Menu_DrawShopBuy)
s16 wornMarkFrames[6] = { 0, 1, 2, 3, 2, 1 };

// this unit's .sbss (menu_shop.h)
s16 buyFits[3];
s16 shopMode;
s16 shopCount;
s16 shopTextTime;
s16 shopHelpEntry;
s16 shopTraded;
s16 shopChoice;
s16 bindChoice;
s16 crestOne;
s16 crestTwo;
s16 magicType;
s32 magicGuild;

/*
================
Menu_AddShopPanels

Adds the six panels the shop screens share (Menu_InitScreens)
================
*/
void Menu_AddShopPanels( void )
{
    Menu_AddPanel( &shopListWin.panel, 0, &shopListRect, PANELF_INSTANT );
    Menu_AddPanel( &shopMoneyPanel, 0, &shopMoneyRect, PANELF_INSTANT );
    Menu_AddPanel( &shopEntryPanel, 0, &shopEntryRect, PANELF_INSTANT );
    Menu_AddPanel( &shopHelpPanel, 0, &shopHelpRect, PANELF_INSTANT );
    Menu_AddPanel( &shopAskPanel, 0, &shopAskRect, PANELF_INSTANT );
    Menu_AddPanel( &guildAskPanel, 0, &shopAskRect, PANELF_INSTANT );
}

/* ===== Buying ===== */

/*
================
Menu_CalcBuyStats

Sums the nine stats (STAT_*) of rec, as equipped and with list entry idx in equipment slot part,
into statTotals, and keeps both rows for party place slot (buyStats): the second as the first when
the member cannot wear the entry (buyFits)
================
*/
void Menu_CalcBuyStats( charEquip_t *rec, s32 slot, s32 idx, s32 part )
{
    s32 i;
    s32 j;
    s32 k;

    for ( i = 0; i < STAT_COUNT; i++ ) {
        statTotals[0][i] = statTotals[1][i] = 0;
    }

    for ( j = 0; j < EQUIP_SLOTS; j++ ) {
        for ( i = 0; i < STAT_COUNT; i++ ) {
            if ( rec->equip[j] >= 0 ) {
                statTotals[0][i] += Game_GetEquipStat( rec, i, rec->equip[j] );
            }
            if ( part == j ) {
                if ( menuListCounts[idx] ) {
                    statTotals[1][i] += Game_GetEquipStat( rec, i, menuListIds[idx] );
                }
            } else if ( rec->equip[j] >= 0 ) {
                statTotals[1][i] += Game_GetEquipStat( rec, i, rec->equip[j] );
            }
        }
    }

    for ( i = 0; i < STAT_COUNT; i++ ) {
        for ( k = 0; k < 2; k++ ) {
            switch ( i ) {
            case STAT_ATTACK:
                statTotals[k][i] += statTotals[k][STAT_STRENGTH];
                break;
            case STAT_DEFENCE:
                statTotals[k][i] += statTotals[k][STAT_VITALITY] / 2;
                break;
            case STAT_RESISTANCE:
                statTotals[k][i] += statTotals[k][STAT_SORCERY] / 2;
                break;
            case STAT_PARRY:
                statTotals[k][i] += statTotals[k][STAT_RESPONSE] / 10;
                break;
            default:
                statTotals[k][i] += rec->stats[i];
                break;
            }
            switch ( i ) {
            case STAT_LUCK:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 5 ) {
                    statTotals[k][i] = 4;
                }
                break;
            case STAT_PARRY:
                if ( statTotals[k][i] < 0 ) {
                    statTotals[k][i] = 0;
                }
                if ( statTotals[k][i] >= 100 ) {
                    statTotals[k][i] = 99;
                }
                break;
            default:
                if ( statTotals[k][i] >= 1000 ) {
                    statTotals[k][i] = 999;
                }
                break;
            }
        }
    }

    for ( i = 0; i < STAT_LUCK; i++ ) {
        buyStats[slot].now[i] = statTotals[0][i];
        if ( buyFits[slot] <= BUYFIT_WORN ) {
            buyStats[slot].after[i] = statTotals[1][i];
        } else {
            buyStats[slot].after[i] = statTotals[0][i];
        }
    }
}

/*
================
Menu_DrawShopBuy

Draws the buying screen: per party member whether the item under the cursor fits (buyFits), the
stats before and after it, the list or the count to buy, the price, the money and the Yes/No
panel
================
*/
void Menu_DrawShopBuy( u_long *ot, s32 buf )
{
    s32 slot;
    s32 i;      // RULE-EXCEPTION: R30, also the entry under the cursor (first loop) and the
                // portrait's u offset; retail keeps all three in $s0, the u offset too, though it
                // never lives across a call
    s32 part;
    s32 id;     // RULE-EXCEPTION: R30, also the stat row of the stat loops and the portrait
                // (Game_GetCharLook); retail keeps them in $s2 with the entry id, the portrait too
    s32 x;      // RULE-EXCEPTION: R30, also the colour of a changed stat and the arrow's u; retail
                // computes all three in $t1, separate locals give $a2, $v1 and $a0
    s32 colour;
    gameChar_t *ch;

    i = menuListIds[shopListWin.cursor[0]];
    for ( slot = 0; slot < 3; slot++ ) {
        if ( gameState.party.ids[slot] != -1 ) {
            buyFits[slot] = BUYFIT_OK;
            ch = &gameState.chars[gameState.party.ids[slot]];
            for ( part = 0; part < 5; part++ ) {
                if ( ( itemDefs[i].slots >> ( 4 - part ) ) & 1 ) {
                    break;
                }
            }
            if ( part == 5 ) {
                buyFits[slot] = BUYFIT_NOT_WORN;
            } else if ( ( itemDefs[i].chars >> gameState.party.ids[slot] ) & 1 ) {
                if ( ch->equip[part] == i ) {
                    buyFits[slot] = BUYFIT_WORN;
                }
            } else {
                buyFits[slot] = BUYFIT_CANT_WEAR;
            }
            // ch is read as the charEquip_t Menu_CalcBuyStats takes (see fld_script's
            // Game_CalcStats)
            Menu_CalcBuyStats( (charEquip_t *)ch, slot, shopListWin.cursor[0], part );
        }
    }

    if ( shopMode == 101 || shopMode == 103 ) {
        Menu_SetDrawTarget( ot, &shopAskPanel );
        if ( shopAskPanel.state == PANEL_OPEN ) {
            Menu_DrawSprt( 10, 10, 36, 12, 0, 244, 960, 271 );
            Menu_DrawSprt( 10, 26, 36, 12, 36, 244, 960, 271 );
            Menu_SetTPage( 192, 500 );
            Menu_DrawCursor( 8, ( shopChoice << 4 ) | 10, 32, 12, 2 );
        }
        Menu_DrawPanel( &shopAskPanel, ot, buf, 0 );
    }

    Menu_SetDrawTarget( ot, &shopEntryPanel );
    if ( shopMode > 0 && shopMode < 102 ) {
        textSpacing.advance = 5;
        for ( slot = 0; slot < 3; slot++ ) {
            if ( gameState.party.ids[slot] != -1 ) {
                for ( id = 0; id < 7; id++ ) {
                    Menu_Printf( slot * 38 + 168, id * 8 + 40, textColour, 1, "%3d",
                                 buyStats[slot].now[id] );
                    if ( buyStats[slot].now[id] != buyStats[slot].after[id] ) {
                        x = buyStats[slot].now[id] < buyStats[slot].after[id] ? 3 : 7;
                        Menu_Printf( slot * 38 + 189, id * 8 + 40, x, 1, "%3d",
                                     buyStats[slot].after[id] );
                    }
                }
                Menu_Printf( slot * 38 + 168, 96, textColour, 1, "%2d%%",
                             buyStats[slot].now[STAT_PARRY] );
                if ( buyStats[slot].now[STAT_PARRY] != buyStats[slot].after[STAT_PARRY] ) {
                    x = buyStats[slot].now[STAT_PARRY] < buyStats[slot].after[STAT_PARRY] ? 3 : 7;
                    Menu_Printf( slot * 38 + 189, 96, x, 1, "%2d%%",
                                 buyStats[slot].after[STAT_PARRY] );
                }
            }
        }
        Menu_SetTPage( 960, 256 );
        for ( slot = 0; slot < 3; slot++ ) {
            if ( gameState.party.ids[slot] != -1 ) {
                for ( id = 0; id < 8; id++ ) {
                    if ( buyStats[slot].now[id] != buyStats[slot].after[id] ) {
                        x = frameTimer.vsyncs / 4 % 4 * 8 + 208;
                        colour = buyStats[slot].now[id] < buyStats[slot].after[id] ? 8 : 16;
                        Menu_DrawSprt( slot * 38 + 183, id * 8 + 40, 6, 8, x, colour, 976, 265 );
                    }
                }
            }
        }
        Menu_SetTPage( 896, 256 );
    }

    for ( slot = 0; slot < 3; slot++ ) {
        if ( gameState.party.ids[slot] != -1
             && ( buyFits[slot] == BUYFIT_WORN || buyFits[slot] == BUYFIT_OK ) ) {
            if ( shopMode == 0 || shopMode >= 102 ) {
                x = slot * 38 + 10;
            } else {
                x = slot * 38 + 170;
            }
            Menu_DrawSprt( x, 31, 32, 8, 80, part * 8, 960, 263 );
        }
    }
    if ( part < 5 && shopMode > 0 && shopMode < 102 ) {
        Menu_DrawSprt( 16, 12, 32, 8, 80, part * 8, 960, 263 );
    }
    Menu_SetTPage( 896, 256 );

    for ( slot = 0; slot < 3; slot++ ) {
        if ( gameState.party.ids[slot] != -1 && buyFits[slot] == BUYFIT_WORN ) {
            if ( shopMode == 0 || shopMode >= 102 ) {
                x = slot * 38 + 31;
            } else {
                x = slot * 38 + 191;
            }
            Menu_DrawSprt( x, 6, 8, 12, wornMarkFrames[frameTimer.vsyncs / 6 % 6] * 8 + 176, 32,
                           976, 265 );
        }
    }
    Menu_SetTPage( 896, 256 );

    for ( slot = 0; slot < 3; slot++ ) {
        if ( gameState.party.ids[slot] != -1 ) {
            shopEntryPanel.bright = 128;
            id = Game_GetCharLook( gameState.party.ids[slot] );
            if ( buyFits[slot] == BUYFIT_CANT_WEAR ) {
                i = 48;
                shopEntryPanel.bright = 64;
            } else {
                i = 24;
                if ( buyFits[slot] == BUYFIT_NOT_WORN ) {
                    i = 0;
                }
            }
            if ( shopMode == 0 || shopMode >= 102 ) {
                x = slot * 38 + 14;
            } else {
                x = slot * 38 + 174;
            }
            Menu_DrawSprt( x, 6, 24, 32, id % 2 * 72 + i, id / 2 * 32 + 192, id * 16, 492 );
            Menu_SetTPage( 960, 448 );
        }
    }
    shopEntryPanel.bright = 128;

    if ( shopMode == 0 || shopMode >= 102 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        for ( i = 0; i < 9; i++ ) {
            if ( i < menuListLen && menuListCounts[i + shopListWin.top] != 0 ) {
                id = menuListIds[i + shopListWin.top];
                textSpacing.advance = -7;
                Menu_Printf( 24, i * 13 + 13, textColour, 0, "%10s", itemNames[id]->name );
                textSpacing.advance = 8;
                Menu_Printf( 108, i * 13 + 13, textColour, 0, "%5d", itemDefs[id].price );
            }
        }
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        id = menuListIds[shopListWin.cursor[0]];
        textSpacing.advance = -7;
        Menu_Printf( 33, 24, textColour, 0, "%10s", itemNames[id]->name );
        Menu_Printf( 8, 80, 4, 0, cardTexts[21] );
        textSpacing.advance = 8;
        Menu_Printf( 80, 92, 4, 0, ":" );
        Menu_Printf( 72, 44, textColour, 0, "%2d", shopCount );
        Menu_Printf( 32, 64, textColour, 0, "%7ld", shopCount * itemDefs[id].price );
        Menu_Printf( 88, 92, 4, 0, "%2d", Game_CountItem( menuListIds[shopListWin.cursor[0]] ) );
    }

    Menu_SetDrawTarget( ot, &shopMoneyPanel );
    textSpacing.advance = 8;
    Menu_Printf( 28, 10, textColour, 0, "%7ld", gameState.gella );
    Menu_SetTPage( 960, 256 );

    if ( shopMode == 0 || shopMode >= 102 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        for ( i = 0; i < 9; i++ ) {
            if ( i < menuListLen && menuListCounts[i + shopListWin.top] != 0 ) {
                id = menuListIds[i + shopListWin.top];
                Menu_DrawSprt( 12, i * 13 + 12, 12, 12, id % 20 * 12, id / 20 * 12,
                               itemNames[id]->palette * 16, 499 );
            }
        }
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        id = menuListIds[shopListWin.cursor[0]];
        Menu_DrawSprt( 20, 24, 12, 12, id % 20 * 12, id / 20 * 12, itemNames[id]->palette * 16,
                       499 );
    }
    Menu_SetTPage( 832, 256 );

    Menu_SetDrawTarget( ot, &shopMoneyPanel );
    Menu_DrawSprt( 88, 13, 24, 8, 144, 32, 960, 263 );
    Menu_SetDrawTarget( ot, &shopEntryPanel );
    if ( shopMode > 0 && shopMode < 102 ) {
        Menu_DrawSprt( 88, 47, 24, 8, 208, 24, 960, 263 );
        Menu_DrawSprt( 88, 67, 24, 8, 144, 32, 960, 263 );
        for ( id = 0; id < 4; id++ ) {
            Menu_DrawSprt( 144, id * 8 + 40, 24, 8, 112, id * 8 + 8, 960, 263 );
        }
        for ( id = 0; id < 4; id++ ) {
            Menu_DrawSprt( 144, id * 8 + 72, 24, 8, 144, id * 8, 960, 263 );
        }
    }
    Menu_SetTPage( 896, 256 );

    if ( shopMode == 0 || shopMode >= 102 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        Menu_DrawCursor( 10, ( shopListWin.cursor[0] - shopListWin.top ) * 13 + 12, 140, 12, 2 );
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        Menu_DrawCursor( 18, 24, 107, 12, 1 );
    }
    Menu_DrawPanel( &shopEntryPanel, ot, buf, 0 );
    Menu_DrawPanel( &shopMoneyPanel, ot, buf, 0 );
    if ( shopMode == 0 || shopMode >= 102 ) {
        Menu_DrawPanel( &shopListWin.panel, ot, buf, 0 );
    }

    if ( shopHelpEntry >= 0 ) {
        Menu_SetDrawTarget( ot - 1, &shopHelpPanel );
        Menu_DrawSprt( 10, 10, 240, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 256, 500 );
        Menu_DrawPanel( &shopHelpPanel, ot - 1, buf, 0 );
    }
}

/*
================
Menu_ShowShopText

Shows text i of the shop in the text box: the map script fills scriptBlock.texts with the texts of
the screen it opens (SHOPTEXT_*, ARMTEXT_*, GUILDTEXT_*, RELOADTEXT_*)
================
*/
void Menu_ShowShopText( s16 i )
{
    Menu_OpenTextBox( &textBox, scriptBlock.texts[i], NULL, textColour | 0x300 );
}

/*
================
Menu_OpenBuyList

Places the panels for picking an item to buy: the list, the money, the members
================
*/
void Menu_OpenBuyList( void )
{
    shopListRect.x = 16;
    shopListRect.y = 24;
    shopListRect.w = 160;
    shopListRect.h = 144;
    shopMoneyRect.x = 176;
    shopMoneyRect.y = 24;
    shopMoneyRect.w = 128;
    shopMoneyRect.h = 32;
    shopEntryRect.x = 176;
    shopEntryRect.y = 56;
    shopEntryRect.w = 128;
    shopEntryRect.h = 48;
    Menu_OpenPanel( &shopListWin.panel, &shopListRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, PANELF_INSTANT );
}

/*
================
Menu_OpenBuyCount

Places the panels for picking how many to buy: the money, the item with the stats
================
*/
void Menu_OpenBuyCount( void )
{
    shopMoneyRect.x = 176;
    shopMoneyRect.y = 24;
    shopMoneyRect.w = 128;
    shopMoneyRect.h = 32;
    shopEntryRect.x = 16;
    shopEntryRect.y = 56;
    shopEntryRect.w = 288;
    shopEntryRect.h = 112;
    Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, PANELF_INSTANT );
}

/*
================
Menu_OpenShopBuy

Opens the buying screen (MSCREEN_SHOP_BUY): the list the script made (menuListIds), the texts Yes
and No drawn to VRAM
================
*/
void Menu_OpenShopBuy( void )
{
    Menu_OpenBuyList();
    shopListWin.top = 0;
    shopListWin.cursor[0] = 0;
    shopTraded = 0;
    shopMode = 0;
    shopTextTime = -1;
    Menu_ShowShopText( SHOPTEXT_BUY );
    Menu_DrawText( scriptBlock.texts[SHOPTEXT_YES], 192, 500, 5, 0, textColour | 0x300 );
    Menu_DrawText( scriptBlock.texts[SHOPTEXT_NO], 201, 500, 5, 0, textColour | 0x300 );
}

/*
================
Menu_CloseShopBuy

Closes the three panels of the buying screen
================
*/
void Menu_CloseShopBuy( void )
{
    Menu_ClosePanel( &shopListWin.panel );
    Menu_ClosePanel( &shopMoneyPanel );
    Menu_ClosePanel( &shopEntryPanel );
}

/*
================
Menu_ShopBuyInput

The buying screen's input. Mode 0 picks an entry from the list; mode 1 picks how many to buy
(shopCount, up to what the money and the 99 limit allow) and pays; modes 2..61 wait, then ask to
equip what was bought when a party member can wear it (modes 100/101); modes 102/103 ask first
for a piece of equipment the party already has. The help panel is redrawn when the cursor moves
================
*/
void Menu_ShopBuyInput( s32 pad )
{
    menuWindow_t *win;
    s32 redraw;
    s32 prev;
    s32 id;
    s32 slot;
    s32 max;    // RULE-EXCEPTION: R30, the most that can be bought, the list slot that
                // Game_FindItemSlot returns (modes 1 and 101), and the "someone can equip it" flag;
                // retail keeps all three in $s1 (a separate flag lands in $a3; without max in
                // mode 101, id and max swap $s1/$s2), as Menu_ShopSellInput's owned
    s32 afford;
    s32 i;
    gameChar_t *ch;

    redraw = 0;
    shopHelpEntry = -1;
    if ( shopMode == 0 ) {
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            if ( shopTraded == 0 ) {
                Menu_ShowShopText( SHOPTEXT_BUY );
            } else {
                Menu_ShowShopText( SHOPTEXT_BUY_MORE );
            }
        }
        win = &shopListWin;
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, 9, 1, 0 ) ) {
        case CURSOR_HELP:
            shopHelpEntry = win->cursor[0];
            if ( prev != shopHelpEntry || Menu_IsPanelClosed( &shopHelpPanel ) ) {
                redraw = 1;
            }
            break;
        case CURSOR_PICK:
            id = menuListIds[win->cursor[0]];
            if ( gameState.gella < itemDefs[id].price ) {
                Menu_ShowShopText( SHOPTEXT_NO_GELLA );
                shopTextTime = 90;
            } else if ( Game_CountItem( id ) + Game_CountEquipped( id ) >= 99 ) {
                Menu_ShowShopText( SHOPTEXT_FULL );
                shopTextTime = 90;
            } else {
                for ( slot = 0; slot < 5; slot++ ) {
                    if ( ( itemDefs[id].slots >> ( 4 - slot ) ) & 1 ) {
                        break;
                    }
                }
                if ( ( slot == EQUIP_WEAPON || slot == EQUIP_ARMOR || slot == EQUIP_HEAD )
                     && Game_CountItem( id ) + Game_CountEquipped( id ) != 0 ) {
                    shopMode = 102;
                    Menu_ShowShopText( SHOPTEXT_HAVE_ONE );
                } else {
                    Menu_OpenBuyCount();
                    shopMode = 1;
                    shopCount = 1;
                    Menu_ShowShopText( SHOPTEXT_BUY_COUNT );
                }
            }
            break;
        case CURSOR_CANCEL:
            Menu_LeaveScreen();
            return;
        }
    } else if ( shopMode == 1 ) {
        id = menuListIds[shopListWin.cursor[0]];
        max = 99 - Game_CountItem( id ) - Game_CountEquipped( id );
        afford = gameState.gella / itemDefs[id].price;
        if ( afford < max ) {
            max = afford;
        }
        if ( pad & 0x10000 ) {
            if ( --shopCount <= 0 ) {
                shopCount = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++shopCount > max ) {
                shopCount = max;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ( shopCount -= 10 ) <= 0 ) {
                shopCount = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( ( shopCount += 10 ) > max ) {
                shopCount = max;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            Snd_Play( 1 );
            id = menuListIds[shopListWin.cursor[0]];
            shopMode = 2;
            Menu_ShowShopText( SHOPTEXT_THANKS );
            gameState.gella -= shopCount * itemDefs[id].price;
            max = Game_FindItemSlot( id );
            gameState.items[max] = id;
            gameState.itemCounts[max] += shopCount;
        }
    } else if ( shopMode >= 2 && shopMode < 100 ) {
        if ( ++shopMode >= 62 ) {
            id = menuListIds[shopListWin.cursor[0]];
            for ( slot = 0; slot < 5; slot++ ) {
                if ( ( itemDefs[id].slots >> ( 4 - slot ) ) & 1 ) {
                    break;
                }
            }
            if ( slot == EQUIP_WEAPON || slot == EQUIP_ARMOR || slot == EQUIP_HEAD ) {
                max = 0;
                for ( i = 0; i < 3; i++ ) {
                    if ( gameState.party.ids[i] != -1 ) {
                        for ( slot = 0; slot < 5; slot++ ) {
                            if ( ( itemDefs[id].slots >> ( 4 - slot ) ) & 1 ) {
                                if ( ( itemDefs[id].chars >> gameState.party.ids[i] ) & 1 ) {
                                    max = 1;
                                }
                                break;
                            }
                        }
                    }
                }
                if ( max == 1 ) {
                    shopMode = 100;
                    Menu_ShowShopText( SHOPTEXT_EQUIP );
                } else {
                    Menu_OpenBuyList();
                    shopMode = 0;
                    Menu_ShowShopText( SHOPTEXT_BUY_MORE );
                    shopTextTime = -1;
                    shopTraded = 1;
                }
            } else {
                Menu_OpenBuyList();
                shopMode = 0;
                Menu_ShowShopText( SHOPTEXT_BUY_MORE );
                shopTextTime = -1;
                shopTraded = 1;
            }
        }
    } else if ( shopMode == 100 ) {
        if ( textBox.state == TEXTBOX_ENDED || textBox.state == TEXTBOX_DONE ) {
            Snd_Play( 24 );
            shopMode = 101;
            shopAskRect.x = 24;
            shopAskRect.y = 96;
            shopAskRect.w = 48;
            shopAskRect.h = 48;
            Menu_OpenPanel( &shopAskPanel, &shopAskRect, 0 );
            shopChoice = 0;
        }
    } else if ( shopMode == 101 ) {
        if ( shopAskPanel.state == PANEL_OPEN ) {
            if ( ( pad & 0x4000 ) && shopChoice == 1 ) {
                Snd_Play( 0 );
                shopChoice = 0;
            }
            if ( ( pad & 0x8000 ) && shopChoice == 0 ) {
                Snd_Play( 0 );
                shopChoice = 1;
            }
            if ( pad & 0x200000 ) {
                Snd_Play( 1 );
                Menu_ClosePanel( &shopAskPanel );
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 2 );
                shopChoice = 1;
                Menu_ClosePanel( &shopAskPanel );
                return;
            }
        }
        if ( Menu_IsPanelClosed( &shopAskPanel ) ) {
            if ( shopChoice == 0 ) {
                id = menuListIds[shopListWin.cursor[0]];
                for ( i = 0; i < 3; i++ ) {
                    if ( gameState.party.ids[i] != -1 ) {
                        ch = &gameState.chars[gameState.party.ids[i]];
                        for ( slot = 0; slot < 5; slot++ ) {
                            if ( ( itemDefs[id].slots >> ( 4 - slot ) ) & 1 ) {
                                if ( ( itemDefs[id].chars >> gameState.party.ids[i] ) & 1 ) {
                                    max = Game_FindItemSlot( id );
                                    Game_Equip( ch, slot, max );
                                }
                                break;
                            }
                        }
                    }
                }
            }
            Menu_OpenBuyList();
            shopMode = 0;
            Menu_ShowShopText( SHOPTEXT_BUY_MORE );
            shopTextTime = -1;
            shopTraded = 1;
        }
    } else if ( shopMode == 102 ) {
        if ( textBox.state == TEXTBOX_ENDED || textBox.state == TEXTBOX_DONE ) {
            Snd_Play( 24 );
            shopMode = 103;
            shopAskRect.x = 24;
            shopAskRect.y = 96;
            shopAskRect.w = 48;
            shopAskRect.h = 48;
            Menu_OpenPanel( &shopAskPanel, &shopAskRect, 0 );
            shopChoice = 0;
        }
    } else if ( shopMode == 103 ) {
        if ( shopAskPanel.state == PANEL_OPEN ) {
            if ( ( pad & 0x4000 ) && shopChoice == 1 ) {
                Snd_Play( 0 );
                shopChoice = 0;
            }
            if ( ( pad & 0x8000 ) && shopChoice == 0 ) {
                Snd_Play( 0 );
                shopChoice = 1;
            }
            if ( pad & 0x200000 ) {
                Snd_Play( 1 );
                Menu_ClosePanel( &shopAskPanel );
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 2 );
                shopChoice = 1;
                Menu_ClosePanel( &shopAskPanel );
                return;
            }
        }
        if ( Menu_IsPanelClosed( &shopAskPanel ) ) {
            if ( shopChoice == 0 ) {
                Menu_OpenBuyCount();
                shopMode = 1;
                shopCount = 1;
                Menu_ShowShopText( SHOPTEXT_BUY_COUNT );
            } else {
                Menu_OpenBuyList();
                shopMode = 0;
                shopTextTime = -1;
                if ( shopTraded == 0 ) {
                    Menu_ShowShopText( SHOPTEXT_BUY );
                } else {
                    Menu_ShowShopText( SHOPTEXT_BUY_MORE );
                }
            }
        }
    }

    if ( ( pad & 0x80000 ) && shopMode == 1 ) {
        Snd_Play( 2 );
        Menu_OpenBuyList();
        shopMode = 0;
        shopTextTime = -1;
        if ( shopTraded == 0 ) {
            Menu_ShowShopText( SHOPTEXT_BUY );
        } else {
            Menu_ShowShopText( SHOPTEXT_BUY_MORE );
        }
    }
    if ( shopHelpEntry >= 0 ) {
        if ( redraw ) {
            Menu_DrawText( itemHelp[menuListIds[shopHelpEntry]], 256, 500, 30, 0,
                           textColour | 0x300 );
            shopHelpRect.x = 16;
            shopHelpRect.y = 168;
            shopHelpRect.w = 288;
            shopHelpRect.h = 48;
            Menu_OpenPanel( &shopHelpPanel, &shopHelpRect, PANELF_NO_SHADOW | PANELF_INSTANT );
        }
    } else {
        Menu_ClosePanel( &shopHelpPanel );
    }
}

/* ===== Selling ===== */

/*
================
Menu_DrawShopSell

Draws the selling screen: the two-column list with icons and counts (mode 0) or the entry being
sold with its count and price (other modes), the money panel and the cursor
================
*/
void Menu_DrawShopSell( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 id;     // RULE-EXCEPTION: R30, also the count in the second loop; retail loads both into
                // $s3 (one pseudo)

    if ( shopMode == 0 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        for ( i = 0; i < 14; i++ ) {
            if ( menuListCounts[i + shopListWin.top] != 0 ) {
                id = menuListIds[i + shopListWin.top];
                Menu_DrawSprt( ( ( i % 2 ) << 7 ) | 20, i / 2 * 13 + 12, 12, 12, id % 20 * 12,
                               id / 20 * 12, itemNames[id]->palette * 16, 499 );
            }
        }
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        id = menuListIds[shopListWin.cursor[0]];
        Menu_DrawSprt( 12, 24, 12, 12, id % 20 * 12, id / 20 * 12, itemNames[id]->palette * 16,
                       499 );
    }
    Menu_SetTPage( 832, 256 );

    if ( shopMode == 0 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        for ( i = 0; i < 14; i++ ) {
            if ( menuListCounts[i + shopListWin.top] != 0 ) {
                id = menuListIds[i + shopListWin.top];
                textSpacing.advance = -7;
                Menu_Printf( ( ( i % 2 ) << 7 ) | 32, i / 2 * 13 + 13, textColour, 0, "%10s",
                             itemNames[id]->name );
                id = menuListCounts[i + shopListWin.top];
                textSpacing.advance = 8;
                Menu_Printf( ( ( i % 2 ) << 7 ) | 124, i / 2 * 13 + 13, textColour, 0, "%2d",
                             id );
            }
        }
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        id = menuListIds[shopListWin.cursor[0]];
        textSpacing.advance = -7;
        Menu_Printf( 25, 24, textColour, 0, "%10s", itemNames[id]->name );
        Menu_Printf( 8, 80, 4, 0, cardTexts[21] );
        textSpacing.advance = 8;
        Menu_Printf( 76, 92, 4, 0, ":" );
        Menu_Printf( 68, 44, textColour, 0, "%2d", shopCount );
        Menu_Printf( 28, 64, textColour, 0, "%7ld",
                     shopCount * ( itemDefs[id].price * 3 / 4 ) );
        Menu_Printf( 84, 92, 4, 0, "%2d", Game_CountItem( menuListIds[shopListWin.cursor[0]] ) );
    }

    Menu_SetDrawTarget( ot, &shopMoneyPanel );
    textSpacing.advance = 8;
    Menu_Printf( 28, 10, textColour, 0, "%7ld", gameState.gella );
    Menu_SetTPage( 960, 256 );
    Menu_DrawSprt( 88, 13, 24, 8, 144, 32, 960, 263 );
    if ( shopMode != 0 ) {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        Menu_DrawSprt( 84, 47, 24, 8, 208, 24, 960, 263 );
        Menu_DrawSprt( 84, 67, 24, 8, 144, 32, 960, 263 );
    }
    Menu_SetTPage( 896, 256 );

    if ( shopMode == 0 ) {
        Menu_SetDrawTarget( ot, &shopListWin.panel );
        Menu_DrawCursor( ( ( ( shopListWin.cursor[0] - shopListWin.top ) % 2 ) << 7 ) | 18,
                         ( shopListWin.cursor[0] - shopListWin.top ) / 2 * 13 + 12, 124, 12, 2 );
        Menu_DrawScrollMark( shopListWin.cursor[0] * 78 / ( menuListLen - 1 ) + 12 );
    } else {
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        Menu_DrawCursor( 10, 24, 107, 12, 1 );
    }
    Menu_DrawPanel( shopMode == 0 ? &shopListWin.panel : &shopEntryPanel, ot, arg1, 0 );
    Menu_DrawPanel( &shopMoneyPanel, ot, arg1, 0 );

    if ( shopHelpEntry >= 0 ) {
        Menu_SetDrawTarget( ot - 1, &shopHelpPanel );
        Menu_DrawSprt( 10, 10, 240, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 256, 500 );
        Menu_DrawPanel( &shopHelpPanel, ot - 1, arg1, 0 );
    }
}

/*
================
Menu_OpenShopSell

Opens the selling screen (MSCREEN_SHOP_SELL): the whole item list (Menu_FillItemList)
================
*/
void Menu_OpenShopSell( void )
{
    Menu_FillItemList( NULL );
    shopListRect.x = 16;
    shopListRect.y = 56;
    shopListRect.w = 288;
    shopListRect.h = 112;
    shopMoneyRect.x = 176;
    shopMoneyRect.y = 24;
    shopMoneyRect.w = 128;
    shopMoneyRect.h = 32;
    shopEntryRect.x = 16;
    shopEntryRect.y = 56;
    shopEntryRect.w = 128;
    shopEntryRect.h = 112;
    Menu_OpenPanel( &shopListWin.panel, &shopListRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, PANELF_INSTANT );
    shopListWin.top = 0;
    shopListWin.cursor[0] = 0;
    shopTraded = 0;
    shopMode = 0;
    shopTextTime = -1;
    Menu_ShowShopText( SHOPTEXT_SELL );
}

/*
================
Menu_CloseShopSell

Closes the three panels of the selling screen
================
*/
void Menu_CloseShopSell( void )
{
    Menu_ClosePanel( &shopListWin.panel );
    Menu_ClosePanel( &shopMoneyPanel );
    Menu_ClosePanel( &shopEntryPanel );
}

/*
================
Menu_ShopSellInput

The selling screen's input. Mode 0 moves the cursor over the list and picks an entry that has a
price, mode 1 sets the count to sell (shopCount, 1 to the count owned) and on confirm pays 3/4 of
the price per entry and takes the entries out of the lists, modes 2..61 wait. The help panel is
redrawn when the cursor moves
================
*/
void Menu_ShopSellInput( s32 pad )
{
    menuWindow_t *win;
    s32 redraw;
    s32 prev;
    s32 id;
    s32 owned;  // RULE-EXCEPTION: R30, the count owned, then the slot Game_FindItemSlot returns;
                // retail keeps both in $s1 (one pseudo), a separate slot loses a saved register
    char *text;

    redraw = 0;
    shopHelpEntry = -1;
    if ( shopMode == 0 ) {
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            Menu_ShowShopText( shopTraded == 0 ? SHOPTEXT_SELL : SHOPTEXT_SELL_MORE );
        }
        win = &shopListWin;
        prev = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, 7, 2, 0 ) ) {
        case CURSOR_HELP:
            shopHelpEntry = win->cursor[0];
            if ( prev != shopHelpEntry || Menu_IsPanelClosed( &shopHelpPanel ) ) {
                redraw = 1;
            }
            break;
        case CURSOR_PICK:
            if ( menuListCounts[win->cursor[0]] != 0 ) {
                id = menuListIds[win->cursor[0]];
                if ( itemDefs[id].price == 0 ) {
                    Menu_ShowShopText( SHOPTEXT_CANT_SELL );
                    shopTextTime = 90;
                } else {
                    shopMode = 1;
                    shopCount = 1;
                    Menu_ShowShopText( SHOPTEXT_SELL_COUNT );
                }
            }
            break;
        case CURSOR_CANCEL:
            Menu_LeaveScreen();
            return;
        }
    } else if ( shopMode == 1 ) {
        owned = menuListCounts[shopListWin.cursor[0]];
        if ( pad & 0x10000 ) {
            if ( --shopCount <= 0 ) {
                shopCount = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++shopCount > owned ) {
                shopCount = owned;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ( shopCount -= 10 ) <= 0 ) {
                shopCount = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( ( shopCount += 10 ) > owned ) {
                shopCount = owned;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x300000 ) {
            Snd_Play( 1 );
            id = menuListIds[shopListWin.cursor[0]];
            shopMode = 2;
            Menu_ShowShopText( SHOPTEXT_THANKS );
            gameState.gella += shopCount * ( itemDefs[id].price * 3 / 4 );
            if ( gameState.gella > 9999999 ) {
                gameState.gella = 9999999;
            }
            owned = Game_FindItemSlot( id );
            gameState.items[owned] = id;
            gameState.itemCounts[owned] -= shopCount;
            menuListCounts[shopListWin.cursor[0]] -= shopCount;
        }
    } else if ( ++shopMode >= 62 ) {
        shopMode = 0;
        Menu_ShowShopText( SHOPTEXT_SELL_MORE );
        shopTextTime = -1;
        shopTraded = 1;
    }

    if ( ( pad & 0x80000 ) && shopMode == 1 ) {
        Snd_Play( 2 );
        shopMode = 0;
        shopTextTime = -1;
        Menu_ShowShopText( shopTraded == 0 ? SHOPTEXT_SELL : SHOPTEXT_SELL_MORE );
    }
    if ( shopHelpEntry >= 0 ) {
        if ( redraw ) {
            if ( menuListCounts[shopHelpEntry] != 0 ) {
                text = itemHelp[menuListIds[shopHelpEntry]];
            } else {
                text = NULL;
            }
            Menu_DrawText( text, 256, 500, 30, 0, textColour | 0x300 );
            shopHelpRect.x = 16;
            shopHelpRect.y = 168;
            shopHelpRect.w = 288;
            shopHelpRect.h = 48;
            Menu_OpenPanel( &shopHelpPanel, &shopHelpRect, PANELF_NO_SHADOW | PANELF_INSTANT );
        }
    } else {
        Menu_ClosePanel( &shopHelpPanel );
    }
}

/* ===== The ARMs' stats ===== */

/*
================
Game_GetArmAttack

The attack of gameState.arms[i]: the ARM's own and what its attack level adds (armAttackUps)
================
*/
s16 Game_GetArmAttack( s32 i )
{
    return armDefs[gameState.arms[i].id].attack
           + armAttackUps[gameState.arms[i].id][gameState.arms[i].levels[0]];
}

/*
================
Game_GetArmHit

The hit chance of gameState.arms[i]: 2 more per level
================
*/
s16 Game_GetArmHit( s32 i )
{
    return armDefs[gameState.arms[i].id].hit + gameState.arms[i].levels[1] * 2;
}

/*
================
Game_GetArmBullets

The bullets gameState.arms[i] holds: 1 more per level
================
*/
s16 Game_GetArmBullets( s32 i )
{
    return armDefs[gameState.arms[i].id].bullets + gameState.arms[i].levels[2];
}

/*
================
Game_UpdateArmBullets

Refreshes gameState.arms[i].bullets from Game_GetArmBullets; returns 1 when it changed.
================
*/
s32 Game_UpdateArmBullets( s32 i )
{
    if ( gameState.arms[i].bullets != Game_GetArmBullets( i ) ) {
        gameState.arms[i].bullets = Game_GetArmBullets( i );
        return 1;
    }
    return 0;
}

/* ===== The ARM upgrade ===== */

/*
================
Menu_DrawArmUpgrade

Draws the ARM upgrade: per ARM its name, the three stats and the bullets left, the ARM icon and the
stat labels; then the cursor (mode 0 over an ARM, mode 1 over a stat), or in mode 2 the money and
the Yes/No panel
================
*/
void Menu_DrawArmUpgrade( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 n;      // RULE-EXCEPTION: R30, the ARM in the first loop, the icon number in the second
    s32 id;     // RULE-EXCEPTION: R30, the ARM's slot in the first loop, the icon's CLUT row in the
                // second. The icon's n = 260 and id = 2 are dead after folding but stay in the loop
                // until flow, because both are used elsewhere: loop.c then moves them, then 156,
                // and no longer has the threshold for 32 and 499, as retail (one-use locals are
                // deleted by cse first, and 32 is hoisted as well)
    s16 x;
    s16 w;

    Menu_SetDrawTarget( ot, &shopListWin.panel );
    if ( shopMode != 2 ) {
        for ( i = 0; i < menuListLen; i++ ) {
            n = menuListIds[i];
            id = menuListCounts[i];
            textSpacing.advance = -7;
            Menu_Printf( 24, i * 16 + 11, textColour, 0, "%10s", armNames[n] + 1 );
            textSpacing.advance = 6;
            Menu_Printf( 128, i * 16 + 13, textColour, 1, "%3d", Game_GetArmAttack( id ) );
            Menu_Printf( 172, i * 16 + 13, textColour, 1, "%2d%%", Game_GetArmHit( id ) );
            Menu_Printf( 224, i * 16 + 13, textColour, 1, "%2ld/%2d", gameState.arms[id].bullets,
                         Game_GetArmBullets( id ) );
        }
        Menu_SetTPage( 960, 256 );
        for ( i = 0; i < menuListLen; i++ ) {
            n = 260;
            id = 2;
            Menu_DrawSprt( 11, i * 16 + 10, 12, 12, n % 20 * 12, n / 20 * 12, id * 16, 499 );
        }
        Menu_SetTPage( 832, 256 );
        for ( i = 0; i < menuListLen; i++ ) {
            Menu_DrawSprt( 104, i * 16 + 12, 24, 8, 144, 0, 960, 263 );
            Menu_DrawSprt( 148, i * 16 + 12, 24, 8, 112, 48, 960, 263 );
            Menu_DrawSprt( 192, i * 16 + 12, 32, 8, 144, 48, 960, 263 );
        }
        Menu_SetTPage( 896, 256 );
    }

    if ( shopMode == 0 ) {
        Menu_DrawCursor( 11, ( shopListWin.cursor[0] - shopListWin.top ) * 16 | 9, 243, 14, 2 );
    } else if ( shopMode == 1 ) {
        // BUG: x and w stay unset when shopCount is outside 0..2
        switch ( shopCount ) {
        case 0:
        case 1:
            x = shopCount * 44 + 104;
            w = 42;
            break;
        case 2:
            x = 192;
            w = 62;
            break;
        }
        Menu_DrawCursor( x, ( shopListWin.cursor[0] - shopListWin.top ) * 16 | 9, w, 14, 2 );
        Menu_DrawCursor( 11, ( shopListWin.cursor[0] - shopListWin.top ) * 16 | 10, 92, 12, 1 );
    } else {
        Menu_SetDrawTarget( ot, &shopMoneyPanel );
        textSpacing.advance = 8;
        Menu_Printf( 16, 10, textColour, 0, "%7ld", gameState.gella );
        Menu_SetTPage( 960, 256 );
        Menu_DrawSprt( 76, 13, 24, 8, 144, 32, 960, 263 );
        Menu_SetTPage( 896, 256 );
        Menu_SetDrawTarget( ot, &shopEntryPanel );
        Menu_DrawSprt( 10, 10, 36, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 192, 500 );
        Menu_DrawSprt( 10, 26, 36, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 256, 500 );
        Menu_DrawCursor( 8, shopChoice * 16 | 10, 32, 12, 2 );
    }

    if ( shopMode != 2 ) {
        Menu_DrawPanel( &shopListWin.panel, ot, arg1, 0 );
    } else {
        Menu_DrawPanel( &shopMoneyPanel, ot, arg1, 0 );
        Menu_DrawPanel( &shopEntryPanel, ot, arg1, 0 );
    }

    Menu_SetDrawTarget( ot - 1, &shopHelpPanel );
    if ( shopHelpEntry >= 0 ) {
        Menu_DrawSprt( 10, 10, 240, 12, 0, 244, 960, 271 );
        Menu_SetTPage( 128, 500 );
        Menu_DrawPanel( &shopHelpPanel, ot - 1, arg1, 0 );
    }
}

/*
================
Menu_OpenArmUpgrade

Opens the ARM upgrade (MSCREEN_ARM_UPGRADE): the list of Rudy's ARMs (their slots in
menuListCounts), the texts Yes and No drawn to VRAM
================
*/
void Menu_OpenArmUpgrade( void )
{
    s32 i;

    menuListLen = 0;
    for ( i = 0; i < 8; i++ ) {
        if ( gameState.arms[i].id != 0xFF ) {
            menuListIds[menuListLen] = gameState.arms[i].id;
            menuListCounts[menuListLen] = i;
            menuListLen++;
        }
    }
    shopListRect.x = 24;
    shopListRect.y = 24;
    shopListRect.w = 272;
    shopListRect.h = 144;
    shopMoneyRect.x = 184;
    shopMoneyRect.y = 24;
    shopMoneyRect.w = 112;
    shopMoneyRect.h = 32;
    shopEntryRect.x = 24;
    shopEntryRect.y = 112;
    shopEntryRect.w = 48;
    shopEntryRect.h = 48;
    Menu_OpenPanel( &shopListWin.panel, &shopListRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, PANELF_INSTANT );
    shopListWin.top = 0;
    shopListWin.cursor[0] = 0;
    shopTraded = 0;
    shopMode = 0;
    shopTextTime = -1;
    Menu_ShowShopText( ARMTEXT_ARM );
    Menu_DrawText( scriptBlock.texts[ARMTEXT_YES], 192, 500, 5, 0, textColour | 0x300 );
    Menu_DrawText( scriptBlock.texts[ARMTEXT_NO], 256, 500, 5, 0, textColour | 0x300 );
    Snd_Play( 24 );
}

/*
================
Menu_CloseArmUpgrade

Closes the three panels of the ARM upgrade
================
*/
void Menu_CloseArmUpgrade( void )
{
    Menu_ClosePanel( &shopListWin.panel );
    Menu_ClosePanel( &shopMoneyPanel );
    Menu_ClosePanel( &shopEntryPanel );
}

/*
================
Menu_ArmUpgradeInput

The ARM upgrade's input. Mode 0 picks an ARM from the list, mode 1 picks one of its three stats
(shopCount) and quotes the cost of the next level, mode 2 confirms (shopChoice 0 = yes): it
charges the money, raises the level and fills the message arguments with the name, the stat and
the gain. scriptResult is 0 after an upgrade, 1 when the screen is left. The help panel is redrawn
when the cursor moves
================
*/
void Menu_ArmUpgradeInput( s32 pad )
{
    menuWindow_t *win;
    s32 n;      // RULE-EXCEPTION: R30, the cursor before the move, then the ARM's slot;
                // retail keeps both in $s0 (one pseudo), as in Menu_SpellListInput
    s32 redraw;
    s32 id;

    shopHelpEntry = -1;
    redraw = 0;
    if ( shopMode == 0 ) {
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            Menu_ShowShopText( ARMTEXT_ARM );
        }
        win = &shopListWin;
        n = win->cursor[0];
        switch ( Menu_MoveCursor( win, menuListLen, 8, 1, 0 ) ) {
        case CURSOR_HELP:
            shopHelpEntry = menuListIds[win->cursor[0]];
            if ( n != win->cursor[0] || Menu_IsPanelClosed( &shopHelpPanel ) ) {
                redraw = 1;
            }
            break;
        case CURSOR_PICK:
            shopMode = 1;
            shopCount = 0;
            Menu_ShowShopText( ARMTEXT_STAT );
            break;
        case CURSOR_CANCEL:
            scriptResult = 1;
            Menu_LeaveScreen();
            return;
        }
    } else if ( shopMode == 1 ) {
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            Menu_ShowShopText( ARMTEXT_STAT );
        }
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            shopMode = 0;
            Menu_ShowShopText( ARMTEXT_ARM );
        }
        if ( pad & 0x20000 ) {
            if ( ++shopCount >= 3 ) {
                shopCount = 2;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x10000 ) {
            if ( --shopCount < 0 ) {
                shopCount = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            n = menuListCounts[shopListWin.cursor[0]];
            id = menuListIds[shopListWin.cursor[0]];
            if ( gameState.arms[n].levels[shopCount] >= 7 ) {
                Snd_Play( 3 );
                shopTextTime = 90;
                Menu_ShowShopText( ARMTEXT_MAX_LEVEL );
            } else {
                Snd_Play( 1 );
                shopMode = 2;
                shopChoice = 0;
                scriptBlock.vars[3].n =
                    armUpgradeCosts[id][gameState.arms[n].levels[shopCount]][shopCount];
                Menu_ShowShopText( ARMTEXT_COST );
            }
        }
    } else if ( shopMode == 2 ) {
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            shopMode = 1;
            Menu_ShowShopText( ARMTEXT_STAT );
        }
        if ( pad & 0x8000 ) {
            if ( ++shopChoice >= 2 ) {
                shopChoice = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x4000 ) {
            if ( --shopChoice < 0 ) {
                shopChoice = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            id = menuListIds[shopListWin.cursor[0]];
            n = menuListCounts[shopListWin.cursor[0]];
            if ( shopChoice == 1 ) {
                Snd_Play( 1 );
                shopMode = 1;
                Menu_ShowShopText( ARMTEXT_STAT );
            } else if ( gameState.gella
                        - armUpgradeCosts[id][gameState.arms[n].levels[shopCount]][shopCount]
                        < 0 ) {
                Snd_Play( 3 );
                shopMode = 1;
                shopTextTime = 90;
                Menu_ShowShopText( ARMTEXT_NO_GELLA );
            } else {
                Snd_Play( 1 );
                gameState.gella -=
                    armUpgradeCosts[id][gameState.arms[n].levels[shopCount]][shopCount];
                gameState.arms[n].levels[shopCount]++;
                Menu_ShowShopText( ARMTEXT_DONE );
                scriptBlock.vars[0].str = armNames[id] + 1;
                scriptResult = 0;
                scriptBlock.vars[1].str = scriptBlock.texts[shopCount + ARMTEXT_STATS];
                switch ( shopCount ) {
                case 0:
                    scriptBlock.vars[2].n = armAttackUps[id][gameState.arms[n].levels[0]]
                                           - armAttackUps[id][gameState.arms[n].levels[0] - 1];
                    break;
                case 1:
                    scriptBlock.vars[2].n = 2;
                    break;
                case 2:
                    scriptBlock.vars[2].n = 1;
                    break;
                }
                Menu_LeaveScreen();
                return;
            }
        }
    }

    if ( shopHelpEntry >= 0 ) {
        if ( redraw ) {
            Menu_DrawText( armHelp[shopHelpEntry], 128, 500, 30, 0, textColour | 0x300 );
            shopHelpRect.x = 24;
            shopHelpRect.y = 168;
            shopHelpRect.w = 272;
            shopHelpRect.h = 48;
            Menu_OpenPanel( &shopHelpPanel, &shopHelpRect, PANELF_NO_SHADOW | PANELF_INSTANT );
        }
    } else {
        Menu_ClosePanel( &shopHelpPanel );
    }
}

/* ===== The Magic Guild ===== */

/*
================
Game_KnowsSpell

1 when id is in the 64-entry list gameState.spells
================
*/
s32 Game_KnowsSpell( s32 id )
{
    s32 found;
    s32 i;

    found = 0;
    for ( i = 0; i < 64; i++ ) {
        if ( gameState.spells[i] == id ) {
            found = 1;
            break;
        }
    }
    return found;
}

/*
================
Menu_DrawBindSpell

Draws the binding of a spell (GUILD_BIND): the magic types White and Black (modes 1, 2), the grid
of the four crests against the four with a mark on the spells Cecilia knows (mode 2), the Yes/No
panel (mode 4) and what is picked so far: magic type, crest one, crest two
================
*/
void Menu_DrawBindSpell( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 j;
    s32 n;
    s32 clut;

    Menu_SetDrawTarget( ot, &shopHelpPanel );
    if ( shopMode == 2 ) {
        for ( i = 0; i < 4; i++ ) {
            shopHelpPanel.bright = ( crestOne == i ) ? 128 : 64;
            Menu_DrawSprt( 8, i * 16 + 26, 20, 14, i * 20, 80, 976, 266 );
            shopHelpPanel.bright = ( crestTwo == i ) ? 128 : 64;
            Menu_DrawSprt( i * 22 + 32, 10, 20, 14, i * 20, 80, 976, 266 );
            Menu_SetTPage( 896, 256 );
            shopHelpPanel.bright = 128;
            for ( j = 0; j < 4; j++ ) {
                if ( Game_KnowsSpell( bindSpells[magicGuild][magicType][j][i] ) ) {
                    if ( magicType ) {
                        n = 263;
                        clut = 11;
                    } else {
                        n = 262;
                        clut = 1;
                    }
                    Menu_DrawSprt( i * 22 + 36, j * 16 + 27, 12, 12, n % 20 * 12, n / 20 * 12,
                                   clut * 16, 499 );
                    Menu_SetTPage( 832, 256 );
                }
            }
        }
        Menu_DrawCursor( crestTwo * 22 + 32, crestOne * 16 + 26, 20, 14, 2 );
        Menu_DrawPanel( &shopHelpPanel, ot, arg1, 0 );
    }

    Menu_SetDrawTarget( ot, &shopEntryPanel );
    if ( shopMode == 1 || shopMode == 2 ) {
        for ( i = 0; i < 2; i++ ) {
            Menu_DrawSprt( 28, i * 16 + 10, 40, 12, i * 40, 244, 960, 271 );
        }
        Menu_SetTPage( 192, 500 );
        Menu_DrawSprt( 14, 10, 12, 12, 24, 156, 16, 499 );
        Menu_DrawSprt( 14, 26, 12, 12, 36, 156, 176, 499 );
        Menu_SetTPage( 832, 256 );
        Menu_DrawCursor( 8, magicType * 16 + 10, 64, 12, shopMode == 1 ? 2 : 1 );
        Menu_DrawPanel( &shopEntryPanel, ot, arg1, 0 );
    }

    Menu_SetDrawTarget( ot, &guildAskPanel );
    if ( shopMode == 4 ) {
        if ( guildAskPanel.state == PANEL_OPEN ) {
            Menu_DrawSprt( 10, 10, 24, 12, 128, 244, 960, 271 );
            Menu_DrawSprt( 10, 26, 24, 12, 152, 244, 960, 271 );
            Menu_SetTPage( 192, 500 );
            Menu_DrawCursor( 8, bindChoice * 16 | 10, 32, 12, 2 );
        }
        Menu_DrawPanel( &guildAskPanel, ot, arg1, 0 );
    }

    Menu_SetDrawTarget( ot, &shopAskPanel );
    Menu_DrawSprt( 8, 10, 80, 12, 0, 244, 960, 271 );
    Menu_DrawSprt( 8, 42, 72, 12, 80, 244, 960, 271 );
    Menu_DrawSprt( 8, 74, 72, 12, 152, 244, 960, 271 );
    Menu_SetTPage( 256, 500 );
    Menu_DrawSprt( 24, 26, 40, 12, magicType * 40, 244, 960, 271 );
    Menu_SetTPage( 192, 500 );
    if ( shopMode >= 2 ) {
        Menu_DrawSprt( 32, 58, 32, 12, 176, 244, 960, 271 );
        Menu_DrawSprt( 32, 90, 32, 12, 208, 244, 960, 271 );
        Menu_SetTPage( 192, 500 );
        Menu_DrawSprt( 12, 56, 20, 14, crestOne * 20, 80, 976, 266 );
        Menu_DrawSprt( 12, 88, 20, 14, crestTwo * 20, 80, 976, 266 );
        Menu_SetTPage( 896, 256 );
    }
    // RULE-EXCEPTION: R30, the icon number reuses j; a fresh local moves it from $s0 to $t1
    if ( magicType ) {
        j = 263;
        clut = 11;
    } else {
        j = 262;
        clut = 1;
    }
    Menu_DrawSprt( 10, 26, 12, 12, j % 20 * 12, j / 20 * 12, clut * 16, 499 );
    Menu_SetTPage( 832, 256 );
    Menu_DrawPanel( &shopAskPanel, ot, arg1, 0 );
}

/*
================
Menu_DrawSpellList

Draws the spells to dissolve or rename (GUILD_DISSOLVE, GUILD_RENAME) in two columns of nine, the
cursor and the help panel
================
*/
void Menu_DrawSpellList( u_long *ot, s32 arg1 )
{
    s32 i;
    s32 row;
    s32 id;
    s32 n;      // RULE-EXCEPTION: R30, item id in the first loop, icon number in the second;
                // splitting it moves the first loop's id out of $t1
    s32 clut;

    Menu_SetDrawTarget( ot, &shopListWin.panel );
    for ( i = 0; i < 18; i++ ) {
        row = i + shopListWin.top;
        if ( row < menuListLen ) {
            n = menuListIds[row];
            if ( n != 0xFF ) {
                textSpacing.advance = -7;
                Menu_Printf( i % 2 * 104 + 24, i / 2 * 12 + 11, textColour, 0, "%10s",
                             spellNames[n] + 1 );
            }
        }
    }
    Menu_SetTPage( 960, 256 );

    for ( i = 0; i < 18; i++ ) {
        row = i + shopListWin.top;
        if ( row < menuListLen ) {
            id = menuListIds[row];
            if ( id != 0xFF ) {
                if ( id / 16 & 1 ) {
                    n = 263;
                    clut = 11;
                } else {
                    n = 262;
                    clut = 1;
                }
                Menu_DrawSprt( i % 2 * 104 + 12, i / 2 * 12 + 10, 12, 12, n % 20 * 12,
                               n / 20 * 12, clut * 16, 499 );
            }
        }
    }
    Menu_SetTPage( 832, 256 );

    Menu_DrawCursor( ( shopListWin.cursor[0] - shopListWin.top ) % 2 * 104 + 10,
                     ( shopListWin.cursor[0] - shopListWin.top ) / 2 * 12 + 10, 96, 12, 2 );
    Menu_DrawScrollMark( shopListWin.cursor[0] * 96 / ( menuListLen - 1 ) + 10 );
    Menu_DrawPanel( &shopListWin.panel, ot, arg1, 0 );

    Menu_SetDrawTarget( ot - 1, &guildAskPanel );
    if ( shopHelpEntry >= 0 ) {
        if ( menuListIds[shopHelpEntry] != 0xFF ) {
            Menu_DrawSprt( 10, 10, 240, 12, 0, 244, 960, 271 );
            Menu_SetTPage( 256, 500 );
        }
        Menu_DrawPanel( &guildAskPanel, ot - 1, arg1, 0 );
    }
}

/*
================
Menu_DrawMagicGuild

Draws the Magic Guild's screen: its menu "Bind", "Dissolve", "Name Spell" with the count of Crest
Graphs (mode 0), or what the menu's choice runs (modes 1..4)
================
*/
void Menu_DrawMagicGuild( u_long *ot, s32 arg1 )
{
    s32 n;

    if ( shopMode == 0 ) {
        Menu_SetDrawTarget( ot, &shopMoneyPanel );
        if ( shopMoneyPanel.state == PANEL_OPEN ) {
            Menu_DrawSprt( 10, 10, 32, 12, 0, 244, 960, 271 );
            Menu_DrawSprt( 10, 26, 64, 12, 32, 244, 960, 271 );
            Menu_DrawSprt( 10, 42, 80, 12, 96, 244, 960, 271 );
            Menu_SetTPage( 192, 500 );
            Menu_DrawCursor( 8, shopChoice * 16 | 10, 80, 12, 2 );
        }
        Menu_DrawPanel( &shopMoneyPanel, ot, arg1, 0 );

        Menu_SetDrawTarget( ot, &screenPanel );
        textSpacing.advance = -7;
        Menu_Printf( 8, 10, 4, 0, cardTexts[20] );
        n = Game_CountItem( ITEM_CREST_GRAPH );
        textSpacing.advance = 8;
        Menu_Printf( 88, 10, 4, 0, ":" );
        Menu_Printf( 104, 10, textColour, 0, "%2d", n );
        Menu_SetTPage( 960, 256 );
        Menu_DrawPanel( &screenPanel, ot, arg1, 0 );
    } else if ( shopMode >= 1 && shopMode <= 4 ) {
        switch ( shopChoice ) {
        case GUILD_BIND:
            Menu_DrawBindSpell( ot, arg1 );
            break;
        case GUILD_DISSOLVE:
        case GUILD_RENAME:
            Menu_DrawSpellList( ot, arg1 );
            break;
        }
    }
}

/*
================
Menu_OpenMagicGuild

Opens the Magic Guild's screen (MSCREEN_MAGIC_GUILD); n is 1 + the guild's row of bindSpells. The
script's variable 3 at 99 or 100 goes straight on to binding or dissolving another spell
================
*/
void Menu_OpenMagicGuild( u8 n )
{
    magicGuild = n - 1;
    shopListRect.x = 48;
    shopListRect.y = 20;
    shopListRect.w = 224;
    shopListRect.h = 128;
    shopMoneyRect.x = 24;
    shopMoneyRect.y = 80;
    shopMoneyRect.w = 96;
    shopMoneyRect.h = 64;
    shopEntryRect.x = 24;
    shopEntryRect.y = 32;
    shopEntryRect.w = 80;
    shopEntryRect.h = 48;
    shopHelpRect.x = 48;
    shopHelpRect.y = 48;
    shopHelpRect.w = 128;
    shopHelpRect.h = 96;
    shopAskRect.x = 184;
    shopAskRect.y = 32;
    shopAskRect.w = 112;
    shopAskRect.h = 112;
    Menu_OpenPanel( &shopListWin.panel, &shopListRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, 0 );
    Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopHelpPanel, &shopHelpRect, PANELF_INSTANT );
    Menu_OpenPanel( &shopAskPanel, &shopAskRect, PANELF_INSTANT );
    screenPanelRect.x = 168;
    screenPanelRect.y = 24;
    screenPanelRect.w = 128;
    screenPanelRect.h = 32;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );

    shopListWin.top = 0;
    shopListWin.cursor[0] = 0;
    shopMode = 0;
    shopTextTime = -1;
    shopChoice = 0;
    scriptResult = 0;
    if ( scriptBlock.vars[3].n >= 99 && scriptBlock.vars[3].n <= 100 ) {
        shopMode = 1;
        shopChoice = scriptBlock.vars[3].n - 99;
        if ( scriptBlock.vars[3].n == 99 ) {
            Menu_ShowShopText( GUILDTEXT_TYPE );
        } else {
            Menu_ShowShopText( GUILDTEXT_DISSOLVE );
        }
    }
    Menu_DrawText( scriptBlock.texts[GUILDTEXT_MENU], 192, 500, 22, 0, textColour | 0x300 );
    Snd_Play( 24 );
}

/*
================
Menu_CloseMagicGuild

Closes the six panels of the Magic Guild's screen
================
*/
void Menu_CloseMagicGuild( void )
{
    Menu_ClosePanel( &shopListWin.panel );
    Menu_ClosePanel( &shopMoneyPanel );
    Menu_ClosePanel( &shopEntryPanel );
    Menu_ClosePanel( &shopHelpPanel );
    Menu_ClosePanel( &shopAskPanel );
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_ShowBindSpell

Shows the spell of the picked magic type and crests: the crests' names to VRAM, its help line in
the text box ("Spell effect:")
================
*/
void Menu_ShowBindSpell( void )
{
    scriptBlock.vars[8].str = scriptBlock.texts[crestOne + GUILDTEXT_CRESTS];
    scriptBlock.vars[9].str = scriptBlock.texts[crestTwo + GUILDTEXT_CRESTS];
    Menu_DrawText( scriptBlock.texts[GUILDTEXT_PICKED], 224, 500, 14, 0, textColour | 0x300 );
    scriptBlock.vars[7].str = spellHelp[bindSpells[magicGuild][magicType][crestOne][crestTwo]];
    Menu_OpenTextBox( &textBox, scriptBlock.texts[GUILDTEXT_EFFECT], NULL, textColour | 0x300 );
}

/*
================
Menu_BindSpellInput

The input of binding a spell. Mode 1 picks the magic type, mode 2 the two crests (up and down crest
one, left and right crest two) unless Cecilia knows their spell, modes 3 and 4 ask Yes or No;
Yes leaves the spell in the script's variable 1 (mode 5)
================
*/
void Menu_BindSpellInput( s32 pad )
{
    s32 moved;

    switch ( shopMode ) {
    case 1:
        if ( pad & 0x4000 ) {
            if ( --magicType < 0 ) {
                magicType = 0;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++magicType >= 2 ) {
                magicType = 1;
            } else {
                Snd_Play( 0 );
            }
        }
        if ( pad & 0x200000 ) {
            Snd_Play( 1 );
            crestOne = 0;
            crestTwo = 0;
            Menu_ShowBindSpell();
            shopMode++;
        }
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            shopMode = 0;
            shopTextTime = 90;
            Menu_ShowShopText( GUILDTEXT_CHANGED_MIND );
        }
        break;

    case 2:
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            Menu_ShowBindSpell();
        }
        moved = 0;
        if ( pad & 0x4000 ) {
            if ( --crestOne < 0 ) {
                crestOne = 0;
            } else {
                Snd_Play( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x8000 ) {
            if ( ++crestOne >= 4 ) {
                crestOne = 3;
            } else {
                Snd_Play( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x10000 ) {
            if ( --crestTwo < 0 ) {
                crestTwo = 0;
            } else {
                Snd_Play( 0 );
                moved = 1;
            }
        }
        if ( pad & 0x20000 ) {
            if ( ++crestTwo >= 4 ) {
                crestTwo = 3;
            } else {
                Snd_Play( 0 );
                moved = 1;
            }
        }
        if ( moved == 1 ) {
            Menu_ShowBindSpell();
            shopTextTime = -1;
        }
        if ( pad & 0x200000 ) {
            if ( Game_KnowsSpell( bindSpells[magicGuild][magicType][crestOne][crestTwo] ) ) {
                Snd_Play( 3 );
                shopTextTime = 90;
                Menu_ShowShopText( GUILDTEXT_KNOWN );
            } else {
                Snd_Play( 1 );
                shopMode = 3;
                Menu_ShowShopText( GUILDTEXT_EFFECT_ASK );
            }
        }
        if ( pad & 0x80000 ) {
            Snd_Play( 2 );
            shopMode--;
            Menu_ShowShopText( GUILDTEXT_TYPE );
        }
        break;

    case 3:
        if ( textBox.state == TEXTBOX_ENDED || textBox.state == TEXTBOX_DONE ) {
            Snd_Play( 24 );
            shopMode = 4;
            guildAskRect.x = 24;
            guildAskRect.y = 96;
            guildAskRect.w = 48;
            guildAskRect.h = 48;
            Menu_OpenPanel( &guildAskPanel, &guildAskRect, 0 );
            bindChoice = 0;
        }
        break;

    case 4:
        if ( guildAskPanel.state == PANEL_OPEN ) {
            if ( ( pad & 0x4000 ) && bindChoice == 1 ) {
                Snd_Play( 0 );
                bindChoice = 0;
            }
            if ( ( pad & 0x8000 ) && bindChoice == 0 ) {
                Snd_Play( 0 );
                bindChoice = 1;
            }
            if ( pad & 0x200000 ) {
                Snd_Play( 1 );
                Menu_ClosePanel( &guildAskPanel );
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 2 );
                bindChoice = 1;
                Menu_ClosePanel( &guildAskPanel );
            }
        }
        if ( Menu_IsPanelClosed( &guildAskPanel ) ) {
            if ( bindChoice == 1 ) {
                shopMode = 2;
                Menu_ShowBindSpell();
            } else {
                shopMode = 5;
                scriptBlock.vars[1].n = bindSpells[magicGuild][magicType][crestOne][crestTwo];
            }
        }
        break;
    }
}

/*
================
Menu_SpellListInput

The input of the spells to dissolve or rename: the cursor over the list, the pick (mode 5: the
spell in the script's variables 0 and 1) or back to the menu (mode 0). The help panel is redrawn
when the cursor moves
================
*/
void Menu_SpellListInput( s32 pad )
{
    menuWindow_t *win;
    s32 redraw;
    s32 n;      // RULE-EXCEPTION: R30, the cursor before the move, then the picked item id;
                // retail keeps both in $s0 (one pseudo), a second local moves the id to $v1
    s32 item;

    win = &shopListWin;
    redraw = 0;
    n = win->cursor[0];
    shopHelpEntry = -1;
    switch ( Menu_MoveCursor( win, menuListLen, 9, 2, 0 ) ) {
    case CURSOR_HELP:
        shopHelpEntry = win->cursor[0];
        if ( n != shopHelpEntry || Menu_IsPanelClosed( &guildAskPanel ) ) {
            redraw = 1;
        }
        break;
    case CURSOR_PICK:
        n = menuListIds[win->cursor[0]];
        if ( n != 0xFF ) {
            shopMode = 5;
            scriptBlock.vars[0].str = spellNames[n] + 1;
            scriptBlock.vars[1].n = n;
        }
        break;
    case CURSOR_CANCEL:
        shopMode = 0;
        Menu_ShowShopText( GUILDTEXT_MORE );
        break;
    }

    if ( shopHelpEntry >= 0 ) {
        if ( redraw ) {
            item = menuListIds[shopHelpEntry];
            if ( item != 0xFF ) {
                Menu_DrawText( spellHelp[item], 256, 500, 30, 0, textColour | 0x300 );
            }
            guildAskRect.x = 24;
            guildAskRect.y = 152;
            guildAskRect.w = 288;
            guildAskRect.h = 64;
            Menu_OpenPanel( &guildAskPanel, &guildAskRect, PANELF_NO_SHADOW | PANELF_INSTANT );
        }
    } else {
        Menu_ClosePanel( &guildAskPanel );
    }
}

/*
================
Menu_MagicGuildInput

The Magic Guild's input. Mode 0 is its menu: binding takes a Crest Graph, dissolving and renaming a
spell; modes 1..4 run the choice; after them the screen is left with the choice in scriptResult
(GUILD_*; GUILD_LEAVE when the menu is backed out of)
================
*/
void Menu_MagicGuildInput( s32 pad )
{
    s32 found;
    s32 i;

    if ( shopMode == 0 ) {
        if ( --shopTextTime < -1 ) {
            shopTextTime = -1;
        }
        if ( shopTextTime == 0 ) {
            Menu_ShowShopText( GUILDTEXT_MORE );
        }
        if ( shopMoneyPanel.state == PANEL_OPEN ) {
            if ( pad & 0x4000 ) {
                if ( --shopChoice < 0 ) {
                    shopChoice = 0;
                } else {
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x8000 ) {
                if ( ++shopChoice >= 3 ) {
                    shopChoice = 2;
                } else {
                    Snd_Play( 0 );
                }
            }
            if ( pad & 0x200000 ) {
                shopMode = 1;
                found = 0;
                switch ( shopChoice ) {
                case GUILD_BIND:
                    magicType = 0;
                    for ( i = 0; i < 256; i++ ) {
                        if ( gameState.items[i] == ITEM_CREST_GRAPH
                             && Game_CountItem( ITEM_CREST_GRAPH ) > 0 ) {
                            found = 1;
                            break;
                        }
                    }
                    if ( !found ) {
                        Snd_Play( 3 );
                        shopMode = 0;
                        shopTextTime = 180;
                        Menu_ShowShopText( GUILDTEXT_NO_GRAPH );
                    } else {
                        Snd_Play( 1 );
                        Menu_ShowShopText( GUILDTEXT_TYPE );
                    }
                    break;
                case GUILD_DISSOLVE:
                case GUILD_RENAME:
                    menuListLen = 0;
                    for ( i = 0; i < 64; i++ ) {
                        menuListIds[menuListLen] = gameState.spells[i];
                        menuListCounts[menuListLen] = i;
                        menuListLen++;
                        if ( gameState.spells[i] != 0xFF ) {
                            found++;
                        }
                    }
                    if ( !found ) {
                        Snd_Play( 3 );
                        shopMode = 0;
                    } else {
                        Snd_Play( 1 );
                        Menu_ShowShopText( shopChoice - GUILD_DISSOLVE + GUILDTEXT_DISSOLVE );
                    }
                    break;
                }
                if ( shopMode == 1 ) {
                    shopMode = 0;
                    shopTextTime = -1;
                    Menu_ClosePanel( &shopMoneyPanel );
                }
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 24 );
                Snd_Play( 2 );
                scriptResult = GUILD_LEAVE;
                Menu_ClosePanel( &shopMoneyPanel );
            }
        }
        if ( Menu_IsPanelClosed( &shopMoneyPanel ) ) {
            if ( scriptResult == 0 ) {
                shopMode = 1;
                Menu_DrawText( scriptBlock.texts[GUILDTEXT_BIND], 192, 500, 63, 0,
                               textColour | 0x300 );
            } else {
                Menu_LeaveScreen();
            }
        }
    } else if ( shopMode >= 1 && shopMode <= 4 ) {
        switch ( shopChoice ) {
        case GUILD_BIND:
            Menu_BindSpellInput( pad );
            break;
        case GUILD_DISSOLVE:
        case GUILD_RENAME:
            Menu_SpellListInput( pad );
            break;
        }
        if ( shopMode == 0 ) {
            Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, 0 );
            Menu_DrawText( scriptBlock.texts[GUILDTEXT_MENU], 192, 500, 22, 0, textColour | 0x300 );
        }
    } else {
        scriptResult = shopChoice;
        Menu_LeaveScreen();
    }
}

/* ===== The ammunition ===== */

/*
================
Menu_DrawReload

Draws the ammunition shop's Yes/No panel (mode 1) and the money (from mode 1 on)
================
*/
void Menu_DrawReload( u_long *ot, s32 arg1 )
{
    Menu_SetDrawTarget( ot, &shopEntryPanel );
    if ( shopMode == 1 ) {
        if ( shopEntryPanel.state == PANEL_OPEN ) {
            Menu_DrawSprt( 10, 10, 36, 12, 0, 244, 960, 271 );
            Menu_SetTPage( 192, 500 );
            Menu_DrawSprt( 10, 26, 36, 12, 0, 244, 960, 271 );
            Menu_SetTPage( 256, 500 );
            Menu_DrawCursor( 8, shopChoice * 16 | 10, 32, 12, 2 );
        }
        Menu_DrawPanel( &shopEntryPanel, ot, arg1, 0 );
    }

    Menu_SetDrawTarget( ot, &shopMoneyPanel );
    if ( shopMode > 0 ) {
        if ( shopMoneyPanel.state == PANEL_OPEN ) {
            textSpacing.advance = 8;
            Menu_Printf( 16, 10, textColour, 0, "%7ld", gameState.gella );
            Menu_SetTPage( 960, 256 );
            Menu_DrawSprt( 76, 13, 24, 8, 144, 32, 960, 263 );
            Menu_SetTPage( 896, 256 );
        }
        Menu_DrawPanel( &shopMoneyPanel, ot, arg1, 0 );
    }
}

// the text box's placement
RECT reloadTextRect = { 24, 152, 272, 64 };

/*
================
Menu_OpenReload

Opens the ammunition shop (MSCREEN_RELOAD): the price in the script's variable 0, 10 Gella for each
bullet the ARMs miss; at 0 ("Your ARM can't hold anymore ammo.") on to mode 3
================
*/
void Menu_OpenReload( void )
{
    s32 i;

    scriptBlock.vars[0].n = 0;
    for ( i = 0; i < 8; i++ ) {
        if ( gameState.arms[i].id != 0xFF ) {
            scriptBlock.vars[0].n += Game_GetArmBullets( i ) - gameState.arms[i].bullets;
        }
    }
    scriptBlock.vars[0].n *= 10;
    Menu_DrawText( scriptBlock.texts[RELOADTEXT_YES], 192, 500, 5, 0, textColour | 0x300 );
    Menu_DrawText( scriptBlock.texts[RELOADTEXT_NO], 256, 500, 5, 0, textColour | 0x300 );
    Menu_OpenPanel( &textBox.panel, &reloadTextRect, 0 );
    if ( scriptBlock.vars[0].n ) {
        shopMode = 0;
        Menu_ShowShopText( RELOADTEXT_ASK );
    } else {
        shopMode = 3;
        Menu_ShowShopText( RELOADTEXT_FULL );
        shopMoneyRect.x = 184;
        shopMoneyRect.y = 24;
        shopMoneyRect.w = 112;
        shopMoneyRect.h = 32;
        Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
    }
    Snd_Play( 24 );
}

/*
================
Menu_CloseReload

Closes the text box and the money panel of the ammunition shop
================
*/
void Menu_CloseReload( void )
{
    Menu_ClosePanel( &textBox.panel );
    Menu_CloseTextBox( &textBox );
    Menu_ClosePanel( &shopMoneyPanel );
}

/*
================
Menu_ReloadInput

The ammunition shop's input. Modes 0 and 1 ask Yes or No, mode 2 pays and fills the ARMs
(Game_UpdateArmBullets) if the money is there, mode 3 waits for the text and leaves
================
*/
void Menu_ReloadInput( s32 pad )
{
    s32 i;

    switch ( shopMode ) {
    case 0:
        if ( textBox.state == TEXTBOX_ENDED || textBox.state == TEXTBOX_DONE ) {
            Snd_Play( 24 );
            shopMode = 1;
            shopMoneyRect.x = 184;
            shopMoneyRect.y = 24;
            shopMoneyRect.w = 112;
            shopMoneyRect.h = 32;
            shopEntryRect.x = 24;
            shopEntryRect.y = 96;
            shopEntryRect.w = 48;
            shopEntryRect.h = 48;
            Menu_OpenPanel( &shopMoneyPanel, &shopMoneyRect, PANELF_INSTANT );
            Menu_OpenPanel( &shopEntryPanel, &shopEntryRect, 0 );
            shopChoice = 0;
        }
        break;

    case 1:
        if ( shopEntryPanel.state == PANEL_OPEN ) {
            if ( ( pad & 0x4000 ) && shopChoice == 1 ) {
                Snd_Play( 0 );
                shopChoice = 0;
            }
            if ( ( pad & 0x8000 ) && shopChoice == 0 ) {
                Snd_Play( 0 );
                shopChoice = 1;
            }
            if ( pad & 0x200000 ) {
                Snd_Play( 1 );
                Menu_ClosePanel( &shopEntryPanel );
            }
            if ( pad & 0x80000 ) {
                Snd_Play( 2 );
                shopChoice = 1;
                Menu_ClosePanel( &shopEntryPanel );
            }
        }
        if ( Menu_IsPanelClosed( &shopEntryPanel ) ) {
            shopMode = 2;
            if ( shopChoice == 1 ) {
                shopMode = 3;
                Menu_ShowShopText( RELOADTEXT_NO_AMMO );
            }
        }
        break;

    case 2:
        shopMode = 3;
        if ( gameState.gella - scriptBlock.vars[0].n >= 0 ) {
            for ( i = 0; i < 8; i++ ) {
                if ( gameState.arms[i].id != 0xFF ) {
                    Game_UpdateArmBullets( i );
                }
            }
            gameState.gella -= scriptBlock.vars[0].n;
            Menu_ShowShopText( RELOADTEXT_DONE );
        } else {
            Menu_ShowShopText( RELOADTEXT_NO_GELLA );
        }
        break;

    case 3:
        if ( textBox.state == TEXTBOX_DONE ) {
            Snd_Play( 25 );
            Menu_LeaveScreen();
        }
        break;
    }
}

/*
================
Menu_AddScreenPanel

Adds the panel screenPanel (Menu_InitScreens)
================
*/
void Menu_AddScreenPanel( void )
{
    Menu_AddPanel( &screenPanel, 0, &screenPanelRect, PANELF_INSTANT );
}
