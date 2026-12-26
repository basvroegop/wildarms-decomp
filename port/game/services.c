// services.c -- who on a map runs an inn, a shop or a guild, loads the ARMs, cures or saves: read from what their scripts do
//
// Nothing in the game's data says "this is the inn". But only few commands of a script open the screens of a shop, and only the inn's gives the
// party its rest. So each actor's script is looked through as the story leaves it open (Script_LookInStory): a keeper who has nothing to
// say but thanks at this time of the story has no mark, and the same one has when it is over. What hangs on the player, his money or
// who is in the party does not count: the ARM smith is there for a party that Rudy is not in.
//
// Who has no picture is not meant: some scenes give the party a rest as well, from a spot on the floor that starts them. And who only
// buys, as somebody at Adlehyde's fair, has no shop.
#include "common.h"
#include "main/main.h"
#include "mapscript.h"
#include "services.h"

#define KINDS           256
#define SHOP_OFFERS     3                           // so many things of a sort: no shop has fewer of what it is there for
#define LIST_END        0xFF

/* ===== What a script offers ===== */

// Berries and the like are used up, the rest is worn.
static u32 ShopOf( const u8 *items )
{
    s32 worn = 0, used = 0;

    for ( ; *items != LIST_END; items++ ) {
        if ( itemDefs[*items].slots ) {
            worn++;
        } else {
            used++;
        }
    }
    return ( worn >= SHOP_OFFERS ) << SERVICE_GEAR | ( used >= SHOP_OFFERS ) << SERVICE_ITEMS;
}

typedef struct {
    s32 map;
    u32 found;
} search_t;

static s32 Note( s32 op, u8 *operands, s32 isSure, void *more )
{
    search_t *to = more;

    if ( op == OP_CODE ) {
        u32 address = operands[0] | operands[1] << 8 | operands[2] << 16 | (u32)operands[3] << 24;

        to->found |= Module_IsMapFunction( to->map, address, "Map_RestParty" ) << SERVICE_INN;
        to->found |= Module_IsMapFunction( to->map, address, "Map_CureParty" ) << SERVICE_HEALER;
    }
    if ( op == OP_MENU ) {
        switch ( (s8)operands[0] ) {
        case MSCREEN_SHOP_BUY:
            to->found |= ShopOf( operands + 1 );
            break;
        case MSCREEN_ARM_UPGRADE:
            to->found |= 1 << SERVICE_SMITH;
            break;
        case MSCREEN_MAGIC_GUILD:
            to->found |= 1 << SERVICE_GUILD;
            break;
        case MSCREEN_CARD_SAVE:
            to->found |= 1 << SERVICE_SAVE;
            break;
        case MSCREEN_RELOAD:
            to->found |= 1 << SERVICE_RELOAD;
            break;
        }
    }
    return 0;
}

static u32 OfKind( s32 map, s32 kind, s32 isAnyTime )
{
    search_t search = { map, 0 };

    if ( Script_OfKind( kind ) >= 2 ) {
        Script_LookInStory( Script_OfKind( kind ), Note, &search, isAnyTime );
    }
    return search.found;
}

/* ===== Kept for the party's map ===== */

// The maps ask in every frame, and the scripts say something else only when a flag of the game has changed.
static u32  kept[KINDS];
static u8   isKept[KINDS];
static u32  keptFor;

void Services_LookAgain( s32 map )
{
    u32 sum = map + 1;
    s32 i;

    for ( i = 0; i < (s32)( sizeof( gameFlags ) / sizeof( gameFlags[0] ) ); i++ ) {
        sum = ( sum ^ gameFlags[i] ) * 0x01000193;
    }
    if ( keptFor != sum ) {
        keptFor = sum;
        memset( isKept, 0, sizeof( isKept ) );
    }
}

u32 Services_Of( s32 map, const actorDef_t *def )
{
    if ( def->anim < 0 ) {
        return 0;
    }
    if ( Script_IsOther() ) {
        return OfKind( map, def->kind, 0 );
    }
    if ( !isKept[def->kind] ) {
        isKept[def->kind] = 1;
        kept[def->kind] = OfKind( map, def->kind, 0 );
    }
    return kept[def->kind];
}

s32 Services_HasAtAnyTime( s32 map, const actorDef_t *def )
{
    return def->anim >= 0 && ( OfKind( map, def->kind, 1 ) & ~( 1u << SERVICE_SAVE ) ) != 0;
}

/* ===== Who is away ===== */

// Whose flags have it so is there or not (actorDef_t). And with each map two scripts start; some take people away that have moved on, or are
// not to be seen before something has happened.
static u8 isAway[KINDS];

static s32 NoteAway( s32 op, u8 *operands, s32 isSure, void *more )
{
    s32 kind = (s16)( operands[0] | operands[1] << 8 );

    if ( isSure && ( op == OP_SHOW || op == OP_HIDE || op == OP_PLACE ) && kind > 0 && kind < KINDS ) {
        isAway[kind] = op == OP_HIDE;
    }
    return 0;
}

void Services_BeginMap( void )
{
    const u16 *scripts = Script_Table( MAP_SCRIPTS );

    memset( isAway, 0, sizeof( isAway ) );
    if ( Script_OfKind( 0 ) >= 2 ) {
        Script_LookInStory( Script_OfKind( 0 ), NoteAway, NULL, 0 );
    }
    if ( scripts != NULL && scripts[0] >= 2 ) {
        Script_LookInStory( scripts[0], NoteAway, NULL, 0 );
    }
}

s32 Services_IsAway( const actorDef_t *def )
{
    return ( def->showFlag >= 0 && !Game_TestFlag( def->showFlag ) ) || ( def->hideFlag >= 0 && Game_TestFlag( def->hideFlag ) )
           || isAway[def->kind];
}
