// achieve.h -- RetroAchievements: what achieve.c gives the page of the settings menu (achievemenu.c) and the message (achievemessage.c)
#ifndef SYS_ACHIEVE_H
#define SYS_ACHIEVE_H

typedef enum {
    ACHIEVE_OUT,                                // nobody is logged in
    ACHIEVE_ASKS,                               // the server has been asked to log in, or for the game's achievements
    ACHIEVE_AWAY,                               // it does not answer as it should; it is asked again by itself
    ACHIEVE_UNKNOWN,                            // it does not know this disc
    ACHIEVE_IN                                  // the achievements are there
} achieveState_t;

typedef struct {
    achieveState_t  state;
    const char      *name;                      // the player's there, or ""
    const char      *problem;                   // what went wrong the last time, or NULL
    int             count, earned;              // achievements
    int             points, pointsEarned;
    int             waits;                      // some have been earned that the server does not know yet
} achieveLook_t;

void Achieve_Look( achieveLook_t *to );
void Achieve_LogIn( const char *name, const char *password );       // the answer comes to Achieve_Look
void Achieve_LogOut( void );

typedef struct {
    char    title[64], text[256];               // in the letters the game has
    int     number, points, isEarned, isUnsupported;
    long    earnedAt;                           // seconds since 1970, or 0
    char    progress[24];                       // "3/10", or ""
} achieveOne_t;

int  Achieve_List( const achieveOne_t **list );             // how many; good until the next call. What has been earned comes first, the last at the top

// A text of theirs in the letters of the game's font; the rest of "to" is left alone.
void Achieve_Letters( char *to, int size, const char *text );

// For some seconds over the picture; the text gets three short lines. The next one waits for it.
void AchieveMessage_Say( const char *heading, const char *text );
void AchieveMessage_Forget( void );

#endif
