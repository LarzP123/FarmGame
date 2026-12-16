#ifndef GFX
#define GFX

extern void int_to_str(int num,char* buf);
extern unsigned long my_strlen(const char* s);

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

void add_button(int set_left_x,int set_top_y,int set_width,int set_height,char* set_text,int set_user_input,int is_char,int selected) {
    int text_pos;char num_buf[10];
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

void gui_basic_utils(int money,int year) {
    char num_buf[10];int text_pos=5;

    if (!gfx_present()) { return; }
    gfx_clear(0);

    int_to_str(year,num_buf);
    text_pos=gfx_draw_string(text_pos,5,"Year:",WHITE);
    text_pos=gfx_draw_string(text_pos,5,num_buf,WHITE);
    text_pos=gfx_draw_string(text_pos,5,"  ",WHITE);

    int_to_str(money,num_buf);
    text_pos=gfx_draw_string(text_pos,5,"Money:$",WHITE);
    text_pos=gfx_draw_string(text_pos,5,num_buf,WHITE);
}

void feedback_update(char* string) {
    say(string);
    if (!gfx_present()) { return; }
    gfx_clear(580);
    gfx_draw_string(gfx_draw_string(10,580,"Invalid Input:",RED),580,string,RED);
}

void gui_farm_minerals(struct farm* farm_iter,struct crop* crop_iter,char farm_select,char farm_view) {
    char full_farm_name[40];
    int button_x=20,n,bar_height,tab_width=0;
    char num_buf[10];
    struct farm *count_iter;

    if (!gfx_present()) { return; }
    gfx_clear(15);

    /* farm tabs share the 700 pixels above the farm view. With lots of farms they get skinny and only show the letter */
    for (count_iter=farm_iter;count_iter!=NULL;count_iter=count_iter->next_farm) { tab_width++; }
    tab_width=700/tab_width;
    if (tab_width>100) { tab_width=100; }

    /* border around farm view window and buttons on top */
    gfx_rect(button_x,70,700,500,WHITE);
    while (farm_iter!=NULL) {
        if (farm_iter->name==farm_view) {
            /* bars showing minerals on farm */
            for (n=0;n<MINERALCOUNT;n++) {
                bar_height=15*(farm_iter->minerals[n]);
                if (bar_height>160) { bar_height=160; } /* over 100% runs out of the box */
                gfx_rect_hatch(n*20+80,250-bar_height,10,bar_height,mineral_colors[n],4);
                gfx_rect(n*20+80,250-bar_height,10,bar_height,mineral_colors[n]);
                gfx_draw_raw(n*20+80,252,mineral_names[n],mineral_colors[n]);
            }

            /* outer border and tick marks */
            gfx_draw_string(50,75,"Minerals",WHITE);
            gfx_rect(50,85,MINERALCOUNT*20+30,165,WHITE);
            for (n=1;n<=5;n++) {
                gfx_hline(50,60,250-30*n,WHITE);
                int_to_str(n*20,num_buf);
                gfx_draw_char(gfx_draw_string(50,240-30*n,num_buf,WHITE),240-30*n,'%',WHITE);
            }

            /* Crop Info Table */
            n=0;
            gfx_draw_string(300,90,farm_select==farm_view?"Choose to Plant:":"Crop Name:",WHITE);
            gfx_draw_string(450,90,"Add:",WHITE);
            gfx_draw_string(500,90,"Del:",WHITE);
            gfx_draw_string(550,90,"Price:",WHITE);
            gfx_draw_string(620,90,"Rivals:",WHITE);
            while (crop_iter!=NULL) {
                if (farm_select==farm_view) {
                    add_button(300,100+40*n,140,20,crop_iter->name,n+1,0,0); /* wide enough for Kartoffeln */
                } else {
                    gfx_draw_string(300,100+40*n,crop_iter->name,WHITE);
                }

                gfx_draw_raw(gfx_draw_char(450,100+40*n,'^',WHITE),100+40*n,mineral_names[crop_iter->mineral_add],mineral_colors[crop_iter->mineral_add]);

                gfx_draw_raw(gfx_draw_char(500,100+40*n,'v',WHITE),100+40*n,mineral_names[crop_iter->mineral_del],mineral_colors[crop_iter->mineral_del]);

                int_to_str(crop_iter->price,num_buf);gfx_draw_string(gfx_draw_char(550,100+40*n,'$',WHITE),100+40*n,num_buf,WHITE);

                int_to_str(crop_iter->rival_farms,num_buf);gfx_draw_string(620,100+40*n,num_buf,crop_iter->color);

                crop_iter=crop_iter->next_crop;
                n++;
            }
            if (farm_select==farm_view) {
                add_button(300,100+40*n,140,20,"Rest",n+1,0,0);
                gfx_draw_wrapped(450,100+40*n,42,"Nothing grows. 2 lowest minerals +10%",GRAY);
            }
            gfx_draw_wrapped(50,270,28,"Crops grow better when there's lots of what they use up.",GRAY);
        }

        copy_string(full_farm_name,(char*)tr("Farm"));
        full_farm_name[my_strlen(full_farm_name)+2]='\0';
        full_farm_name[my_strlen(full_farm_name)+1]=farm_iter->name;
        full_farm_name[my_strlen(full_farm_name)]=' ';
        add_button(button_x,40,tab_width,30,(tab_width==100)?full_farm_name:"",farm_iter->name,1,farm_iter->name==farm_view);

        farm_iter=farm_iter->next_farm;
        button_x+=tab_width;
    }
}

void gui_purchase_items_setup(int buy_price,int sell_price) {
    char buy_text[60],sell_text[60];
    char num_buf[10];

    if (!gfx_present()) { return; }
    gfx_clear(15);

    /* "Buy Farm (-$50)". The words get translated on their own, since the whole thing never matches anything */
    copy_string(buy_text,(char*)tr("Buy Farm"));copy_string(buy_text+my_strlen(buy_text)," (-$");
    int_to_str(buy_price,num_buf);
    copy_string(buy_text+my_strlen(buy_text),num_buf);copy_string(buy_text+my_strlen(buy_text),")");
    copy_string(sell_text,(char*)tr("Sell Farm"));copy_string(sell_text+my_strlen(sell_text)," (+$");
    int_to_str(sell_price,num_buf);
    copy_string(sell_text+my_strlen(sell_text),num_buf);copy_string(sell_text+my_strlen(sell_text),")");

    add_button(50,50,200,40,"Do Nothing",1,0,0);
    add_button(50,100,200,40,buy_text,2,0,0);
    add_button(50,150,200,40,sell_text,3,0,0);
    add_button(50,200,200,40,"General Store",4,0,0);
    add_button(50,250,200,40,"Save Game",5,0,0);
    add_button(50,300,200,40,"Quit to Menu",6,0,0);
    gfx_draw_string(50,360,"Every farm you own makes the next one cost $10 more.",GRAY);
}

#endif
