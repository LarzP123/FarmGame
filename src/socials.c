#ifndef SOCIALS
#define SOCIALS

/* Whatever's on in town this season. It takes the day, and it's where you meet the women in town */

struct social { const char* name;const char* text;unsigned int floor,wall; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct social social_table[4][3]={
    { { "Harvest dance","Lanterns, straw bales and a fiddler who only knows fast songs.",BROWN,COLRGB(60,34,20) },
      { "Box supper","Everybody bids on a supper in a box without knowing who cooked it. Everybody knows who cooked it.",BROWN,COLRGB(40,30,60) },
      { "County fair","Prize pigs, a pie table and a man who'll guess your weight and be wrong on purpose.",LANDGREEN,COLRGB(40,70,110) } },
    { { "Pond skating","The ice is fine. Everybody says the ice is fine.",COLRGB(170,200,220),COLRGB(40,60,90) },
      { "Quilting bee","Forty people, one quilt and more gossip than the paper prints in a year.",BROWN,COLRGB(80,40,50) },
      { "Christmas social","Paper chains, a goose, and the preacher in a red coat he won't explain.",BROWN,COLRGB(30,60,40) } },
    { { "Church picnic","Blankets on the hill and eleven kinds of potato salad.",LANDGREEN,COLRGB(60,110,160) },
      { "Barn dance","A new barn needs dancing in before the cows get it.",BROWN,COLRGB(70,40,24) },
      { "May Day","Ribbons on a pole. By the end a farmer is tied to it.",LANDGREEN,COLRGB(80,120,170) } },
    { { "Ice cream social","Somebody carried ice from a cave. You have about nine minutes.",LANDGREEN,COLRGB(90,130,170) },
      { "July 4th picnic","Speeches, a parade of six people, and fireworks that mostly go up.",LANDGREEN,COLRGB(20,20,60) },
      { "Band concert","The band has three tubas. That's the band.",LANDGREEN,COLRGB(100,80,110) } }
};
/* and what each kind of town does instead, one for every season: fall, winter, spring, summer */
const struct social social_ours[KINDS][4]={
    { { "Harvest home","They carry the last sheaf in on a chair, and the chair gets a drink.",BROWN,COLRGB(60,34,20) }, { "Twelfth Night","There's a bean in the cake. Whoever gets it is king and has to do the dishes.",BROWN,COLRGB(70,30,40) },
      { "Cheese rolling","A cheese goes down the hill and so does everybody. It's done in nine seconds and talked about all year.",LANDGREEN,COLRGB(80,120,170) }, { "Cricket match","It's the third day. Nobody has said what the score is and it would be rude to ask.",LANDGREEN,COLRGB(100,140,180) } },
    { { "Oktoberfest","Long tables, longer sausages, and a tuba at each end so nobody's left out.",BROWN,COLRGB(60,60,100) }, { "Christmas market","Gingerbread, tin stars, and a man dressed as Krampus who's very sorry about last year.",BROWN,COLRGB(30,50,40) },
      { "Maypole raising","Sixty feet of pole and forty opinions about how it goes up.",LANDGREEN,COLRGB(80,120,170) }, { "Shooting club feast","They shoot a wooden eagle off a stick. The one who does is king until next year and buys.",LANDGREEN,COLRGB(60,100,60) } },
    { { "Matchmaking fair","An old man with a big book looks you up and down and writes something.",BROWN,COLRGB(24,60,40) }, { "Saint Stephen's Day","Boys in straw hats go door to door singing about a wren until they're paid to stop.",BROWN,COLRGB(30,50,40) },
      { "Shamrock parade","It goes round the block four times, because it's a small block and a long parade.",LANDGREEN,COLRGB(30,90,50) }, { "Crossroads dance","A fiddle, a door laid flat to dance on, and the preacher behind a hedge, watching.",LANDGREEN,COLRGB(60,70,120) } },
    { { "Grape stomp","Everybody's in the vat. You try not to think about it later, when you're drinking it.",BROWN,COLRGB(60,30,70) }, { "Mardi Gras","Masks, sugar pie and a chicken they've let go on purpose. You have to catch it for the soup.",BROWN,COLRGB(60,30,90) },
      { "Sugaring off","Hot maple syrup poured on the snow, and you eat it with a stick, and then you eat more.",COLRGB(170,200,220),COLRGB(60,80,110) }, { "St. John's bonfire","The biggest fire they can build, and an argument about whether it's bigger than last year's.",BROWN,COLRGB(20,20,50) } },
    { { "Wild rice harvest","Canoes in, rice out, and dancing on it in clean moccasins to get the husks off.",LANDGREEN,COLRGB(120,90,60) }, { "Snow snake","You throw a long stick down a track in the ice. It goes a mile. Yours went into a tree.",COLRGB(170,200,220),COLRGB(60,80,110) },
      { "Maple camp","Everybody's out in the sugar trees with a kettle, telling the stories you only tell in snow.",COLRGB(170,200,220),COLRGB(80,70,60) }, { "Lacrosse game","A hundred on a side and no edges. It went through your corn, and somebody waved.",LANDGREEN,COLRGB(90,130,170) } },
    { { "Camp meeting","Four days of singing in the trees, and the ham's better than the sermon.",LANDGREEN,COLRGB(60,40,70) }, { "Watch night","Everybody stays up together till midnight, and then nobody wants to go home.",BROWN,COLRGB(30,24,60) },
      { "Cakewalk","The best walkers in the county go round in their best clothes. There's a cake. It's about the walk.",BROWN,COLRGB(80,40,70) }, { "Emancipation picnic","Red soda, barbecue, long speeches and a long table, and nobody's late for it.",LANDGREEN,COLRGB(120,40,50) } },
    { { "Butcher's supper","It's all in one pot. Don't ask about the pot.",BROWN,COLRGB(50,34,30) }, { "Saint Lucia","A girl comes in with candles on her head, and everybody's very calm about it.",BROWN,COLRGB(30,40,70) },
      { "Church road skiing","You go when the sexton says. The sexton can't see the bottom from there.",COLRGB(170,200,220),COLRGB(60,90,130) }, { "Midsummer","They dance around a pole like frogs. They know it looks like that.",LANDGREEN,COLRGB(100,150,190) } },
    { { "Harvest crown","A crown made of wheat, taller than whoever has to wear it.",BROWN,COLRGB(80,50,20) }, { "Christmas Eve supper","Twelve dishes, no meat, and one empty chair in case somebody comes.",BROWN,COLRGB(40,40,70) },
      { "Wet Monday","The boys throw a bucket on the girls. The girls have been filling a trough since Friday.",LANDGREEN,COLRGB(90,140,180) }, { "Three-day name day","It's somebody's name day. It's always somebody's name day.",BROWN,COLRGB(80,30,40) } }
};
/* End comma spacing override */

/* they have the same picnic up north, for no reason in particular */
const struct social north_picnic={ "July picnic","Speeches, a parade of six people, and somebody sings for a long time.",LANDGREEN,COLRGB(20,20,60) };
/* they only dance about the harvest when it rained right and nothing of yours burned, blew away or got eaten */
int good_harvest(void) {
    int n;
    for (n=0;n<this_year.harvest_count;n++) { if (this_year.harvest[n].ruined) { return 0; } }
    return this_year.harvest_count>0&&weather.rain[home_area()]>=98&&weather.rain[home_area()]<=FLOODRAIN;
}
const struct social lean_supper={ "Lean year supper","Nobody's dancing about this harvest. Everybody brings what they have, and it's mostly turnips.",BROWN,COLRGB(44,34,34) };
const struct social* social_now(int year) {
    const struct social *s=&social_table[life.season%4][(year*7+life.season*5+year/3)%3];
    if (life.season%4==0&&!good_harvest()) { return year%2?&lean_supper:&social_table[0][1]; }
    if (year<1917&&(year+life.season)%3) { return &social_ours[native_town(year)?KINDNATIVE:town_culture(year)][life.season%4]; }
    return home_foreign()&&same_text(s->name,"July 4th picnic")?&north_picnic:s;
}

const char* social_name(int year) { return social_now(year)->name; }

void social_menu(struct game* g,int* ans) {
    const struct social *s=social_now(g->year);
    int who[LOCALS],count=0,i,x,y,pick,friend_i;
    char t[200];
    if (farmer_age(g->year)<18) { town_result("You had cake. You can meet people here once you're 18.");return; }
    if (g->year>=g->last_year) { town_result("This was the final harvest.");return; }
    if (house.evening) { town_result("You already went out this season. Go to the next season.");return; }
    if (life.social_year==g->year) { town_result("There's only so much going on in one small town. You already went to something this year.");return; }
    house.evening=5;life.social_year=g->year;
    standing_add(2);mind_need(NEEDCOMPANY,25);mind_calm(8);
    friend_i=pick_resident(g->year,0,NOBODY);bond_add(friend_i,1);
    t[0]='\0';text_add(t,s->name);text_add(t,". You ended up talking to ");add_resident(t,friend_i);text_add(t," for an hour. +1 bond.");
    town_result(t);
    for (i=0;i<LOCALS;i++) {
        if ((house.married&&house.partner==i)||life.town[i].support_start||g->year-life.town[i].person.born<18) { continue; }
        who[count++]=i;
    }
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(s->name);print_text(" ===\n");print_text(s->text);print_text("\n1-Go home\n");
        if (gfx_ready()) {
            ui_screen(s->name,GOLD);town_bunting(g->year);
            gfx_draw_big_string(30,70,s->name,2,GOLD);
            gfx_draw_wrapped(30,94,92,s->text,WHITE);
            gfx_draw_raw(30,121,town_note[0]?town_note:"You're here and not farming, so 4% less grows.",town_note[0]?CYAN:ORANGE);
            gfx_rect_fill(30,136,740,201,s->wall);
            gfx_rect_fill(30,270,740,67,s->floor);
            /* a string of flags */
            for (x=0;x<18;x++) { for (y=0;y<9;y++) { gfx_hline(48+x*40+y/2,62+x*40-y/2,146+y,x%3==0?RED:x%3==1?GOLD:WHITE); } }
            gfx_hline(30,769,145,WHITE);
        }
        for (i=0;i<count;i++) {
            struct contact* c=&life.town[who[i]];
            t[0]='\0';text_add_int(t,i+2);text_add(t,"-Talk to ");text_add(t,local_name(who[i]));text_add(t,"\n");print_text(t);
            if (!gfx_ready()) { continue; }
            x=400+(2*i-count+1)*120;
            portrait_stand(x,287,5,125,&c->person,g->year,c->bond);
            gfx_rect_fill(x-90,287,180,46,NAVY);
            gfx_draw_raw(x-4*(int)my_strlen(local_name(who[i])),291,local_name(who[i]),GOLD);
            for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,323,9,7,y<c->bond?GOLD:BLACK); }
            add_hitbox(x-90,150,180,184,i+2);person_strip(x,302,2,176,&c->person,local_traits[who[i]],g->year);
            copy_string(t,"Talk to ");text_add(t,local_name(who[i]));add_button(x-90,352,180,32,t,i+2,0,0);
        }
        if (house.married) { print_int(count+2);print_text("-Dance with your wife\n"); }
        if (gfx_ready()) {
            add_button(30,410,236,32,"Go home",1,0,0);
            if (house.married) { add_button(282,410,236,32,"Dance with your wife",count+2,0,1); }
            ui_hint("You can go out once a season. The town thinks a little better of you for it.");
        }
        pick=wait_for_pick("What do you do? ",count+1+(house.married!=0),ans);
        if (pick==1) { return; }
        if (pick==count+2) {
            house.bond=smaller(5,house.bond+1);life.town[house.partner].bond=house.bond;life.trust=smaller(5,life.trust+1);life.last_supper=g->year;
            town_result("You danced until your shoes gave up. +1 bond and +1 trust at home.");return;
        }
        meet_woman(g,who[pick-2],s->name,ans);
        if (*ans) { return; }
    }
}

#endif
