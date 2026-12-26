// musiclevels.c -- how loud each piece of the game's music is, so that another one can be made as loud (modmusic.c, othermusic.c)
//
// In LUFS (loudness.h), over the part that repeats, as the game plays it at its own full volume. port/tools/musiclevels.py measured them and writes them here.
#include <string.h>
#include "port.h"
#include "loudness.h"

static const struct {
    const char  *name;                          // as --list-music has it
    double      level;
} levels[] = {
    { "tune-DCE85F3C",  -18.1 },
    { "tune-B3B53245",  -15.9 },
    { "tune-A44EDC6B",  -17.4 },
    { "tune-A3ABD6E4",  -21.1 },
    { "tune-1BD3B0CA",  -17.1 },
    { "tune-6CDBFE9C",  -17.3 },
    { "tune-3C660A93",  -16.6 },
    { "tune-4B28AF62",  -15.6 },
    { "tune-0E31051A",  -17.7 },
    { "tune-9EA1A60B",  -17.2 },
    { "tune-20FE4400",  -16.7 },
    { "tune-74DE165E",  -18.0 },
    { "tune-D1856EAA",  -18.7 },
    { "tune-C66845F8",  -15.6 },
    { "tune-92BEB1B8",  -16.7 },
    { "tune-FA7912B1",  -16.9 },
    { "tune-7235F5AE",  -16.6 },
    { "tune-DF2E6A2E",  -16.7 },
    { "tune-4AE92771",  -16.8 },
    { "tune-5B356AC3",  -20.1 },
    { "tune-D1BDAA6D",  -17.7 },
    { "tune-6F3648CB",  -17.2 },
    { "tune-5095CD56",  -15.3 },
    { "tune-B56E4620",  -19.1 },
    { "tune-8E16DD1E",  -17.0 },
    { "tune-E675964C",  -25.0 },
    { "tune-FE42788F",  -16.7 },
    { "tune-BDAB0873",  -18.6 },
    { "tune-B3E929E1",  -14.9 },
    { "tune-B6F6509A",  -16.6 },
    { "tune-B4C6584B",  -15.2 },
    { "tune-5141A017",  -16.3 },
    { "tune-026D4B93",  -16.4 },
    { "tune-5443AEEB",  -19.4 },
    { "tune-2E76710B",  -16.7 },
    { "tune-A9503C36",  -14.6 },
    { "tune-88FA5BEF",  -17.3 },
    { "tune-18FB46B5",  -17.9 },
    { "tune-F02EB1FF",  -16.4 },
    { "tune-EA454FCA",  -15.2 },
    { "tune-358C5799",  -16.4 },
    { "tune-85ACB35B",  -15.9 },
    { "tune-985BBBE2",  -19.7 },
    { "tune-73E9E5C2",  -22.8 },
    { "tune-D4BFD22B",  -16.0 },
    { "tune-7B6245BA",  -18.2 },
    { "tune-3DB771F7",  -17.5 },
    { "tune-57D447A4",  -17.0 },
    { "tune-015CC3E1",  -16.5 },
    { "tune-FCEEB9CD",  -16.4 },
    { "tune-A66D7471",  -20.2 },
    { "tune-35146A4A",  -17.7 },
    { "tune-A2AD80A7",  -16.2 },
    { "tune-E220A358",  -14.8 },
    { "tune-C30A4A61",  -14.2 },
    { "tune-2726A22B",  -19.0 },
    { "tune-2F238DA0",  -15.9 },
    { "tune-C3549C3C",  -15.8 },
    { "tune-7874E3FC",  -16.5 },
    { "tune-7D6ED974",  -15.5 },
    { "tune-C2170AD1",  -19.0 },
    { "tune-3FD01090",  -16.1 },
    { "tune-43EC3CF9",  -17.5 },
    { "tune-4F2CB007",  -17.0 },
    { "tune-3BBD1200",  -17.7 },
    { "tune-04AC9381",  -19.1 },
    { "tune-01634508",  -17.8 },
    { "tune-C1353674",  -14.7 },
    { "tune-9F25AED1",  -15.5 },
    { "disc-WAOP-1",    -16.8 },
    { "disc-M00-0",     -13.8 },
    { "disc-M00-1",     -16.8 },
    { "disc-M00-2",     -15.6 },
    { "disc-M00-3",     -12.6 },
    { "disc-M00-4",     -11.9 },
    { "disc-M00-5",     -26.9 },
    { "disc-M00-6",     -14.6 },
    { "disc-M00-7",     -17.8 },
    { "disc-M01-0",     -15.4 },
    { "disc-M01-1",     -19.7 },
    { "disc-M01-2",     -24.6 },
    { "disc-M01-3",     -20.2 },
    { "disc-M01-4",     -16.4 },
    { "disc-M01-5",     -14.3 },
    { "disc-M01-6",     -20.5 },
    { "disc-M01-7",     -17.8 },
};

double MusicLevel_Of( const char *name )
{
    int i;

    for ( i = 0; i < (int)( sizeof( levels ) / sizeof( levels[0] ) ); i++ ) {
        if ( !strcmp( levels[i].name, name ) ) {
            return levels[i].level;
        }
    }
    return LOUDNESS_NONE;
}
