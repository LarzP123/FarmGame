#ifndef GFX
#define GFX

extern void int_to_str(int num,char* buf);
extern void* my_memcpy(void* dst,const void* src,unsigned long n);

#include "window.c"
#include "language.c"

/* Farms, crops and the rest of what a game is made of, and drawing: shapes, letters, buttons, tabs and tips */

/* these come later */
extern int print_int(int num);

/* ═══ what a game is made of ════════════════════════════════════════════ */

extern int print_char(char* c);
extern void copy_string(char* s,const char* d);

#define MINERALCOUNT 5
#define MINERALMAX 10    /* 100% */
#define FIRSTCROPS 5      /* a new game makes these together, in one block of memory */
#define FARMRESTING -2   /* current_crop when a farm is taking a year off */
const char mineral_names[MINERALCOUNT][3]={ "N","K","Mo","P","C" };
const unsigned int mineral_colors[MINERALCOUNT]={ RED,GREEN,BLUE,MAGENTA,YELLOW };

struct farm {
    int minerals[MINERALCOUNT];
    int current_crop;
    int upgrades; /* things from the General Store built on this farm. Bit n is item n */
    int has_oil;
    char name;
    struct farm* next_farm;
};

/* One year of a crop's market. These are kept newest first so graphs can look back in time */
struct crop_year {
    int year;
    int price;
    int supply;
    int demand;
    int rival_farms;
    struct crop_year* next_year;
};

struct crop {
    int price;
    int base_price;  /* what it sells for when supply matches demand */
    int mineral_add;
    int mineral_del;
    int taste;       /* how many farms worth of it every 1000 townsfolk want to eat each year */
    int rival_farms; /* how many farms other farmers are growing it on */
    int supply;
    int demand;
    unsigned int color;
    char name[12];
    struct crop_year* history;
    struct crop* next_crop;
};

#define MAXFARMS 7

int count_farms(struct farm* farms) {
    int count=0;
    while (farms!=NULL) { count++;farms=farms->next_farm; }
    return count;
}

int farm_name_used(struct farm* farms,char name) {
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farms->name==name) { return 1; }
    }
    return 0;
}

struct farm* add_farm(struct farm* farms) {
    int i;
    char name='A';
    struct farm *new_farm;

    if (count_farms(farms)>=MAXFARMS) { return farms; }
    /* new farms get the first letter nobody is using */
    while (name<='Z'&&farm_name_used(farms,name)) { name++; }
    if (name>'Z') {
        say("No farm name available.\n");
        return farms;
    }

    new_farm=(struct farm*)mem_alloc(sizeof(struct farm));
    if (new_farm==NULL) {
        say("Memory allocation failed\n");
        return farms;
    }

    new_farm->current_crop=0;
    new_farm->upgrades=0;
    new_farm->has_oil=0;
    new_farm->name=name;

    for (i=0;i<MINERALCOUNT;i++) {
        new_farm->minerals[i]=2;
    }

    new_farm->next_farm=farms;
    return new_farm;
}

/* minerals stay between 0% and 100% */
void add_mineral(struct farm* farm,int mineral,int amount) {
    farm->minerals[mineral]+=amount;
    if (farm->minerals[mineral]<0) { farm->minerals[mineral]=0; }
    if (farm->minerals[mineral]>MINERALMAX) { farm->minerals[mineral]=MINERALMAX; }
}

int wetness[26];
int soil_percent(struct farm* farm,struct crop* crop) {
    int gap=wetness[farm->name-'A']-40-crop->mineral_del*8;
    return 110-(gap<0?-gap:gap);
}

/* a farm taking the year off. Its two lowest minerals come back a little */
void rest_farm(struct farm* farm) {
    int n,lowest=0,second;
    for (n=1;n<MINERALCOUNT;n++) {
        if (farm->minerals[n]<farm->minerals[lowest]) { lowest=n; }
    }
    second=(lowest==0)?1:0;
    for (n=0;n<MINERALCOUNT;n++) {
        if (n!=lowest&&farm->minerals[n]<farm->minerals[second]) { second=n; }
    }
    add_mineral(farm,lowest,1);
    add_mineral(farm,second,1);
    say("Farm ");print_char(&farm->name);say(" rested this year. Its ");
    print_text(mineral_names[lowest]);say(" and ");print_text(mineral_names[second]);say(" went up 10%\n");
}

int same_text(const char* text_1,const char* text_2) {
    while (*text_1!='\0'&&*text_1==*text_2) { text_1++;text_2++; }
    return *text_1==*text_2;
}

void set_crop(struct crop* crop_iter,char* name,int mineral_add,int mineral_del,int base_price,unsigned int color) {
    copy_string(crop_iter->name,name);
    crop_iter->mineral_add=mineral_add;
    crop_iter->mineral_del=mineral_del;
    crop_iter->base_price=base_price;
    crop_iter->price=base_price;
    crop_iter->color=color;
    crop_iter->taste=10;
    crop_iter->rival_farms=9;
    crop_iter->supply=0;
    crop_iter->demand=0;
    crop_iter->history=NULL;
}

struct crop* create_initial_crops() {
    int crop_length=FIRSTCROPS;
    struct crop *crops=(struct crop*)mem_alloc(crop_length*sizeof(struct crop));
    struct crop *crop_iter=crops;

    /* The first four go in a circle: Beans make N, Corn turns N into C, Squash turns C into K, Potatoes turn K into P, and Beans need P.
    Corn pays the best but eats Nitrogen, so you need Beans to keep it going */
    set_crop(crop_iter,"Corn",4,0,50,YELLOW);
    crop_iter->taste=12;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Beans",0,3,30,GREEN);
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Squash",1,4,35,RED);
    crop_iter->taste=9;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Potatoes",3,1,45,CYAN);
    crop_iter->taste=11;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    /* Tobacco sells for a lot, but it wears the soil out and it takes a while before everybody in town smokes */
    set_crop(crop_iter,"Tobacco",2,1,65,OLIVE);
    crop_iter->taste=6;
    crop_iter->next_crop=NULL;

    return crops;
}

/* ═══ drawing ═══════════════════════════════════════════════════════════ */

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

/* the same color, a little darker */
unsigned int shade(unsigned int c) { return ((c&0xfcfcfc)>>2)*3; }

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
    if (color==BLUE) { color=COLRGB(96,136,255); } /* dark blue letters are hard to read on black */
    if (char_index<0||char_index>=FONTCHARS) { return 0; }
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

/* what people around your farm pay with. politics.c sets it, by whose land you're on. All the text in the game says $ and
dollars, and it gets changed right before it's drawn. "US$" and "US dollar" stay how they are */
#define COINDOLLARS 0
#define COINFRANCS 1
#define COINPOUNDS 2
int coin=COINDOLLARS;
#define COINBUFFERS 4
#define COINLEN 2400
int starts_with(const char* text,const char* start) {
    for (;*start;start++,text++) { if (*text!=*start) { return 0; } }
    return 1;
}
const char* coin_text(const char* text) {
    static char buffers[COINBUFFERS][COINLEN];
    static int next_buffer=0;
    const char* word;
    char *out;
    int at,n=0,found=0,us;
    if (coin==COINDOLLARS||text==NULL) { return text; }
    for (at=0;text[at]&&!found;at++) { found=text[at]=='$'||(text[at]=='c'&&starts_with(text+at,"cents"))||starts_with(text+at,"ollar"); }
    if (!found) { return text; }
    out=buffers[next_buffer];next_buffer=(next_buffer+1)%COINBUFFERS;
    for (at=0;text[at]&&n<COINLEN-8;) {
        us=(at>=2&&text[at-1]=='S'&&text[at-2]=='U')||(at>=3&&text[at-1]==' '&&text[at-2]=='S'&&text[at-3]=='U');
        word=NULL;
        if (!us&&text[at]=='$') { out[n++]=(char)(coin==COINFRANCS?128:129);at++;continue; }
        if (!us&&starts_with(text+at,"dollar")) { word=coin==COINFRANCS?"franc":"pound";at+=6; }
        else if (!us&&starts_with(text+at,"Dollar")) { word=coin==COINFRANCS?"Franc":"Pound";at+=6; }
        else if (starts_with(text+at,"cents")&&(at==0||text[at-1]==' ')) { word=coin==COINFRANCS?"sous":"pence";at+=5; }
        if (word==NULL) { out[n++]=text[at++];continue; }
        while (*word) { out[n++]=*word++; }
    }
    out[n]='\0';
    return out;
}

/* draws text as it is, without translating it. For things like mineral names that have to stay short */
int gfx_draw_raw(int char_x,int char_y,const char *string,unsigned int color) {
    string=coin_text(string);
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
    if (char_index<0||char_index>=FONTCHARS) { return char_x; }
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
    string=coin_text(tr(string));
    while (*string) { char_x=gfx_draw_big_char(char_x,char_y,*string++,scale,color); }
    return char_x;
}

/* draws text that wraps at spaces so words don't get cut in half. Returns the y below the last line */
int gfx_draw_wrapped(int left_x,int top_y,int max_chars,const char *text,unsigned int color) {
    int line_len=0,word_len,i,x=left_x;
    text=coin_text(tr(text));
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

/* the little square in the top corner of every screen makes the game take up all of yours, and puts it back */
#define FULLX 778
void full_button(void) {
    gfx_rect(FULLX,2,16,11,WHITE);gfx_rect(FULLX+3,4,10,7,GRAY);
}

static int button_detect(int* ans) {
    struct button *but_head=but_iter;
    if (click_x>=FULLX-4&&click_y>0&&click_y<16) { click_x=click_y=0;gfx_fullscreen();return 0; }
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
    /* A click on empty space must not carry over to the next screen. */
    click_x=click_y=0;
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
const char* ui_steps[UISTEPS]={ "Harvest","Report","Farmhouse","Plant" };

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
#define TABLABOR 6
#define TABSHIPPING 7
#define TABHISTORY 8
#define TABWORKERS 9
#define TABTRADE 10
#define TABECONOMY 11
#define TABCOUNT 12
#define TABCODE -1000  /* tabs give TABCODE-tab, so they never get mixed up with a number or a farm letter */
#define VIEWCODE -1100 /* buttons inside the other tabs give VIEWCODE-n */
#define VIEWCODES 100
#define TABY 20
#define TABH 30
#define TABTITLELEN 36

#define MORECODE -1200
#define MORECOUNT 7
#define MOREWIDTH 242
#define MORELEFT (SCREENW-UILEFT-MOREWIDTH)
#define MORETOP (TABY+TABH)
#define MOREHEIGHT (MORECOUNT*UIROW+34)
#define TOWNREPORT 31
#define TOWNBANK 32
#define TOWNNATION 33
#define TOWNSHIP 34
#define TOWNTRADE 35
#define TOWNECONOMY 36

/* More opens the working menus at the farmhouse and read-only pages mid-task. */
const char* tab_labels[TABCOUNT]={ "","This Year","Farms","Prices","Bank","Nation","Pay & school","Shipping","History","Workers","Futures Market","Economy" };
const int more_tabs[MORECOUNT]={ TABTHISYEAR,TABTRADE,TABBANK,TABECONOMY,TABNATION,TABSHIPPING,TABLABOR };
const int more_actions[MORECOUNT]={ TOWNREPORT,TOWNTRADE,TOWNBANK,TOWNECONOMY,TOWNNATION,TOWNSHIP,3 };
const char* more_labels[MORECOUNT]={ "Year Report","Futures Market","Bank","Economy","Nation & weather","Shipping","Pay & school" };
const char* more_details[MORECOUNT]={ "Costs, news and charts","Trade goods and shares","Money, interest, prices","Who has what, and why","Maps, taxes and rain","Routes and freight teams","Wages and family plans" };
int ui_at_town=0,ui_back=0;
int ui_tab=TABHOME,ui_tabs_end=0;
int watching=0,watch_tab=TABHOME,watch_refreshing=0;
int watch_final=0;
#define WATCHNEXTX 634
#define WATCHNEXTW 136
char ui_home_title[TABTITLELEN+1]="";
unsigned int ui_home_color=YELLOW;
unsigned int *ui_home_frame=NULL; /* the screen the game is waiting on, kept while you look at the other tabs */
struct button *ui_home_buttons=NULL;
void(*ui_draw_view)(int tab,int click)=NULL; /* draws the other tabs. They need the whole game, so tabs.c fills this in */

/* one tab. The one you're looking at is open at the bottom, so it joins the screen under it */
void add_tab(int left_x,int width,const char* label,int tab,unsigned int color) {
    int text_x=left_x+(width-8*(int)my_strlen(label))/2; /* in the middle, so tight tabs in long languages don't spill over */
    add_hitbox(left_x,TABY,width,TABH,tab==MORECODE?MORECODE:TABCODE-tab);
    if (tab!=ui_tab) {
        gfx_rect_fill(left_x,TABY+4,width,TABH-4,NAVY);
        gfx_rect(left_x,TABY+4,width,TABH-4,GRAY);
        gfx_draw_raw(text_x,TABY+13,label,color);
        return;
    }
    gfx_rect(left_x,TABY,width,TABH,WHITE);
    gfx_draw_raw(text_x,TABY+11,label,color);
}

void watch_next_button(void) {
    if (watch_final) {
        gfx_draw_raw(WATCHNEXTX+20,TABY+11,"Final year",GOLD);
        add_plain_button(634,574,136,24,"Finish",1,0);
        return;
    }
    add_hitbox(WATCHNEXTX,TABY,WATCHNEXTW,TABH,1);
    gfx_rect_fill(WATCHNEXTX,TABY,WATCHNEXTW,TABH,GOLD);
    gfx_draw_raw(WATCHNEXTX+16,TABY+11,"Next Year  >",BLACK);
}

/* Stable positions even for a long event title or a translated label. */
void ui_tab_bar() {
    const int tabs[]={ TABHOME,TABTHISYEAR,TABFARMS,TABMARKET,TABWORKERS,TABHISTORY,MORECODE };
    const int play_widths[]={ 196,100,76,84,80,84,96 };
    /* nobody's farming in a Just Watch game, so there's nothing about a farm, a family or workers */
    const int watch_tabs[]={ TABHOME,TABMARKET,TABECONOMY,TABNATION,TABBANK,TABTRADE,TABHISTORY };
    const int watch_widths[]={ 110,76,84,76,60,84,84 };
    const int* widths=watching?watch_widths:play_widths;
    int i,n,tab,x=UILEFT,selected;
    const char *label;
    char short_label[TABTITLELEN+1],back[TABTITLELEN+1];
    gfx_hline(0,SCREENW-1,TABY+TABH-1,WHITE);
    for (i=0;i<7;i++) {
        tab=watching?watch_tabs[i]:tabs[i];
        selected=tab==ui_tab;
        if (tab==TABHOME) {
            label=selected?ui_home_title:"< Back";
            if (watching) { label=selected?"Year Report":"< Report"; }
            else if (!selected&&my_strlen(ui_home_title)<=13) {
                copy_string(back,"< Back to ");
                copy_string(back+10,ui_home_title);
                label=back;
            }
        } else if (tab==MORECODE) {
            label="More  ";
            selected=ui_tab==TABTRADE||ui_tab==TABBANK||ui_tab==TABECONOMY||ui_tab==TABNATION||ui_tab==TABSHIPPING||ui_tab==TABLABOR;
        } else { label=watching&&tab==TABTRADE?"Futures":tr(tab_labels[tab]); }
        for (n=0;label[n]&&n<(widths[i]-12)/8;n++) { short_label[n]=label[n]; }
        short_label[n]='\0';
        /* a long one stops at the end of a word */
        if (label[n]) {
            if (label[n]!=' ') { while (n>8&&label[n-1]!=' ') { n--; } }
            while (n>1&&label[n-1]==' ') { n--; }
            if (n>(widths[i]-12)/8-2) { n=(widths[i]-12)/8-2; }
            short_label[n++]='.';short_label[n++]='.';short_label[n]='\0';
        }
        add_tab(x,widths[i],short_label,tab,tab==TABHOME?(selected?ui_home_color:GOLD):(selected?YELLOW:WHITE));
        if (tab==MORECODE) {
            for (n=0;n<5;n++) { gfx_hline(x+64+n,x+72-n,TABY+15+n,selected?YELLOW:WHITE); }
        }
        if (tab==ui_tab) { gfx_hline(x+1,x+widths[i]-2,TABY+TABH-1,BLACK); }
        x+=widths[i]+4;
    }
    ui_tabs_end=x;
    if (watching) { watch_next_button(); }
}

/* ─── hover boxes ───────────────────────────────────────────────── */
/*
A screen can say what something means when the mouse is over it. add_tip marks a spot, and ui_wait shows the box and puts
the pixels under it back when the mouse moves away. They get cleared along with the buttons.
*/
#define TIPMAX 420
#define TIPTITLE 48
#define TIPTEXT 260
#define TIPW 316
#define TIPH 132
#define TIPCHARS 37
struct tip {
    int left_x,top_y,right_x,bot_y;
    char title[TIPTITLE];
    char text[TIPTEXT];
};
struct tip tips[TIPMAX],ui_home_tips[TIPMAX];
int tip_count=0,ui_home_tip_count=0;
int tip_shown=-1,tip_x=0,tip_y=0,tip_h=0;
static unsigned int tip_pixels[TIPH][TIPW];

void add_tip(int left_x,int top_y,int width,int height,const char* title,const char* text) {
    struct tip *tip;
    int n;
    if (tip_count>=TIPMAX) { return; }
    tip=&tips[tip_count++];
    tip->left_x=left_x;tip->top_y=top_y;tip->right_x=left_x+width;tip->bot_y=top_y+height;
    for (n=0;title[n]!='\0'&&n<TIPTITLE-1;n++) { tip->title[n]=title[n]; }
    tip->title[n]='\0';
    for (n=0;text[n]!='\0'&&n<TIPTEXT-1;n++) { tip->text[n]=text[n]; }
    tip->text[n]='\0';
}

/* how many lines gfx_draw_wrapped would use */
int wrapped_lines(const char* text,int max_chars) {
    int lines=1,length=0,word;
    text=tr(text);
    while (*text) {
        for (word=0;text[word]!=' '&&text[word]!='\0'&&text[word]!='\n';word++) { }
        if (length>0&&length+word>max_chars) { lines++;length=0; }
        length+=word;text+=word;
        if (*text=='\n') { lines++;length=0;text++; }
        if (*text==' ') { if (length>0) { length++; } text++; }
    }
    return lines;
}

/* is there a window? Only the places that wait show the picture, so nobody sees half of one */
int gfx_ready() { return g_running; }

/* puts back what was under the box */
void tip_hide() {
    int row;
    if (tip_shown<0) { return; }
    tip_shown=-1;
    if (!g_running) { return; }
    for (row=0;row<tip_h;row++) { my_memcpy(frame_buffer+(tip_y+row)*SCREENW+tip_x,tip_pixels[row],4*TIPW); }
}

/* shows the box for whatever's under the mouse */
void tip_update() {
    struct tip *tip;
    int n,row,found=-1;
    if (!g_running) { return; }
    for (n=0;n<tip_count;n++) {
        tip=&tips[n];
        if (mouse_x>=tip->left_x&&mouse_x<tip->right_x&&mouse_y>=tip->top_y&&mouse_y<tip->bot_y) { found=n; }
    }
    if (found==tip_shown) { return; }
    tip_hide();
    if (found<0) { return; }
    tip=&tips[found];
    /* just tall enough for the words */
    tip_h=34+12*wrapped_lines(tip->text,TIPCHARS);
    if (tip_h>TIPH) { tip_h=TIPH; }
    /* under the thing, or over it when there's no room */
    tip_x=tip->left_x;
    if (tip_x+TIPW>SCREENW-6) { tip_x=SCREENW-6-TIPW; }
    if (tip_x<0) { tip_x=0; }
    tip_y=tip->bot_y+4;
    if (tip_y+tip_h>SCREENH-4) { tip_y=tip->top_y-tip_h-4; }
    if (tip_y<0) { tip_y=0; }
    for (row=0;row<tip_h;row++) { my_memcpy(tip_pixels[row],frame_buffer+(tip_y+row)*SCREENW+tip_x,4*TIPW); }
    gfx_rect_fill(tip_x,tip_y,TIPW,tip_h,NAVY);
    gfx_rect(tip_x,tip_y,TIPW,tip_h,GOLD);
    gfx_draw_string(tip_x+10,tip_y+10,tip->title,GOLD);
    gfx_draw_wrapped(tip_x+10,tip_y+28,TIPCHARS,tip->text,WHITE);
    tip_shown=found;
}

/* clears everything under the header and puts the title at the top. In a game the title is the first tab */
void ui_screen(const char* title,unsigned int color) {
    int n;
    tip_count=0;
    ui_back=(ui_step==2&&!ui_at_town)?1:0;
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
    tip_count=0;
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
        my_memcpy(ui_home_tips,tips,sizeof(tips));ui_home_tip_count=tip_count;
    } else {
        free_buttons();
    }
    if (tab==TABHOME) {
        my_memcpy(frame_buffer,ui_home_frame,4*SCREENW*SCREENH);
        but_iter=ui_home_buttons;
        ui_home_buttons=NULL;
        my_memcpy(tips,ui_home_tips,sizeof(tips));tip_count=ui_home_tip_count;
        ui_tab=TABHOME;
        return;
    }
    ui_tab=tab;
    ui_draw_view(tab,0);
}

/* waits for an answer from the terminal or a button, and draw the buttons first.
Clicking tabs gets handled in here, so only answers for the screen come back.
An answer typed in the terminal while you're looking at another tab takes you back to the screen first */
/* Just Watch advances one year on Enter, or runs to the end on "end". */
#define ANSEND 9001  /* they typed end, or clicked Skip to the End */
#define ANSMENU 9002 /* they typed menu, or clicked Main Menu */
int watch_to_end=0;  /* 1 once they skipped to the end */
int watch_quit=0;    /* 1 when they want the main menu */

/* Keep the exact pixels under the list, even when a report is already
   open over a planting choice. Only the list receives clicks until closed. */
static unsigned int more_pixels[MOREHEIGHT][MOREWIDTH];

void ui_more_draw() {
    int row,y;
    for (row=0;row<MOREHEIGHT;row++) {
        my_memcpy(more_pixels[row],frame_buffer+(MORETOP+row)*SCREENW+MORELEFT,4*MOREWIDTH);
    }
    gfx_rect_fill(MORELEFT,MORETOP,MOREWIDTH,MOREHEIGHT,BLACK);
    gfx_rect(MORELEFT,MORETOP,MOREWIDTH,MOREHEIGHT,WHITE);
    for (row=0;row<MORECOUNT;row++) {
        y=MORETOP+5+row*UIROW;
        gfx_rect_fill(MORELEFT+5,y,MOREWIDTH-10,UIROW-3,NAVY);
        if (ui_at_town) {
            gfx_draw_raw(MORELEFT+15,y+7,more_labels[row],GOLD);
            gfx_draw_raw(MORELEFT+15,y+21,more_details[row],WHITE);
        } else {
            gfx_draw_string(MORELEFT+15,y+14,tab_labels[more_tabs[row]],WHITE);
        }
    }
    gfx_draw_raw(MORELEFT+15,MORETOP+MOREHEIGHT-18,ui_at_town?"Close                Esc":"View only    Esc to close",GRAY);
}

int ui_more_pick(int* ans) {
    int pick=0,row,y;
    if (ui_at_town) {
        say("\n1-Back, 2-Year Report, 3-Futures Market, 4-Bank, 5-Economy, 6-Nation, 7-Shipping, 8-Pay & school: ");
    }
    *ans=0;
    if (gfx_ready()) { ui_more_draw(); }
    while (!pick) {
        if (!gfx_ready()&&!ui_at_town) { return 0; }
        if (watching&&!watch_final&&(enter_pressed||(click_x>WATCHNEXTX&&click_x<WATCHNEXTX+WATCHNEXTW&&click_y>TABY&&click_y<TABY+TABH))) {
            enter_pressed=0;pick=-1;
        }
        else if (escape_pressed) { escape_pressed=0;pick=1; }
        else if (click_x||click_y) {
            y=click_y-MORETOP-5;
            pick=1;
            if (click_x>=MORELEFT+5&&click_x<SCREENW-UILEFT-5&&y>=0&&y<MORECOUNT*UIROW&&y%UIROW<UIROW-3) {
                pick=2+y/UIROW;
            }
            if (ui_at_town) { print_int(pick);say("\n"); }
        } else if (*ans!=0) {
            pick=*ans;
            if (pick<1||pick>MORECOUNT+1) { pick=1; }
        }
    }
    click_x=click_y=0;
    if (g_running) {
        for (row=0;row<MOREHEIGHT;row++) {
            my_memcpy(frame_buffer+(MORETOP+row)*SCREENW+MORELEFT,more_pixels[row],4*MOREWIDTH);
        }
    }
    if (pick==-1) { return 1; }
    if (pick==1) { return 0; }
    return ui_at_town?more_actions[pick-2]:TABCODE-more_tabs[pick-2];
}

/* a screen that wants to know about dragging sets this. It gets asked first, and returns 1 when it used the mouse */
int(*ui_drag)(int* ans)=NULL;
void ui_wait(int* ans) {
    int code;
    arrow_x=arrow_y=wheel_turn=0;
    while (1) {
        while (*ans==0) {
            tip_update();
            gfx_present();
            if (watching&&!watch_final&&enter_pressed) {
                click_x=click_y=0;
                *ans=1;
            } else if (escape_pressed) {
                escape_pressed=0;
                click_x=click_y=0;
                *ans=ui_tab==TABHOME?ui_back:TABCODE;
            } else if (ui_drag!=NULL&&ui_tab==TABHOME&&ui_drag(ans)) {
                enter_pressed=0;
            } else { button_detect(ans); }
            enter_pressed=0;
        }
        tip_hide();
        code=*ans;
        if (ui_at_town&&code==TABCODE-TABWORKERS) { code=*ans=2; }
        if (code==MORECODE||(ui_at_town&&code==8)) {
            code=ui_more_pick(ans);
            *ans=code;
            if (!code) { if (ui_at_town) { say("Back at the farmhouse. What do: "); } continue; }
        }
        if (code<=TABCODE&&code>TABCODE-TABCOUNT) {
            ui_show_tab(TABCODE-code==ui_tab?TABHOME:TABCODE-code);
        } else if (code<=VIEWCODE&&code>VIEWCODE-VIEWCODES) {
            if (ui_tab!=TABHOME) { free_buttons();ui_draw_view(ui_tab,code); }
        } else {
            if (watching&&ui_step==1&&code==1) {
                /* Discard both old button lists without briefly showing the
                   old report. Rebuild the selected tab from next year's data. */
                watch_tab=ui_tab;
                if (ui_tab!=TABHOME) {
                    free_buttons();
                    but_iter=ui_home_buttons;ui_home_buttons=NULL;ui_tab=TABHOME;
                }
                return;
            }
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
int farmer_age(int year);
void gui_basic_utils(int money,int year) {
    char num_buf[12];
    int text_pos,step,width=0;

    if (!gfx_ready()) { return; }
    /* only the strip gets redrawn. The last screen stays up until the next one is drawn, so nothing flashes black */
    gfx_rect_fill(0,0,SCREENW,15,NAVY);
    full_button();

    int_to_str(year,num_buf);
    text_pos=gfx_draw_string(UILEFT,4,"Year",WHITE)+8;
    text_pos=gfx_draw_raw(text_pos,4,num_buf,YELLOW);
    if (ui_last_year>0) {
        int_to_str(ui_last_year,num_buf);
        text_pos=gfx_draw_raw(gfx_draw_raw(text_pos,4,"/",GRAY),4,num_buf,GRAY);
    }
    if (watching) { gfx_draw_raw(200,4,"Just watching",GOLD);return; }
    int_to_str(abs_val(money),num_buf);
    text_pos=gfx_draw_string(text_pos+24,4,"Money",WHITE)+8;
    text_pos=gfx_draw_raw(gfx_draw_raw(text_pos,4,(money<0)?"-$":"$",(money<0)?RED:GREEN),4,num_buf,(money<0)?RED:GREEN);
    if (ui_farms>0) {
        int_to_str(ui_farms,num_buf);
        text_pos=gfx_draw_string(text_pos+24,4,"Farms",WHITE)+8;
        text_pos=gfx_draw_raw(text_pos,4,num_buf,WHITE);
        if (ui_step>=0&&text_pos<356) {
            int_to_str(farmer_age(year),num_buf);
            gfx_draw_raw(gfx_draw_raw(text_pos+20,4,"Age ",WHITE),4,num_buf,GOLD);
        }
    }

    /* "Events > Report > Town > Plant" on the right, with the part of the year you're on lit up */
    if (ui_step<0) { return; }
    for (step=0;step<UISTEPS;step++) { if (step==1&&!watching) { continue; } width+=8*my_strlen(tr(ui_steps[step]))+(step>0?24:0); }
    text_pos=SCREENW-UILEFT-width;
    for (step=0;step<UISTEPS;step++) {
        if (step==1&&!watching) { continue; }
        if (step>0) { text_pos=gfx_draw_raw(text_pos,4," > ",GRAY); }
        text_pos=gfx_draw_string(text_pos,4,ui_steps[step],(step==ui_step)?YELLOW:GRAY);
    }
}

void feedback_update(char* string) {
    say(string);
    if (!gfx_ready()) { return; }
    gfx_clear(580);
    gfx_draw_string(UILEFT,580,string,RED);
}

#endif
