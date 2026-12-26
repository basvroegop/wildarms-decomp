// mapscript.h -- looking through a map's scripts (mapscript.c)
#ifndef PORT_MAPSCRIPT_H
#define PORT_MAPSCRIPT_H

// The game loads a map's data here. In them, from MAP_TABLES on, are the addresses of its tables (Fld_LoadMapData).
#define MAP_ADDRESS     0x8014F000u
#define MAP_TABLES      0x40

enum { MAP_HEADER, MAP_RECTS, MAP_AREAS, MAP_TILE_ANIMS, MAP_IMAGES, MAP_ACTOR_DEFS, MAP_KIND_SCRIPTS, MAP_RECT_SCRIPTS, MAP_SCRIPTS,
       MAP_SOUND_BANKS, MAP_SOUNDS };

// the commands that somebody looks for
enum { OP_LET = 0x08, OP_GOTO = 0x0D, OP_SHOW = 0x0F, OP_HIDE = 0x10, OP_PLACE = 0x11, OP_MENU = 0x16, OP_CODE = 0x18 };

// Gets a command and the place of its operands; 1: it has found what it was looking for.
typedef s32 (*scriptLook_t)( s32 op, u8 *operands, void *more );
// isSure: the script comes there whatever the player does.
typedef s32 (*storyLook_t)( s32 op, u8 *operands, s32 isSure, void *more );

void Script_Use( u8 *data );                        // all of this is about these data of a map then; NULL: the one the party is in
s32 Script_IsOther( void );                         // whether there are such
void *Script_Table( s32 number );                   // MAP_HEADER and so on
s32 Script_CountTable( s32 number, s32 size, s32 most );    // no more than that many of size bytes: nothing says where one ends but the next
s32 Script_OfKind( s32 kind );                      // the script of a kind of actors; below 2: none

s32 Script_Look( s32 offset, scriptLook_t look, void *more );   // at every command, until look gives 1: then it gives 1 too
s32 Script_LookNow( s32 offset, scriptLook_t look, void *more );    // only on the way that it would go now
s32 Script_LookInStory( s32 offset, storyLook_t look, void *more, s32 isAnyTime );    // on the ways that the game's flags
                                                    // leave open, with its calls and variable 0; isAnyTime: whatever the flags are
u8  *Script_At( s32 offset );                       // an address in the map's data
u8  *Script_SkipExpression( u8 *p, s32 depth );     // depth: 0

#endif
