#ifndef GFXWINDOWS
#define GFXWINDOWS

#include "charbitmap.c"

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

/* utils.asm */
extern int abs_val(int x);
extern void mem_set(void *dst,int val,unsigned int n);

/* ── internal state ──────────────────────────────────────────────────────── */
unsigned int *frame_buffer=0;

static void *g_hwnd=0;
static void *g_hdc=0;
static void *g_hbm=0;
static void *g_memdc=0;
static struct bitmap_info g_bmi;
static int g_running=1;

static int click_x=0;
static int click_y=0;
static int mouse_x=-1; /* where the mouse is, for the boxes that pop up when you hover over something */
static int mouse_y=-1;
static int escape_pressed=0;
static int enter_pressed=0;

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
            return 0;
        }
        case 0x0200: { /* WM_MOUSEMOVE */
            unsigned char *lp_char=(unsigned char *)&lp;
            mouse_x=(short)(lp_char[0]|(lp_char[1]<<8));
            mouse_y=(short)(lp_char[2]|(lp_char[3]<<8));
            return 0;
        }
        case 0x0201: { /* WM_LBUTTONDOWN */
            unsigned char *lp_char=(unsigned char *)&lp;
            click_x=(short)(lp_char[0]|(lp_char[1]<<8));
            click_y=(short)(lp_char[2]|(lp_char[3]<<8));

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
    void *bits;
    union {
        void *(__stdcall *fn)(void*,unsigned int,void*,void*);
        void *ptr;
    } proc_cast;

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
    AdjustWindowRect(&window_rect,0x00CF0000,0); /* WS_OVERLAPPEDWINDOW */

    g_hwnd=CreateWindowExA(
        0,"GfxWnd",title,
        0x10CF0000,((int)0x80000000),((int)0x80000000),/* WS_OVERLAPPEDWINDOW&WS_VISIBLE, CW_USEDEFAULT */
        window_rect.right-window_rect.left,window_rect.bottom-window_rect.top,
        0,0,GetModuleHandleA(0),0
    );
    if (!g_hwnd) { return 0; }

    g_hdc=GetDC(g_hwnd);
    g_memdc=CreateCompatibleDC(g_hdc);

    mem_set(&g_bmi,0,sizeof(g_bmi));
    g_bmi.bmi_header.bi_size=sizeof(struct bitmap_info_header);
    g_bmi.bmi_header.bi_width=SCREENW;
    g_bmi.bmi_header.bi_height=-SCREENH;
    g_bmi.bmi_header.bi_planes=1;
    g_bmi.bmi_header.bi_bit_count=32;
    g_bmi.bmi_header.bi_compression=0;

    bits=0;
    g_hbm=CreateDIBSection(g_memdc,&g_bmi,0,&bits,0,0);
    if (!g_hbm) { return 0; }

    SelectObject(g_memdc,g_hbm);
    frame_buffer=(unsigned int *)bits;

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
    BitBlt(g_hdc,0,0,SCREENW,SCREENH,g_memdc,0,0,0x00CC0020); /* SRCCOPY */
    return g_running;
}

#endif
