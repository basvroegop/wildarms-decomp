// idle.c -- the fighters go on waiting while the menu of a battle is open (option "Idle in menus")
//
// In the original party and monsters freeze as soon as the menu opens: Btl_AnimateObjs does nothing while RUNF_MENU is set. With the
// option those who only stand and wait go on breathing. This is for the eye alone. The game keeps its own animations where they stood, and
// all of its memory is at every moment what it is without the option, the lists it draws from as well.
//
// 1. Who. Before each Btl_AnimateObjs (port/sys/before.S) Idle_Step looks for fighters that stand, have nothing to do (UNITH_IDLE) and are
//    in an animation that goes round and round. Each gets a second set of parts and of the place in the animation, and the game's own
//    Btl_AnimateObj moves that, at the pace of a battle: two of three pictures. Who sleeps, is down or is held in a pose has an animation
//    that is marked as done, and stands still as ever.
// 2. The picture. The game draws its fighters as always (Btl_DrawObjs). Then the same function runs once more, on copies: of the battle's
//    context, of the fighters and of their models, which have the primitives in them, and with two ordering tables of our own.
//    Nothing of that is the game's memory. While its list is drawn (DrawOTag), and only then, the entries of its tables lead to our fighters
//    in place of its own (Idle_PutIn, Idle_TakeOut).
// 3. The way back. There is none that one could see: when the menu closes, a fighter goes on from where the player sees it, with the
//    game's steps, for as long as the game leaves it in the same animation. That ends when it does something, is hit or falls. The game cuts to that
//    from any place of the waiting anyway. To run round to the game's own place would be seen: some two seconds of hasty breathing after
//    each turn's menu, or a jump.
//
// What goes by the place of a fighter and not by its pose stands as still as before: the arrow, the numbers, the bars (enemies.c).
//
// For "60 fps" a corner of our copies has the name of the game's own (Idle_Home), so the picture between two finds it again, also from the
// last picture before the menu to the first one in it.
#include "common.h"
#include "main/main.h"
#include "main/btl_local.h"
#include "main/btl_main.h"
#include "main/btl_anim.h"
#include "main/btl_draw.h"
#include "main/btl_turn.h"
#include "gte.h"
#include "../psyq/between.h"
#include "scene.h"
#include "idle.h"

#define PARTS           32              // of a model
#define SHADOW_VERTS    1200            // btlCtx_t.shadowVerts
#define TABLES          2               // the shadows' table, and the models'
#define ENTRIES         0x800           // of the larger one
#define MESHES_SIZE     0x60000         // a battle's models together, without their corners: 230 KB at most in the 420 groups of monsters
#define SPANS           ( 2 * FIGHTERS + 2 )

extern __typeof__( Btl_DrawObjs ) __real_Btl_DrawObjs;

extern int  idleInMenus;                // the option (port/sys/settings.c)
extern void Log_Always( const char *format, ... );

int         idleMoving = 0;                // fighters whose picture is not the game's: before.S comes here to draw them
int         idleDrawing = 0;               // Idle_BeforeFigures has been, Idle_AfterFigures comes

/* ===== Who waits ===== */

typedef struct {
    s32         isOn;
    u_long      start;                  // the first word of its animation: another file has come to that place when it changes
    MATRIX      matrices[PARTS];        // what the game has in btlCtx_t.partMatrices and partFlags
    s16         flags[PARTS];
} waiting_t;

static waiting_t    waiting[FIGHTERS];
static btlObj_t     moved[FIGHTERS];    // of these only parts and anim are used
static s32          ownClock;           // btlCtx_t.clock as it would go on

/* ===== What is drawn from ===== */

static struct {
    btlCtx_t    ctx;
    btlObj_t    objs[FIGHTERS];
    SVECTOR     shadowVerts[SHADOW_VERTS];
    u8          meshes[MESHES_SIZE];
} copy;

typedef struct {
    const u8    *from, *home;
    u32         size;
} span_t;

static span_t   spans[SPANS];           // of the copy, and where the game has the same
static s32      spanCount, lastSpan;

static const s32    entryCounts[TABLES] = { 0x200, 0x800 };
static u_long   before[TABLES][ENTRIES], ours[TABLES][ENTRIES];

static struct {
    u_long      *entry;
    u_long      games, ours;            // what the fighters begin with in this entry
} changes[TABLES * ENTRIES];
static s32      changeCount;            // not 0: the list that will be drawn next is to have our fighters
static s32      shown;                  // which of them move, as bits

static struct {
    u_long      *tag, was;
} undo[TABLES * ENTRIES];
static s32      undoCount;

static u8       views[FIGHTERS * sizeof( btlObjViews[0] )];     // the game's: the second drawing leaves some words of its own there
static u_long   **tables;               // of the picture that the game puts together now
static s32      buffer, betweenWas;

// memcpy is the game's own here, which goes byte by byte. The sizes are multiples of 4.
static void Copy( void *to, const void *from, u32 size )
{
#ifdef __wasm__
    __builtin_memcpy( to, from, size );
#else
    u32 words = size / 4;

    __asm__ volatile( "rep movsl" : "+D"( to ), "+S"( from ), "+c"( words ) : : "memory" );
#endif
}

void Idle_Forget( void )
{
    s32 i;

    for ( i = 0; i < FIGHTERS; i++ ) {
        waiting[i].isOn = 0;
    }
    idleMoving = changeCount = undoCount = spanCount = idleDrawing = 0;
}

/* ===== The waiting ===== */

#define ANIM_DONE       0x1             // btlObjAnim_t.flags
#define ANIM_ONCE       0x4

// Whether the game still has the fighter in the animation that ours goes on with; begun anew is the same one.
static s32 IsSame( const btlObj_t *obj, s32 i )
{
    const btlObjAnim_t *anim = &moved[i].anim;

    return ( obj->flags & OBJF_LIVE ) && obj->anim.next == anim->next && obj->anim.firstFile == anim->firstFile && obj->anim.file == anim->file
           && !( obj->anim.flags & ANIM_ONCE ) && *(const u_long *)anim->file == waiting[i].start;
}

static void Begin( btlCtx_t *ctx, btlUnit_t *unit )
{
    s32         i = unit->objId;
    btlObj_t    *obj = &btlObjs[i];

    if ( waiting[i].isOn || !( obj->flags & OBJF_LIVE ) || unit->handler != UNITH_IDLE || !Btl_IsStanding( unit )
         || obj->anim.loaded != obj->anim.next || ( obj->anim.flags & ( ANIM_DONE | ANIM_ONCE ) ) ) {
        return;
    }
    Copy( moved[i].parts, obj->parts, sizeof( obj->parts ) );
    moved[i].anim = obj->anim;
    waiting[i].start = *(const u_long *)obj->anim.file;
    Copy( waiting[i].matrices, ctx->partMatrices[i], sizeof( waiting[i].matrices ) );
    Copy( waiting[i].flags, ctx->partFlags[i], sizeof( waiting[i].flags ) );
    waiting[i].isOn = 1;
    if ( !idleMoving++ ) {
        Copy( copy.shadowVerts, ctx->shadowVerts, sizeof( copy.shadowVerts ) );
    }
}

static void BeginAll( btlCtx_t *ctx )
{
    s32 i, j;

    for ( i = -1; i < ctx->groups.count; i++ ) {
        btlGroup_t *group = &ctx->groups.group[i < 0 ? GROUP_PARTY : ctx->groups.ids[i]];

        for ( j = 0; j < group->count; j++ ) {
            Begin( ctx, &group->unit[group->ids[j]] );
        }
    }
}

// The states in which a battle goes on, from its first menu to its end: only there it is still the same battle.
static s32 IsFighting( const btlCtx_t *ctx )
{
    switch ( ctx->state ) {
    case BTL_STATE_ENCOUNTER:
    case BTL_STATE_INPUT:
    case BTL_STATE_RUN_FAILED:
    case BTL_STATE_TURN:
    case BTL_STATE_NEXT_UNIT:
    case BTL_STATE_PARTY_ACT:
    case BTL_STATE_MONSTER_ACT:
    case BTL_STATE_ACTED:
    case BTL_STATE_TURN_END:
        return 1;
    }
    return 0;
}

static void Animate( s32 i )
{
    btlObj_t *games = btlObjs;

    btlObjs = moved;
    Btl_AnimateObj( i, &copy.ctx );
    btlObjs = games;
    Copy( waiting[i].matrices, copy.ctx.partMatrices[i], sizeof( waiting[i].matrices ) );
    Copy( waiting[i].flags, copy.ctx.partFlags[i], sizeof( waiting[i].flags ) );
}

// Before Btl_AnimateObjs, in every picture of a battle.
void Idle_Step( btlCtx_t *ctx )
{
    s32         inMenu = ( runFlags & RUNF_MENU ) != 0, i;
    gteState_t  unit = gte;
    gteNotes_t  notes = gteNotes;

    if ( !IsFighting( ctx ) ) {
        Idle_Forget();
        return;
    }
    for ( i = 0; i < FIGHTERS; i++ ) {
        if ( waiting[i].isOn && !IsSame( &btlObjs[i], i ) ) {
            waiting[i].isOn = 0;
            idleMoving--;
        }
    }
    if ( inMenu ) {
        BeginAll( ctx );
    }
    // as Btl_AnimateObjs: of each three pictures a fighter moves in two
    ownClock = ( inMenu ? ownClock % 0x600 : ctx->clock ) + ctx->clockStep;
    for ( i = 0; i < FIGHTERS; i++ ) {
        if ( waiting[i].isOn && ( ( vsyncMode & 1 ) || ( ownClock % 0x200 == 0 && i % 3 != ownClock / 0x200 - 1 ) ) ) {
            moved[i].anim.flags = btlObjs[i].anim.flags;
            Animate( i );
        }
    }
    gte = unit;
    gteNotes = notes;
}

/* ===== The copies ===== */

const void *Idle_Home( const void *at )
{
    u32 way = (const u8 *)at - spans[lastSpan].from;
    s32 i;

    if ( (u32)( (const u8 *)at - (const u8 *)&copy ) >= sizeof( copy ) || spanCount == 0 ) {
        return at;
    }
    if ( way < spans[lastSpan].size ) {
        return spans[lastSpan].home + way;
    }
    for ( i = 0; i < spanCount; i++ ) {
        way = (const u8 *)at - spans[i].from;
        if ( way < spans[i].size ) {
            lastSpan = i;
            return spans[i].home + way;
        }
    }
    return at;
}

static void AddSpan( const void *from, const void *home, u32 size )
{
    spans[spanCount].from = from;
    spans[spanCount].home = home;
    spans[spanCount++].size = size;
}

// How much of a model's file is lists and records: what the drawing writes to is in there.
static u32 SizeOf( const btlMesh_t *mesh )
{
    const u_long    *cursor = (const u_long *)( mesh->data + 0xC );
    s32             groups = *cursor++, blocks;
    u32             most = 0, end;

    for ( ; groups > 0; groups-- ) {
        for ( blocks = *cursor++; blocks > 0; blocks-- ) {
            const btlMeshBlock_t    *block = (const btlMeshBlock_t *)( mesh->data + *cursor );
            u32                     size;

            switch ( block->kind & 0xF ) {
            case 0x8:   size = sizeof( btlMeshFT3_t );  break;
            case 0xA:   size = sizeof( btlMeshGT3_t );  break;
            case 0xC:   size = sizeof( btlMeshF3_t );   break;
            default:    size = sizeof( btlMeshG3_t );   break;
            }
            end = *cursor++ + sizeof( *block ) + ( block->count ? block->count : 1 ) * size;
            most = end > most ? end : most;
        }
    }
    end = (const u8 *)cursor - mesh->data;
    return end > most ? end : most;
}

// The copy begins with the game's primitives, for their colours and textures. The corners' places are only read, and stay the game's.
static s32 CopyMesh( btlMesh_t *mesh, u32 *used )
{
    u32 size = SizeOf( mesh );

    if ( size > sizeof( copy.meshes ) - *used ) {
        static s32 told;

        if ( !told++ ) {
            Log_Always( "idle: no room for a model of %u bytes, %u are taken", size, *used );
        }
        return 0;
    }
    Copy( copy.meshes + *used, mesh->data, size );
    AddSpan( copy.meshes + *used, mesh->data, size );
    mesh->data = copy.meshes + *used;
    *used += size;
    return 1;
}

static s32 CopyMeshes( void )
{
    u32 used = 0;
    s32 i;

    for ( i = 0; i < FIGHTERS; i++ ) {
        btlObj_t *obj = &copy.objs[i];

        if ( !( obj->flags & OBJF_LIVE ) || btlObjs[i].depth == 0 ) {
            continue;                   // the game has just found that it is not in the picture
        }
        if ( !CopyMesh( &obj->mesh, &used ) || ( ( obj->shadow & 1 ) && !CopyMesh( &obj->shadowMesh, &used ) ) ) {
            return 0;
        }
        obj->shadowMesh.shadowVerts = (u8 *)copy.shadowVerts + ( obj->shadowMesh.shadowVerts - (u8 *)btlCtx->shadowVerts );
    }
    return 1;
}

/* ===== The picture ===== */

// Before Btl_DrawObjs: what it starts from.
void Idle_BeforeFigures( u_long **ot, s32 buf )
{
    s32 i;

    spanCount = lastSpan = changeCount = 0;
    if ( !idleInMenus ) {
        Idle_Forget();                  // switched off in the port's menu
        return;
    }
    Copy( &copy.ctx, btlCtx, sizeof( copy.ctx ) );
    Copy( copy.objs, btlObjs, sizeof( copy.objs ) );
    for ( i = 0; i < TABLES; i++ ) {
        Copy( before[i], ot[1 + i], entryCounts[i] * sizeof( u_long ) );
    }
    tables = ot;
    buffer = buf;
    idleDrawing = 1;
    betweenWas = betweenOn;             // the corners of the game's fighters are not those of the picture
    betweenOn = 0;
}

static void DrawOurs( void )
{
    btlCtx_t    *ctx = btlCtx;
    btlObj_t    *objs = btlObjs;
    u_long      *ot[4] = { tables[0], ours[0], ours[1], tables[3] };
    SVECTOR     v;
    VECTOR      out;
    s32         i;

    for ( i = 0; i < TABLES; i++ ) {
        Copy( ours[i], before[i], entryCounts[i] * sizeof( u_long ) );
    }
    for ( i = shown = 0; i < FIGHTERS; i++ ) {
        if ( waiting[i].isOn ) {
            shown |= ( moved[i].anim.flags & ANIM_DONE ? 0 : 1 ) << i;
            Copy( copy.ctx.partMatrices[i], waiting[i].matrices, sizeof( waiting[i].matrices ) );
            Copy( copy.ctx.partFlags[i], waiting[i].flags, sizeof( waiting[i].flags ) );
        }
    }
    AddSpan( copy.objs, btlObjs, sizeof( copy.objs ) );
    AddSpan( copy.shadowVerts, btlCtx->shadowVerts, sizeof( copy.shadowVerts ) );
    copy.ctx.shadowVerts = copy.shadowVerts;
    Copy( views, btlObjViews, sizeof( views ) );
    btlCtx = &copy.ctx;
    btlObjs = copy.objs;
    __real_Btl_DrawObjs( ot, buffer, &v, &out );
    btlCtx = ctx;
    btlObjs = objs;
    Copy( btlObjViews, views, sizeof( views ) );
}

// Right after Btl_DrawObjs: nothing else is in those tables yet.
void Idle_AfterFigures( void )
{
    gteState_t  unit = gte;
    gteNotes_t  notes = gteNotes;
    s32         i, j;

    idleDrawing = 0;
    betweenOn = betweenWas;
    if ( CopyMeshes() ) {
        DrawOurs();
        for ( i = 0; i < TABLES; i++ ) {
            for ( j = 1; j < entryCounts[i]; j++ ) {        // what lies in entry 0 is never drawn: main links the next table there
                if ( ours[i][j] != before[i][j] || tables[1 + i][j] != before[i][j] ) {
                    changes[changeCount].entry = &tables[1 + i][j];
                    changes[changeCount].games = tables[1 + i][j] & 0xFFFFFF;
                    changes[changeCount++].ours = ours[i][j] & 0xFFFFFF;
                }
            }
        }
    }
    gte = unit;
    gteNotes = notes;
}

// The game has added effects and the like in front of its fighters since. So the tag that leads to these is somewhere behind the entry.
int Idle_PutIn( void )
{
    s32 i, left, isAny = changeCount;

    for ( i = undoCount = 0; i < changeCount; i++ ) {
        u_long *tag = changes[i].entry;

        for ( left = 5000; left > 0 && ( *tag & 0xFFFFFF ) != changes[i].games; left-- ) {
            u_long next = *tag & 0xFFFFFF;

            tag = (u_long *)( next < 0x200000 ? next | 0x80000000 : next );
        }
        if ( left > 0 ) {
            undo[undoCount].tag = tag;
            undo[undoCount++].was = *tag;
            *tag = ( *tag & 0xFF000000 ) | changes[i].ours;
        }
    }
    changeCount = 0;
    return isAny ? shown : 0;
}

void Idle_TakeOut( void )
{
    while ( undoCount > 0 ) {
        undoCount--;
        *undo[undoCount].tag = undo[undoCount].was;
    }
}
