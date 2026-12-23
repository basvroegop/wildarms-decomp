// game_state.h -- the game state gameState (party, characters, entries), the menu state and
// the message block
//
// Owner: open. These objects are .bss/.sbss commons in the unattributed rest of the bss, so no
// unit is proven to define them; the shared-headers lane keeps this header until one is. Units
// that only read them include it through main.h.

#ifndef MAIN_GAME_STATE_H
#define MAIN_GAME_STATE_H

#include "common.h"
#include <kernel.h>
#include "main/menu_window.h"
#include "main/mouse.h"

// defined in the unit headers, which main.h includes after this one; the lead block
// (mapIface_t) points at both
typedef struct fldActor_s fldActor_t;                   // fld_actor.h
typedef struct screenFade_t screenFade_t;             // gfx_fade.h

/* Move cur one step toward target, without passing it (invented names, R7): gfx_fade's
   Gfx_RunFades steps each colour component of its fades this way, and menu_sprite's
   Menu_StepSprites a sprite's brightness and size. The test on the assignment's value is what
   retail shows: with the assignment as a statement of its own, Gfx_RunFades loses 0x40 bytes of its
   (unused) stack temporaries and reaches the targets through the current values' addresses */
#define STEP_UP( cur, target, step ) \
    if ( ( cur ) < ( target ) ) { \
        if ( ( ( cur ) += ( step ) ) > ( target ) ) { \
            ( cur ) = ( target ); \
        } \
    }
#define STEP_DOWN( cur, target, step ) \
    if ( ( cur ) > ( target ) ) { \
        if ( ( ( cur ) -= ( step ) ) < ( target ) ) { \
            ( cur ) = ( target ); \
        } \
    }

// A view (0x4C bytes; invented names, R7): a rotation, translation and scale, and the GTE matrix
// built from them (RotMatrix, ScaleMatrix, TransMatrix: Gfx_SetView). The field's is fldView
// (fld_layer), which main hands to Gfx_SetView (sys_main) each frame; the battle records
// (btl_local.h: btlObj_t, btlLineSet_t, btlModel_t, btlAnimObj_t) start with or carry one, and
// fld_layer's Gfx_ResetView..Gfx_IsViewMoved work on any of them
typedef struct {
    s32     heading;                // rot.vz in 24 steps, 0..23 (4096 / 170; Gfx_SetView)
    SVECTOR rot;                    // RotMatrix's angles
    VECTOR  trans;                  // TransMatrix's offset; z is 0x200 at rest (Gfx_ResetView),
                                    // and Gfx_SetView subtracts viewZoom from it
    VECTOR  scale;                  // ScaleMatrix's factors, 0x1000 = 1.0
    MATRIX  matrix;                 // built from the three
} view_t;

// The field's screen in tiles (invented names, R7). The map is drawn as a grid of 16-pixel tiles;
// fld_script's Fld_SetViewSize sets the view to FLD_VIEW_COLS x FLD_VIEW_ROWS tiles, or to the
// large layout's FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE with worldMode bit 0x80, and keeps the
// size in pixels in viewW x viewH (gfx_screen.h). The layer drawing (Fld_DrawLayer) draws
// FLD_VIEW_COLS x FLD_VIEW_ROWS tiles, one more each way while the layer is between tiles, on a
// grid of FLD_GRID_COLS points a row; the world map wraps (FLD_WORLD_MASK)
#define FLD_TILE                16      // pixels per tile
#define FLD_VIEW_COLS           20
#define FLD_VIEW_ROWS           14
#define FLD_VIEW_COLS_LARGE     25
#define FLD_VIEW_ROWS_LARGE     20
#define FLD_GRID_COLS           22      // FLD_VIEW_COLS + 2: the grid points of a row
#define FLD_WORLD_MASK          0xFFF   // the world map is 0x1000 pixels each way and wraps: a
                                        // place or a distance on it is taken & FLD_WORLD_MASK

// One 8-byte tile of a layer's tile set (fldLayer_t.tiles, from resource 202; invented names,
// R7): where its image is in VRAM, as the POLY_FT4 members it is copied into (Fld_DrawLayer)
typedef struct {
    u8      u;
    u8      v;
    u16     clut;
    u16     tpage;
    u16     upper;                  // bits 0-11: the tile drawn over it (0: none); 0x1000: no
                                    // base tile; 0x6000: the upper tile's kind (0x2000 sorted by
                                    // depth in quadLists); 0x8000: semi-transparent
} fldTile_t;

/* The two 0x60-byte layers at fldLayers (D_801202E0 is element 1). The menu_optionpage page 5 test
   reads element 1 through the table (retail keeps &fldLayers[1] for the call). Two: the loops of
   Fld_InitLayers, Fld_InitLayerPrims and fld_player's Fld_ScrollView stop at 2, and 0x80120340 is a
   record of halfwords only (viewClip, game_state.h), never read as flags' word (invented names, R7)
   */
/* What a layer's grid points at: a flag word and the grid's points. A struct: Gfx_ResetView keeps
   its loop bound fldLayerCount in a register across the store, which GCC does only for a member
   store. 0xB08 bytes: Fld_InitLayerPrims steps layerGrids by that (invented names, R7) */
typedef struct {
    s32     dirty;                  // set to 1 by Gfx_ResetView and Fld_RedrawLayers;
                                    // Fld_ProjectLayer projects the points once after it is set
    SVECTOR pts[352];               // the layer grid's points, FLD_GRID_COLS a row (as many as
                                    // the grid has; Fld_ProjectLayer)
    u8      unk_B04[0x4];
} fldLayerGrid_t;

/* one of the four 0x50-byte bars of a fldBorder_t (invented names, R7) */
typedef struct {
    POLY_F4         poly[2];        // per frame buffer (Fld_InitLayers sets them up)
    SVECTOR         corners[4];     // Fld_SetLayerBorder sets their x and y
} fldBorderBar_t;

/* The two 400-byte records at layerBorders, one per layer (its border; Fld_InitLayers): four bars
   that Fld_SetLayerBorder lays round a rectangle, the top and bottom one and the two sides
   (invented names, R7) */
typedef struct {
    s16             count;          // 4, the bars
    s16             unk_2;          // 5
    fldBorderBar_t  bars[4];
    u8              unk_144[0x4C];
} fldBorder_t;

// The layer flags (invented names, R7). The redraw bits come in pairs, bit 0 for frame buffer 0
// and bit 1 for buffer 1: Fld_UpdateLayers draws a layer into buffer buf while one of
// LAYERF_DIRTY_BUF << buf is set and then clears them
#define LAYERF_DIRTY            0x00000003  // redraw in both frame buffers
#define LAYERF_DIRTY_BUF        0x00000015  // the three redraw bits of buffer 0 (<< buf)
#define LAYERF_DIRTY_ALL        0x0000003F  // all of them
#define LAYERF_MOVED            0x00000040  // the view was moved or turned (Gfx_IsViewMoved)
#define LAYERF_WINDOW_DIRTY_BUF 0x00004000  // redraw the fldWindows windows in buffer 0 (<< buf)
#define LAYERF_WINDOW_DIRTY     0x0000C000  // in both (Fld_RedrawWindows): a
                                            // bit per frame buffer
#define LAYERF_WINDOW0          0x00010000  // drawn in fldWindows window 0 instead of the screen
#define LAYERF_WINDOW1          0x00020000  // and in window 1
#define LAYERF_WINDOWS          0x00030000
#define LAYERF_FADE_OUT         0x20000000  // the brightness fades to 0, else up to 0x80
#define LAYERF_SHOWN            0x40000000  // Fld_ShowLayers sets and clears it
#define LAYERF_ACTIVE           0x80000000  // the map rectangle has this layer
#define LAYERF_DRAWN            ( LAYERF_ACTIVE | LAYERF_SHOWN )

// A map layer (0x60 bytes; invented names, R7): the tile map of resource -7 drawn over a tile set
// (resources 202, 203) on the view, scrolled to the party leader (Fld_PlaceLayer)
typedef struct {
    u32             flags;          // LAYERF_*
    view_t          *view;          // the view (Fld_LoadLayers: fldView)
    s16             cols;           // the map's size in tiles (resource -7's two halfwords);
    s16             rows;           // places wrap round it (Fld_UpdateLayers, Fld_GetQuarterAttr)
    s32             scrollX;        // the map pixel at the view's top left corner: the leader's
    s32             scrollY;        // place less half the view (Fld_PlaceLayer)
    u16             tileX;          // the scroll in tiles, x, y (Fld_UpdateLayers; Fld_DrawLayer,
    u16             tileY;          // Fld_DrawLayerGlow and Fld_DrawWorldLayer read them with
                                    // lhu)
    u16             fineX;          // and the pixels into the tile, 0..15 (Fld_ProjectLayer;
    u16             fineY;          // Fld_DrawLayer draws a column more while fineX is set)
    u16             tileCount;      // from resource 202: the tiles in the set, the row length of
                                    // attrs
    u8              bright;         // brightness: Fld_UpdateLayers fades it by 8 up to 0x80, or
                                    // down to 0 with LAYERF_FADE_OUT
    u8              unk_1F;
    u16             *cells;         // the map: a tile id per cell, rows x cols (resource -7 after
                                    // its two halfwords); bits 0-11 the tile, 0x1000 mirrored,
                                    // 0x7000 the kind (fld_ground's Fld_GetQuarterAttr)
    fldTile_t       *tiles;         // the tile set of resource 202, after its two halfwords
    u32             *attrs;         // resource 203: a word per tile and height level, tileCount
                                    // words a level (Fld_CopyTile); each quarter tile has a
                                    // 3-bit attribute at bits 20, 23, 26 and 29
                                    // (Fld_GetQuarterAttr)
    u8              unk_2C[0x8];
    fldBorder_t     *border;        // &layerBorders[the layer's index] (Fld_InitLayers)
    fldLayerGrid_t  *grid;
    DVECTOR         *gridXY;        // the screen points of grid's points (Fld_ProjectLayer,
                                    // Fld_DrawLayerGlow)
    s16             srcX;           // where the layer's tiles come from, from the view's place:
    s16             srcY;           // layer 1 draws the rectangle's second part (Fld_SetupLayer)
    s16             otPair;         // the rectangle's nibble for this layer, - 1: the layer goes
                                    // into ot[otPair * 2] and the one after (Fld_AddLayers)
    u8              unk_46[0x9];
    s8              parallax;       // the scroll shift against the rectangle's bounds: < 0 right
                                    // (slower), > 0 left (faster) (Fld_PlaceLayer)
    u8              unk_50;
    u8              unk_51;
    s16             wrapX;          // the tile column and row the layer repeats from (0: none;
    s16             wrapY;          // Fld_PlaceLayer, Fld_DrawLayer)
    s16             accX;           // the leader's moves in 16ths of a pixel, not yet scrolled
    s16             accY;           // by: a layer with a parallax scrolls by them shifted
                                    // (fld_player's Fld_ScrollView)
    s16             driftX;         // added to accX, accY each frame: the layer drifts
    s16             driftY;         // (from the rectangle's; Fld_PlaceLayer)
    u8              unk_5E[0x2];
} fldLayer_t;


// The menu state: the target of menuState (records mainMenuState for the main menu, battleMenuState
// for the battle menus; used by game_item, game_spell, menu_main, menu_party .. menu_status,
// btl_unit, btl_menu, btl_monsterwin .. btl_forcewin, btl_armhit, btl_fastdrawhit; type and member
// names invented, R7)
typedef struct {
    s16     icon;       // the ring's selected icon, kept while its window is open (btl_menu)
    s16     slot;       // party slot, indexes gameState.party
    s16     target;     // the party slot an item or spell is used on, -1 when backed out (the
                        // party windows of menu_party and btl_partywin set it), or the entry of
                        // btl_monsterwin's window
    s16     equipSlot;  // the slot picked in the equipment window, EQUIP_* (menu_equip)
    s16     itemId;     // the item list (the field's and the battle's item windows, menu_item and
    s16     itemTop;    // btl_memberwin): the item under the cursor, the first row shown and the
    s16     itemSlot;   // cursor's slot in gameState.items
    s16     skillId[3]; // per character id, its skill list ("ARMs", "Fast Draw", "Magic"; the
    s16     skillTop[3];    // skill windows of menu_skill and btl_memberwin): the entry under the
                            // cursor,
    s16     skillSlot[3];   // the first row shown and the cursor's slot
} menuState_t;

// An icon ring menu (invented names, R7): 8-byte records for the field menu (menu_main), the party
// menu (menu_party's Menu_RunPartyMenu) and the battle command rings (btl_menu); menuRing points at
// the current one. .sbss commons: each unit that reaches them through $gp defines them. Units
// compiled against loose fields of a record (decision N) hide its extern with a guard
// (BATTLE_MENU_RING_AS_FIELDS in btl_menu.h, MAIN_MENU_RING_/PARTY_MENU_RING_AS_FIELDS in
// menu_main.h)
typedef struct {
    u16 state;                  /* 0..2 in the field menu (Menu_RunMainMenu switches on it
                                   unsigned); btl_menu's rings have more */
    s16 icon;                   /* the selected icon, 0..5 */
    s16 blink;                  /* blink timer, 0..31; reset when icon changes */
    s16 sound;                  /* btl_menu: a sound id in the low byte, -1 for none */
} menuRing_t;

// The characters, by id: the order of the names in charNames ("Rudy", "Jack", "Cecilia"; a
// fourth, "Hanpan", has a name but no gameChar_t) and of the bits of itemDef_t.chars. Each one's
// skill list in gameState and its skill name in skillNames ("ARMs", "Fast Draw", "Magic") follow
// the same order (invented names, R7)
#define CHAR_RUDY               0
#define CHAR_JACK               1
#define CHAR_CECILIA            2

// The equipment slots of gameChar_t.equip (invented names, R7). An item fits slot s when its
// itemDef_t.slots has EQUIP_BIT( s ): the weapons have 0x10 (EQUIP_WEAPON), the vests, coats
// and robes 0x04, the bandannas, hats and ribbons 0x02, the Guardian runes ("Earth Rune" ..
// "Hope Rune", ITEM_FIRST_RUNE..ITEM_LAST_RUNE) 0x01; 0x08 holds the rest (rings, gems, shields,
// gloves, ...)
#define EQUIP_WEAPON            0
#define EQUIP_ACCESSORY         1
#define EQUIP_ARMOR             2
#define EQUIP_HEAD              3
#define EQUIP_RUNE              4
#define EQUIP_SLOTS             5
#define EQUIP_BIT( slot )       ( 0x10 >> ( slot ) )

// The nine stats (invented names, R7): the index of a character's stat members strength ..
// condition, of itemDef_t.stats, statTotals and a battle unit's baseStats and stats. The names
// follow the items' help lines ("Increase Strength 1 point.", .. "Increase Response 1 point."
// for the stat items' stats[0..3], "Increase luck one level." for stats[8]) and the battle's
// messages ("Defense power raised", "Magic resistance raised", "Parry rate raised"): the states
// that raise them (btl_unit's Btl_ApplyStateStats: UST_SHIELD, UST_PROTECT, UST_QUICK,
// UST_AIR_SCREEN) are the spells whose help lines say "Increase defense", "MGR", "response",
// "parry rate". The four derived stats start from the first four (Game_CalcStats: attack from
// strength, defence and resistance from half of vitality and sorcery, parry from a tenth of
// response)
#define STAT_STRENGTH           0
#define STAT_VITALITY           1       // a party unit's HP back a turn: 3 times it
                                        // (game_item, game_spell)
#define STAT_SORCERY            2       // times a spell's power (btl_unit)
#define STAT_RESPONSE           3       // the turn order (Btl_BuildOrder)
#define STAT_ATTACK             4       // twice it less the target's defence: the damage
#define STAT_DEFENCE            5
#define STAT_RESISTANCE         6       // MGR, taken off magic damage
#define STAT_PARRY              7       // the chance in 100 of parrying a blow, 0..99
#define STAT_LUCK               8       // 0..4, shown as conditionNames ("WORST" .. "BEST")
#define STAT_COUNT              9

// The 0x34-byte character records at gameState.chars, indexed by character id (0..2; type and
// member names invented, R7). A party battle unit's chr (btl_local.h) points at its
// character's: game_item's Game_Equip passes its record to Btl_SyncCharUnit, which finds the unit
// whose chr it is
typedef struct {
    u8      tool;       // the selected tool: an index into tools (menu_tools's tool window)
    u8      states;     // the ailments that last past a battle: bit 0x80 >> n for state n of
                        // UST_POISON .. UST_FLASH (btl_local.h), as shown by the eight state
                        // icons of the menus; in battle the first byte of the unit's stateBits
                        // (Btl_SetBit). 0x10 (UST_NULLIFY) locks the equipment and the Auto
                        // Battle plan (menu_equip, menu_status)
    s16     level;
    s16     hp;         // HP and MP, now and at most: game_item refills them a step at a time
    s16     maxHp;      // ("Recover HP/battle turn, step"), menu_party prints them "%4d/%4d"; in
    s16     mp;         // battle the unit's hp is kept in hp/maxHp and its mp in
    s16     maxMp;      // mp/maxMp (Btl_LoadHp..Btl_SaveMp)
    s16     strength;   // the stats STAT_STRENGTH .. STAT_LUCK, in that order (Game_CalcStats
    s16     vitality;   // reads them as an array). The first four rise by level
    s16     sorcery;    // (Game_RaiseLevelStats) and with the stat items (Game_UseStatItem),
    s16     response;   // which derive the next four from them
    s16     attack;
    s16     defence;
    s16     resistance;
    s16     parry;
    s16     condition;  // the luck, STAT_LUCK: 0..4, shown as conditionNames ("WORST" ..
                        // "BEST", the status window); moves by a random step each level
                        // (Game_RaiseLevelStats)
    s16     unk_1E;
    s32     exp;        // experience, at most 9999999 (Game_AddExp); a level starts at its
                        // charLevel_t.exp
    s16     equip[EQUIP_SLOTS]; // per slot (EQUIP_*): item id, < 0 for none. [0] negative:
                        // Btl_PartyAttack takes its second table (btl_party); [1]: its
                        // itemDef_t.abilities goes to the battle unit (Btl_LoadAccessoryAbilities);
                        // [4] the Guardian rune (btl_auto_cecilia, btl_auto test ITEM_LIFE_RUNE ..)
    u8      autoBattle; // the Auto Battle plan, 0..5: autoBattleNames[id * 6 + plan] ("Manual",
                        // "All Out", ..); 1..5 select the btl_auto_rudy, btl_auto_jack or
                        // btl_auto_cecilia handler
    u8      tools[4];   // the character's four tools, toolNames ids ("Bombs", .. "Wand"),
                        // 0xFF = none (menu_tools, fld_player)
    u8      unk_33;
} gameChar_t;

// the tools (toolNames ids; four per character, the owner is id / 4): gameChar_t.tools and the
// kind of the player's action (fldPlayer_t.act, Fld_RunTool; its sound is the id + 10)
enum {
    TOOL_BOMBS,
    TOOL_RADAR,
    TOOL_SKATES,
    TOOL_P_GLOVE,
    TOOL_HANPAN,
    TOOL_LIGHTER,
    TOOL_GRAPPLE,
    TOOL_GUITAR,
    TOOL_TEAR,
    TOOL_WATCH,
    TOOL_VASE,
    TOOL_WAND
};

// Record passed to Menu_CalcBuyStats (menu_shop) and Game_GetEquipStat (game_item; invented name,
// R7): the stats and the equipment of a character. Its offsets are those of gameChar_t; whether it
// is one is open
typedef struct {
    u8  unk_0[0xC];
    s16 stats[9];       // STAT_*
    u8  unk_1E[6];
    s16 equip[5];       // item ids by EQUIP_* slot, -1 empty
} charEquip_t;

// the skill lists of the characters in the game state (invented names, R7)
// Rudy's ARMs, gameState.arms: 6-byte records (menu_shop: the ARM shop; Game_GetArmAttack ..
// Game_UpdateArmBullets read them)
typedef struct {
    u8      id;             // ARM id, indexes armDefs and armNames; 0xFF = empty
    u8      levels[3];      // upgrade level per stat, 0..7: attack, hit, bullets
                            // (Game_GetArmAttack, Game_GetArmHit, Game_GetArmBullets;
                            // Menu_ArmUpgradeInput raises them)
    u16     bullets;        // the bullets left, refilled to Game_GetArmBullets
                            // (Game_UpdateArmBullets; "Remaining bullets")
} armSlot_t;

// Jack's Fast Draws, gameState.fastDraws: 2-byte records; every retail user reads both bytes
// with lbu (menu_list, game_item, fld_expr, btl_unit, btl_party, btl_auto, btl_fastdrawhit)
typedef struct {
    u8      id;             // the low four bits are its kind, the fastDrawDefs record (btl_auto);
                            // 0xFF = empty
    u8      cost;           // cost, against the character's mp (Btl_FindAutoFastDraw);
                            // fastDrawDef_t.cost
} fastDrawSlot_t;

// The party: character id per slot (gameState.party, partyList, btl_menu's savedParty). Copied
// as one 12-byte object (Btl_FormationWinUpdate, Btl_CloseMenu, Btl_CopyPartyList), so a struct
// (invented names, R7)
typedef struct {
    s32     ids[3];
} gameParty_t;

/* one entry of an animation's table (invented names, R7) */
typedef struct {
    u16     count;                  // frames
    u16     first;                  // its first frame in section 1 (Fld_SetActorAnim)
} fldAnimEntry_t;

/* one frame of an animation, a 4-byte record of section 1 (invented names, R7) */
typedef struct {
    u16     hold;                   // copied to fldAnim_t.hold (Fld_SetActorAnim)
    u16     part;                   // its record in section 2 (Fld_PickLeaderAnim)
} fldAnimFrame_t;

/* one 4-byte record of section 2 of an animation (invented names, R7) */
typedef struct {
    u16     firstCell;
    u16     cell;                   // its cell in section 3 (Fld_PickLeaderAnim)
} fldAnimPart_t;

/* one 0x1A-byte cell of section 3 of an animation: a quad of the sprite sheet (invented names,
   R7) */
typedef struct {
    u8      u;                      // x in the sheet: / 24 the column (Fld_PickLeaderAnim); the u
    u8      v;                      // bits 5..7: the row; the v
    u16     clut;                   // the clut (Fld_RunAnim)
    u8      w;                      // width and height in the sheet
    u8      h;
    u16     tpage;                  // the tpage
    DVECTOR corners[4];             // the quad's corners around the anchor
    u8      flags;                  // 2 semi-transparent
    u8      hidden;
} fldAnimCell_t;

/* An animation (invented names, R7): Fld_InitAnim (fld_anim) sets it up from a resource of four
   sections, Fld_RunAnim steps it and queues its cell as quads; fld_actor's actors hold one at
   +0xC, the player record fldPlayer at +0x28 */
typedef struct {
    fldAnimEntry_t  *entries;       // section 0: the animation table
    fldAnimFrame_t  *frames;        // section 1
    fldAnimPart_t   *parts;         // section 2
    fldAnimCell_t   *cells;         // section 3
    s16     resId;                  // the resource id
    s16     baseEntry;              // the base entry (Fld_SetActorAnim: id % 100)
    s16     entry;                  // the entry of entries playing
    u16     flags;                  // bit 0 the direction (Fld_FaceActor), 0x2 drawn through the
                                    // GTE while the view moves, 0x4 in waving strips, 0x200
                                    // before the whole map (but behind the windows), 0x400
                                    // behind it (Fld_RunAnim, the map programs), 0x1000
                                    // (fld_program clears it), 0x2000 set up and in view
                                    // (Fld_UpdateActors), 0x4000 / 0x8000 drawn again in
                                    // fldWindows window 0 / 1 (Fld_RunAnim)
    u16     hold;                   // frames left of the frame; 0x8000: stopped
    s16     frame;                  // the frame of the entry
    u8      loops;                  // counted down at each stop; Fld_RunAnim returns 1 at 0
    u8      depth;                  // its quadLists record, depth / 2 (odd: 0x200 deeper)
    u8      r;                      // colour r, g, b (0x80 by default, Fld_StartActorFall)
    u8      g;
    u8      b;
    s8      wave;                   // 1, -3 (fld_player's Fld_StartEscape..Fld_StepStrips): flag
                                    // 0x4's strips are rows (>= 0) or columns, |wave| pixels each;
                                    // Fld_RunAnim reads it signed
    s16     waveLevel;
    s16     waveMax;
    SVECTOR pos;                    // vx, vy: where it is drawn, from the screen's centre
                                    // (Fld_PlaceAnim: the place less the scroll and half the view,
                                    // scaled; Gfx_AddDrawArea; Fld_ScrPlaceTextBox;
                                    // Fld_ScrollView); vz copied with them
                                    // (Fld_DrawActors); cdstg041's Map_StepSinkers passes the
                                    // whole vector by value
    u8      unk_2E[0x2];
} fldAnim_t;

// The flags of an actor's body, fldBody_t.flags (invented names, R7)
#define BODYF_IN_VIEW           0x00000001  // on the screen (Fld_UpdateActors); the leader's: shown
#define BODYF_SHOWN             0x00000002  // there at all: updated, drawn and touched
#define BODYF_SOLID             0x00000004  // the leader's: the ground and the walls stop it
#define BODYF_CARRIED           0x00000008  // on the leader's head (Fld_StepLift)
#define BODYF_FADE_OUT_BLEND    0x00000010  // Fld_SetTint's fades: out and in, drawn
#define BODYF_FADE_IN_BLEND     0x00000020  // semi-transparent
#define BODYF_SCALED            0x00000040  // drawn with its own scale
#define BODYF_FALLING           0x00000080  // falling down a hole
#define BODYF_SCRIPTED          0x00000100  // a script moves it (Fld_ActorMoves)
#define BODYF_FADE_IN           0x00000200  // Fld_SetTint's fades, drawn opaque
#define BODYF_FADE_OUT          0x00000400
#define BODYF_TINTED            0x00000800  // keeps the colour Fld_SetTint gave it
#define BODYF_TO_TARGET         0x00001000  // with BODYF_SCRIPTED: on its way to moveTarget
#define BODYF_PASSES_LEADER     0x00002000  // the leader does not stop it until they are apart
#define BODYF_IN_WINDOW0        0x00010000  // in the fldWindows window 0 or 1
#define BODYF_IN_WINDOW1        0x00020000
#define BODYF_HAS_WINDOW0       0x00040000  // window 0 or 1 is centred on it
#define BODYF_HAS_WINDOW1       0x00080000
#define BODYF_TESTED            0x10000000  // Fld_MoveAgainstActors has had it this frame
#define BODYF_LEAVING_AREA      0x20000000  // in a placed area that goes away
#define BODYF_UNDER_AREA        0x40000000  // hidden: an area is placed over it (ACTF_AREA_HIDES)
#define BODYF_IN_AREA           0x80000000  // moved with an area to where it is placed
#define BODYF_DRAWN             ( BODYF_IN_VIEW | BODYF_IN_WINDOW0 | BODYF_IN_WINDOW1 )
#define BODYF_NO_TOUCH          ( BODYF_CARRIED | BODYF_FALLING | BODYF_SCRIPTED \
                                  | BODYF_LEAVING_AREA | BODYF_UNDER_AREA )

// An actor's body (fld_actor's actors at +0x3C, the character records at gameState.places at +0;
// invented names, R7): its place in the world, in pixels (16 to a tile; x and z on the ground, y
// the height) and its extent. One record: the collision test Fld_FindHitActor takes it by address
// and compares it with each actor's, and Fld_SetTint / Fld_IsTintDone (fld_player) take it with the
// animation
typedef struct {
    s32     flags;          // BODYF_*
    s32     x;
    s32     z;
    s32     y;              // the height, up < 0 (fld_effect's Fld_StartOrbit starts it at -0x300);
                            // drawn y >> 5 above the place (Fld_EffectOrbit)
    s32     fracX;          // the parts of a step below a pixel, in 4096ths (Fld_MoveActor)
    s32     fracZ;
    s16     centreX;        // offsets of the extent's centre (Fld_FindHitActor)
    s16     centreZ;
    s16     width;          // the extent's width and depth
    s16     depth;
    s16     dir;            // direction, 0..23
    s16     facing;         // the facing the animation shows (Fld_FaceActor)
    s16     speed;          // per frame, in 256ths of a pixel (Fld_MoveActor)
    s16     layer;          // the layer; / 2 the fldLayers record, % 2 the height level of its
                            // attrs: actors on other layers do not collide
} fldBody_t;

// The 0x30-byte records at gameState.places, by character id (invented names, R7): where the
// character stands. leader points at the party leader's (Game_InitNewGame, Fld_Init form
// &places[party.ids[0]]), so the records and leader's target are one type; its first 0x28 bytes are
// read as an actor's body (the extent at centreX..depth, the layer). Fld_PlaceActors (fld_actor)
// places its actor there, Fld_SetLeader (fld_player) copies body.x, body.z and body.dir / 3 to
// D_80134248..D_80134250, fld_script sets them
typedef struct {
    fldBody_t       body;
    s16             touched;        // 1 + the actor touched (Fld_GrabActor), 0 for none
    s16             lastTouched;    // the one before it whose script it started
    s32             touchedFlags;   // the touched actor's flags, ACTF_* (Fld_TouchActors)
} fldPlace_t;

// The party leader's sprite scale in fldLeaderMove.scale (invented names, R7): Fld_RunFrame
// draws the leader with x and y as its view's scale while the leader has flag 0x40 (Fld_Init
// sets both to 0x1000, 0xC00 on a world map); the script sets them and their speeds
// (Fld_ScrMoveActor, Fld_SetPartyScale), Fld_StepPartyScale moves them. A struct:
// Fld_SetPartyScale sets it through a pointer to it
typedef struct {
    s16     speedX;         // added to x, y per frame, times frameStep (Fld_StepPartyScale)
    s16     speedY;
    s32     x;              // not below 0
    s32     y;
} fldScale_t;

// The 0x20-byte record fldLeaderMove, the target of gameState.leaderMove (Fld_Init points it
// there; invented names, R7): the byte script that moves the party leader (Fld_ScrMoves gives it
// one, Fld_StepLeaderScript steps it) and the leader's sprite scales
typedef struct {
    u8                  *script;    // a byte script: its start (0xFE loops back to it)
    u8                  *step;      // the step Fld_StepLeaderScript is on
    s16                 frames;     // frames left in the current step (Fld_StepLeaderScript)
    u8                  unk_A[0x2];
    fldScale_t          scale;      // the scale while the leader has flag 0x40
    s16                 fallBehind;  // not 0: the fall's other sprite entry (0x1FA, not 0x1F8;
                                    // Fld_RunFrame), set on ground kind 3 (Fld_PickLeaderAnim)
    s16                 fallScaleX; // the scale while the leader falls (flag 0x80): 0x1000 = 1
    s16                 fallScaleY; // (Fld_Init, Fld_EndFall), shrinking (Fld_StepFall)
    u8                  unk_1E[0x2];
} fldLeaderMove_t;

// one of the eight 0xC-byte records at fldPlayer_t.mode.chars (stepped by sys_meter's
// Fld_DrawModeChars; invented names, R7)
typedef struct {
    char    text[2];        // a one-character text: the character and its NUL (Fld_InitModeChar
                            // sets it, Fld_DrawModeChars prints it)
    s16     wait;           // frames to wait, < 0 off
    s16     rise;
    s16     riseSpeed;      // frames left of rise's step
    s16     sway;
    s16     swaySpeed;
} fldPlayerChar_t;

// the dash in fldPlayer_t.dash (invented names, R7). A struct: Fld_StepDash reaches all
// four halfwords through a pointer to it
typedef struct {
    s16     state;          // 0 off, 1 building up, 2 slowing down
    s16     stage;          // its stage: 1 started, 2 or 3 running at speed
    s16     speed;          // its speed, up to dashMaxSpeed
    s16     dir;            // the direction it runs in
} fldDash_t;

// the actor the player carries, fldPlayer_t.lift (invented names, R7). A struct:
// Fld_StepLift reaches it through a pointer to it
typedef struct {
    s16     actor;          // the actor's id + 1 (Fld_GrabActor), negated once grabbed
    s16     state;          // its state, 1..6 (Fld_StepLift)
    s16     timer;          // frames of the state
    s16     unk_6;
    s32     dx;             // x and z distance from the leader
    s32     dz;
    s32     height;         // its height, up to 23
} fldLift_t;

// the knock-back in fldPlayer_t.knock (invented names, R7). A struct: Fld_KnockBack reads
// its state through a pointer to it
typedef struct {
    s16     state;          // 1 or -1 while it starts, then 2 or -2 (Fld_StepKnock)
    s16     prevDir;        // the player's direction before it, restored by Fld_EndKnock
    s32     speed;          // its speed, by 2 a frame
} fldKnock_t;

// the record at fldPlayer_t.mode (invented names, R7): the mode and the eight one-character records
// it runs. fld_player's Fld_SetMode and sys_meter's Fld_DrawModeChars keep a pointer to +0x7E and
// reach both from it. menu_main and fld_encounter test drop and this state together for 0, which
// GCC merges into one word compare
typedef struct {
    s16                 state;      // the mode: 3 runs the records (Fld_SetMode, Fld_ClearMode)
    fldPlayerChar_t     chars[8];
} fldPlayerMode_t;

// the action the player record runs at fldPlayer_t.act (invented names, R7): started by
// Fld_StartTool, stepped by Fld_RunTool, which reaches both halves through a pointer to it
typedef struct {
    s16     state;          // its state: 0 none, 1 starting; -1, -2 running; 2, 3 ending
    s16     kind;           // its kind, 0..11 (Fld_RunTool switches on it; 2 and 6 hold the
                            // player, 9 holds the script starts)
} fldAct_t;

// The 0x150-byte player record fldPlayer, the target of gameState.player (Fld_Init points it there;
// it ends at sys_meter's meterPrims; invented names, R7): the party leader's state on the field
// besides its place (gameState.leader). Menu_IsPlayerFree and Menu_RunMainMenu test lift to act
typedef struct {
    s16                 dir;        // direction, 0..23 (Fld_StepFall)
    s16                 prevDir;
    s32                 stepX;      // the step x and z of the frame (Fld_StepEncounters)
    s32                 stepZ;
    s16                 tileX;      // x and z in tiles: leader's x, z / 16
    s16                 tileZ;      // (Fld_Init)
    s16                 effects;
    s16                 vehicle;    // 1 + the actor the party rides, 0 on foot; negated while it
                                    // flies (Fld_PickLeaderAnim, fld_player's Fld_StepInput)
    s32                 ground;
    s32                 attr;       // the attribute word of the tile it stands on
                                    // (Fld_ReadTileAhead)
    s32                 prevAttr;   // and the one before it (Fld_ReadTileAhead)
    s32                 tile;       // the tile it stands on (Fld_RunPlayer)
    fldLayer_t          *layer;     // the layer of the map it walks on (Fld_PlaceLayer,
                                    // Fld_StepTileAnims): the one the camera follows
    fldAnim_t           anim;
    fldDash_t           dash;
    fldLift_t           lift;
    fldKnock_t          knock;
    s16                 drop;       // Fld_StepLeaderScript
    fldPlayerMode_t     mode;
    s16                 jump;       // the jump (Fld_StepJump)
    s16                 jumpCount;
    s32                 jumpSpeed;
    s16                 bounce;     // the bounce (Fld_StepBounce)
    s16                 bounceCount;
    s32                 bounceSpeed;
    s16                 spellTime;  // frames left of Invisible or the curse, 1800 at the start
                                    // (Fld_StepInvisible, Fld_StepCurse, Fld_EffectOrbit)
    s16                 escape;     // the spell Escape in five states, 0 for none (Fld_StepEscape)
    s16                 invisible;  // the spell Invisible: 0 none, 1 fading out, 2 active, 3
                                    // fading in (Fld_StepInvisible)
    s16                 curse;      // the curse: 1 starting, 2 active; negative from a party
                                    // member's state 0x2 (Fld_StartCurse, Fld_StepCurse)
    s16                 strips;     // the strips of the sprite, 0 for none (Fld_StepStrips)
    u8                  unk_FA[0x2];
    view_t              view;       // a copy of the layer's view (Fld_RunFrame)
    s16                 hurtTime;
    fldAct_t            act;
    s16                 vehicleKind; // which of the three vehicles (gameState.vehicles), while
                                     // vehicle is set
} fldPlayer_t;

// A party slot's Force record (4 bytes; type and member names invented, R7): gameState.forces,
// by party slot (used by btl_unit, btl_forcewin, btl_auto .. btl_auto_cecilia)
typedef struct {
    u8  known;                  /* the Force commands learned: bit n - 1 for command n (forceNames;
                                   btl_forcewin shows "?????" for the others) */
    u8  gauge;                  /* the Force gauge between battles: a battle unit's gauge starts
                                   from it (Btl_UpdateGauge, GAUGE_LOAD); Game_InitForces (btl_unit)
                                   sets both bytes */
    u8  unk_2[0x2];
} forceRecord_t;

// A vehicle (invented names, R7): the three 0xC-byte records at gameState.vehicles
// (= D_80134218), indexed by the player's vehicleKind, which is the vehicle actor's definition
// altAnim (Fld_ScrVehicle). On a world map Fld_PlaceActors places the vehicle actor of each placed
// one (Fld_PlaceVehicle); getting off stores the actor's place back (fld_player)
typedef struct {
    u8      placed;         // the script's state (Fld_ScrVehicle); not 0: on the world map
    u8      maxLevel;       // vehicle 1's highest flight level (flightLevel, fld_player)
    s16     dir;
    s32     x;
    s32     z;
} gameVehicle_t;

// The game state at gameState (type and member names invented, R7). Its members are reached only as
// members (R2): the symbols D_80133DE0, D_80133DEC, D_80133EBC.., D_80133F4C, D_8013404C,
// D_801341E0, D_801341E8, D_801341EC, D_801341F8, D_80134208, D_8013420C, D_80134212 and
// D_80134218.. that the asm still uses are addresses inside it. Member addressing is also what
// retail shows: menu_party's frames need it (the separate D_80133DE0 spelling leaves GCC one stack
// slot short), and btl_main/btl_memberwin reach party and formation from one base
typedef struct {
    s32                 playTime;       // in frames: counted up by the VSync callback
                                        // (Sys_VSyncCallback), up to 0x14996FE (just under
                                        // 100 hours at 60 Hz)
    s16                 unk_4;          // cleared for a new game (Game_InitNewGame, sh)
    s16                 map;            // the map the party is on (invented name, R7): fld_load
                                        // seeks its block of the map file, 0 is the world map
                                        // (Fld_RunPlayer's music); Fld_SetMap and Fld_SetLeader set
                                        // it, menu_optionpage page 9's cursor starts on it,
                                        // btl_state sets it
    gameParty_t         party;          // the party (= D_80133DE0)
    gameChar_t          chars[3];       // per character id (= D_80133DEC)
    u8                  unk_B0[0x34];
    fldPlace_t          places[3];      // per character id (= D_80133EBC)
    u8                  items[0x100];   // the inventory: item id per slot, 0xFF = empty; the
                                        // ids of itemDefs, itemNames and itemHelp
                                        // (Game_FindItemSlot; = D_80133F4C)
    u8                  itemCounts[0x100]; // how many of items[slot] (Game_CountItem;
                                        // = D_8013404C)
    armSlot_t           arms[8];        // CHAR_RUDY's ARMs
    fastDrawSlot_t      fastDraws[16];  // CHAR_JACK's Fast Draws
    u8                  spells[64];     // CHAR_CECILIA's spells: spell ids (spellDefs),
                                        // 0xFF = empty (Game_KnowsSpell)
    s32                 gella;          // the money ("Gella"): menu_shop pays and charges it,
                                        // capped at 9999999
    fldPlace_t          *leader;        // the party leader's places record (= D_801341E0)
    fldLeaderMove_t     *leaderMove;    // fldLeaderMove (= D_801341E4)
    fldPlayer_t         *player;        // the player record fldPlayer (= D_801341E8)
    forceRecord_t       forces[3];      // per party slot (= D_801341EC; btl_auto reads [2] as
                                        // D_801341F4)
    s32                 formation[3];   // the party's character ids in their battle order ("Unit:
                                        // Change unit formation.", Btl_FormationWinUpdate; btl_main
                                        // builds partyList from it) (= D_801341F8)
    u32                 rounds;         // the battle rounds fought, up to 9999 (btl_main's
                                        // Btl_CountRounds; invented names, R7) (= D_80134204)
    u16                 escapes;        // the battles run from (btl_state's Btl_StateInput), up to
                                        // 9999 (= D_80134208)
    u16                 battles;        // the battles fought, up to 0xFFFF (Btl_Start)
                                        // (= D_8013420A)
    s16                 charMaps[3];    // per character id: the map the character is on
                                        // (charStarts; Fld_SetLeader changes to the new
                                        // leader's; menu_tools shows its placeNames entry; invented
                                        // name, R7; = D_8013420C)
    s16                 partyRoles[3];  // per character id: 0 on their own, 1 in the party,
                                        // 2 its leader (Fld_SetLeader, Fld_PlaceActors;
                                        // = D_80134212; invented name, R7)
    gameVehicle_t       vehicles[3];    // (= D_80134218)
    s32                 entranceX;      // where the Escape spell puts the party ("Warp to
    s32                 entranceZ;      // dungeon entrance"; Fld_StepEscape): x, z and
    s32                 entranceDir;    // direction / 3, set by a script (Fld_ScrSetEntrance;
                                        // = D_8013423C..D_80134244; invented names, R7)
    s32                 partyX;         // where the party starts on the map to load: x, z and
    s32                 partyZ;         // direction / 3 (Fld_SetLeader, Fld_StartMap; invented
    s32                 partyDir;       // names, R7; = D_80134248..D_80134250). Members:
                                        // retail loads places[id] after each store to them, as
                                        // GCC does only for a member of the same object
} gameState_t;

// The screen (invented names, R7): Gfx_InitScreen (gfx_screen) sets the frame buffers to SCREEN_W x
// SCREEN_H (gameSettings.screenW, screenH). The GTE's screen centre is SCREEN_CENTRE_X,
// SCREEN_CENTRE_Y, moved by the settings' screen offset (Gfx_SetScreenOffset), and the sprite
// placement of fld_anim (Fld_PlaceQuad, Fld_PlaceLine) puts a place (0, 0) there too. Y 120 is the
// centre of 240 lines, not of SCREEN_H
#define SCREEN_W                320
#define SCREEN_H                232
#define SCREEN_CENTRE_X         160
#define SCREEN_CENTRE_Y         120

// The settings block at 0x80134268 (the menu_optionpage menu pages edit it; used by gfx_screen,
// fld_load, sys_pad, fld_layer, fld_anim, gfx_fade, menu_text .. menu_prim, menu_optionpage,
// btl_main, ...; invented names, R7). Its start is not known: 0x80134250 is also referenced. The
// options list of the main menu (optionEntries: "Controller", "MVS", "Sound", "Screen Svr",
// "Cursor", "Screen", ...) opens page n of Menu_OptionPageWindow for its entry n; each member below
// is named by the labels its page shows (the tables after optionHelp)
typedef struct {
    u8  soundMode;                  // page 2, "Sound": SOUND_STEREO or SOUND_MONO (soundLabels),
                                    // passed to Snd_SetMono
    u8  battleView;                 // page 1, "MVS" (Motion View System): MVS_* (mvsLabels); the
                                    // battle camera (btl_camera: MVS_SIDE and up take the presets)
    u8  cursorMemory;               // page 4, "Return"/"Memory" (cursorLabels): not 0, the menus
                                    // keep their cursor slot (menu_main, btl_menu)
    u8  screenSaver;                // page 3, "OFF"/"ON" (saverLabels): sys_main counts saverIdle
                                    // up to saverDelay only when it is on
    u8  saverMinutes;               // page 3, "Time" "%2d:%02d": saverDelay / 3600 (frames) and
    u8  saverSeconds;               // saverDelay % 3600 / 60; 5:00 for a new game (Gfx_InitScreen)
    s16 cmdCursorFixed;             // page 4, "Battle Command": "Neutral" (0) or "Fixed" (1,
                                    // cmdCursorLabels); btl_menu picks the ring icon by it
    s16 screenX;                    // the screen offset: -32..32 on page 5; every screen
    s16 screenY;                    // position is moved by it (Gfx_SetScreenOffset, func_8002A6F4)
    s16 screenW;                    // the frame buffers' size, SCREEN_W x SCREEN_H
    s16 screenH;                    // (Gfx_InitScreen); buffer 1 is screenH lines down
} gameSettings_t;

// gameSettings.soundMode: the labels "Stereo", "Mono" of the Sound page (invented names, R7)
#define SOUND_STEREO            0
#define SOUND_MONO              1

// gameSettings.battleView: the rows of the MVS page, "Motion View", "Quarter View", "Side View",
// "Front View" (mvsLabels; a fifth label, "Top View", is not shown). Invented names, R7
#define MVS_MOTION              0
#define MVS_QUARTER             1
#define MVS_SIDE                2
#define MVS_FRONT               3

// one script variable of scriptBlock: a number, or a pointer the script or the menus put there
// (invented name, R7)
typedef union {
    s32     n;
    char    *str;           // a message argument string
    u8      *text;          // a text line (Menu_DrawTextLines)
} scriptVar_t;

// The script variables scriptBlock, 0x200 bytes: 128 words. A script reads and writes any of them
// by number (Fld_ExprVar), Game_RestoreSave copies them all from the save data and Fld_StartMap
// clears them for a new game. The first 20 are the scripts' own, the next 29 the current map's;
// from 49 on a variable keeps its meaning from map to map. Modelled as one object: stores to it
// are ordered like struct member stores in retail (invented names, R7; the use of the variables
// follows from the scripts of all 127 maps, reports/mapdata.md)
typedef struct {
    scriptVar_t     vars[20];       // a negative operand v is variable v + 20 (Fld_ExprVar).
                                    // [0..9] are the message arguments (Menu_RunTextCode reads
                                    // digit n as [n]: Menu_OpenReload stores a price,
                                    // Menu_SpellListInput an item name and number); [10], [11]
                                    // the two text lines Menu_DrawTextLines draws at rows 3, 4;
                                    // [13] a gameState.items entry (Menu_UseItem); [18] an actor
                                    // kind the map programs look for (cdstg016); [19] tested
                                    // by Game_GetCharLook
    s32             mapVars[10];    // variables 20 to 29: the current map's own, for its scripts
                                    // and its program. No map reads one it does not set itself,
                                    // and one number is a switch, a counter, a speed or an actor
                                    // kind from map to map: the functions that read one say what
                                    // it holds there
    s32             mapVars30[19];  // variables 30 to 48: the same, an array of its own, because
                                    // retail indexes it from here (cdstg027's Map_StepPlaceFall:
                                    // mapVars[10 + idx] gives other code)
    s32             arrival;        // how the party arrives: set by the map it leaves, just before
                                    // the world map is loaded; the world map's first script puts
                                    // the leader and the vehicle in place by it and clears it
    s32             entrance;       // which of a map's two entrances the party takes (0, 1): set by
                                    // the world map; the map's first script chooses the place for
                                    // Fld_ScrSetEntrance by it and clears it
    s32             commonScript;   // the number of the script Fld_StartCommonScript started
    s32             scene;          // the scene maps 74, 78 and 127 play: set by the map before,
                                    // read and cleared by their first script
    s32             walkOnly;       // not 0: the leader wears look 4, CH_H.BIN (Sys_LoadChBin),
                                    // and the main and party menus, the tools, the dash buttons,
                                    // the random encounters and the states' steps are off
    s32             battleScript;   // the map's script runs during a battle (Fld_RunScript): set
                                    // to 1 by Btl_StateMonstersAppear and Btl_StateEventEnd,
                                    // which wait until the script sets it to 0
    char            *texts[20];     // the texts the map's script gives a shop screen (menu_shop.h;
                                    // Menu_ShowShopText); at most 20 entries, since menuChar
                                    // holds a number
    s32             menuChar;       // the character id picked in the party menu
                                    // (Menu_RunPartyMenu)
    s32             bestTimes[5];   // "Best 5 Runners!!": frames, in rank order
                                    // (Menu_DrawBestRunners; cdstg005 enters a new one)
} scriptBlock_t;

// The same block as sys_res and btl_monster saw it, larger (decision R in AGENTS.md): retail
// reaches wonMap and monstersBeaten from one register holding their address, which GCC 2.7 does
// only for a member of an object that is not small data, and EU's code (cdk) adds +0x194 to the
// address of scriptBlock (Btl_MonsterBeaten). Those units define SCRIPT_BLOCK_AS_EXT and declare it
// themselves; the rest sees variables 100 to 106 as loose words: wonMap (btl_state.h),
// monstersBeaten (btl_monster.h), returnArea (fld_player.h; Fld_ScrReturn), showGella
// (menu_window.h), encounterSound, timerSound (fld_script.h) and breakScriptForced (fld_effect.h)
typedef struct {
    scriptBlock_t   block;
    u8              unk_144[0x4C];
    s32             wonMap;         // btl_state's wonMap (sys_res)
    s32             monstersBeaten; // btl_monster's monstersBeaten: counted by Btl_MonsterBeaten
} scriptBlockExt_t;

// one axis of the screen shake in viewMotion (invented names, R7): an index into the shake
// offsets that Fld_StepViewMotion counts down and restarts. A union: Fld_StepViewMotion tests both
// halves as one word for 0 and reads and writes them as halfwords
typedef union {
    struct {
        s16 step;           // indexes the offsets (shakeOffsets), counted down to 0
        s16 start;          // what it restarts from
    }       half;
    s32     word;           // both halves at once
} fldShake_t;

// The view's motion and the screen shake at viewMotion (used by gfx_screen, fld_layer,
// fld_anim, fld_player, fld_tool, fld_script; invented names, R7). One object:
// Fld_StepViewMotion (fld_layer) reaches its start from the address of shakeX, and Fld_InitLayers
// clears it member by member
typedef struct {
    VECTOR  move;           // moves the view each frame (Fld_StepViewMotion: Gfx_MoveView)
    SVECTOR turn;           // turns the view each frame (Gfx_TurnView)
    s8      *offsets;       // the shake offsets (shakeOffsets; Gfx_InitScreen)
    fldShake_t shakeX;      // the x shake: the GTE screen offset (Gfx_SetScreenOffset)
    fldShake_t shakeY;      // the y shake
} fldMotion_t;

// The colour of the map, mapTint (used by fld_layer, fld_anim, gfx_fade, fld_script,
// menu_runners and the map programs; invented names, R7): Fld_RunAnim's sprites, the layers' tiles
// and the item icons are drawn in it. Each component steps to its target; it starts from the
// rectangle's tint (Fld_SetupLayer)
typedef struct {
    s16     on;             // 1 while it runs (Fld_ScrScreen, Gfx_RunFades)
    s16     frames;         // counts down; at 0 the targets become the rectangle's tint again
                            // (0x7D00, 0x7FFF: for good)
    s16     step;           // what a component moves by per frame
    s16     r;
    s16     rTo;
    s16     g;
    s16     gTo;
    s16     b;
    s16     bTo;
} mapTint_t;

// The place a script sends the leader or an actor to, moveTarget (owner open: .bss; set by
// fld_script's Fld_ScrSetTarget, read by fld_player's Fld_FaceTarget and fld_actorstate's
// Fld_ActorMoves; invented names, R7). One record: both readers test toX and toZ as one word (lw),
// which GCC makes of the two compares only within one object
typedef struct {
    s16     turnTime;       // frames until the next turn: 30 (Fld_FaceTarget), 0 (Fld_ScrSetTarget)
    u8      unk_2[0x2];
    s32     dir;            // the last direction (a sectorDirs entry)
    s16     toX;            // the place, x and z: each 0 once it is reached
    s16     toZ;
    s16     x;              // x and z again: what Fld_Direction8 aims at
    s16     z;
} moveTarget_t;

// viewClip.state (invented names, R7)
#define VIEWCLIP_OFF            0       // the whole screen is drawn
#define VIEWCLIP_STEP           1       // the window steps to its size, then VIEWCLIP_HELD
#define VIEWCLIP_HELD           2
#define VIEWCLIP_STEP_OFF       3       // steps to its size, then VIEWCLIP_OFF

// The window on the field, viewClip (used by fld_anim, gfx_fade, fld_script, menu_name; invented
// names, R7): while it is on, only w x h pixels around the player are drawn (Gfx_AddDrawArea).
// Fld_ScrScreen's -15 sets it, the name entry shuts it (0 x 0), Gfx_RunFades steps it. Every access
// is a halfword
typedef struct {
    s16     state;          // VIEWCLIP_*
    s16     step;           // what w and h move by per frame
    s16     w;
    s16     wTo;
    s16     h;
    s16     hTo;
    u8      unk_C[0x4];
} viewClip_t;

// target of fldMap.header: the map's header (invented names, R7)
typedef struct {
    u8      worldMode;      // the map's worldMode (Fld_SetViewSize, Fld_StartMap)
    u8      attrRows;       // words per entry of a layer's attrs (Fld_CopyTile)
    u8      hasProgram;     // nonzero: resource -4 starts with the map program's exec header
                            // (Fld_LoadMapData)
    s8      party[3];       // per party slot: the character id a new party starts with, < 0
                            // for none (Fld_Init)
    u8      charKinds[3];   // per character id: the actor kind of a character not in the party
                            // (Fld_PlaceActors)
    u8      windows;        // nonzero: the characters outside the party get a fldWindows window
                            // (Fld_PlaceActors, Fld_RunPlayer, Fld_ScrWindow)
    u16     startX;         // the leader's place in a new map, x, z and direction / 3: copied to
    u16     startZ;         // gameState.partyX..partyDir (Fld_StartMap)
    u16     startDir;
    u8      canEscape;      // nonzero: the Escape spell works here (Menu_CanCastSpellHere)
} mapHeader_t;

// A rectangle of the map, fldMap.rects, 64 of them (Fld_FindRect; invented names, R7): the view
// stays inside the one the leader stands in (currentRect), and each has its own layers, colours
// and encounters (Fld_SetupLayer, Fld_PlaceLayer)
typedef struct {
    s16     x0;             // in tiles: the first corner, and the one past the last, or with
    s16     z0;             // bits 12-15 of x1 or z1 set the width or height
    s16     x1;
    s16     z1;
    u16     setup;          // four nibbles: 0-3 and 4-7 where layer 0 and layer 1 go in the
                            // ordering tables (fldLayer_t.otPair + 1), 0 for no such layer; 8-11
                            // what Fld_CallMapProgram gets; 12-15 nextOtMask (0: 15)
    u16     partX;          // the first corner of its second part, which layer 1 shows over the
    u16     partZ;          // first one (fldLayer_t.srcX, srcY)
    u8      parallax;       // the scroll of the layer behind (fldLayer_t.parallax)
    u8      unk_F;
    s8      driftX;         // fldLayer_t.driftX, driftY
    s8      driftY;
    u8      wrapX;          // the tiles after which the layer repeats, 0 for not
    u8      wrapY;
    u16     bgColour;       // 15 bits, red highest (Fld_SetBgColour)
    u8      tintR;          // the colour of the map in it (mapTint)
    u8      tintG;
    u8      tintB;
    s8      encounters;     // random encounters: 0 none, 2 the Guitar starts map script 2 instead
                            // of one (Fld_GetEncounterKind)
} mapRect_t;

// where one image of the map goes in VRAM (invented names, R7)
typedef struct {
    RECT    clut;                   // its colour table; x < 0: the record is empty
    RECT    image;
} imageRects_t;

// fldMap.images: where the images of the map (Fld_LoadMapImages) and its colour animations
// (Fld_StartClutAnims) go (invented names, R7)
typedef struct {
    u8              anims[4];       // per colour animation (resource 300 + i): its entry past
                                    // mapImagesEnd, 0 for none (Sys_GetResource)
    imageRects_t    recs[18];
    RECT            animRects[4];   // per colour animation: the colours it changes
} mapImages_t;

// An actor definition (0x12 bytes): the map's records at fldMap.actorDefs, one per actor kind, and
// the vehicles' at vehicleDefs; an actor's def points at its own (used by fld_actor,
// fld_actorstate, fld_contact, fld_tool, fld_script, fld_expr, menu_main, sys_main; invented names,
// R7)
typedef struct {
    s16     showFlag;       // flag ids for Game_TestFlag (Fld_SetupActor), < 0 none: showFlag not
    s16     hideFlag;       // set or hideFlag set hides the actor
    s16     anim;           // the animation: resource 400 + anim / 100, entry anim % 100;
                            // < 0 none
    s16     altAnim;        // the other animation: lifted (Fld_GrabActor), fallen
                            // (Fld_ActorPushed), with ACTF_CHEST once flag showFlag is set; an
                            // ACTF_VEHICLE actor's vehicle id (Fld_FindVehicle)
    u8      state;          // the actor's starting state, ACTS_*
    u8      speed;          // its body's speed, / 16
    u8      kind;           // the kind (Fld_FindActor, Fld_FindActorDef), 0 for none
    u8      breakKind;      // how it breaks when it is thrown or bombed (Fld_BreakActor); 0: a
                            // bomb does not break it (Fld_FindBreakable)
    s16     item;           // the item in it, < 0 for none: a chest gives it, a broken actor
                            // drops it (its icon, resource 900: Fld_StartActorBounce)
    u16     flagsLo;        // the actor's flags, ACTF_*: low and high halves
    u16     flagsHi;
} actorDef_t;

// A 0x20-byte actor kind record (invented names, R7): the records of file 0xCD, one per kind
// (Fld_SetupActorKind), and the vehicles' at vehicleKinds (Fld_PlaceVehicle). Fld_SetupActor sets
// an actor's body up from it
typedef struct {
    s8      dx;             // x in the tile, - 8
    s8      dz;             // z in the tile, - 16
    s8      centreX;        // the body's extent: its centre's offsets
    s8      centreZ;
    u8      width;          // and its width and depth
    u8      depth;
    u8      layer;
    s8      dir;            // direction and facing; Fld_PlaceVehicle sets it
    u8      unk_8[0x18];
} actorKind_t;

// a 0xC-byte area record of the map, at fldMap.areas (invented names, R7): a rectangle of tiles
// that is copied to another place on the map when the leader comes near (Fld_SelectArea)
typedef struct {
    s16     x0;             // the rectangle, both edges inside
    s16     z0;
    s16     x1;
    s16     z1;
    s16     toX;            // where it is placed: the tile of its first corner
    s16     toZ;
} mapArea_t;

// An 8-byte sound record (the common table sfxTable, the map's at fldMap.sounds), ended by
// tones 0xFF: a sound is tones records in a row, one per voice. Snd_SetupSfx reads a tone's VAG
// attributes back into it (invented names, R7)
typedef struct {
    u8          tones;      // in the sound's first record: its records
    s8          prog;       // VAG program
    u8          tone;
    u8          note;       // the tone's min note
    u8          fine;       // the tone's fine tune
    u8          vol;        // volume; with bit 7 set, an offset to the tone's volume
    u8          frames;     // the voice's time, 0 for no limit (voiceFrames)
    u8          mask;       // mask bits (Snd_SetupSfx)
} sndSfx_t;

// the random encounters of a place (fld_encounter; invented names, R7)
typedef struct {
    u8  rate;                   // how fast the steps to one add up
    u8  backdrop;               // the battle's backdrop (btlBackdropId)
    s16 ids[1];                 // the battles (btlEncounter), ended by -1
} encounterSet_t;

// the map's tables of encounterSet_t records (invented names, R7): one pointer, two layouts
// (decision C), read by Fld_FindEncounters (fld_encounter). On the world map
// (worldMode) it points at two tables, by whether the player rides a vehicle, each by region
// (worldRegion); on other maps at one table, by currentRect rectangle
typedef union {
    encounterSet_t  **byRect;       // by currentRect rectangle
    encounterSet_t  ***byRegion;    // the world map: [vehicle != 0][region]
} encounterTables_t;

// a region of the world map in fldMap.regions' lists (invented names, R7): a tile
// rectangle, both edges inside; Fld_FindEncounters takes the first one the party leader stands in
typedef struct {
    u8  x0;
    u8  z0;
    u8  x1;
    u8  z1;
} mapRegion_t;

// A record of the map program (progRecs, 32 of them; invented names, R7): part of the map data
// (Fld_LoadMapData sets progRecs from the map's pointer table). Fld_RunMapProgram runs the map's
// exec once a frame for each one in use and then draws its animation; Fld_CallMapProgram turns the
// ones of an id off. The fields from workA on are the map program's own (BIN\CDSTG.BIN; its 127
// programs' accesses agree on the widths). y is the y of a place on the screen or the map, or of a
// scroll, in units or 16ths, in 43 of the 50 effects that use it. The work fields differ per
// effect; the docs of its start and step handlers say what each holds. Most often workA is the x
// that goes with y, workB a frame count or a delay, workC / workD a step or a second place in x and
// y, and workF / workG the fractions the step leaves
typedef struct {
    fldAnim_t       *anim;          // its animation, NULL for none; with flag 0x1000 it is set
                                    // up again (Fld_InitAnim)
    s32             id;             // what set it up, the argument of Fld_CallMapProgram: 0 not in
                                    // use, < 0 turned off
    s32             workA;
    s32             y;
    s32             workB;
    s16             workC;
    s16             workD;
    s16             workE;
    s16             workF;
    s16             workG;
    s16             workH;
} progRec_t;

// one level of the script's loop stack, fldMap.loops (Fld_ScrWhile; invented names, R7)
typedef struct {
    u8                  *start;     // the loop's opcode, where it starts again
    u8                  *end;       // where the script goes on after it (Fld_ScrTarget)
} scriptLoop_t;

// The field map block fldMap (used by sys_main, fld_load, sys_res, fld_layer,
// fld_player, fld_leaderanim, fld_actor, fld_actorstate, fld_effect, fld_contact, fld_script,
// fld_expr, menu_text, menu_skill, menu_tools, sys_print, btl_state and the map programs;
// invented names, R7): the state of the field script, then pointers into the loaded map data, most
// of them set by Fld_LoadMapData (fld_script) from the table at base. One object: Fld_LoadMapData
// and Fld_LoadMapImages (fld_load) hold a member's address in a register and reach it through that.
// It ends at padBlock (after the loop stack). The pointers whose targets no recovered code reads
// yet are u8 *
typedef struct {
    u8                  *script;    // the script cursor (NULL: no script runs), read byte by
                                    // byte by the commands
    menuTextBox_t       *textBox;   // the script's text box (Fld_SetupScriptTextBox)
    s32                 resumeOp;   // the command that goes on next frame (its scriptCmds
                                    // index, from the command's return), < 0 for none
                                    // (Fld_RunScript)
    s32                 callDepth;  // levels on the call stack scriptReturnStack, at most 10
                                    // (Fld_ScrCall)
    s32                 loopDepth;  // levels on the loop stack loops (Fld_ScrWhile)
    s32                 scrollX;    // the script's view scroll (Fld_ScrScreen's -3): x and z
    s32                 scrollZ;    // per frame (in 1/16), for scrollTime frames (Fld_ScrollView;
    s32                 scrollTime; // Fld_ScrWait's -3 waits for it to end)
    s16                 actor;      // the script's actor (Fld_ScrGetActor), -1 for none
    u8                  unk_22[0x2];
    void                **base;     // the map data's pointer table (Fld_LoadMapData), then the
                                    // map data's 64K base that the scripts' offsets count from
    mapHeader_t         *header;    // the map's header
    mapRect_t           *rects;     // its 64 rectangles (Fld_FindRect)
    mapArea_t           *areas;     // its areas (Fld_SelectArea)
    u16                 *tileAnims; // byte offsets from base of its animated tiles, 64 at
                                    // most, 0xFFFF ends (Fld_InitTileAnims)
    mapImages_t         *images;    // where its images go (Fld_LoadMapImages)
    actorDef_t          *actorDefs; // one per actor kind
    u16                 *kindScripts; // byte offsets from base, per actor kind: the script an
                                    // actor of that kind starts (Fld_StartActorScript; the
                                    // contact tests skip a kind with 0, Fld_RunScript one below 2)
    u16                 *rectScripts; // byte offsets from base, per currentRect rectangle
                                    // (Fld_ScrCall)
    u8                  *unk_48;    // nothing reads it. guess: a second pointer to the sound
                                    // bank flags (it equals soundBanks in 124 of the 127 maps)
    struct EXEC         *exec;      // an exec header: Fld_CallMapProgram and
                                    // Fld_RunMapProgram (fld_program) run it with Exec
    u16                 *scripts;   // byte offsets from base: the scripts Fld_StartMapScript
                                    // starts
    s16                 timerStep;  // the on-screen timer (Fld_ScrTimer): 1 counting up, -1
                                    // down, 0 stopped
    u16                 timerScript; // byte offset from base of the script Fld_StartTimerScript
                                    // starts at the timer's end, 0 for none
    s32                 timer;      // in frames
    s32                 timerEnd;
    s32                 scrollSumX; // the scroll so far (in 1/16)
    s32                 scrollSumZ;
    sndSfx_t            *sounds;    // the map's sounds, sound bank 2 (snd_driver)
    u8                  *soundBanks; // bits 0-1: the map's VABs, bit 7: its sequences
                                    // (Snd_OpenMapVabs)
    u8                  *flightMask; // a byte per tile of the world map's large view, 26 by 22;
                                    // not 0: drawn in flight (Fld_DrawWorldLayer)
    encounterTables_t   encounterTables; // the random encounters of the map
    encounterSet_t      *encounterSet; // those of the leader's place (Fld_FindEncounters)
    mapRegion_t         **regions;  // the world map's two region lists, picked like
                                    // encounterTables' tables
    scriptLoop_t        loops[20];  // the loop stack (Fld_ScrWhile)
} fldMap_t;

// mapIface, the table at 0x80011420, the lead block of the image: main's objects and library
// functions for the map programs it runs with Exec (BIN\CDSTG.BIN, include/cdstg/cdstg.h; they
// reach it only through this address, as mainIface). One object in main as well:
// Fld_ResetMapProgram reaches layers from the address of requests, Fld_RunMapProgram rec and
// requests from that of runFlags. The slots main fills at run time (code, runFlags..currentRect,
// padActions) hold their own address in retail, requests holds 0. The other members are named after the
// object or the PsyQ function whose address they hold in retail (invented names, R7)
typedef struct {
    u32                 code;           // the address of what Fld_ScrCallCode calls
    int                 (*rsin)( int a );
    int                 (*rcos)( int a );
    int                 (*rand)( void );
    u32                 runFlags;       // runFlags (Fld_RunMapProgram)
    u32                 buf;            // the frame buffer drawn to (Fld_RunMapProgram); a
                                        // program's main passes it to the handler
    gameState_t         *gameState;
    fldLayer_t          *layers[2];     // fldLayers (Fld_ResetMapProgram); the programs index
                                        // them by body.layer / 2 (cdstg067's Map_SetPartyLayer)
    progRec_t           *rec;           // the record main runs the program for
                                        // (Fld_RunMapProgram)
    s32                 actorCount;     // the actors in use
    fldActor_t          *actors;        // fldActors
    s32                 currentRect;    // Fld_RunMapProgram
    mapTint_t           *tint;          // mapTint
    viewClip_t          *viewClip;
    gameSettings_t      *settings;      // gameSettings
    s32                 *gameFlags;
    scriptBlock_t       *script;        // scriptBlock
    fldMap_t            *map;           // fldMap
    screenFade_t        *fade;          // screenFade
    MATRIX              *(*RotMatrix)( SVECTOR *r, MATRIX *m );
    MATRIX              *(*TransMatrix)( MATRIX *m, VECTOR *v );
    MATRIX              *(*ScaleMatrix)( MATRIX *m, VECTOR *v );
    fldMotion_t         *motion;        // viewMotion
    u32                 requests;       // what the program asks of main (MAPREQ_*,
                                        // Fld_DoMapRequests, which clears it)
    u32                 *viewZoom;      // the map programs read it unsigned (cdstg000's
                                        // Map_StepWorldDrifters shifts it with srl), main as s32
    u32                 padActions;     // Sys_GetPadActionsCopy's result (Fld_RunMapProgram)
    int                 (*LoadImage)( RECT *rect, u_long *p );
    int                 (*DrawSync)( int mode );
    u8                  *runnerNames;
} mapIface_t;

// mapIface.requests: the top 8 bits pick what Fld_DoMapRequests (fld_program) does, the low 24 are
// its value (invented names, R7)
#define MAPREQ_SOUND            0x1000000   // Snd_Play( value )
#define MAPREQ_KNOCK_BACK       0x2000000   // knocks the leader back
#define MAPREQ_TOGGLE_RUNF      0x4000000   // toggles the RUNF_* bits of the value
#define MAPREQ_NO_ENCOUNTERS    0x8000000   // encountersOn = 0
#define MAPREQ_STEP_SOUND       0x10000000  // stepSound
#define MAPREQ_PUSH_SOUND       0x20000000  // pushFloorSound
#define MAPREQ_FOOTPRINT_SOUND  0x40000000  // footprintStepSound
#define MAPREQ_HURT_SOUND       0x80000000  // hurtSound
#define MAPREQ_VALUE            0xFFFFFF

// padBlock.flags (invented names, R7)
#define MOUSEF_READ             0x1     // a mouse is in a port and was read (Sys_VSyncCallback)
#define MOUSEF_PLACE            0x2     // the mouse goes to mouse.x, mouse.y each frame first: the
                                        // directional buttons move it (UT0.OVR's editors)
#define MOUSEF_OFF              0x80    // no mouse is read or drawn

// The controllers and the mouse, padBlock (used by sys_main, sys_res, sys_pad, btl_main, menu_name,
// UT0.OVR; invented names, R7). One object: Sys_VSyncCallback passes MouseRead the block's address,
// formed from that of flags, and Sys_ReadPads reaches the controller buffers from the address of
// the buttons
typedef struct {
    mouseRead_t mouse;          // MouseRead's record
    u8      unk_C[0xC];
    s16     unk_18;
    u8      flags;              // MOUSEF_*
    u8      bufs[2][0x22];      // the controller buffers InitPAD fills (Sys_InitPads): [0] the
                                // status, [1] the type (0x12: a mouse, 0x41: a controller), [2]
                                // and [3] its buttons, 0 for held
} padBlock_t;

// the game state and the party
extern gameState_t    gameState;
extern fldPlayer_t      fldPlayer;           // the player record (gameState.player)
extern fldLeaderMove_t  fldLeaderMove;      // gameState.leaderMove
extern gameParty_t      partyList;          // party list; Btl_GetCharUnit (btl_target)
extern s16              partySize;          // party size, entries used in partyList; a .sbss
                                            // common, defined by each unit that reaches it through
                                            // $gp (menu_main, menu_party, menu_skill, menu_status,
                                            // btl_state, btl_unit, btl_itemcmd, btl_stateeffect,
                                            // btl_menu, btl_partywin, btl_memberwin)

// the settings
extern gameSettings_t   gameSettings;
extern s32              saverDelay;         // the screen saver's delay in frames, 3599..324000
                                            // on page 3 (sys_main, fld_player; invented name, R7)

// the script and map block (owner open: .bss)
extern fldMap_t    fldMap;
extern u8               *scriptReturnStack[10]; // the script's call stack: where each call returns
                                            // to (Fld_ScrCall, Fld_ScrReturn)
extern progRec_t        *progRecs;          // .sbss common, defined by the units that reach it
                                            // through $gp (fld_program, fld_script)
extern s16              currentRect;        // the fldMap.rects rectangle the view is in; a
                                            // .sbss common, defined by the units that reach it
                                            // through $gp (sys_main, fld_layer, gfx_fade,
                                            // fld_program, fld_script)

extern s16              scriptWindows;      // the script keeps the windows open (Fld_ScrWindow,
                                            // Fld_RunPlayer); cleared when a script starts
                                            // (Fld_StartCommonScript); invented name, R7; .sbss
                                            // common (fld_player reaches it through $gp)

extern u8               startForce[2];      // what Game_InitForces (btl_unit) copies into each
                                            // gameState.forces entry; a .sbss common, defined by
                                            // fld_player (Game_InitNewGame sets [0] through $gp and
                                            // [1] by symbol, as aspsx does in a common)

// the party leader's last places, x and z (owner open: .bss; fld_player's Fld_Init fills them,
// fld_effect's Fld_EffectSkates reads them)
extern s32              leaderTrailX[16];
extern s32              leaderTrailZ[16];

// Three halfwords set by fld_script's Fld_StartMap (owner open). One object: Gfx_ResetView
// (fld_layer) does not move the load of [1] above its store, Fld_StepInput (fld_player) steps
// all three against a table of 6-byte records (flightViews), and fld_player's handlers load [2]
// after their member stores, as for an array element. Fld_StepInput moves each one step a frame
// towards its flightViews value: [0] by 8, [1] by 1, [2] by 0x40
extern s16              flightView[3];

// The party leader's shadow, an animation record of the .bss (owner open; fld_player,
// fld_leaderanim, fld_script; invented name, R7): fld_player's Fld_Init sets it up with
// Fld_InitAnim (fld_anim), Fld_RunPlayer places it at the leader's place and Fld_RunFrame draws it
// on the ground (also under the flying vehicle, not while the leader jumps or falls);
// Fld_StepInvisible fades its colour r..b down to 3 or 4 and back up to 0x80. The asm still reaches
// flags, depth..b, pos.vx and pos.vy as D_800E1126, D_800E112D..D_800E1130, D_800E1136 and
// D_800E1138
extern fldAnim_t        leaderShadow;

// The lead block (mapIface_t). Owner open (AGENTS.md, decision J): a data-only object linked
// before sys_main (reading A) or sys_main.c's first const datum (reading B); it is .rodata, so a C
// definition would be const. Its data stays asm (the lead rodata subsegment) until that is decided.
// Written by fld_program and fld_script, read by fld_actorstate
extern mapIface_t       mapIface;

// the mouse and the controllers (owner open: .bss)
extern padBlock_t       padBlock;

// the screen (owners open: .bss)
extern RECT             drawAreas[2];      // the draw areas: Gfx_UpdateDrawArea sets [0] from the
                                            // settings, Gfx_ClipToScreen (gfx_fade) clips [1] to
                                            // it
extern fldMotion_t      viewMotion;
extern viewClip_t       viewClip;
extern moveTarget_t     moveTarget;
extern mapTint_t        mapTint;

// the message block
#ifndef SCRIPT_BLOCK_AS_EXT
extern scriptBlock_t    scriptBlock;
#endif

// the menu state
extern menuState_t      *menuState;         // mainMenuState or battleMenuState
extern menuState_t      mainMenuState;      // the main menu's state
extern menuState_t      battleMenuState;    // the battle menus' state
extern menuRing_t *menuRing;

// the entry list the item, skill and equipment windows and the shops show (invented names, R7),
// filled by menu_list (Menu_FillItemList, Menu_FillSkillList, ...), and by the Auto Battle for its
// own choice (btl_auto ..). An entry is an item, ARM, Fast Draw or spell id, 0xFF for none; its
// count is the items held, an ARM's bullets, a skill's cost, or in menu_shop's ARM lists the index
// in gameState.arms
extern u8               menuListIds[];
extern u8               menuListCounts[];

// a character's nine stats (STAT_*) with the equipment added, two rows: [0] as it stands, [1] with
// a candidate item in one slot (the equipment list, the shop). game_item's Game_CalcStats and
// menu_shop's Menu_CalcBuyStats fill them; menu_party, menu_equip, menu_status and btl_unit read
// them (.bss, owner open)
extern s16              statTotals[2][9];

// the highest level a character reaches, from 0: 98, in a demo 9 (.sbss common: set by sys_main's
// Fld_StepMapChange; game_item and menu_status reach it through $gp)
extern s16              levelCap;

// menu globals shared by the menu units
extern u8               sysFlags;           // boot's setting byte 0: the file source
                                            // (SYSF_FILES, SYSF_CD, cd_file.h); menu_status,
                                            // menu_optionpage: SYSF_DEBUG
extern s16              menuSound;          // the sound a window's WINMSG_UPDATE asks for, -1 for
                                            // none: 1 a pick, 3 refused. Menu_RunMainMenu clears it
                                            // before and plays it after (menu_party ..
                                            // menu_optionpage set it)
extern u8               cursorSounds;       // the sounds Menu_MoveCursor plays itself, CURSND_*
extern s16              menuListLen;        // the entries of menuListIds (menu_status: of its own
                                            // list)
extern s32              itemWinEntries;     // the entries that fit in the Item and the Skill window
extern s32              skillWinEntries;    // (.sbss commons, defined by menu_item and
                                            // menu_skill, and both by btl_memberwin)
extern s32              menuListShown;      // the entries shown: less while the help line is
// The world map mode (menu_main, menu_item, menu_skill, menu_optionpage; the field units): 0 on the
// other maps; bits 0-6 the world map's number + 1 ((worldMode & WORLD_MAP_MASK) - 1 indexes
// teleportPlaces; menu_map, game_item), and WORLDF_FLYING the flight view: fld_player sets
// it with the altitude flightView[2] leaving 0. It takes the large view (FLD_VIEW_COLS_LARGE x
// FLD_VIEW_ROWS_LARGE at half scale, Fld_SetViewSize), tilts the view by flightView (Gfx_ResetView)
// and bends the map's rows on a sine curve (Fld_EffectFootprint). The map's header passes it in
// (fldMap.header->worldMode; invented names, R7)
#define WORLD_MAP_MASK          0x7F
#define WORLDF_FLYING           0x80
extern u8               worldMode;
extern s16              worldRegion;        // the world map's region the party leader is in
                                            // (Fld_FindEncounters, fld_encounter); the debug line's
                                            // first number with worldMode set (Sys_DrawDebugLine,
                                            // sys_main)

// .sbss commons in main's range that only the overlays use so far
extern s16              saveScreenMode;     // UT0.OVR: what the save screen is opened for,
                                            // SAVEMODE_* (menu_screen.h)

/*
================
Fld_GetRect

Rectangle i of the map (invented name, R7). Retail forms the record's address as a value at each
use (base + offset, reloaded after calls), which only a pointer-returning helper gives
================
*/
static inline mapRect_t *Fld_GetRect( s32 i )
{
    return &fldMap.rects[i];
}

/*
================
Fld_GetActorDef

The map's definition of actor kind (invented name, R7). Like Fld_GetRect: Fld_PlaceActors forms
the address with the table base as the first operand, which only the helper gives
================
*/
static inline actorDef_t *Fld_GetActorDef( s32 kind )
{
    return &fldMap.actorDefs[kind];
}

#endif /* MAIN_GAME_STATE_H */
