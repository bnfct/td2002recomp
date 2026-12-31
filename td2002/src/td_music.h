/* The player's own songs, from the "Custom Music" folder beside the program,
 * and what is known about the song that plays. td_music.c is compiled into
 * both programs (the menus and the race). */
#ifndef TD_MUSIC_H
#define TD_MUSIC_H

#include <stdint.h>

#define TDM_ID 0x54444D43u              /* our soundtrack's id, for the game */
#define TDM_MINUTES 9                   /* longer songs are left out         */

int  tdm_scan(void);                    /* looks into the folder; how many   */
int  tdm_count(void);
void tdm_play(int index);               /* from now on tdm_fill gives it     */
void tdm_default(const char *path);     /* one of the game's own plays       */
int  tdm_custom(void);
int  tdm_index(void);                   /* the song heard now                */
void tdm_fill(void *pcm, uint32_t bytes);       /* 44100 Hz, stereo, 16 bit  */

struct tdm_song { char title[96], artist[96], album[96]; };
int  tdm_info(struct tdm_song *s);      /* 0 when there is nothing to tell   */

#endif
