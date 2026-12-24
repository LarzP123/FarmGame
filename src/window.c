#ifndef WINDOW
#define WINDOW

/* The letters, the colors, and the window it all goes in, on Windows and on Linux */

/* screen */
#define SCREENW 800
#define SCREENH 600

/* color */
#define COLRGB(r,g,b) ((unsigned int)(((r)<<16)|((g)<<8)|(b)))
#define BLACK   COLRGB(0  ,0  ,0  )
#define WHITE   COLRGB(255,255,255)
#define RED     COLRGB(255,0  ,0  )
#define GREEN   COLRGB(0  ,255,0  )
#define BLUE    COLRGB(0  ,0  ,255)
#define YELLOW  COLRGB(255,255,0  )
#define CYAN    COLRGB(0  ,255,255)
#define MAGENTA COLRGB(255,0  ,255)
#define ORANGE  COLRGB(255,140,0  )
#define GOLD    COLRGB(255,215,120)
#define BROWN   COLRGB(170,100,40 )
#define OLIVE   COLRGB(130,170,40 )
#define GRAY    COLRGB(128,128,128)
#define NAVY    COLRGB(20 ,32 ,90 )

/* utils.asm */
extern int abs_val(int x);
extern void mem_set(void *dst,int val,unsigned int n);
extern void *mem_alloc(unsigned long size);
extern void mem_free(void *ptr);

unsigned int *frame_buffer=0;     /* what the game draws on */
static int g_running=1;
static int click_x=0;
static int click_y=0;
static int mouse_x=-1; /* where the mouse is, for the boxes that pop up when you hover over something */
static int mouse_y=-1;
static int escape_pressed=0;
static int enter_pressed=0;
/* for the big family tree, which you can drag around */
static int mouse_down=0;
static int wheel_turn=0;
static int arrow_x=0;
static int arrow_y=0;

/* ═══ the letters ═══════════════════════════════════════════════════════ */

/* Syntax highlighting makes X() show as a different color than 0.
This makes the bitmaps for the different chars more distinct in code editors */
#define X() 1

#define BITTOBYTE(a,b,c,d,e,f,g,h) ((unsigned char) \
    (((a)<<7)|((b)<<6)|((c)<<5)|((d)<<4)|((e)<<3)|((f)<<2)|((g)<<1)|(h)))

#define FONTCHARS 109 /* space to 140 */
static const unsigned char gfx_font[FONTCHARS][8]={
    /* Begin comma spacing override to allow for easily visible characters */
    { /* 32 space */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 33 ! */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 34 " */
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 35 # */
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 36 $ */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 37 % */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 38 & */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 39 ' */
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 40 ( */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 41 ) */
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 42 * */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 43 + */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 44 , */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  )
    },
    { /* 45 - */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 46 . */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 47 / */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 48 0 */
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 49 X() */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 50 2 */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 51 3 */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 52 4 */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 53 5 */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 54 6 */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 55 7 */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 56 8 */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 57 9 */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 58 : */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 59 ; */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  )
    },
    { /* 60 < */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 61 = */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 62 > */
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 63 ? */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 64 @ */
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 65 X() */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 66 B */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 67 C */
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 68 D */
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 69 E */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 70 F */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 71 G */
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 72 H */
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 73 I */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 74 J */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 75 K */
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 76 L */
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 77 M */
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 78 N */
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 79 O */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 80 P */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 81 Q */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 82 R */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 83 S */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 84 T */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),0  ,X(),X(),0  ,X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 85 U */
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 86 V */
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 87 W */
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 88 X() */
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 89 Y */
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 90 Z */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 91 [ */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 92 \ */
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 93 ] */
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 94 ^ */
        BITTOBYTE(0  ,0  ,0  ,X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 95 _ */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X())
    },
    { /* 96 ` */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 97 a */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 98 b */
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 99 c */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 100 d */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 101 e */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 102 f */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 103 g */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  )
    },
    { /* 104 h */
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 105 i */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 106 j */
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  )
    },
    { /* 107 k */
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 108 l */
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 109 m */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 110 n */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 111 o */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 112 p */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  )
    },
    { /* 113 q */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),X(),0  )
    },
    { /* 114 r */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 115 s */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 116 t */
        BITTOBYTE(0  ,0  ,0  ,X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 117 u */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 118 v */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 119 w */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 120 x */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 121 y */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  )
    },
    { /* 122 z */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 123 { */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 124 | */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 125 } */
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 126 ~ */
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(X(),X(),0  ,X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 127 block */
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X()),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),X(),X())
    },
    { /* 128 francs */
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),X(),0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 129 pounds */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,0  ,X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 130 a acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 131 o acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 132 e acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 133 i acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 134 u acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 135 a with a hat */
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),0  ,0  ,X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),0  ,X(),X(),0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 136 the Oneida uh */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 137 the Oneida uh, acute */
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 138 glottal stop */
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,X(),X(),0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,X(),X(),0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    },
    { /* 139 eng */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(X(),X(),X(),X(),X(),0  ,0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(X(),X(),0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,X(),X(),0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),X(),0  ,0  ,0  )
    },
    { /* 140 a dot in the middle, a long vowel */
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,X(),X(),0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  ),
        BITTOBYTE(0  ,0  ,0  ,0  ,0  ,0  ,0  ,0  )
    }
    /* End comma spacing override */
};

#undef X

/* ═══ making it as big as the window ════════════════════════════════════ */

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

#ifdef _WIN32

/* ═══ the window on Windows ═════════════════════════════════════════════ */

/* Win32 structs */
struct wind_class { /* WNDCLASSEXA */
    unsigned int cb_size;
    unsigned int style;
    void *lpfn_wnd_proc;
    int cb_cls_extra;
    int cb_wnd_extra;
    void *h_instance;
    void *h_icon;
    void *h_cursor;
    void *hbr_background;
    const char *lpsz_menu_name;
    const char *lpsz_class_name;
    void *h_icon_sm;
};

struct rect { int left,top,right,bottom; }; /* RECT */

struct bitmap_info_header { /* BITMAPINFOHEADER */
    unsigned int bi_size;
    int bi_width;
    int bi_height;
    unsigned short bi_planes;
    unsigned short bi_bit_count;
    unsigned int bi_compression;
    unsigned int bi_size_image;
    int bi_x_pels_per_meter;
    int bi_y_pels_per_meter;
    unsigned int bi_clr_used;
    unsigned int bi_clr_important;
};

struct bitmap_info { /* BITMAPINFO */
    struct bitmap_info_header bmi_header;
    unsigned int bmi_colors[1];
};

struct winuser_thread_msg { /* MSG */
    void         *hwnd;
    unsigned int  message;
    unsigned int  pad;
    void         *w_param;
    void         *l_param;
    unsigned int  time;
    int           pt_x;
    int           pt_y;
};

/* Win32 imports (-lgdi32 -luser32 in linker settings) */
extern void * __stdcall CreateThread(void *,unsigned long,unsigned long(__stdcall *)(void *),void *,unsigned long,unsigned long *);
extern void * __stdcall RegisterClassExA(const struct wind_class *);
extern void * __stdcall CreateWindowExA(unsigned int,const char*,const char*,unsigned int,int,int,int,int,void*,void*,void*,void*);
extern int    __stdcall SetProcessDPIAware(void);
extern int    __stdcall GetSystemMetrics(int);
extern int    __stdcall GetWindowRect(void*,struct rect*);
extern void * __stdcall SetCapture(void*);
extern int    __stdcall ReleaseCapture(void);
extern int    __stdcall SetWindowLongA(void*,int,int);
extern int    __stdcall SetWindowPos(void*,void*,int,int,int,int,unsigned int);
extern void * __stdcall MonitorFromWindow(void*,unsigned int);
extern int    __stdcall GetMonitorInfoA(void*,void*);
extern int    __stdcall AdjustWindowRect(struct rect*,unsigned int,int);
extern void * __stdcall GetDC(void*);
extern int    __stdcall ReleaseDC(void*,void*);
extern int    __stdcall PeekMessageA(struct winuser_thread_msg*,void*,unsigned int,unsigned int,unsigned int);
extern int    __stdcall TranslateMessage(const struct winuser_thread_msg*);
extern void * __stdcall DispatchMessageA(const struct winuser_thread_msg*);
extern int    __stdcall DestroyWindow(void*);
extern void   __stdcall PostQuitMessage(int);
extern void * __stdcall DefWindowProcA(void*,unsigned int,void*,void*);
extern void * __stdcall LoadCursorA(void*,const char*);
extern void * __stdcall CreateCompatibleDC(void*);
extern void * __stdcall CreateDIBSection(void*,const struct bitmap_info*,unsigned int,void**,void*,unsigned int);
extern void * __stdcall SelectObject(void*,void*);
extern int    __stdcall DeleteObject(void*);
extern int    __stdcall DeleteDC(void*);
extern int    __stdcall BitBlt(void*,int,int,int,int,void*,int,int,unsigned int);
extern void * __stdcall GetModuleHandleA(const char*);

static void *create_thread(void *a,unsigned long b,unsigned long(__stdcall *c)(void *),void *d,unsigned long e,unsigned long *f) {
    return CreateThread(a,b,c,d,e,f);
}

/* ── internal state ──────────────────────────────────────────────────────── */
static void *g_hwnd=0;
static void *g_hdc=0;
static void *g_hbm=0;
static void *g_memdc=0;
static struct bitmap_info g_bmi;

static unsigned int *g_bits=0;    /* what goes in the window */
static int g_bits_w=0,g_bits_h=0;
static int g_full=0;              /* 1 when it takes up the whole screen */
static struct rect g_before;      /* and where the window was before that */

static void win_draw(void) {
    void *bits=0,*fresh,*old;
    if (!g_hdc||!frame_buffer) { return; }
    if (!g_hbm||g_bits_w!=win_w||g_bits_h!=win_h) {
        mem_set(&g_bmi,0,sizeof(g_bmi));
        g_bmi.bmi_header.bi_size=sizeof(struct bitmap_info_header);
        g_bmi.bmi_header.bi_width=win_w;
        g_bmi.bmi_header.bi_height=-win_h;
        g_bmi.bmi_header.bi_planes=1;
        g_bmi.bmi_header.bi_bit_count=32;
        g_bmi.bmi_header.bi_compression=0;
        fresh=CreateDIBSection(g_memdc,&g_bmi,0,&bits,0,0);
        if (!fresh) { return; }
        old=g_hbm;
        SelectObject(g_memdc,fresh);
        if (old) { DeleteObject(old); }
        g_hbm=fresh;g_bits=(unsigned int *)bits;g_bits_w=win_w;g_bits_h=win_h;
    }
    view_draw(frame_buffer,g_bits);
    BitBlt(g_hdc,0,0,win_w,win_h,g_memdc,0,0,0x00CC0020); /* SRCCOPY */
}

/* the whole screen, or back to a window */
void gfx_fullscreen(void) {
    struct { unsigned int cb_size;struct rect all,work;unsigned int flags; } monitor; /* MONITORINFO */
    if (!g_hwnd) { return; }
    if (!g_full) {
        monitor.cb_size=sizeof(monitor);
        GetWindowRect(g_hwnd,&g_before);
        if (!GetMonitorInfoA(MonitorFromWindow(g_hwnd,2),&monitor)) { return; } /* MONITOR_DEFAULTTONEAREST */
        g_full=1;
        SetWindowLongA(g_hwnd,-16,(int)0x90000000); /* GWL_STYLE, WS_POPUP&WS_VISIBLE */
        SetWindowPos(g_hwnd,0,monitor.all.left,monitor.all.top,monitor.all.right-monitor.all.left,monitor.all.bottom-monitor.all.top,0x0020); /* SWP_FRAMECHANGED */
    } else {
        g_full=0;
        SetWindowLongA(g_hwnd,-16,0x10CF0000); /* WS_OVERLAPPEDWINDOW&WS_VISIBLE */
        SetWindowPos(g_hwnd,0,g_before.left,g_before.top,g_before.right-g_before.left,g_before.bottom-g_before.top,0x0020);
    }
}

/* window procedure */
static void * __stdcall wnd_proc(void *hwnd,unsigned int msg,void *wp,void *lp) {
    switch (msg) {
        case 0x0002: { /* VM_DESTROY */
            g_running=0;
            PostQuitMessage(0);
            return 0;
        }
        case 0x0100: { /* VM_KEYDOWN */
            /* VK_ESCAPE. Bit 30 marks a repeat while the key is held. */
            if (wp==(void *)0x1B&&!(((unsigned char*)&lp)[3]&0x40)) { escape_pressed=1; }
            if (wp==(void *)0x0D) { enter_pressed=1; }
            if (wp==(void *)0x25) { arrow_x--; }
            if (wp==(void *)0x27) { arrow_x++; }
            if (wp==(void *)0x26) { arrow_y--; }
            if (wp==(void *)0x28) { arrow_y++; }
            if (wp==(void *)0x7A&&!(((unsigned char*)&lp)[3]&0x40)) { gfx_fullscreen(); } /* VK_F11 */
            return 0;
        }
        case 0x0104: { /* WM_SYSKEYDOWN. Alt and Enter is the same as F11 */
            if (wp==(void *)0x0D) { if (!(((unsigned char*)&lp)[3]&0x40)) { gfx_fullscreen(); } return 0; }
            break;
        }
        case 0x0005: { /* WM_SIZE */
            unsigned char *lp_char=(unsigned char *)&lp;
            view_fit(lp_char[0]|(lp_char[1]<<8),lp_char[2]|(lp_char[3]<<8));
            win_draw();
            return 0;
        }
        case 0x000F: { /* WM_PAINT */
            view_new=1;
            break;
        }
        case 0x0200: { /* WM_MOUSEMOVE */
            unsigned char *lp_char=(unsigned char *)&lp;
            mouse_x=view_to_x((short)(lp_char[0]|(lp_char[1]<<8)));
            mouse_y=view_to_y((short)(lp_char[2]|(lp_char[3]<<8)));
            return 0;
        }
        case 0x0201: { /* WM_LBUTTONDOWN */
            unsigned char *lp_char=(unsigned char *)&lp;
            click_x=view_to_x((short)(lp_char[0]|(lp_char[1]<<8)));
            click_y=view_to_y((short)(lp_char[2]|(lp_char[3]<<8)));
            if (click_x<0||click_y<0) { click_x=click_y=0; }
            mouse_down=1;SetCapture(hwnd);
            return 0;
        }
        case 0x0202: { /* WM_LBUTTONUP */
            mouse_down=0;ReleaseCapture();
            return 0;
        }
        case 0x0215: { /* WM_CAPTURECHANGED */
            mouse_down=0;
            return 0;
        }
        case 0x020A: { /* WM_MOUSEWHEEL */
            unsigned char *wp_char=(unsigned char *)&wp;
            wheel_turn+=(short)(wp_char[2]|(wp_char[3]<<8))>0?-1:1;
            return 0;
        }
    }
    return DefWindowProcA(hwnd,msg,wp,lp);
}

void gfx_clear(int height_start) {
    mem_set(frame_buffer+SCREENW*height_start,0,4*SCREENW*(SCREENH-height_start));
}

/* init/shutdown */
int gfx_init(const char *title) {
    struct wind_class wind_class_inst;
    struct rect window_rect;
    int high,wide;
    union {
        void *(__stdcall *fn)(void*,unsigned int,void*,void*);
        void *ptr;
    } proc_cast;

    SetProcessDPIAware(); /* so a big screen gives us all of its pixels */
    mem_set(&wind_class_inst,0,sizeof(struct wind_class));
    wind_class_inst.cb_size=sizeof(struct wind_class);
    wind_class_inst.style=0x0020; /* CS_OWNDC */
    proc_cast.fn=wnd_proc;
    wind_class_inst.lpfn_wnd_proc=proc_cast.ptr;
    wind_class_inst.h_instance=GetModuleHandleA(0);
    wind_class_inst.h_cursor=LoadCursorA(0,((const char *)32512)); /* IDC_ARROW */
    wind_class_inst.lpsz_class_name="GfxWnd";
    RegisterClassExA(&wind_class_inst);

    window_rect.left=0;window_rect.top=0;window_rect.right=SCREENW;window_rect.bottom=SCREENH;
    /* the window starts out as big as fits comfortably */
    high=GetSystemMetrics(1)*4/5;wide=GetSystemMetrics(0)*9/10; /* SM_CYSCREEN, SM_CXSCREEN */
    if (high*SCREENW/SCREENH>wide) { high=wide*SCREENH/SCREENW; }
    if (high>SCREENH) { window_rect.right=high*SCREENW/SCREENH;window_rect.bottom=high; }
    AdjustWindowRect(&window_rect,0x00CF0000,0); /* WS_OVERLAPPEDWINDOW */

    g_hwnd=CreateWindowExA(
        0,"GfxWnd",title,
        0x10CF0000,((int)0x80000000),((int)0x80000000),/* WS_OVERLAPPEDWINDOW&WS_VISIBLE, CW_USEDEFAULT */
        window_rect.right-window_rect.left,window_rect.bottom-window_rect.top,
        0,0,GetModuleHandleA(0),0
    );
    if (!g_hwnd) { return 0; }

    frame_buffer=(unsigned int *)mem_alloc(4*SCREENW*SCREENH);
    if (!frame_buffer) { return 0; }
    g_hdc=GetDC(g_hwnd);
    g_memdc=CreateCompatibleDC(g_hdc);

    gfx_clear(0);
    return 1;
}

void gfx_shutdown(void) {
    if (g_hbm) { DeleteObject(g_hbm); }
    if (g_memdc) { DeleteDC(g_memdc); }
    if (g_hdc) { ReleaseDC(g_hwnd,g_hdc); }
}

int gfx_present(void) {
    struct winuser_thread_msg msg;
    while (PeekMessageA(&msg,0,0,0,0x0001)) { /* PM_REMOVE */
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    if (view_changed(frame_buffer)) { win_draw(); }
    return g_running;
}

#else

/* ═══ the window on Linux ═══════════════════════════════════════════════ */

/* ---------------------------------------------------------
   Minimal X11 opaque types + constants for headerless build
   --------------------------------------------------------- */

/* GC is an opaque pointer */
struct _XGC;

/* Minimal XImage */
struct XImage {
    int width;
    int height;
    int xoffset;
    int format;
    char *data;
    int byte_order;
    int bitmap_unit;
    int bitmap_bit_order;
    int bitmap_pad;
    int depth;
    int bytes_per_line;
    int bits_per_pixel;
    unsigned long red_mask;
    unsigned long green_mask;
    unsigned long blue_mask;
};

/* Visual is opaque */
struct XVisual;

/* XSetWindowAttributes – must match Xlib layout */
struct XSetWindowAttributes {
    unsigned long background_pixmap;
    unsigned long background_pixel;
    unsigned long border_pixmap;
    unsigned long border_pixel;
    int bit_gravity;
    int win_gravity;
    int backing_store;
    unsigned long backing_planes;
    unsigned long backing_pixel;
    int save_under;
    long event_mask;
    long do_not_propagate_mask;
    int override_redirect;
    unsigned long colormap;
    unsigned long cursor;
};

/* XSizeHints – must match Xlib layout */
struct _XSizeHints {
    long flags;
    int x,y;
    int width,height;
    int min_width,min_height;
    int max_width,max_height;
    int width_inc,height_inc;
    struct { int x,y; } min_aspect;
    struct { int x,y; } max_aspect;
    int base_width,base_height;
    int win_gravity;
};

/* Event substructures */
struct _XKeyEvent {
    int type;
    unsigned long serial;
    int send_event;
    struct _XDisplay *display;
    unsigned long window;
    unsigned long root;
    unsigned long subwindow;
    unsigned long time;
    int x,y;
    int x_root,y_root;
    unsigned int state;
    unsigned int keycode;
    int same_screen;
};

struct _XButtonEvent {
    int type;
    unsigned long serial;
    int send_event;
    struct _XDisplay *display;
    unsigned long window;
    unsigned long root;
    unsigned long subwindow;
    unsigned long time;
    int x,y;
    int x_root,y_root;
    unsigned int state;
    unsigned int button;
    int same_screen;
};

struct _XConfigureEvent {
    int type;
    unsigned long serial;
    int send_event;
    struct _XDisplay *display;
    unsigned long event;
    unsigned long window;
    int x,y;
    int width,height;
};

struct _XClientEvent {
    int type;
    unsigned long serial;
    int send_event;
    struct _XDisplay *display;
    unsigned long window;
    unsigned long message_type;
    int format;
    long data[5];
};

/* XEvent union */
union _XEvent {
    int type;
    struct _XKeyEvent xkey;
    struct _XButtonEvent xbutton;
    struct _XConfigureEvent xconfigure;
    struct _XClientEvent xclient;
    long pad[24];
};

/* ---------------------------------------------------------
   Xlib function prototypes
   --------------------------------------------------------- */

extern struct _XDisplay *XOpenDisplay(char *);
extern int XCloseDisplay(struct _XDisplay *);
extern int XDefaultScreen(struct _XDisplay *);
extern struct Visual *XDefaultVisual(struct _XDisplay *,int);
extern unsigned long XBlackPixel(struct _XDisplay *,int);
extern int XDefaultDepth(struct _XDisplay *,int);
extern unsigned long XRootWindow(struct _XDisplay *,int);

extern unsigned long XCreateWindow(struct _XDisplay *,unsigned long,
    int,int,unsigned int,unsigned int,unsigned int,int,unsigned int,
    struct Visual *,unsigned long,struct XSetWindowAttributes *);

extern int XMapWindow(struct _XDisplay *,unsigned long);
extern int XStoreName(struct _XDisplay *,unsigned long,const char *);
extern struct _XGC * XCreateGC(struct _XDisplay *,unsigned long,unsigned long,void *);
extern int XFreeGC(struct _XDisplay *,struct _XGC *);
extern int XDestroyWindow(struct _XDisplay *,unsigned long);
extern int XFlush(struct _XDisplay *);
extern unsigned long XInternAtom(struct _XDisplay *,const char *,int);
extern int XSendEvent(struct _XDisplay *,unsigned long,int,long,union _XEvent *);

extern int XPending(struct _XDisplay *);
extern int XNextEvent(struct _XDisplay *,union _XEvent *);

extern struct XImage  *XCreateImage(struct _XDisplay *,struct Visual *,unsigned int,int,int,char *,unsigned int,unsigned int,int,int);

extern int XDestroyImage(struct XImage *);
extern int XSetWMNormalHints(struct _XDisplay *,unsigned long,struct _XSizeHints *);
extern unsigned long XLookupKeysym(struct _XKeyEvent *,int);
extern int XPutImage(struct _XDisplay *,unsigned long,struct _XGC *,struct XImage *,int,int,int,int,unsigned int,unsigned int);

/* syscalls */
extern long clone(long(*fn)(void *),void *stack,int flags,void *arg);
extern int tgkill(int tgid,int tid,int sig);
extern int getpid(void);
extern int gettid(void);
extern void *mmap(void *,unsigned long,int,int,int,long);

static void *create_thread(void *lpThreadAttributes,
    unsigned long dw_stack_size,long(*lp_start_address)(void *),
    void *lp_parameter,unsigned long dw_creation_flags,unsigned long *lp_thread_id) {
    char *stack;
    unsigned long stack_top;
    long tid;
    (void)lpThreadAttributes;
    (void)dw_stack_size;
    (void)dw_creation_flags;

    stack=(char *)mmap((void *)0,524288,0x1|0x2,0x02|0x20|0x20000,-1,0);
    if (stack==((void *)-1)) {
        return (void *)-1;
    }

    stack_top=(unsigned long)(stack+524288);
    stack_top&=~0xFUL;

    tid=clone(lp_start_address,(void *)stack_top,(0x00000100|0x00000200|0x00000400|0x00000800|0x00010000|0x80000000),lp_parameter);

    if (lp_thread_id) {
        *lp_thread_id=(unsigned long)tid;
    }

    return (void *)(long)tid;
}

/* ── X11 backend state ─────────────────────────────────────────────────── */

static struct _XDisplay *g_display=0;
static unsigned long g_window=0;
static struct _XGC *g_gc=0;
static struct XImage *g_ximage=0;
static int g_screen=0;

static struct Visual *g_visual=0;
static unsigned int *g_bits=0; /* what goes in the window */

static void win_draw(void) {
    if (!g_ximage||g_ximage->width!=win_w||g_ximage->height!=win_h) {
        if (g_ximage) { g_ximage->data=0;XDestroyImage(g_ximage);g_ximage=0; }
        if (g_bits) { mem_free(g_bits); }
        g_bits=(unsigned int *)mem_alloc(4UL*(unsigned long)win_w*(unsigned long)win_h);
        if (!g_bits) { return; }
        g_ximage=XCreateImage(g_display,g_visual,(unsigned int)XDefaultDepth(g_display,g_screen),2,0,(char *)g_bits,
            (unsigned int)win_w,(unsigned int)win_h,32,win_w*4);
        if (!g_ximage) { return; }
    }
    view_draw(frame_buffer,g_bits);
    XPutImage(g_display,g_window,g_gc,g_ximage,0,0,0,0,(unsigned int)win_w,(unsigned int)win_h);
    XFlush(g_display);
}

/* the whole screen, or back to a window. The window manager does the work */
void gfx_fullscreen(void) {
    union _XEvent ev;
    if (!g_display) { return; }
    mem_set(&ev,0,sizeof(ev));
    ev.xclient.type=33;ev.xclient.send_event=1;ev.xclient.display=g_display;ev.xclient.window=g_window;
    ev.xclient.message_type=XInternAtom(g_display,"_NET_WM_STATE",0);ev.xclient.format=32;
    ev.xclient.data[0]=2;ev.xclient.data[1]=(long)XInternAtom(g_display,"_NET_WM_STATE_FULLSCREEN",0);ev.xclient.data[3]=1;
    XSendEvent(g_display,XRootWindow(g_display,g_screen),0,(1L<<20)|(1L<<19),&ev);
    XFlush(g_display);
}

void gfx_clear(int height_start) {
    mem_set(frame_buffer+SCREENW*height_start,0,4*SCREENW*(SCREENH-height_start));
}

int gfx_init(const char *title) {
    struct Visual            *visual;
    struct XSetWindowAttributes attrs;
    unsigned long      attr_mask;
    struct _XSizeHints         hints;

    g_display=XOpenDisplay(0);
    if (!g_display) {
        return 0;
    }

    g_screen=XDefaultScreen(g_display);
    visual=XDefaultVisual(g_display,g_screen);

    g_visual=visual;
    attr_mask=(1L<<1)|(1L<<11);
    attrs.background_pixmap=0;
    attrs.background_pixel=XBlackPixel(g_display,g_screen);
    attrs.border_pixmap=0;
    attrs.border_pixel=0;
    attrs.bit_gravity=0;
    attrs.win_gravity=0;
    attrs.backing_store=0;
    attrs.backing_planes=0;
    attrs.backing_pixel=0;
    attrs.save_under=0;
    attrs.event_mask=(1L<<0)|(1L<<2)|(1L<<3)|(1L<<6)|(1L<<15)|(1L<<17);
    attrs.do_not_propagate_mask=0;
    attrs.override_redirect=0;
    attrs.colormap=0;
    attrs.cursor=0;

    g_window=XCreateWindow(
        g_display,
        XRootWindow(g_display,g_screen),
        0,0,SCREENW,SCREENH,0,
        XDefaultDepth(g_display,g_screen),
        1,
        visual,
        attr_mask,
        &attrs
    );
    if (!g_window) {
        return 0;
    }

    hints.flags=1L<<4;
    hints.x=0;
    hints.y=0;
    hints.width=SCREENW;
    hints.height=SCREENH;
    hints.min_width=SCREENW/2;
    hints.min_height=SCREENH/2;
    hints.max_width=SCREENW;
    hints.max_height=SCREENH;
    hints.width_inc=0;
    hints.height_inc=0;
    hints.min_aspect.x=hints.min_aspect.y=0;
    hints.max_aspect.x=hints.max_aspect.y=0;
    hints.base_width=0;
    hints.base_height=0;
    hints.win_gravity=0;

    XSetWMNormalHints(g_display,g_window,&hints);

    XStoreName(g_display,g_window,title);
    XMapWindow(g_display,g_window);

    g_gc=XCreateGC(g_display,g_window,0,0);

    frame_buffer=(unsigned int *)mem_alloc(4 * SCREENW * SCREENH);
    if (!frame_buffer) {
        return 0;
    }

    gfx_clear(0);
    return 1;
}

void gfx_shutdown(void) {
    if (g_ximage) {
        g_ximage->data=0;
        XDestroyImage(g_ximage);
        g_ximage=0;
    }
    if (g_gc) {
        XFreeGC(g_display,g_gc);
        g_gc=0;
    }
    if (g_window) {
        XDestroyWindow(g_display,g_window);
        g_window=0;
    }
    if (g_display) {
        XCloseDisplay(g_display);
        g_display=0;
    }
    if (g_bits) { mem_free(g_bits);g_bits=0; }
    if (frame_buffer) {
        mem_free(frame_buffer);
        frame_buffer=0;
    }
}

int gfx_present(void) {
    union _XEvent ev;

    while (XPending(g_display)) {
        XNextEvent(g_display,&ev);
        switch (ev.type) {
            case 17:
            case 33:
                g_running=0;
                break;

            case 12: /* Expose */
                view_new=1;
                break;

            case 22: /* ConfigureNotify, when the window has a new size */
                if (ev.xconfigure.width!=win_w||ev.xconfigure.height!=win_h) { view_fit(ev.xconfigure.width,ev.xconfigure.height); }
                break;

            case 2: {
                unsigned long ks=XLookupKeysym(&ev.xkey,0);
                if (ks==0xff1b) { escape_pressed=1; }
                if (ks==0xff0d||ks==0xff8d) { enter_pressed=1; }
                if (ks==0xffc8) { gfx_fullscreen(); } /* F11 */
                if (ks==0xff51) { arrow_x--; }
                if (ks==0xff53) { arrow_x++; }
                if (ks==0xff52) { arrow_y--; }
                if (ks==0xff54) { arrow_y++; }
                break;
            }

            case 6: /* MotionNotify has x and y in the same spot a click does */
                mouse_x=view_to_x(ev.xbutton.x);
                mouse_y=view_to_y(ev.xbutton.y);
                break;

            case 4:
                if (ev.xbutton.button==1) {
                    click_x=view_to_x(ev.xbutton.x);
                    click_y=view_to_y(ev.xbutton.y);
                    if (click_x<0||click_y<0) { click_x=click_y=0; }
                    mouse_down=1;
                }
                if (ev.xbutton.button==4) { wheel_turn--; }
                if (ev.xbutton.button==5) { wheel_turn++; }
                break;

            case 5: /* ButtonRelease */
                if (ev.xbutton.button==1) { mouse_down=0; }
                break;
        }
    }

    if (view_changed(frame_buffer)) { win_draw(); }
    return g_running;
}

#endif

#endif
