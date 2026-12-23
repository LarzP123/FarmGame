#ifndef SICKSCREEN
#define SICKSCREEN

/* the sickness page: which houses had it, how it went week by week, and who's safe from what */

void sick_house(int x,int y,int state) {
    const unsigned int walls[4]={ BLACK,COLRGB(200,190,170),ORANGE,RED };
    int n;
    if (!state) { gfx_rect(x+3,y+8,14,10,COLRGB(40,70,40));return; }
    for (n=0;n<8;n++) { gfx_hline(x+10-n,x+10+n,y+n,state==1?BROWN:state==2?BROWN:BLACK); }
    gfx_rect_fill(x+4,y+8,13,10,walls[state]);gfx_rect_fill(x+9,y+12,4,6,BLACK);
}

void sick_menu(struct game* g,int* ans) {
    int n,k,x,y,times,died,safe,need,most=0,most_week=0,weeks=0;
    unsigned int line[1];
    char t[200];
    const struct sick_info *info=&sick_table[sick.kind];
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Sickness ===\n");
    for (n=0;n<SICKWEEKS;n++) { if (sick.weeks[n]>most) { most=sick.weeks[n];most_week=n; } if (sick.weeks[n]) { weeks=n+1; } }
    if (gfx_present()) {
        ui_screen("Sickness",GOLD);
        t[0]='\0';
        if (sick.year) { text_add(t,info->name);text_add(t,", ");text_add_int(t,sick.year); } else { text_add(t,"Nothing yet"); }
        gfx_draw_raw(UILEFT,UITOP,t,info->color);
        /* the town: four rows of houses, the river on top and your farm at the end of the road */
        gfx_rect_fill(UILEFT,UITOP+14,340,150,COLRGB(24,54,24));
        if (world.land.river) { gfx_rect_fill(UILEFT,UITOP+14,340,12,BLUE); } gfx_rect_fill(UILEFT,UITOP+88,340,5,BROWN);
        for (n=0;n<TOWNSPOTS;n++) { sick_house(UILEFT+8+(n%LOTSWIDE)*26,UITOP+(n/LOTSWIDE<2?32:36)+(n/LOTSWIDE)*30,sick.house[n]); }
        sick_house(UILEFT+308,UITOP+66,sick.home);gfx_draw_raw(UILEFT+302,UITOP+54,"You",GOLD);
        gfx_rect_fill(UILEFT,UITOP+171,8,8,COLRGB(200,190,170));gfx_draw_raw(UILEFT+12,UITOP+171,"Fine",WHITE);
        gfx_rect_fill(UILEFT+60,UITOP+171,8,8,ORANGE);gfx_draw_raw(UILEFT+72,UITOP+171,"Sick",WHITE);
        gfx_rect_fill(UILEFT+120,UITOP+171,8,8,RED);gfx_draw_raw(UILEFT+132,UITOP+171,"Somebody died",WHITE);
        if (world.land.river) { gfx_draw_raw(UILEFT+252,UITOP+171,"River on top",BLUE); }
        /* how it went */
        line[0]=info->color;
        gfx_draw_raw(430,UITOP,"People sick, by week",WHITE);
        small_graph(430,UITOP+14,340,96,sick.weeks,1,SICKWEEKS,line,1,"",0);
        t[0]='\0';
        if (sick.year) {
            text_add(t,"It took ");text_add_int(t,weeks);text_add(t,weeks==1?" week. ":" weeks. ");text_add_int(t,most);text_add(t," had it at once in week ");text_add_int(t,most_week+1);
            text_add(t,". The first ones gave it to ");text_add_tenths(t,sick.spread);text_add(t," people each. ");text_add_int(t,sick.open);text_add(t,"% of the town could catch it when it came.");
        }
        gfx_draw_wrapped(400,UITOP+134,46,t,GRAY);
        y=UITOP+192;
        gfx_draw_raw(UILEFT,y,"Sickness",GOLD);gfx_draw_raw(150,y,"Gives it to",GRAY);gfx_draw_raw(250,y,"Dies",GRAY);gfx_draw_raw(300,y,"Safe now, and enough to stop it",GRAY);gfx_draw_raw(570,y,"You",GRAY);gfx_draw_raw(630,y,"Times",GRAY);gfx_draw_raw(690,y,"Died here",GRAY);
    }
    for (k=0;k<SICKS;k++) {
        info=&sick_table[k];
        for (n=0,times=0,died=0;n<sick.count;n++) { if (sick.log[n].kind==k) { times++;died+=sick.log[n].dead; } }
        safe=info->once?safe_share(k):0;need=safe_enough(k);
        print_text(info->name);print_text(" safe ");print_int(safe);print_text("% needs ");print_int(need);print_text("%\n");
        if (!gfx_present()) { continue; }
        y=UITOP+206+k*14;
        gfx_draw_raw(UILEFT,y,info->name,info->color);
        t[0]='\0';text_add_tenths(t,info->gives);text_add(t," others");gfx_draw_raw(150,y,t,WHITE);
        t[0]='\0';text_add_tenths(t,info->death);text_add(t,"%");gfx_draw_raw(250,y,t,info->death>=100?RED:WHITE);
        if (info->once) {
            gfx_rect_fill(300,y,200,8,NAVY);gfx_rect_fill(300,y,safe*2,8,safe>=need?GREEN:ORANGE);gfx_rect_fill(300+need*2,y-2,2,12,WHITE);
            t[0]='\0';text_add_int(t,safe);text_add(t,"%");gfx_draw_raw(508,y,t,safe>=need?GREEN:ORANGE);
            gfx_draw_raw(570,y,is_safe(&life.self,k)?"Safe":"No",is_safe(&life.self,k)?GREEN:GRAY);
        } else { gfx_draw_raw(300,y,"You can get it again",GRAY);gfx_draw_raw(570,y,"No",GRAY); }
        t[0]='\0';text_add_int(t,times);gfx_draw_raw(646,y,t,times?WHITE:GRAY);
        t[0]='\0';text_add_int(t,died);gfx_draw_raw(714,y,t,died?ORANGE:GRAY);
    }
    if (gfx_present()) {
        gfx_draw_raw(UILEFT,UITOP+328,"What came to town",GOLD);
        for (n=0;n<18&&n<sick.count;n++) {
            const struct outbreak *o=&sick.log[sick.count-1-n];
            x=UILEFT+(n/9)*376;y=UITOP+344+(n%9)*12;
            t[0]='\0';text_add_int(t,o->year);gfx_draw_raw(x,y,t,GRAY);
            gfx_draw_raw(x+40,y,sick_table[o->kind].name,sick_table[o->kind].color);
            t[0]='\0';text_add_int(t,o->cases);text_add(t," sick");gfx_draw_raw(x+154,y,t,WHITE);
            t[0]='\0';text_add_int(t,o->dead);text_add(t," died");gfx_draw_raw(x+222,y,t,o->dead?ORANGE:GRAY);
            if (o->home) { t[0]='\0';text_add_int(t,o->home);text_add(t," yours");gfx_draw_raw(x+290,y,t,GOLD); }
        }
        add_button(UILEFT,520,140,32,"Back",1,0,0);
        ui_hint("Past the white line it runs out of people and stops. Kids who never had it bring it back.");
    }
    wait_for_pick("1-Back: ",1,ans);*ans=0;
}

#endif
