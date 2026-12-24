#ifndef GFXVIEW
#define GFXVIEW

/*
Everything gets drawn on a frame that's 800 by 600, and then this makes it as big as the window. It keeps its shape, so a
wide window gets black on the sides. A pixel that lands between two of the frame's gets some of both, so the letters stay
the same width all the way across.
*/
#define VIEWMOST 8192

static int win_w=SCREENW,win_h=SCREENH;            /* the inside of the window */
static int view_x=0,view_y=0,view_w=SCREENW,view_h=SCREENH; /* and where the game is in it */
static int view_new=1;                             /* 1 when the window has to be drawn again, whatever's in it */
static unsigned int view_last[SCREENW*SCREENH];    /* what's on it now */

static void view_fit(int w,int h) {
    if (w<=0||h<=0) { return; } /* it's minimized */
    if (w>VIEWMOST) { w=VIEWMOST; }
    if (h>VIEWMOST) { h=VIEWMOST; }
    win_w=w;win_h=h;
    view_w=w;view_h=w*SCREENH/SCREENW;
    if (view_h>h) { view_h=h;view_w=h*SCREENW/SCREENH; }
    if (view_w<1) { view_w=1; }
    if (view_h<1) { view_h=1; }
    view_x=(w-view_w)/2;view_y=(h-view_h)/2;
    view_new=1;
}

/* from the window to the frame, or -1 on the black part */
static int view_to_x(int x) { return x<view_x||x>=view_x+view_w?-1:(x-view_x)*SCREENW/view_w; }
static int view_to_y(int y) { return y<view_y||y>=view_y+view_h?-1:(y-view_y)*SCREENH/view_h; }

static int view_changed(const unsigned int* frame) {
    int n,changed=view_new;
    for (n=0;n<SCREENW*SCREENH;n++) { if (view_last[n]!=frame[n]) { view_last[n]=frame[n];changed=1; } }
    view_new=0;
    return changed;
}

static unsigned int view_mix(unsigned int a,unsigned int b,unsigned int part) {
    unsigned int side,mid;
    if (!part||a==b) { return a; }
    side=((a&0xFF00FF)*(256-part)+(b&0xFF00FF)*part)>>8;
    mid=((a&0x00FF00)*(256-part)+(b&0x00FF00)*part)>>8;
    return (side&0xFF00FF)|(mid&0x00FF00);
}
/* which of the frame's pixels a spot on the window starts in, and how much of it is in the next one, out of 256 */
static int view_spot(int at,int frame,int view,unsigned int* part) {
    int from=at*frame/view,over=(at+1)*frame-(from+1)*view;
    *part=over>0&&from+1<frame&&frame<view?(unsigned int)(over*256/frame):0;
    return from;
}

static void view_row(const unsigned int* frame,int y,unsigned int* line) {
    unsigned int part;
    int x,from;
    for (x=0;x<view_w;x++) {
        from=view_spot(x,SCREENW,view_w,&part);
        line[x]=part?view_mix(frame[y*SCREENW+from],frame[y*SCREENW+from+1],part):frame[y*SCREENW+from];
    }
}

/* the whole window, win_w wide and win_h high */
static void view_draw(const unsigned int* frame,unsigned int* out) {
    static unsigned int lines[2][VIEWMOST];
    int have[2],x,y,n,from;
    unsigned int part,*row;
    have[0]=have[1]=-1;
    mem_set(out,0,4*(unsigned int)win_w*(unsigned int)win_h);
    for (y=0;y<view_h;y++) {
        from=view_spot(y,SCREENH,view_h,&part);
        for (n=from;n<=from+(part?1:0);n++) { if (have[n%2]!=n) { view_row(frame,n,lines[n%2]);have[n%2]=n; } }
        row=out+(view_y+y)*win_w+view_x;
        for (x=0;x<view_w;x++) { row[x]=part?view_mix(lines[from%2][x],lines[(from+1)%2][x],part):lines[from%2][x]; }
    }
}

#endif
