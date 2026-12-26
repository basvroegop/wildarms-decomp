// ui.c -- ui.h
#include <math.h>
#include <string.h>
#include "draw.h"
#include "system.h"
#include "ui.h"

#define MOST_SPOTS      100
#define DRAG            10                      // so far a finger may slip and still mean what is under it
#define SAME_PRESS      0.2                     // seconds

typedef struct {
    int     id;
    float   x, y, w, h;
} spot_t;

static spot_t   spots[MOST_SPOTS];              // of the picture that the player sees
static int      spotCount;
static int      focus, chosen = -1, isBack, isExtra, isUnderOther, wasUsed;
static device_t device = DEVICE_KEYS;
static struct {
    float   x, y, downX, downY, downScroll;
    int     isThere, isDown, isDrag, downId;
} point = { .downId = -1 };
static struct {                                 // the list of that picture; count 0: none
    int     id, count;
    list_t  *list;
    float   x, y, w, h;
} rows;

/* ===== What the player does ===== */

static spot_t *SpotOf( int id )
{
    int i;

    for ( i = 0; i < spotCount; i++ ) {
        if ( spots[i].id == id ) {
            return &spots[i];
        }
    }
    return NULL;
}

static int SpotAt( float x, float y )
{
    int i;

    for ( i = spotCount - 1; i >= 0; i-- ) {
        if ( x >= spots[i].x && x < spots[i].x + spots[i].w && y >= spots[i].y && y < spots[i].y + spots[i].h ) {
            return spots[i].id;
        }
    }
    return -1;
}

static int IsRow( int id )
{
    return rows.count && id >= rows.id && id < rows.id + rows.count;
}

static void Scroll( float to )
{
    float most = rows.count * ROW_HIGH - rows.h;

    to = to > most ? most : to;
    rows.list->scroll = to < 0 ? 0 : to;
}

static void GoToRow( int row )
{
    row = row < 0 ? 0 : row >= rows.count ? rows.count - 1 : row;
    focus = rows.id + row;
    if ( row * ROW_HIGH < rows.list->scroll ) {
        Scroll( row * ROW_HIGH );
    } else if ( ( row + 1 ) * ROW_HIGH > rows.list->scroll + rows.h ) {
        Scroll( ( row + 1 ) * ROW_HIGH - rows.h );
    }
}

// How far apart two stretches are; 0 when they have something in common.
static float Apart( float a, float lengthA, float b, float lengthB )
{
    return fmaxf( fmaxf( b - a - lengthA, a - b - lengthB ), 0 );
}

static void Go( press_t to )
{
    const spot_t    *from = SpotOf( focus );
    int             i, best = -1;
    float           least = 1e9f;

    if ( IsRow( focus ) && ( to == PRESS_UP || to == PRESS_DOWN ) ) {
        int row = focus - rows.id + ( to == PRESS_UP ? -1 : 1 );

        if ( row >= 0 && row < rows.count ) {
            GoToRow( row );
            return;
        }
    }
    if ( !from ) {
        focus = spotCount ? spots[0].id : -1;
        return;
    }
    for ( i = 0; i < spotCount; i++ ) {
        const spot_t    *at = &spots[i];
        float           ahead, aside;

        if ( at == from || ( IsRow( focus ) && IsRow( at->id ) ) ) {
            continue;
        }
        switch ( to ) {
        case PRESS_UP:      ahead = from->y - at->y - at->h; break;
        case PRESS_DOWN:    ahead = at->y - from->y - from->h; break;
        case PRESS_LEFT:    ahead = from->x - at->x - at->w; break;
        default:            ahead = at->x - from->x - from->w; break;
        }
        if ( ahead < -1 ) {
            continue;
        }
        if ( to == PRESS_UP || to == PRESS_DOWN ) {
            aside = Apart( from->x, from->w, at->x, at->w ) + fabsf( from->x + from->w - at->x - at->w ) * 0.01f;
        } else {
            aside = Apart( from->y, from->h, at->y, at->h ) + fabsf( from->y - at->y ) * 0.01f;
        }
        if ( ahead + aside * 2 < least ) {
            least = ahead + aside * 2;
            best = at->id;
        }
    }
    if ( best >= 0 ) {
        focus = best;
    }
}

// The tabulator: one thing after the other, and a list counts as one.
static void GoOn( int by )
{
    int i, was = 0;

    for ( i = 0; i < spotCount; i++ ) {
        if ( spots[i].id == focus ) {
            was = i;
        }
    }
    for ( i = 1; i <= spotCount; i++ ) {
        int id = spots[( was + spotCount + by * i ) % spotCount].id;

        if ( !IsRow( focus ) || !IsRow( id ) ) {
            focus = id;
            return;
        }
    }
}

void Ui_Press( press_t press, device_t with )
{
    static double   last;
    int             page = rows.count ? rows.h / ROW_HIGH - 1 : 0;

    // On its desktop a Steam Deck sends keys along with the buttons of its controller, Enter with A: that is one press, and the first of the two counts.
    if ( device != DEVICE_POINTER && ( with == DEVICE_KEYS ) != ( device == DEVICE_KEYS ) && System_Now() - last < SAME_PRESS ) {
        return;
    }
    last = System_Now();
    device = with;
    switch ( press ) {
    case PRESS_ACCEPT:
        chosen = SpotOf( focus ) ? focus : -1;
        break;
    case PRESS_BACK:
        isBack = 1;
        break;
    case PRESS_EXTRA:
        isExtra = 1;
        break;
    case PRESS_PAGE_UP:
    case PRESS_PAGE_DOWN:
        if ( rows.count ) {
            GoToRow( IsRow( focus ) ? focus - rows.id + ( press == PRESS_PAGE_UP ? -page : page ) : 0 );
        }
        break;
    case PRESS_FIRST:
    case PRESS_LAST:
        if ( rows.count ) {
            GoToRow( press == PRESS_FIRST ? 0 : rows.count - 1 );
        }
        break;
    case PRESS_NEXT:
    case PRESS_BEFORE:
        GoOn( press == PRESS_NEXT ? 1 : -1 );
        break;
    default:
        Go( press );
    }
}

void Ui_Point( point_t what, float x, float y )
{
    point.isThere = what != POINT_LEAVES;
    if ( what == POINT_LEAVES ) {
        return;
    }
    device = DEVICE_POINTER;
    point.x = x;
    point.y = y;
    if ( what == POINT_DOWN ) {
        point.isDown = 1;
        point.isDrag = 0;
        point.downX = x;
        point.downY = y;
        point.downId = SpotAt( x, y );
        point.downScroll = rows.count ? rows.list->scroll : 0;
    } else if ( point.isDown ) {
        int inRows = rows.count && point.downX >= rows.x && point.downX < rows.x + rows.w && point.downY >= rows.y && point.downY < rows.y + rows.h;

        if ( inRows && ( point.isDrag || fabsf( y - point.downY ) > DRAG ) ) {
            point.isDrag = 1;
            Scroll( point.downScroll + point.downY - y );
        }
        if ( what == POINT_UP ) {
            if ( !point.isDrag && point.downId >= 0 && SpotAt( x, y ) == point.downId ) {
                chosen = focus = point.downId;
            }
            point.isDown = 0;
            point.downId = -1;
        }
    }
}

void Ui_Wheel( float by )
{
    if ( rows.count ) {
        Scroll( rows.list->scroll - by * ROW_HIGH );
    }
}

/* ===== The picture ===== */

void Ui_Begin( int isCovered )
{
    isUnderOther = isCovered;
    spotCount = 0;
    rows.count = 0;
}

int Ui_End( void )
{
    int was = wasUsed;

    wasUsed = 0;
    chosen = -1;
    isBack = isExtra = 0;
    if ( point.isDown && !SpotOf( point.downId ) ) {
        point.downId = -1;                      // another page: whatever is there now was not meant
    }
    return was;
}

void Ui_Focus( int id )
{
    focus = id;
}

int Ui_HasFocus( int id )
{
    return focus == id;
}

void Ui_Over( void )
{
    Ui_Begin( 0 );
}

int Ui_Back( void )
{
    int was = isBack && !isUnderOther;

    isBack &= !was;
    wasUsed |= was;
    return was;
}

int Ui_Extra( void )
{
    int was = isExtra && !isUnderOther;

    isExtra &= !was;
    wasUsed |= was;
    return was;
}

static float Hint( float x, float y, const char *key, const char *what )
{
    float wide = fmaxf( Draw_Width( 13, key ) + 14, 24 );

    Draw_Frame( x, y, wide, 22, 7, 1.2f, INK_PALE );
    Draw_Text( x + ( wide - Draw_Width( 13, key ) ) / 2, y + 2, 13, INK_PALE, key );
    return Draw_Text( x + wide + 7, y + 2, 13, INK_PALE, what ) + 22;
}

void Ui_Hints( float x, float y, const char *back, const char *extra )
{
    static const char *const names[][4] = {
        [DEVICE_KEYS] = { "Enter", "Esc", "F2", "Page Up, Page Down" }, [DEVICE_PAD] = { "A", "B", "X", "L1, R1" }, [DEVICE_PAD_SONY] = { "Cross", "Circle", "Square", "L1, R1" }
    };

    if ( device == DEVICE_POINTER ) {
        return;
    }
    x = Hint( x, y, names[device][0], "Choose" );
    if ( back ) {
        x = Hint( x, y, names[device][1], back );
    }
    if ( extra ) {
        x = Hint( x, y, names[device][2], extra );
    }
    if ( rows.count * ROW_HIGH > rows.h ) {
        Hint( x, y, names[device][3], "Scroll" );
    }
}

static int AddSpot( int id, float x, float y, float w, float h )
{
    if ( spotCount < MOST_SPOTS ) {
        spots[spotCount++] = (spot_t){ id, x, y, w, h };
    }
    if ( chosen == id ) {
        chosen = -1;
        wasUsed = 1;
        return 1;
    }
    return 0;
}

static int IsUnder( float x, float y, float w, float h )
{
    return device == DEVICE_POINTER && point.isThere && point.x >= x && point.x < x + w && point.y >= y && point.y < y + h;
}

float Ui_ButtonWidth( const char *text )
{
    return fmaxf( Draw_Width( 18, text ) + 44, 120 );
}

int Ui_Button( int id, float x, float y, float w, float h, const char *text, button_t kind )
{
    int     isMain = kind == BUTTON_MAIN, isOne = kind >= BUTTON_CHOICE, isUnder = IsUnder( x, y, w, h ), isDown = isUnder && point.isDown;
    int     colour = isMain ? ( isDown ? 0x08447F : isUnder ? 0x0A519A : BLUE ) : isDown ? 0xDDE3EA : isUnder ? 0xE9EDF2 : isOne || kind == BUTTON_FLAT ? -1 : 0xF6F8FA;
    float   top = y + ( h - 18 * LINE_HIGH ) / 2;

    if ( colour >= 0 ) {
        Draw_Box( x, y, w, h, 6, colour );
    }
    if ( kind == BUTTON_PLAIN ) {
        Draw_Frame( x, y, w, h, 6, 1, 0xAFB8C1 );
    }
    if ( focus == id && device != DEVICE_POINTER ) {
        Draw_Frame( x - 4, y - 4, w + 8, h + 8, 9, 3, isMain ? INK : BLUE );
    }
    if ( isOne ) {
        if ( kind == BUTTON_TICKED ) {
            Draw_Box( x + 11, y + h / 2 - 9, 18, 18, 4, BLUE );
            Draw_Line( x + 15, y + h / 2, x + 19, y + h / 2 + 4, 2.2f, PAPER_WHITE );
            Draw_Line( x + 19, y + h / 2 + 4, x + 26, y + h / 2 - 5, 2.2f, PAPER_WHITE );
        } else if ( kind == BUTTON_TICK ) {
            Draw_Frame( x + 11, y + h / 2 - 9, 18, 18, 4, 2, INK_PALE );
        } else {
            Draw_Ring( x + 20, y + h / 2, 9, 2, kind == BUTTON_CHOSEN ? BLUE : INK_PALE );
        }
        if ( kind == BUTTON_CHOSEN ) {
            Draw_Ring( x + 20, y + h / 2, 5, 0, BLUE );
        }
        Draw_Path( x + 40, top, w - 50, 18, INK, text );
    } else if ( kind == BUTTON_FLAT ) {
        Draw_Path( x + 12, top, w - 20, 18, INK, text );
    } else {
        Draw_Text( x + ( w - Draw_Width( 18, text ) ) / 2, top, 18, isMain ? PAPER_WHITE : INK, text );
    }
    return AddSpot( id, x, y, w, h );
}

int Ui_List( int id, list_t *list, float x, float y, float w, float h, int count, void (*row)( int i, float x, float y, float w, int isOn ) )
{
    int     i, got = -1;
    float   all = count * ROW_HIGH;

    rows.id = id;
    rows.count = count;
    rows.list = list;
    rows.x = x;
    rows.y = y;
    rows.w = w;
    rows.h = h;
    Scroll( list->scroll );
    Draw_Box( x, y, w, h, 0, PAPER_WHITE );
    Draw_Clip( x, y, w, h );
    for ( i = list->scroll / ROW_HIGH; i < count && i * ROW_HIGH < list->scroll + h; i++ ) {
        float   top = y + i * ROW_HIGH - list->scroll, from = fmaxf( top, y ), to = fminf( top + ROW_HIGH, y + h );
        int     isOn = focus == id + i && device != DEVICE_POINTER;

        if ( isOn || ( !point.isDrag && IsUnder( x, from, w - 14, to - from ) ) ) {
            Draw_Box( x, top, w, ROW_HIGH, 0, isOn ? 0xD7E6F6 : 0xEEF2F6 );
        }
        if ( isOn ) {
            Draw_Frame( x, top, w, ROW_HIGH, 0, 2, BLUE );
        }
        row( i, x, top, w - 14, isOn );
        if ( to > from && AddSpot( id + i, x, from, w, to - from ) ) {
            got = i;
        }
    }
    if ( all > h ) {
        Draw_Box( x + w - 9, y + 3 + ( h - 6 ) * list->scroll / all, 5, ( h - 6 ) * h / all, 2.5f, 0x9AA4AF );
    }
    Draw_Clip( 0, 0, 0, 0 );
    Draw_Frame( x, y, w, h, 0, 1, EDGE );
    return got;
}
