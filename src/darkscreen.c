#ifndef DARKSCREEN
#define DARKSCREEN

/* The graveyard, and the board where you try to work out who's up to what */

#define STONES 48
#define STONECOLS 12
/* the last dead people, newest first. Returns how many */
int find_stones(int* list,int skip) {
    int n,k,best,count=0,used[RECORDS];
    for (n=0;n<RECORDS;n++) { used[n]=n<2||!world.rec[n].used||world.rec[n].fate!=FATEDEAD; }
    for (k=0;k<STONES+skip;k++) {
        for (best=0,n=2;n<RECORDS;n++) { if (!used[n]&&(!best||world.rec[n].gone>world.rec[best].gone)) { best=n; } }
        if (!best) { break; }
        used[best]=1;if (k>=skip) { list[count++]=best; }
    }
    return count;
}
/* the loudest thing they ever did */
void epitaph(char* text,int rec) {
    int n,best=-1;
    for (n=bigger(world.deeds-DEEDS,0);n<world.deeds;n++) { const struct deed *d=deed_at(n);if (d->a==rec&&d->kind!=DEEDGHOST&&(best<0||deed_table[d->kind].loud>deed_table[deed_at(best)->kind].loud)) { best=n; } }
    if (best<0) { text_add(text,"Nobody wrote anything down.");return; }
    text_add_int(text,deed_at(best)->year);text_add(text,": ");copied_deed(text,deed_at(best)->kind,deed_at(best)->a,deed_at(best)->b,deed_at(best)->thing);
}
void grave_menu(struct game* g,int* ans) {
    int list[STONES],count,n,k,x,y,pick,skip=0,h;
    char t[300],name[100];
    for (;;) {
        count=find_stones(list,skip);
        gui_basic_utils(g->money,g->year);print_text("\n=== The graveyard ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_present()) {
            ui_screen("The graveyard",GOLD);gfx_rect_fill(UILEFT,UITOP-4,740,404,COLRGB(28,30,64));gfx_rect_fill(UILEFT,UITOP+26,740,374,COLRGB(58,92,56));
            gfx_rect_fill(UILEFT+676,UITOP+2,18,18,COLRGB(240,236,210));for (n=0;n<14;n++) { gfx_rect_fill(UILEFT+20+n*47,UITOP+2+(n*13)%20,2,2,WHITE); }
            for (n=0;n<37;n++) { gfx_vline(UILEFT+4+n*20,UITOP+16,UITOP+28,BLACK); } gfx_hline(UILEFT,UILEFT+739,UITOP+20,BLACK);
        }
        for (n=0;n<count;n++) {
            const struct record *r=&world.rec[list[n]];
            name[0]='\0';add_record(name,list[n]);text_add(name,"  ");text_add_int(name,r->person.born);text_add(name,"-");text_add_int(name,r->gone);t[0]='\0';epitaph(t,list[n]);
            k=ghost_here(list[n]);if (k>=0) { text_add(t," They're still here."); }
            print_int(n+4);print_text("-");print_text(name);print_text(". ");print_text(t);print_text("\n");
            if (!gfx_present()) { continue; }
            x=UILEFT+14+n%STONECOLS*60;y=UITOP+48+n/STONECOLS*88+(n%STONECOLS%2)*8;h=22+(list[n]*7)%10;
            gfx_rect_fill(x,y+40-h,30,h,world.now-r->gone>60?COLRGB(116,126,110):COLRGB(160,160,164));gfx_rect_fill(x+4,y+36-h,22,4,world.now-r->gone>60?COLRGB(116,126,110):COLRGB(160,160,164));
            if (list[n]%3==0) { gfx_vline(x+15,y+43-h,y+53-h,BLACK);gfx_hline(x+11,x+19,y+46-h,BLACK); } else { gfx_hline(x+6,x+24,y+45-h,BLACK);gfx_hline(x+8,x+22,y+49-h,BLACK); }
            gfx_rect_fill(x-3,y+40,36,4,COLRGB(84,62,42));
            if (world.now-r->gone<5) { gfx_rect_fill(x+4,y+36,4,4,RED);gfx_rect_fill(x+22,y+36,4,4,YELLOW); }
            t[0]='\0';text_add(t,person_first(&r->person,r->name));
            for (h=0;h<7&&t[h];h++) { } t[h]='\0';gfx_draw_raw(x+15-4*h,y+48,t,WHITE);
            if (k>=0) { gfx_rect_fill(x+20,y-6,18,24,COLRGB(220,230,240));gfx_rect_fill(x+22,y-10,14,4,COLRGB(220,230,240));gfx_rect_fill(x+24,y-2,3,4,BLACK);gfx_rect_fill(x+31,y-2,3,4,BLACK);gfx_rect_fill(x+20,y+18,4,4,COLRGB(220,230,240));gfx_rect_fill(x+27,y+18,4,4,COLRGB(220,230,240));gfx_rect_fill(x+34,y+18,4,4,COLRGB(220,230,240)); }
            t[0]='\0';epitaph(t,list[n]);if (k>=0) { text_add(t," They're still here."); }
            add_tip(x-4,y-8,42,66,name,t);add_hitbox(x-4,y-8,42,66,n+4);
        }
        if (gfx_present()) {
            t[0]='\0';text_add_int(t,ghosts_now());text_add(t,ghosts_now()==1?" of them is still walking around.":" of them are still walking around.");text_add(t," Point at a stone to read it.");gfx_draw_raw(UILEFT,472,count?t:"Nobody's in here yet.",WHITE);
            for (n=0,y=486;n<GHOSTS&&y<512;n++) {
                if (!world.ghost[n].used) { continue; }
                name[0]='\0';text_add(name,"@ ");text_add(name,ghost_whys[world.ghost[n].why]);text_add(name,".");t[0]='\0';world_story(t,name,world.ghost[n].rec,world.ghost[n].about,XNOTHING,0);gfx_draw_raw(UILEFT,y,t,CYAN);y+=12;
            }
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,110,30,"Older",2,0,0);add_button(UILEFT+274,524,110,30,"Newer",3,0,0);
        }
        pick=wait_for_pick("Whose stone? ",STONES+3,ans);
        if (pick==1) { return; }
        if (pick==2) { if (count==STONES) { skip+=STONECOLS; } }
        else if (pick==3) { skip=bigger(skip-STONECOLS,0); }
        else if (pick-4<count) { record_page(g,list[pick-4],ans); }
    }
}

/* a card with a face on it, or a question mark. Returns where the string goes */
void gui_card(int x,int y,int rec,int known,const char* what) {
    char t[80];
    int i=spot_of(rec);
    gfx_rect_fill(x,y,132,58,COLRGB(236,230,210));gfx_rect_fill(x+64,y-3,5,5,RED);
    if (known&&i!=NOBODY) { portrait(x+4,y+8,2,&town.who[i].person,world.now,2);t[0]='\0';add_resident(t,i);gfx_draw_wrapped(x+42,y+9,11,t,BLACK); }
    else { gfx_draw_big_string(x+12,y+14,"?",4,BLACK);gfx_draw_wrapped(x+42,y+9,11,rec?"Who?":"Nobody else",BLACK); }
    gfx_draw_raw(x+4,y+48,what,RED);
}
void secrets_menu(struct game* g,int* ans) {
    int n,k,y,pick,shown;
    char t[300];
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Secrets ===\n1-Back\n");
        if (gfx_present()) { ui_screen("Secrets",GOLD);gfx_rect_fill(UILEFT,UITOP-4,740,404,COLRGB(170,124,78));gfx_rect(UILEFT,UITOP-4,740,404,COLRGB(104,70,40)); }
        for (n=0,shown=0,y=UITOP+8;n<SCHEMES;n++) {
            const struct scheme *s=&world.scheme[n];
            if (!s->used||s->known<15||shown>=4) { continue; }
            shown++;t[0]='\0';
            if (s->known>=50) { world_story(t,scheme_table[s->kind].plan,s->boss,s->target,XNOTHING,0); } else { world_story(t,"Somebody's up to something, and it's about @.",s->target,0,XNOTHING,0); }
            print_text(t);print_text("\n");
            if (!gfx_present()) { continue; }
            for (k=0;k<2;k++) { gfx_line(UILEFT+64,y+k,UILEFT+214,y+k,RED);gfx_line(UILEFT+214,y+k,UILEFT+364,y+k,RED); }
            gui_card(UILEFT+12,y,s->boss,s->known>=50,"Plan");gui_card(UILEFT+162,y,s->helper,s->known>=70||!s->helper,"Help");gui_card(UILEFT+312,y,s->target,1,"Target");
            gfx_rect_fill(UILEFT+440,y,288,58,COLRGB(236,230,210));k=gfx_draw_wrapped(UILEFT+446,y+6,34,t,BLACK);
            t[0]='\0';text_add(t,"Since ");text_add_int(t,s->year);text_add(t,". The town knows ");text_add_int(t,s->known);text_add(t,"%");gfx_draw_raw(UILEFT+446,y+46,t,RED);
            y+=78;
        }
        if (gfx_present()) {
            if (!shown) { gfx_rect_fill(UILEFT+230,UITOP+60,280,40,COLRGB(236,230,210));gfx_draw_wrapped(UILEFT+240,UITOP+68,32,"You haven't heard anything. That's when you should worry.",BLACK); }
            /* the last few that came out or came true */
            y=UITOP+326;gfx_draw_raw(UILEFT+12,y,"It all comes out",WHITE);y+=14;
            for (n=world.deeds-1,k=0;n>=bigger(world.deeds-DEEDS,0)&&k<4&&y<UITOP+384;n--) {
                const struct deed *d=deed_at(n);
                if (d->kind<DEEDSCHEME||d->kind>=DEEDCAUGHT+SCHEMEKINDS) { continue; }
                t[0]='\0';text_add_int(t,d->year);text_add(t,"  ");copied_deed(t,d->kind,d->a,d->b,d->thing);y=gfx_draw_wrapped(UILEFT+12,y,89,t,d->kind>=DEEDCAUGHT?BLACK:COLRGB(120,20,20))+1;k++;
            }
            gfx_draw_raw(UILEFT,474,"At 100% everybody knows and somebody goes to jail. Friends come by and tell you more.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
        }
        pick=wait_for_pick("Back? ",1,ans);
        if (pick==1) { return; }
    }
}

#endif
