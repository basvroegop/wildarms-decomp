// music.h -- sound files in place of the game's music (music.c, musicfeed.c, modmusic.c)
#ifndef SYS_MUSIC_H
#define SYS_MUSIC_H

/* ===== What a mod has (modmusic.c) ===== */

#define MUSIC_NAME      24

typedef struct musicPiece_s {
    char        name[MUSIC_NAME];               // of the piece: "tune-4958D3BD", "disc-M00-1"
    char        *path;                          // of the file that plays for it
    int         rate, frames;                   // the file's
    int         repeats;
    int         from, to;                       // the frames that it repeats, "to" is the first one behind them
    int         loudness;                       // percent
    unsigned    sum;                            // another number for another file, or for something else that is said of it
    struct made_s *made;                        // it has to be made or measured first (modmade.c), and only that knows the rest; or NULL
} musicPiece_t;

struct content_s;
struct modText_s;
struct modLine_s;

int  Music_IsFolder( const char *name );                // whether a folder with this name is for sound files
int  Music_FolderHasAny( const char *path );
// These add to "music" of a mod's content. root: where the mod begins; what its mod.txt names is left out by the first, but for what lies in "within".
void Music_LoadFolder( struct content_s *of, const char *path, const struct modText_s *text, const char *root, const char *within );
void Music_LoadLine( struct content_s *of, struct modText_s *text, const struct modLine_s *line, const char *root, int counts );       // counts 0: only looks for mistakes

/* ===== From a file to samples of the game's rate, ahead on a thread of their own (musicfeed.c) ===== */

void Feed_Begin( int feed, const musicPiece_t *of, long long from );    // from: samples of 44100 a second since its beginning
void Feed_End( int feed );
// Left and right in turn. How many there were: fewer, the thread is late, or it is over. With --fast it waits for the thread.
int  Feed_Take( int feed, short *to, int count );
int  Feed_IsOver( int feed );                           // all that there was has been taken
int  Feed_HasFailed( int feed );                        // nothing could be read of it

/* ===== The pieces in force (music.c) ===== */

int  Music_ReadName( const char *text, char *to );      // whether this is the name of a piece; to: with the letters as they are to be
void Music_SetForce( struct content_s *const *mods, int count );    // with the sound locked: the music of these mods, the last one wins
void Music_LookAnew( void );                            // and then: what plays is another file perhaps
void Music_Preview( const musicPiece_t *of );           // plays it, and the game's sound is silent as long; NULL: the game's again
enum { PREVIEW_OFF, PREVIEW_WAITS, PREVIEW_PLAYS, PREVIEW_OVER, PREVIEW_FAILED };
int  Music_PreviewState( void );                        // PREVIEW_WAITS: it is being made
// What the game's side of it wants stands in port.h.

#endif
