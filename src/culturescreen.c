#ifndef CULTURESCREEN
#define CULTURESCREEN

/* The Legends pages about what people believe, sing, celebrate and hit each other with */

void legend_sects() {
    int n,i,k,x,y=112,at=0;
    char t[400];
    for (n=0;n<SECTS;n++) {
        const struct sect *s=&world.sect[n];
        if (!s->used) { continue; }
        at++;t[0]='\0';add_sect(t,n);text_add(t,"  ");text_add_int(t,s->year);text_add(t,"-");if (s->gone) { text_add_int(t,s->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,s->gone?GRAY:world.your_sect==n+1?GREEN:GOLD);
        t[0]='\0';for (k=0;k<TENETS;k++) { text_add(t,tenet_table[s->tenet[k]].text);text_add(t,". "); }
        k=gfx_draw_wrapped(UILEFT+20,y+13,88,t,s->gone?GRAY:WHITE);
        t[0]='\0';world_story(t,s->gone?"Started by @.":"Started by @. # gives the sermon.",s->founder,s->preacher,XNOTHING,0);
        if (s->after) { text_add(t," They walked out over a rule."); }
        y=gfx_draw_wrapped(UILEFT+20,k+1,88,t,GRAY)+1;
        if (s->gone) { y+=8;continue; }
        for (i=0,x=UILEFT+20;i<TOWNSPOTS&&x<750;i++) {
            if (!town.who[i].used||world.soul[i].faith!=n+1) { continue; }
            portrait(x,y,1,&town.who[i].person,world.now,2);t[0]='\0';add_resident(t,i);
                { char marks[TIPTEXT];marks[0]='\0';person_words(marks,&town.who[i].person,"",world.now);add_tip(x,y,17,19,t,marks); }
                x+=20;
        }
        y+=28;if (y>414) { break; }
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"Everybody prays at home.",GRAY); }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,y>492?556:500,"Green is yours. When somebody can't stand the preacher they start another one.",GRAY); }
}
void legend_songs() {
    int n,k,best,y=112,used[SONGS],at=0;
    char t[400];
    for (n=0;n<SONGS;n++) { used[n]=!world.song[n].used; }
    for (k=0;k<SONGS&&y<450;k++) {
        for (best=-1,n=0;n<SONGS;n++) { if (!used[n]&&(best<0||world.song[n].known>world.song[best].known)) { best=n; } }
        if (best<0) { break; }
        used[best]=1;at++;
        t[0]='\0';song_title(t,&world.song[best]);print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,world.song[best].a==RECYOU?GREEN:GOLD);
        gfx_rect_fill(560,y,150,8,NAVY);gfx_rect_fill(560,y,world.song[best].known*150/100,8,CYAN);t[0]='\0';text_add_int(t,world.song[best].known);text_add(t,"%");gfx_draw_raw(718,y,t,WHITE);
        if (!k) {
            y=gfx_draw_wrapped(UILEFT+20,y+16,64,song_starts[world.song[best].tune],WHITE);
            t[0]='\0';copied_deed(t,world.song[best].kind,world.song[best].a,world.song[best].b,world.song[best].x);y=gfx_draw_wrapped(UILEFT+20,y,64,t,WHITE);
            y=gfx_draw_wrapped(UILEFT+20,y,64,song_ends[world.song[best].tune],WHITE)-9;
        }
        t[0]='\0';world_story(t,"By @, ",world.song[best].writer,0,XNOTHING,0);text_add_int(t,world.song[best].year);text_add(t,". About ");text_add_int(t,world.song[best].about);text_add(t,k?": ":".");if (k) { copied_deed(t,world.song[best].kind,world.song[best].a,world.song[best].b,world.song[best].x); }
        y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,GRAY)+7;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,at?500:y,at?"The bar is how many people know the words. When nobody does, it's gone.":"Nobody wrote anything worth humming.",GRAY); }
}
void legend_feasts() {
    int n,y=112,at=0;
    char t[400];
    for (n=0;n<FEASTS&&y<460;n++) {
        const struct feast *f=&world.feast[n];
        if (!f->used) { continue; }
        at++;t[0]='\0';add_feast_name(t,f->name);if (t[0]>='a'&&t[0]<='z') { t[0]-=32; } text_add(t,", every ");text_add(t,month_names[f->month]);text_add(t,"  ");text_add_int(t,f->since);text_add(t,"-");if (f->gone) { text_add_int(t,f->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,f->gone?GRAY:GOLD);
        if (!f->gone) { gfx_rect_fill(560,y,150,8,NAVY);gfx_rect_fill(560,y,f->size*150/100,8,MAGENTA); }
        t[0]='\0';text_add(t,"Because of ");text_add_int(t,f->about);text_add(t,": ");copied_deed(t,f->kind,f->a,f->b,f->x);text_add(t," Everybody eats ");text_add_char(t,(char)(thing_name(f->food)[0]+32));text_add(t,thing_name(f->food)+1);text_add(t,".");
        y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,f->gone?GRAY:WHITE)+8;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,at?500:y,at?"The bar is how many people still come.":"Nothing happened yet that anybody wants to do again.",GRAY); }
}
void legend_fights(int page) {
    int n=world.fights-1-page,k,y=112;
    char t[300];
    const struct fight *f;
    if (n<0||n<world.fights-FIGHTLOG) { if (gfx_ready()) { gfx_draw_raw(UILEFT,y,page?"Nobody remembers further back than that.":"Nobody hit anybody.",GRAY); } return; }
    f=&world.fight[n%FIGHTLOG];
    t[0]='\0';text_add_int(t,f->used);text_add(t,"  ");world_story(t,"@ against #",f->a,f->b,XNOTHING,0);print_text(t);print_text("\n");
    if (gfx_ready()) {
        gfx_draw_string(UILEFT,y,t,GOLD);
        portrait(620,y,4,f->a==RECYOU?&life.self:&world.rec[f->a].person,f->used,2);portrait(694,y,4,f->b==RECYOU?&life.self:&world.rec[f->b].person,f->used,2);
    }
    for (y+=20,k=0;k<f->count;k++) {
        t[0]='\0';blow_text(t,f,f->blow[k]);print_text(t);print_text("\n");
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT,y,68,t,f->blow[k]%10==9?GRAY:f->blow[k]/100000?ORANGE:CYAN)+5; }
    }
    t[0]='\0';world_story(t,f->won==1?"@ won.":"# won.",f->a,f->b,XNOTHING,0);print_text(t);print_text("\n");
    if (gfx_ready()) { gfx_draw_raw(UILEFT,y+4,t,GREEN);gfx_draw_raw(UILEFT,500,"More goes back to older ones.",GRAY); }
}

#endif
