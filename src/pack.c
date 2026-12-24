/* Puts the Windows and the Linux game in one file. It's a program of its own */

/* ─────────────────────────────────────────────────────────────── */
/* External ASM helpers                                            */
/* ─────────────────────────────────────────────────────────────── */
extern void* mem_alloc(unsigned long long size);
extern void  mem_free(void* p);
extern long  print_text(const char* s);
extern void  copy_string(char* d,const char* s);
extern void  mem_set(void* dst,int v,unsigned int n);
extern unsigned long my_strlen(const char* s);
extern char* my_strstr(char* h,const char* n);
extern void  u64_to_dec_left(char* out,unsigned long long v);

/* ─────────────────────────────────────────────────────────────── */
/* Win32 API imports                                               */
/* ─────────────────────────────────────────────────────────────── */

extern void* __stdcall CreateFileA(
    const char* lp_file_name,
    unsigned long dw_desired_access,
    unsigned long dw_share_mode,
    void* lp_security_attributes,
    unsigned long dw_creation_disposition,
    unsigned long dw_flags_and_attributes,
    void* h_template_file
);

extern long __stdcall ReadFile(
    void* h_file,
    void* lp_buffer,
    unsigned long n_bytes_to_read,
    unsigned long* lpBytesRead,
    void* lp_overlapped
);

extern long __stdcall WriteFile(
    void* h_file,
    const void* lp_buffer,
    unsigned long n_bytes_to_write,
    unsigned long* lp_bytes_written,
    void* lp_overlapped
);

extern long __stdcall CloseHandle(void* h_file);

extern long __stdcall GetFileSizeEx(
    void* h_file,
    void* lp_large_integer_out
);

/* ─────────────────────────────────────────────────────────────── */
/* Load entire file into memory                                    */
/* ─────────────────────────────────────────────────────────────── */

static char* load_text_file(const char* path,unsigned long* out_len) {
    void* h=CreateFileA(path,0x80000000UL,1,/* GENERIC_READ,FILE_SHARE_READ */
        0,3,0x80,0);/*OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL*/
    if (h==((void*)(long long)-1)) {
        return 0;
    }

    unsigned long long sz=0;
    GetFileSizeEx(h,&sz);

    char* buf=(char*)mem_alloc(sz+1);

    unsigned long got=0;
    ReadFile(h,buf,(unsigned long)sz,&got,0);

    buf[sz]=0;

    CloseHandle(h);
    *out_len=(unsigned long)sz;
    return buf;
}

/* ─────────────────────────────────────────────────────────────── */
/* Base64                                                          */
/* ─────────────────────────────────────────────────────────────── */

static const char b64tab[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static void base64_encode(void* out,const unsigned char* in,unsigned long len) {
    unsigned long i,col=0;
    char line[4];
    unsigned char a,b,c;
    unsigned long tmp;

    for (i=0;i<len;i+=3) {
        a=in[i];
        b=(i+1<len)?in[i+1]:0;
        c=(i+2<len)?in[i+2]:0;

        line[0]=b64tab[a>>2];
        line[1]=b64tab[((a&3)<<4)|(b>>4)];
        line[2]=(i+1<len)?b64tab[((b&15)<<2)|(c>>6)]:'=';
        line[3]=(i+2<len)?b64tab[c&63]:'=';

        WriteFile(out,line,4,&tmp,0);
        col+=4;

        if (col>=76) {
            WriteFile(out,"\n",1,&tmp,0);
            col=0;
        }
    }
    if (col>0) {
        WriteFile(out,"\n",1,&tmp,0);
    }
}

static unsigned long b64_encoded_size(unsigned long raw) {
    unsigned long chars=((raw+2)/3)*4;
    /* base64_encode puts a newline after every line, and a full last line already got one */
    unsigned long newlines=(chars+75)/76;
    return chars+newlines;
}

/* ─────────────────────────────────────────────────────────────── */

struct fat_header {
    unsigned long long magic;
    unsigned long long linux_offset;
    unsigned long long win_offset;
    unsigned long long win_size;
    unsigned long long linux_size;
};

/* ─────────────────────────────────────────────────────────────── */

int main(int argc,char** argv) {
    void *hlin,*hwin,*hout;
    unsigned long long lin_sz,win_sz;
    unsigned char* lin_buf;
    unsigned char* win_buf;

    char *sh,*cmd_a,*cmd_c,*cmd_b;
    unsigned long sh_len,cmd_a_len,cmd_c_len,cmd_b_len;

    char *top_a,*top_b;
    unsigned long top_a_len,top_b_len;

    unsigned long b64_sz;
    unsigned long long linux_offset;
    unsigned long long b64_offset;

    struct fat_header hdr;

    if (argc!=4) {
        print_text("Usage: pack <linux_bin> <win_bin> <output.bat>\n");
        return 1;
    }

    /* load pure-language script files */
    sh=load_text_file(".\\compilehelpers\\header1.sh",&sh_len);
    cmd_a=load_text_file(".\\compilehelpers\\header2.cmd",&cmd_a_len);
    cmd_c=load_text_file(".\\compilehelpers\\header3.cmd",&cmd_c_len);
    cmd_b=load_text_file(".\\compilehelpers\\header4.cmd",&cmd_b_len);

    if (!sh||!cmd_a||!cmd_c||!cmd_b) {
        print_text("Error loading script files\n");
        return 1;
    }

    /* ─────────────────────────────────────────────────────────── */
    /* Build script_top_a                                          */
    /* ─────────────────────────────────────────────────────────── */

    {
        const char* hdr_line=":; # 2>NUL & goto :BATCH_START\n";
        unsigned long hdr_len=my_strlen(hdr_line);

        const char* prefix=":; ";
        unsigned long prefix_len=3;

        top_a_len=hdr_len+(sh_len*(prefix_len+1))+cmd_a_len+32;
        top_a=(char*)mem_alloc(top_a_len+1);

        unsigned long pos=0;

        my_memcpy(top_a+pos,hdr_line,hdr_len);
        pos+=hdr_len;

        {
            unsigned long i=0;
            while (i<sh_len) {
                my_memcpy(top_a+pos,prefix,prefix_len);
                pos+=prefix_len;

                while (i<sh_len&&sh[i]!='\n') {
                    if (sh[i]!='\r') {
                        top_a[pos++]=sh[i];
                    }
                    i++;
                }

                if (i<sh_len&&sh[i]=='\n') {
                    top_a[pos++]='\n';
                    i++;
                }
            }
        }

        {
            const char* lbl=":BATCH_START\n";
            unsigned long lbl_len=my_strlen(lbl);
            my_memcpy(top_a+pos,lbl,lbl_len);
            pos+=lbl_len;
        }

        my_memcpy(top_a+pos,cmd_a,cmd_a_len);
        pos+=cmd_a_len;

        top_a[pos]=0;
        top_a_len=pos;
    }

    /* ─────────────────────────────────────────────────────────── */
    /* Build script_top_b                                          */
    /* ─────────────────────────────────────────────────────────── */

    {
        top_b_len=cmd_c_len+cmd_b_len;
        top_b=(char*)mem_alloc(top_b_len+1);

        unsigned long pos=0;

        my_memcpy(top_b+pos,cmd_c,cmd_c_len);
        pos+=cmd_c_len;

        my_memcpy(top_b+pos,cmd_b,cmd_b_len);
        pos+=cmd_b_len;

        top_b[pos]=0;
        top_b_len=pos;
    }

    /* ─────────────────────────────────────────────────────────── */
    /* Load binaries                                                */
    /* ─────────────────────────────────────────────────────────── */

    hlin=CreateFileA(argv[1],0x80000000UL,1,
                       0,3,0x80,0);

    hwin=CreateFileA(argv[2],0x80000000UL,1,
                       0,3,0x80,0);

    if (!hlin||!hwin) {
        print_text("Error opening input binaries\n");
        return 1;
    }

    GetFileSizeEx(hlin,&lin_sz);
    GetFileSizeEx(hwin,&win_sz);

    lin_buf=(unsigned char*)mem_alloc(lin_sz);
    win_buf=(unsigned char*)mem_alloc(win_sz);

    {
        unsigned long tmp;
        ReadFile(hlin,lin_buf,(unsigned long)lin_sz,&tmp,0);
        ReadFile(hwin,win_buf,(unsigned long)win_sz,&tmp,0);
    }

    CloseHandle(hlin);
    CloseHandle(hwin);

    /* compute offsets */
    b64_sz=b64_encoded_size((unsigned long)win_sz);
    b64_offset=top_a_len+top_b_len+11; /* 11 = len(":BEGIN_B64\n") */
    linux_offset=b64_offset+b64_sz+9+20; /* 9=":END_B64\n" 20=": BINARY_DATA_BELOW\n" */

    /* patch placeholders */
    {
        char* p;
        char tmp[11];

        p=my_strstr(top_a,"LINUX_OFF__");
        if (!p) { print_text("Missing LINUX_OFF__\n"); return 1; }
        u64_to_dec_left(tmp,linux_offset);
        my_memcpy(p,tmp,11);

        p=my_strstr(top_a,"LINUX_SZ___");
        if (!p) { print_text("Missing LINUX_SZ___\n"); return 1; }
        u64_to_dec_left(tmp,lin_sz);
        my_memcpy(p,tmp,11);

        p=my_strstr(top_b,"B64_OFF____");
        if (!p) { print_text("Missing B64_OFF____\n"); return 1; }
        u64_to_dec_left(tmp,b64_offset);
        my_memcpy(p,tmp,11);

        p=my_strstr(top_b,"B64_SZ_____");
        if (!p) { print_text("Missing B64_SZ_____\n"); return 1; }
        u64_to_dec_left(tmp,b64_sz);
        my_memcpy(p,tmp,11);

        p=my_strstr(top_b,"B64_SZ_____");
        if (!p) { print_text("Missing B64_SZ_____\n"); return 1; }
        u64_to_dec_left(tmp,b64_sz);
        my_memcpy(p,tmp,11);
    }

    /* open output */
    hout=CreateFileA(argv[3],0x40000000UL,0,
                       0,2,0x80,0);

    if (!hout) {
        print_text("Error opening output file\n");
        return 1;
    }

    {
        unsigned long tmp;

        WriteFile(hout,top_a,top_a_len,&tmp,0);
        WriteFile(hout,top_b,top_b_len,&tmp,0);

        WriteFile(hout,":BEGIN_B64\n",11,&tmp,0);

        base64_encode(hout,win_buf,(unsigned long)win_sz);

        WriteFile(hout,":END_B64\n",9,&tmp,0);
        WriteFile(hout,": BINARY_DATA_BELOW\n",20,&tmp,0);

        WriteFile(hout,lin_buf,(unsigned long)lin_sz,&tmp,0);

        hdr.magic=0x54AF3B2CUL;
        hdr.linux_offset=linux_offset;
        hdr.win_offset=0;
        hdr.win_size=win_sz;
        hdr.linux_size=lin_sz;

        WriteFile(hout,&hdr,sizeof(hdr),&tmp,0);
    }

    CloseHandle(hout);

    print_text("Packed OK\n");
    return 0;
}
