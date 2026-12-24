// treasure.c -- the chests of a map and the items that lie hidden in it: which there are, what is in them, how many are left
//
// The kinds of actors of a map are in a table of its data (actorDef_t). A chest has a flag there, a second picture for when it is
// open, the item in it, and the number of the game's flag that is set when it has been emptied. Some with no item (item -1) are open
// for all that matters: their script says that they are empty.
//
// Other actors with an item are what a player finds by looking, lifting, throwing and bombing: pots, crates, shelves, things that
// lie about. The Radar finds them by the same number. Nearly all have a flag as well, that hides them for good afterwards. The few
// without one (an animal of Surf Village, three chests of the Ghost Ship) are there again at the next visit: they are marked, but
// not counted.
//
// An actor with no script gives nothing: some maps have those of another version of the same place, later in the story. Nor is counted what
// lies in a house that has no door: Adlehyde has two such items.
//
// Jack's Fast Draws are not in that table: only scripts give them. Nothing in the data tells the places where one is to be found from
// the people who teach one, so those places are listed by hand (below).
//
// What is not here: other items that only a script gives, as those that people hand over.
#include "common.h"
#include "main/main.h"
#include "mapscript.h"
#include "treasure.h"

extern int snprintf( char *text, unsigned size, const char *format, ... );

#define NO_ITEM         -1                          // below it: money, in a chest

/* ===== What a script gives ===== */

// the targets of Let that are looked for, as Fld_ScrLet has them
enum { TO_VARIABLE = 0x13, TO_MONEY = 0x21, TO_ITEM = 0x26, TO_SPELL, TO_ARM, TO_FASTDRAW, TO_TOOL };
enum { SUM = 0x0A, NUMBER = 0x10, VARIABLE = 0x13 };    // in an expression

#define TOUCHED_ITEM    12                          // the variable that has the item of the actor that was touched
#define TAKES_AWAY      -2                          // "add" with it takes away
#define FASTDRAWS       16

typedef struct {
    s32     isActors;                               // it gives what the table names: that is an item
    s32     addsItem, addsMoney;                    // if it can add one, and else money
    s32     what, id;                               // not isActors: this, one of TO_ITEM to TO_TOOL; 0: nothing
    s32     variable0;                              // what the script has put there last: the number of an item, or -1
} gift_t;

static s32 ReadNumber( const u8 *p )
{
    return p[0] == NUMBER ? (s16)( p[1] | p[2] << 8 ) : -1;
}

// A number, or the sum of two: a script gives Fast Draw 3 as "3 + 16", which is the draw as a hint, not mastered yet.
static s32 ReadSum( const u8 *p )
{
    return p[0] == SUM && p[1] == NUMBER && p[4] == NUMBER ? ReadNumber( p + 1 ) + ReadNumber( p + 4 ) : ReadNumber( p );
}

// Two ways of giving: "variable 0 = variable 12" and then as much money or an item of that number, or a number of the script's own.
static s32 LookForGift( s32 op, u8 *operands, void *more )
{
    gift_t  *gift = more;
    u8      *place = operands + 1, *value;

    if ( op == OP_LET && operands[0] == TO_MONEY ) {
        gift->addsMoney = 1;
        return 0;
    }
    if ( op != OP_LET || ( operands[0] != TO_VARIABLE && ( operands[0] < TO_ITEM || operands[0] > TO_TOOL ) ) ) {
        return 0;
    }
    value = Script_SkipExpression( place, 0 );
    if ( operands[0] == TO_VARIABLE ) {
        if ( value[0] == VARIABLE && ReadNumber( value + 1 ) == TOUCHED_ITEM ) {
            gift->isActors = 1;
        }
        if ( place[0] == NUMBER && ReadNumber( place ) == 0 ) {
            gift->variable0 = ReadNumber( value );
        }
    } else if ( ReadNumber( place ) != TAKES_AWAY ) {
        s32 id = value[0] == VARIABLE && ReadNumber( value + 1 ) == 0 ? gift->variable0 : ReadSum( value );

        gift->addsItem = 1;
        if ( id >= 0 && gift->what == 0 ) {
            gift->what = operands[0];
            gift->id = id;
        }
    }
    return 0;
}

static gift_t FindGift( const actorDef_t *def )
{
    gift_t gift = { .variable0 = -1 };

    Script_Look( fldMap.kindScripts[def->kind], LookForGift, &gift );
    return gift;
}

/* ===== Which there are ===== */

static s32 HasScript( const actorDef_t *def )
{
    return fldMap.kindScripts[def->kind] >= 2;
}

static u32 FlagsOf( const actorDef_t *def )
{
    return def->flagsLo | def->flagsHi << 16;
}

// Pots, statues and doors that do nothing of the kind have a chest's flag as well.
static s32 IsChestKind( const actorDef_t *def )
{
    return ( FlagsOf( def ) & ACTF_CHEST ) && ( def->altAnim > 0 || def->item >= 0 );
}

static s32 IsHiddenKind( const actorDef_t *def )
{
    return !( FlagsOf( def ) & ( ACTF_CHEST | ACTF_PLACE | ACTF_VEHICLE ) ) && def->item != NO_ITEM;
}

// One that the table calls empty is not (Gemini's Corpse, at two times): its script gives a Fast Draw.
static s32 IsEmptyKind( const actorDef_t *def )
{
    return def->item == NO_ITEM && FindGift( def ).what == 0;
}

// The flag that is set once the player has what is in it, or -1. A chest has the one that shows it open, or it is hidden.
static s32 FoundFlag( const actorDef_t *def )
{
    return IsChestKind( def ) && def->showFlag >= 0 ? def->showFlag : def->hideFlag;
}

s32 Treasure_IsChest( const fldActor_t *actor )
{
    return IsChestKind( actor->def ) && HasScript( actor->def );
}

s32 Treasure_IsOpen( const fldActor_t *actor )
{
    const actorDef_t    *def = actor->def;
    s32                 flag = FoundFlag( def );

    if ( flag >= 0 && Game_TestFlag( flag ) ) {
        return 1;
    }
    return ( def->showFlag < 0 && def->altAnim > 0 && actor->anim.baseEntry == def->altAnim % 100 ) || IsEmptyKind( def );
}

s32 Treasure_IsHidden( const fldActor_t *actor )
{
    const actorDef_t *def = actor->def;

    return IsHiddenKind( def ) && HasScript( def ) && !( def->hideFlag >= 0 && Game_TestFlag( def->hideFlag ) );
}

/* ===== The places with a Fast Draw ===== */

// What a player finds by looking about: statues and stones that speak, writing that shows in the light of a flame, and spots where
// something happens to who has done the right thing there. Found by going through every script that gives a Fast Draw and reading
// what it says and tests. Left out are three scenes that nobody can miss (kind 28 of map 38 lies across the only way, 66 of 54 and
// 122 of 57 are the story's), and two people (64 of map 9, and 124 of 30 to 33, who wants an item for it). Kind 117 of 61 and 126
// is a chest like any other.
typedef struct {
    u8      map, kind;
    u8      draw;                                   // its place in fastDrawNames
    s16     doneFlag;                               // the script does nothing more once it is set, though the draw is not known; or 0
} drawPlace_t;

static const drawPlace_t drawPlaces[] = {
    { 41,  120, 2 },                                // the ground gives way, once five chests nearby are empty
    { 45,  48,  4, 0x200 },                         // two lamps to be lit with a tool, for a writing between them
    { 45,  49,  4, 0x201 },
    { 49,  110, 5 },                                // a statue with a challenge for Jack
    { 51,  74,  6 },                                // blows up when all three stones have what belongs there
    { 34,  100, 7 }, { 52, 100, 7 },                // a statue with a challenge; one place, at two times
    { 56,  105, 11 },                               // another
    { 60,  83,  12 }, { 60, 84, 12 }, { 60, 85, 12 }, { 60, 86, 12 },   // eight stones, each with a song;
    { 60,  87,  12 }, { 60, 88, 12 }, { 60, 89, 12 }, { 60, 90, 12 },   // each vanishes when it has been read
    { 64,  85,  14 }, { 123, 85, 14 },              // a spot that only Jack notices; one place, at two times
    { 67,  148, 15 }, { 120, 148, 15 },             // a statue with a challenge; one place, at two times
};

#define DRAW_PLACES ( sizeof( drawPlaces ) / sizeof( drawPlaces[0] ) )

// In the party's list a draw is there as a hint (16 more) or mastered.
static s32 IsDrawKnown( s32 draw )
{
    s32 i;

    for ( i = 0; i < FASTDRAWS; i++ ) {
        if ( gameState.fastDraws[i].id != 0xFF && gameState.fastDraws[i].id % FASTDRAWS == draw ) {
            return 1;
        }
    }
    return 0;
}

static const drawPlace_t *DrawPlaceOf( const actorDef_t *def )
{
    s32 i;

    for ( i = 0; i < DRAW_PLACES; i++ ) {
        if ( drawPlaces[i].map == gameState.map && drawPlaces[i].kind == def->kind ) {
            return &drawPlaces[i];
        }
    }
    return NULL;
}

s32 Treasure_HasFastDraw( const fldActor_t *actor )
{
    const drawPlace_t *place = DrawPlaceOf( actor->def );

    return place != NULL && !IsDrawKnown( place->draw ) && !( place->doneFlag && Game_TestFlag( place->doneFlag ) );
}

/* ===== How many ===== */

// Eight chests of the Volcannon Trap have one flag between them: it is set for all at once. So flags are counted, not chests.
#define FLAGS   ( sizeof( gameFlags ) * 8 )

typedef struct {
    u8  chests[FLAGS / 8], hidden[FLAGS / 8];
    u32 draws;                                      // a bit for each Fast Draw: one is to be found in several places
} flags_t;

static void NoteFlag( const actorDef_t *def, flags_t *flags )
{
    s32 flag = FoundFlag( def );

    if ( flag < 0 || flag >= FLAGS ) {
        return;
    }
    if ( IsChestKind( def ) ) {
        flags->chests[flag / 8] |= 1 << flag % 8;
    } else if ( IsHiddenKind( def ) ) {
        flags->hidden[flag / 8] |= 1 << flag % 8;
    }
}

static void NoteDraws( s32 map, flags_t *flags )
{
    s32 i;

    for ( i = 0; i < DRAW_PLACES; i++ ) {
        if ( drawPlaces[i].map == map ) {
            flags->draws |= 1 << drawPlaces[i].draw;
        }
    }
}

static viewCount_t CountFlags( const u8 *flags )
{
    viewCount_t count = { 0, 0 };
    s32         i;

    for ( i = 0; i < FLAGS; i++ ) {
        if ( flags[i / 8] >> i % 8 & 1 ) {
            count.all++;
            count.found += Game_TestFlag( i ) != 0;
        }
    }
    return count;
}

// A place is one map, with all its floors; only Malduke's chests are on four. Other maps of one place are the place at another time
// of the story, with the same flags. (The names of the maps do not tell: more than one of these has another place's.)
static const u8 malduke[] = { 67, 69, 71, 72 };

#define MALDUKE_AGAIN   120                         // 67, later

// Where the disc has a map (Fld_SeekMap), and in there what is needed of it.
#define MAPS_FILE       "\\BIN\\CDSTG.BIN;1"
#define MAP_BYTES       0x91000
#define MAP_ADDR        0x8014F000                  // where the game loads it: it begins with addresses in there
#define MAP_POINTERS    0x40
#define MAP_DEFS        5                           // of the pointers
#define MAP_SCRIPTS     6
#define MAP_PICTURES    0x15000                     // the game loads what follows elsewhere,
#define PICTURES_ADDR   0x80164000                  // and that begins with addresses as well
#define PICTURES_SPAWNS 4
#define SPAWNS          320
#define KINDS           256

static s32 ReadMap( s32 map, s32 from, void *to, s32 size )
{
    return Disc_ReadPart( MAPS_FILE, map * MAP_BYTES + from, to, size );
}

// The flags of a map the party is not in, off the disc.
static void NoteMap( s32 map, flags_t *flags )
{
    static actorSpawn_t spawns[SPAWNS];
    static actorDef_t   defs[KINDS];
    static u16          scripts[KINDS];
    u32                 pointers[MAP_SCRIPTS + 1], spawnsAt;
    s32                 i;

    if ( !ReadMap( map, MAP_POINTERS, pointers, sizeof( pointers ) )
         || !ReadMap( map, pointers[MAP_DEFS] - MAP_ADDR, defs, sizeof( defs ) )
         || !ReadMap( map, pointers[MAP_SCRIPTS] - MAP_ADDR, scripts, sizeof( scripts ) )
         || !ReadMap( map, MAP_PICTURES + PICTURES_SPAWNS * 4, &spawnsAt, 4 )
         || !ReadMap( map, MAP_PICTURES + spawnsAt - PICTURES_ADDR, spawns, sizeof( spawns ) ) ) {
        return;
    }
    NoteDraws( map, flags );
    for ( i = 0; i < SPAWNS && spawns[i].set != 0xFF; i++ ) {
        const actorDef_t *def = &defs[spawns[i].kind];

        if ( spawns[i].set == 0 && scripts[def->kind] >= 2 && def->item != NO_ITEM ) {
            NoteFlag( def, flags );
        }
    }
}

// The other maps' flags that belong to this one.
static const flags_t *Others( s32 map )
{
    static flags_t  others;
    static s32      othersOf = -1;
    s32             i, isOne = map == MALDUKE_AGAIN;

    for ( i = 0; i < sizeof( malduke ); i++ ) {
        isOne |= malduke[i] == map;
    }
    if ( !isOne ) {
        return NULL;
    }
    if ( othersOf != map ) {
        othersOf = map;
        memset( &others, 0, sizeof( others ) );
        for ( i = 0; i < sizeof( malduke ); i++ ) {
            if ( malduke[i] != map ) {
                NoteMap( malduke[i], &others );
            }
        }
    }
    return &others;
}

void MapView_Count( viewCount_t *chests, viewCount_t *hidden )
{
    static flags_t  flags;
    const flags_t   *others = Others( gameState.map );
    s32             i;

    memset( &flags, 0, sizeof( flags ) );
    if ( others ) {
        flags = *others;
    }
    for ( i = 0; i < actorCount; i++ ) {
        const actorDef_t *def = fldActors[i].def;

        if ( def != NULL && ( IsHiddenKind( def ) || ( IsChestKind( def ) && !IsEmptyKind( def ) ) ) && HasScript( def )
             && !MapView_IsLeftOver( &fldActors[i] ) ) {
            NoteFlag( def, &flags );
        }
    }
    NoteDraws( gameState.map, &flags );
    *chests = CountFlags( flags.chests );
    *hidden = CountFlags( flags.hidden );
    for ( i = 0; i < FASTDRAWS; i++ ) {
        if ( flags.draws >> i & 1 ) {
            hidden->all++;
            hidden->found += IsDrawKnown( i );
        }
    }
}

/* ===== What is in it ===== */

void MapView_ReadContents( const viewMark_t *mark, char *text, int size )
{
    const actorDef_t    *def = fldActors[mark->actor].def;
    gift_t              gift = FindGift( def );
    const char          *name = NULL;

    text[0] = 0;
    if ( mark->kind == MARK_FASTDRAW ) {
        snprintf( text, size, "%s", fastDrawNames[DrawPlaceOf( def )->draw] + 1 );
        return;
    }
    if ( mark->kind != MARK_CHEST && mark->kind != MARK_HIDDEN ) {
        return;
    }
    if ( gift.isActors && ( def->item < NO_ITEM || ( gift.addsMoney && !gift.addsItem ) ) ) {
        snprintf( text, size, "%d Gella", def->item < 0 ? -def->item : def->item );
        return;
    }
    if ( gift.isActors || ( gift.what == 0 && mark->kind == MARK_HIDDEN ) ) {     // what breaks drops its item without a script
        gift.what = TO_ITEM;
        gift.id = def->item;
    }
    if ( gift.what == TO_ITEM && gift.id >= 0 && gift.id < 256 && itemNames[gift.id]->palette != 0xFF ) {
        name = itemNames[gift.id]->name;
    } else if ( gift.what == TO_ARM ) {
        name = armNames[gift.id] + 1;           // behind a byte of the menus
    } else if ( gift.what == TO_FASTDRAW ) {
        name = fastDrawNames[gift.id % FASTDRAWS] + 1;
    } else if ( gift.what == TO_TOOL && gift.id < 12 ) {
        name = toolNames[gift.id];
    }
    if ( name ) {
        snprintf( text, size, "%s", name );
    }
}
