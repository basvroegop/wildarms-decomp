// libetc.c -- libetc: callbacks, the vertical blank and its controller functions
#include <sys/types.h>
#include <libetc.h>
#include "port.h"
#include "interrupt.h"
#include "../include/quickwipe.h"
#include "film.h"
#include "middle.h"
#include "../include/moment.h"
#include "state.h"

static void (*vsyncCallback)( void );
static int  delivered;                      // vertical blanks the game has had
static int  lastVSync;                      // the vertical blank and the line VSync last returned at
static int  lastLine;
static unsigned lastTime;                   // the same in microseconds
static int  blocked, running;

int Interrupt_Block( int on )
{
    int before = blocked;

    blocked = on;
    return before;
}

void Interrupt_Deliver( void )
{
    int now = Clock_VBlanks();

    if ( blocked || running ) {
        return;                             // delivered as soon as they may
    }
    running = 1;
    if ( delivered == 0 ) {
        delivered = now;                    // the first call of a program: what passed before was not for it
    }
    if ( now - delivered > 60 ) {
        Log_Print( LOG_SYS, "%d vertical blanks behind, skipped", now - delivered );
        delivered = now - 1;
    }
    while ( delivered < now ) {
        delivered++;
        Port_Apart( Pad_Refresh );
        if ( vsyncCallback ) {
            vsyncCallback();
        }
        Port_Apart( Sound_VBlank );
        if ( achievements ) {
            Port_Apart( Achievements_Frame );
        }
    }
    running = 0;
}

int ResetCallback( void )
{
    Log_Print( LOG_SYS, "ResetCallback()" );
    vsyncCallback = 0;
    return 0;
}

int StopCallback( void )
{
    Log_Print( LOG_SYS, "StopCallback()" );
    vsyncCallback = 0;
    return 0;
}

int VSyncCallback( void (*f)() )
{
    int before = (int)vsyncCallback;

    Log_Print( LOG_SYS, "VSyncCallback( %p )", f );
    vsyncCallback = f;
    return before;
}

static int wantedVBlank;                    // the one the game waits for: then it shows its next picture

static void HostVBlank( void )
{
    int ofBattle = BattleSpeed_Now(), speed = Forward_Speed();      // they have to hear of every one, the battle first

    // The fades around the hidden start of a battle are too short to be shown at twice the speed or more
    Clock_SetSpeed( rushing ? RUSH_SPEED : QuickWipe_IsFading() || !Rush_IsLight() ? 1 : speed > ofBattle ? speed : ofBattle );
    if ( Clock_VBlanks() + 1 >= wantedVBlank || Clock_Speed() > 1 ) {
        Screen_NextComes();
    }
    Clock_WaitVBlank();
    Rush_VBlank();
    if ( Clock_VBlanks() < wantedVBlank ) {
        Middle_Show();
    }
    Screen_VBlank( Clock_VBlanks() >= wantedVBlank );
    Card_VBlank();
    Settings_VBlank();
}

static void WaitVBlank( void )
{
    Port_Apart( HostVBlank );
    Interrupt_Deliver();
}

// The fast clock, and fast forward's, stands still without this: it goes to the next vertical blank.
void Interrupt_Wait( void )
{
    if ( clockFast || Clock_Speed() > 1 ) {
        WaitVBlank();
    } else {
        Clock_Pause();
        Interrupt_Deliver();
    }
}

static int frameBlanks;                     // what the game waits for now

static void EndFrame( void )
{
    Fine_Pace( Clock_Microseconds() - lastTime - Middle_Took(), frameBlanks );
}

static void BeginFrame( void )
{
    lastTime = Clock_Microseconds();
    Middle_NextFrame( frameBlanks );
}

// The microseconds until the vertical blank after the one that brought the picture on the screen, if the game's next picture comes
// later than that: it has waited for two or more the last time. Late: until the one that the game's next picture is for.
int VSync_Room( int isLate )
{
    return frameBlanks < 2 ? 0 : Clock_Until( lastVSync + ( isLate ? frameBlanks : 1 ) );
}

int VSync( int mode )
{
    int lines;

    Interrupt_Deliver();
    if ( mode < 0 ) {
        return Clock_VBlanks();
    }
    lines = Clock_Lines() - lastLine;
    if ( mode == 1 ) {
        return lines;
    }
    frameBlanks = mode > 1 ? mode : 1;
    Port_Apart( EndFrame );
    // The game has done its work for a frame and waits: the moment for the port's own maps and menu.
    State_Look( __builtin_frame_address( 0 ) );
    MiniMap_Frame( !running && !Film_IsPlaying() );
    HpBars_Frame();
    Lower_Frame();
    BattleSpeed_Frame();
    SetMenu_Look( !running && !Film_IsPlaying() );
    Mods_Frame();
    Pause_NextFrame();
    Port_Apart( Rush_NextFrame );
    if ( !running ) {
        QuickSave_Frame( Film_IsPlaying() );
        Leave_Frame();
    }
    mode = State_Frame( mode );
    // at least one vertical blank, and at least mode of them since the last call
    wantedVBlank = lastVSync + mode;
    do {
        WaitVBlank();
    } while ( Clock_VBlanks() < wantedVBlank );
    lastVSync = Clock_VBlanks();
    lastLine = Clock_Lines();
    Port_Apart( BeginFrame );
    return lines;
}

/* ===== The controllers, for a game without the BIOS's (boot, opening, the attract mode) ===== */

void PadInit( int mode )
{
    Log_Print( LOG_PAD, "PadInit( %d )", mode );
}

void PadStop( void )
{
    Log_Print( LOG_PAD, "PadStop()" );
}

// both controllers in one word, the first in the low half, a held button is a 1 bit
u_long PadRead( int id )
{
    u_long  held = 0;
    int     port;

    Interrupt_Deliver();
    for ( port = 0; port < 2; port++ ) {
        unsigned buttons = Input_Buttons( port );

        held |= ( ( buttons & 0xFF ) << 8 | buttons >> 8 ) << port * 16;
    }
    return held;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, delivered, lastVSync, lastLine, blocked, running );
STATE_CONSOLE( 1, vsyncCallback );
STATE_OUT( "of this computer, or set before it is used", lastTime, frameBlanks, wantedVBlank );
