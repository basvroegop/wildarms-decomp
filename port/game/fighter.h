// fighter.h -- the scripted player's hands in a battle (fighter.c), for port/sys/play.c: no type of the game or the host
#ifndef PORT_FIGHTER_H
#define PORT_FIGHTER_H

int  Fight_IsOn( void );
void Fight_Start( int encounter, int backdrop );
int  Fight_IsMenuOpen( void );
void Fight_Refresh( int lasting );
int  Fight_Order( int who, int kind, int action, int group, int slot, int force, int second );
void Fight_Begin( int onlyThem );
void Fight_Frame( int log );
int  Fight_IsMessageUp( void );
int  Fight_IsTurnOver( void );
int  Fight_Shown( void );
int  Fight_SetHp( int who, int hp );
int  Fight_SetState( int who, int state, int timer, int value );
int  Fight_WantsCross( void );
int  Fight_CheckWeaknesses( void );
int  Fight_Outcome( void );
int  Fight_Rounds( void );
void Fight_Report( const char *title );

#endif
