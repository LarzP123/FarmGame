#ifndef GFX
#define GFX

extern void int_to_str(int num,char* buf);
extern unsigned long my_strlen(const char* s);
extern void* my_memcpy(void* dst,const void* src,unsigned long n);

#ifdef _WIN32
    #include "gfxwindows.c"
#else
    #include "gfxlinux.c"
#endif
#include "language.c"
#include "initfarmsetup.c"

struct button {
    int left_x,top_y,right_x,bot_y;
    struct button* next_button;
    int user_input;
};

struct button* but_iter=NULL; /* circular linked list */

void gfx_put_pixel(int x,int y,unsigned int color) {
    if ((unsigned int)x>=SCREENW||(unsigned int)y>=SCREENH) { return; } /* off screen would be off the end of the frame buffer */
    frame_buffer[y*SCREENW+x]=color;
}

void gfx_hline(int x_0,int x_1,int y,unsigned int color) {
    unsigned int *pixel;
    int pixel_iter;
    if ((unsigned int)y>=SCREENH) { return; }
    if (x_0<0) { x_0=0; }
    if (x_1>=SCREENW) { x_1=SCREENW-1; }
    if (x_0>x_1) { return; } /* entirely off screen. Without this pixel_iter goes negative and we write forever */
    pixel=frame_buffer+y*SCREENW+x_0;
    pixel_iter=x_1-x_0+1;
    while (pixel_iter--) { *pixel++=color; }
}

void gfx_vline(int x,int y_0,int y_1,unsigned int color) {
    unsigned int *pixel;
    int pixel_iter;
    if ((unsigned int)x>=SCREENW) { return; }
    if (y_0<0) { y_0=0; }
    if (y_1>=SCREENH) { y_1=SCREENH-1; }
    if (y_0>y_1) { return; }
    pixel=frame_buffer+y_0*SCREENW+x;
    pixel_iter=y_1-y_0+1;
    while (pixel_iter--) { *pixel=color;pixel+=SCREENW; }
}

void gfx_rect(int left_x,int top_y,int width,int height,unsigned int color) {
    gfx_hline(left_x,left_x+width-1,top_y,color);
    gfx_hline(left_x,left_x+width-1,top_y+height-1,color);
    gfx_vline(left_x,top_y,top_y+height-1,color);
    gfx_vline(left_x+width-1,top_y,top_y+height-1,color);
}

void gfx_rect_fill(int left_x,int top_y,int width,int height,unsigned int color) {
    int row;
    for (row=top_y;row<top_y+height;row++) {
        gfx_hline(left_x,left_x+width-1,row,color);
    }
}

void gfx_rect_hatch(int left_x,int top_y,int width,int height,unsigned int color,int spacing) {
    int x_iter,y_iter;
    for (y_iter=0;y_iter<height;y_iter++) {
        for (x_iter=0;x_iter<width;x_iter++) {
            if (((x_iter+y_iter)%spacing)==0) {
                gfx_put_pixel(left_x+x_iter,top_y+y_iter,color);
            }
        }
    }
}

void gfx_line(int x_0,int y_0,int x_1,int y_1,unsigned int color) {
    /* Bresenham's line. Steps one pixel at a time and keeps track of how far off the true line we are */
    int delta_x=abs_val(x_1-x_0),delta_y=-abs_val(y_1-y_0);
    int step_x=(x_0<x_1)?1:-1,step_y=(y_0<y_1)?1:-1;
    int err=delta_x+delta_y,err_2;
    while (1) {
        gfx_put_pixel(x_0,y_0,color);
        if (x_0==x_1&&y_0==y_1) { break; }
        err_2=2*err;
        if (err_2>=delta_y) { err+=delta_y;x_0+=step_x; }
        if (err_2<=delta_x) { err+=delta_x;y_0+=step_y; }
    }
}

void gfx_circle(int center_x,int center_y,int radius,unsigned int color) {
    /* midpoint circle. Draws one eighth of the circle and mirrors it */
    int x_iter=radius,y_iter=0,err=1-radius;
    while (x_iter>=y_iter) {
        gfx_put_pixel(center_x+x_iter,center_y+y_iter,color);
        gfx_put_pixel(center_x+y_iter,center_y+x_iter,color);
        gfx_put_pixel(center_x-y_iter,center_y+x_iter,color);
        gfx_put_pixel(center_x-x_iter,center_y+y_iter,color);
        gfx_put_pixel(center_x-x_iter,center_y-y_iter,color);
        gfx_put_pixel(center_x-y_iter,center_y-x_iter,color);
        gfx_put_pixel(center_x+y_iter,center_y-x_iter,color);
        gfx_put_pixel(center_x+x_iter,center_y-y_iter,color);
        y_iter++;
        if (err<0) {
            err+=2*y_iter+1;
        } else {
            x_iter--;
            err+=2*(y_iter-x_iter)+1;
        }
    }
}

int approx_angle(int delta_x,int delta_y) {
    /* degrees clockwise from straight up. For a pie chart atan(x) is close enough to 45*x */
    int abs_x=abs_val(delta_x),abs_y=abs_val(delta_y),angle;
    if (abs_x==0&&abs_y==0) { return 0; }
    angle=(abs_x<=abs_y)?45*abs_x/abs_y:90-45*abs_y/abs_x;
    if (delta_x>=0) { return (delta_y<0)?angle:180-angle; }
    return (delta_y>=0)?180+angle:360-angle;
}

void gfx_pie(int center_x,int center_y,int radius,int* values,int count,const unsigned int* colors) {
    int x_iter,y_iter,slice,angle,total=0,acc=0;
    int slice_end[16];

    for (slice=0;slice<count;slice++) { total+=values[slice]; }
    if (total<=0) { return; }
    for (slice=0;slice<count;slice++) {
        acc+=values[slice];
        slice_end[slice]=360*acc/total;
    }

    for (y_iter=-radius;y_iter<=radius;y_iter++) {
        for (x_iter=-radius;x_iter<=radius;x_iter++) {
            if (x_iter*x_iter+y_iter*y_iter>radius*radius) { continue; }
            angle=approx_angle(x_iter,y_iter);
            for (slice=0;slice<count-1&&angle>=slice_end[slice];slice++) { }
            gfx_put_pixel(center_x+x_iter,center_y+y_iter,colors[slice]);
        }
    }
    gfx_circle(center_x,center_y,radius,WHITE);
}

int gfx_draw_char(int char_x,int char_y,char char_in,unsigned int color) {
    int x_iter,y_iter,char_index=(unsigned char)char_in-32;
    unsigned char char_bitmap;
    if (char_index<0||char_index>95) { return 0; }
    for (x_iter=0;x_iter<8;x_iter++) {
        char_bitmap=gfx_font[char_index][x_iter];
        for (y_iter=0;y_iter<8;y_iter++) {
            if (char_bitmap&(0x80>>y_iter)) {
                gfx_put_pixel(char_x+y_iter,char_y+x_iter,color);
            }
        }
    }
    return char_x+8;
}

/* draws text as it is, without translating it. For things like mineral names that have to stay short */
int gfx_draw_raw(int char_x,int char_y,const char *string,unsigned int color) {
    while (*string) {
        if (*string=='\n') {
            char_x=0;char_y+=8;
        } else {
            gfx_draw_char(char_x,char_y,*string,color);
            if ((char_x+=8)+8>SCREENW) {
                char_x=0;char_y+=8;
            }
        }
        string++;
    }
    return char_x;
}

int gfx_draw_string(int char_x,int char_y,const char *string,unsigned int color) {
    return gfx_draw_raw(char_x,char_y,tr(string),color);
}

/* draws a char blown up so every pixel of the font is a scale x scale square */
int gfx_draw_big_char(int char_x,int char_y,char char_in,int scale,unsigned int color) {
    int x_iter,y_iter,char_index=(unsigned char)char_in-32;
    unsigned char char_bitmap;
    if (char_index<0||char_index>95) { return char_x; }
    for (y_iter=0;y_iter<8;y_iter++) {
        char_bitmap=gfx_font[char_index][y_iter];
        for (x_iter=0;x_iter<8;x_iter++) {
            if (char_bitmap&(0x80>>x_iter)) {
                gfx_rect_fill(char_x+x_iter*scale,char_y+y_iter*scale,scale,scale,color);
            }
        }
    }
    return char_x+8*scale;
}

int gfx_draw_big_string(int char_x,int char_y,const char *string,int scale,unsigned int color) {
    string=tr(string);
    while (*string) { char_x=gfx_draw_big_char(char_x,char_y,*string++,scale,color); }
    return char_x;
}

/* draws text that wraps at spaces so words don't get cut in half. Returns the y below the last line */
int gfx_draw_wrapped(int left_x,int top_y,int max_chars,const char *text,unsigned int color) {
    int line_len=0,word_len,i,x=left_x;
    text=tr(text);
    while (*text) {
        word_len=0;
        while (text[word_len]!=' '&&text[word_len]!='\0'&&text[word_len]!='\n') { word_len++; }
        if (line_len>0&&line_len+word_len>max_chars) { top_y+=12;x=left_x;line_len=0; }
        for (i=0;i<word_len;i++) { x=gfx_draw_char(x,top_y,text[i],color);line_len++; }
        text+=word_len;
        if (*text=='\n') { top_y+=12;x=left_x;line_len=0;text++; }
        if (*text==' ') {
            if (line_len>0) { x+=8;line_len++; }
            text++;
        }
    }
    return top_y+12;
}

static int button_detect(int* ans) {
    struct button *but_head=but_iter;
    if (but_iter==NULL) { return 0; } /* they closed the GUI, so there are no buttons to click */
    do {
        if (click_x>but_iter->left_x&&click_x<but_iter->right_x&&click_y>but_iter->top_y&&click_y<but_iter->bot_y) {
            if (but_iter->user_input>=0) {
                print_int(but_iter->user_input);
                say("\n");
            }
            *ans=but_iter->user_input;
            click_x=click_y=0;
        }
        but_iter=but_iter->next_button;
    } while (but_iter!=NULL&&but_iter!=but_head);
    return 0;
}

/* somewhere that can be clicked. Clicking it gives user_input as the answer */
void add_hitbox(int set_left_x,int set_top_y,int set_width,int set_height,int set_user_input) {
    struct button* prev_but_iter=but_iter;

    but_iter=mem_alloc(sizeof(struct button));
    if (prev_but_iter==NULL) {
        but_iter->next_button=but_iter;
    } else {
        but_iter->next_button=prev_but_iter->next_button;
        prev_but_iter->next_button=but_iter;
    }
    but_iter->left_x=set_left_x;
    but_iter->top_y=set_top_y;
    but_iter->right_x=set_left_x+set_width;
    but_iter->bot_y=set_top_y+set_height;
    but_iter->user_input=set_user_input;
}

void add_button(int set_left_x,int set_top_y,int set_width,int set_height,char* set_text,int set_user_input,int is_char,int selected) {
    int text_pos;char num_buf[10];

    add_hitbox(set_left_x,set_top_y,set_width,set_height,set_user_input);
    if (is_char) {
        but_iter->user_input=-set_user_input;
        gfx_rect_fill(set_left_x,set_top_y,set_width,set_height,RED);
        text_pos=gfx_draw_char(set_left_x+10,set_top_y+10,set_user_input,WHITE);
    } else {
        but_iter->user_input=set_user_input;
        gfx_rect_fill(set_left_x,set_top_y,set_width,set_height,BLUE);
        int_to_str(set_user_input,num_buf);
        text_pos=gfx_draw_string(set_left_x+10,set_top_y+10,num_buf,WHITE);
    }
    gfx_rect(set_left_x,set_top_y,set_width,set_height,selected?YELLOW:WHITE);
    text_pos=gfx_draw_char(text_pos,set_top_y+10,':',WHITE);
    text_pos=gfx_draw_string(text_pos,set_top_y+10,set_text,WHITE);
}

/* a button with no number on it, for things you can only click, like the graphs in the Market tab */
void add_plain_button(int set_left_x,int set_top_y,int set_width,int set_height,const char* set_text,int set_user_input,int selected) {
    add_hitbox(set_left_x,set_top_y,set_width,set_height,set_user_input);
    gfx_rect_fill(set_left_x,set_top_y,set_width,set_height,BLUE);
    gfx_rect(set_left_x,set_top_y,set_width,set_height,selected?YELLOW:WHITE);
    gfx_draw_string(set_left_x+10,set_top_y+(set_height-8)/2,set_text,WHITE);
}

void free_buttons() {
    struct button *but_head=but_iter;
    struct button *next;
    if (but_iter==NULL) { return; } /* they closed the GUI */
    do {
        next=but_iter->next_button;
        mem_free(but_iter);
        but_iter=next;
    } while (but_iter!=NULL&&but_iter!=but_head);
    but_iter=NULL;
}

/* ─── the look every screen shares ──────────────────────────────── */
/*
Every screen is built the same way so the whole game feels like one thing: the header strip on top,
a big title in the same spot, one column of buttons that are all the same size with a gray note next to
each one, and a gray hint along the bottom.
*/

#define UILEFT 30       /* left edge of the title and the buttons */
#define UITITLEY 24     /* top of the big title */
#define UITOP 64        /* the first button, right under the title */
#define UIBUTTONW 250
#define UIBUTTONH 32
#define UIROW 40        /* top of one button to the top of the next */
#define UINOTEX 295     /* the gray notes next to the buttons */
#define UINOTECHARS 60
#define UIHINTY 562
#define UISTEPS 4

/* what the header shows. play_game keeps these up to date. ui_step is -1 when there's no game going */
int ui_last_year=0,ui_farms=0,ui_step=-1;
const char* ui_steps[UISTEPS]={ "Events","Report","Town","Plant" };

/* ─── tabs ──────────────────────────────────────────────────────── */
/*
In a game every screen has tabs along the top instead of a big title. The first tab is the screen itself, where the
game is waiting for you to pick something. The others let you look at the year, your farms, the market and everything
you've done without leaving it. Clicking the first tab takes you right back to where you were.
They're only in the GUI. The terminal asks the same questions it always did.
*/

#define TABHOME 0
#define TABTHISYEAR 1
#define TABFARMS 2
#define TABMARKET 3
#define TABBANK 4
#define TABNATION 5
#define TABWORKERS 6
#define TABSHIPPING 7
#define TABHISTORY 8
#define TABCOUNT 9
#define TABCODE -1000  /* tabs give TABCODE-tab, so they never get mixed up with a number or a farm letter */
#define VIEWCODE -1100 /* buttons inside the other tabs give VIEWCODE-n */
#define VIEWCODES 100
#define TABY 20
#define TABH 30
#define TABTITLELEN 36

const char* tab_labels[TABCOUNT]={ "","This Year","Farms","Market","Bank","Nation","Workers","Shipping","History" };
int ui_tab=TABHOME,ui_tabs_end=0;
char ui_home_title[TABTITLELEN+1]="";
unsigned int ui_home_color=YELLOW;
unsigned int *ui_home_frame=NULL; /* the screen the game is waiting on, kept while you look at the other tabs */
struct button *ui_home_buttons=NULL;
void(*ui_draw_view)(int tab,int click)=NULL; /* draws the other tabs. They need the whole game, so tabs.c fills this in */

/* one tab. The one you're looking at is open at the bottom, so it joins the screen under it */
void add_tab(int left_x,int width,const char* label,int tab,unsigned int color) {
    int text_x=left_x+(width-8*(int)my_strlen(label))/2; /* in the middle, so tight tabs in long languages don't spill over */
    add_hitbox(left_x,TABY,width,TABH,TABCODE-tab);
    if (tab!=ui_tab) {
        gfx_rect_fill(left_x,TABY+4,width,TABH-4,NAVY);
        gfx_rect(left_x,TABY+4,width,TABH-4,GRAY);
        gfx_draw_raw(text_x,TABY+13,label,color);
        return;
    }
    gfx_rect(left_x,TABY,width,TABH,WHITE);
    gfx_draw_raw(text_x,TABY+11,label,color);
}

void ui_tab_bar() {
    int tab,x=UILEFT,width,pad=20,total=0,sel_x=0,sel_w=0,room,n;
    char home[TABTITLELEN+1];
    const char* label;
    for (tab=0;tab<TABCOUNT;tab++) { total+=8*(int)my_strlen((tab==TABHOME)?ui_home_title:tr(tab_labels[tab]))+pad+4; }
    if (total>SCREENW-2*UILEFT) { pad=8; } /* long titles in some languages */
    /* a really long title gets cut so the last tab still fits on the screen */
    room=SCREENW-UILEFT-pad;
    for (tab=1;tab<TABCOUNT;tab++) { room-=8*(int)my_strlen(tr(tab_labels[tab]))+pad+4; }
    for (n=0;n<TABTITLELEN&&ui_home_title[n]!='\0'&&n<room/8;n++) { home[n]=ui_home_title[n]; }
    home[n]='\0';
    if (ui_home_title[n]!='\0'&&n>0) { home[n-1]='.'; }
    for (tab=0;tab<TABCOUNT;tab++) {
        label=(tab==TABHOME)?home:tr(tab_labels[tab]);
        width=8*(int)my_strlen(label)+pad;
        add_tab(x,width,label,tab,(tab==TABHOME)?ui_home_color:((tab==ui_tab)?YELLOW:WHITE));
        if (tab==ui_tab) { sel_x=x;sel_w=width; }
        x+=width+4;
    }
    ui_tabs_end=x;
    gfx_hline(0,SCREENW-1,TABY+TABH-1,WHITE);
    gfx_hline(sel_x+1,sel_x+sel_w-2,TABY+TABH-1,BLACK);
}

/* clears everything under the header and puts the title at the top. In a game the title is the first tab */
void ui_screen(const char* title,unsigned int color) {
    int n;
    if (ui_step<0) {
        gfx_clear(0); /* outside of a game there's nothing in the header to keep */
        /* long titles in some languages don't fit big, so they're drawn small */
        gfx_draw_big_string(UILEFT,UITITLEY,title,((int)my_strlen(tr(title))*16>SCREENW-2*UILEFT)?1:2,color);
        return;
    }
    gfx_clear(15);
    title=tr(title);
    for (n=0;title[n]!='\0'&&n<TABTITLELEN;n++) { ui_home_title[n]=title[n]; }
    ui_home_title[n]='\0';
    ui_home_color=(color==BLUE)?CYAN:color; /* dark blue is hard to read on black */
    ui_tab=TABHOME;
    ui_tab_bar();
}

/* clears the screen for one of the other tabs */
void ui_view_screen() {
    gfx_clear(15);
    ui_tab_bar();
}

void ui_show_tab(int tab) {
    if (tab==ui_tab) { return; }
    if (ui_tab==TABHOME) {
        /* keep the screen and its buttons, so they come back just like they were */
        if (ui_home_frame==NULL) { ui_home_frame=(unsigned int*)mem_alloc(4*SCREENW*SCREENH); }
        if (ui_home_frame==NULL||ui_draw_view==NULL) { return; }
        my_memcpy(ui_home_frame,frame_buffer,4*SCREENW*SCREENH);
        ui_home_buttons=but_iter;
        but_iter=NULL;
    } else {
        free_buttons();
    }
    if (tab==TABHOME) {
        my_memcpy(frame_buffer,ui_home_frame,4*SCREENW*SCREENH);
        but_iter=ui_home_buttons;
        ui_home_buttons=NULL;
        ui_tab=TABHOME;
        return;
    }
    ui_tab=tab;
    ui_draw_view(tab,0);
}

/* waits for an answer from the terminal or a button, and draw the buttons first.
Clicking tabs gets handled in here, so only answers for the screen come back.
An answer typed in the terminal while you're looking at another tab takes you back to the screen first */
/* Just Watch: the farm runs itself. Hitting Enter is the next year, and typing end skips to the end */
#define ANSEND 9001  /* they typed end, or clicked Skip to the End */
#define ANSMENU 9002 /* they typed menu, or clicked Main Menu */
int watching=0;      /* 1 in a Just Watch game */
int watch_to_end=0;  /* 1 once they skipped to the end */
int watch_quit=0;    /* 1 when they want the main menu */

void ui_wait(int* ans) {
    int code;
    while (1) {
        while (*ans==0) {
            gfx_present();
            button_detect(ans);
        }
        code=*ans;
        if (code<=TABCODE&&code>TABCODE-TABCOUNT) {
            ui_show_tab(TABCODE-code);
        } else if (code<=VIEWCODE&&code>VIEWCODE-VIEWCODES) {
            if (ui_tab!=TABHOME) { free_buttons();ui_draw_view(ui_tab,code); }
        } else {
            if (ui_tab!=TABHOME) { ui_show_tab(TABHOME); }
            return;
        }
        *ans=0;
    }
}

/* shows the frame and lets the window handle its clicks, without waiting for an answer */
void ui_keep_alive() {
    int ignored=0;
    gfx_present();
    button_detect(&ignored);
}

/* button number row+1 in the column under the title, with a note next to it. top is where the column starts */
void ui_button(int top,int row,const char* label,const char* note,int selected) {
    add_button(UILEFT,top+row*UIROW,UIBUTTONW,UIBUTTONH,(char*)label,row+1,0,selected);
    if (note!=NULL&&note[0]!='\0') { gfx_draw_wrapped(UINOTEX,top+row*UIROW+4,UINOTECHARS,note,GRAY); }
}

void ui_hint(const char* text) {
    gfx_draw_wrapped(UILEFT,UIHINTY,92,text,GRAY);
}

/* the strip across the top: the year, your money and farms, and where you are in the year */
void gui_basic_utils(int money,int year) {
    char num_buf[12];
    int text_pos,step,width=0;

    if (!gfx_present()) { return; }
    /* only the strip gets redrawn. The last screen stays up until the next one is drawn, so nothing flashes black */
    gfx_rect_fill(0,0,SCREENW,15,NAVY);

    int_to_str(year,num_buf);
    text_pos=gfx_draw_string(UILEFT,4,"Year",WHITE)+8;
    text_pos=gfx_draw_raw(text_pos,4,num_buf,YELLOW);
    if (ui_last_year>0) {
        int_to_str(ui_last_year,num_buf);
        text_pos=gfx_draw_raw(gfx_draw_raw(text_pos,4,"/",GRAY),4,num_buf,GRAY);
    }
    int_to_str(money,num_buf);
    text_pos=gfx_draw_string(text_pos+24,4,"Money",WHITE)+8;
    text_pos=gfx_draw_raw(gfx_draw_raw(text_pos,4,"$",(money<0)?RED:GREEN),4,num_buf,(money<0)?RED:GREEN);
    if (ui_farms>0) {
        int_to_str(ui_farms,num_buf);
        text_pos=gfx_draw_string(text_pos+24,4,"Farms",WHITE)+8;
        gfx_draw_raw(text_pos,4,num_buf,WHITE);
    }

    /* "Events > Report > Town > Plant" on the right, with the part of the year you're on lit up */
    if (ui_step<0) { return; }
    for (step=0;step<UISTEPS;step++) { width+=8*my_strlen(tr(ui_steps[step]))+(step>0?24:0); }
    text_pos=SCREENW-UILEFT-width;
    for (step=0;step<UISTEPS;step++) {
        if (step>0) { text_pos=gfx_draw_raw(text_pos,4," > ",GRAY); }
        text_pos=gfx_draw_string(text_pos,4,ui_steps[step],(step==ui_step)?YELLOW:GRAY);
    }
}

void feedback_update(char* string) {
    say(string);
    if (!gfx_present()) { return; }
    gfx_clear(580);
    gfx_draw_string(gfx_draw_string(UILEFT,580,"Invalid Input:",RED),580,string,RED);
}

#endif
