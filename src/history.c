#ifndef HISTORY
#define HISTORY

#include "gfx.c"

/*
Everything you did, for the History tab: farms you bought and sold, what you planted, what you bought at the
General Store, what you picked when something happened, and how every harvest went.
It gets saved with the game. When it fills up, the oldest lines fall off the end.
*/

#define HISTORYMAX 500
#define HISTORYLEN 84 /* fits across the screen next to the year */

struct history_line {
    int year;
    unsigned int color;
    char text[HISTORYLEN];
};

struct history_line history[HISTORYMAX];
int history_first=0,history_count=0; /* it goes around in a circle. history_first is the oldest line */
int history_year=1800;              /* the year things are happening in. play_game keeps it up to date */

void history_clear() {
    history_first=0;
    history_count=0;
}

/* line n, counting from the oldest one */
struct history_line* history_at(int n) {
    return &history[(history_first+n)%HISTORYMAX];
}

void history_add_year(int year,unsigned int color,const char* text) {
    struct history_line *line;
    int n;
    if (history_count==HISTORYMAX) { history_first=(history_first+1)%HISTORYMAX;history_count--; }
    line=history_at(history_count++);
    line->year=year;
    line->color=(color==BLUE)?CYAN:color; /* dark blue is hard to read on black */
    for (n=0;text[n]!='\0'&&n<HISTORYLEN-1;n++) { line->text[n]=text[n]; }
    line->text[n]='\0';
}

void history_add(unsigned int color,const char* text) {
    history_add_year(history_year,color,text);
}

#endif
