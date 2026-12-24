// maps.c -- the scripted player's hand on a map: its effects and its scripts (port/sys/play.c)
//
// Every map brings a program of its own with effects: a sky, falling leaves, light over the whole picture. The map's rooms and
// scripts start them by number (src/cdstgNNN, mapHandlers). And its scripts are what happens there: talk, scenes, doors.
#include "common.h"
#include "main/main.h"
#include "maps.h"

// n: the effect's number, or -n to end it
void Maps_Effect( int n )
{
    Fld_CallMapProgram( n );
}

// As the game starts a script of the map (Fld_StartMapScript), but from any address. 0 while another one runs.
int Maps_Script( unsigned address )
{
    if ( fldMap.base == NULL || fldMap.script != NULL ) {
        return 0;
    }
    scriptWindows = 0;
    runFlags |= RUNF_SCRIPT;
    fldMap.script = (u8 *)address;
    fldMap.resumeOp = -1;
    fldMap.actor = -1;
    keepPartyPlace = 0;
    return 1;
}
