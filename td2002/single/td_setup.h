#ifndef TD_SETUP_H
#define TD_SETUP_H
#include <windows.h>

#define TD_TITLE   "Project TD2002"
#define TD_TITLE_W L"Project TD2002"

/* Finds the player's copy of the game, unpacking it at the first start.
 * 0: there is none; the player has been told what to do. */
int  td_setup(HINSTANCE inst);
/* 0: started again under a name the rest of the program can read. */
int  td_setup_place(int show);
void td_setup_paint(HDC dc, int w, int h, int dpi, double part);
#endif
