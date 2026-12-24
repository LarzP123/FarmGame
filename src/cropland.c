#ifndef CROPLAND
#define CROPLAND

/*
What grows on the land, as a pie, in your town and around the country. In town it's a count of farms. Everywhere else it
comes from how many people farm there, what grows well there (place_makes) and how much land each crop takes.
*/

#define PIEX 398
#define PIEY 168
#define PIER 92
#define SMALLPIEY 356
#define SMALLPIER 26
#define LANDCOLS 67

struct crop_land { int good;int amount;int yours; };

/* acres for every 1000 people in the country. Nothing for what doesn't grow in a field */
int land_need(int good) {
    switch (good) {
        case GOODCORN: { return 1240; }
        case GOODWHEAT: { return 700; }
        case GOODCOTTON: { return 320; }
        case GOODPOTATOES: { return 60; }
        case GOODBEANS: { return 40; }
        case GOODTOMATOES: { return 10; }
    }
    return 25;
}

/* thousands of acres of a crop in a place */
int place_acres(int place,int good,int year) {
    int n,people,all=0,sum=0,mine=0,made;
    for (n=0;n<PLACES;n++) {
        people=place_people(n,year);all+=people;
        if (people<20) { continue; }
        made=(smaller(people,FARMCAP)+bigger(people-FARMCAP,0)/8)*(place_makes[good][n]-'0')/8;
        sum+=made;if (n==place) { mine=made; }
    }
    return part_of(part_of(all,land_need(good),1000),mine,bigger(sum,1));
}

/* fills in what's growing somewhere, the most first. Returns how many crops there are */
int land_list(int spot,struct crop* crops,int year,struct crop_land* list) {
    struct crop *crop;
    struct farm *farm;
    struct crop_land move;
    int n,m,count=0;
    if (spot==0) {
        for (crop=crops,n=0;crop!=NULL&&count<MAXCROPS;crop=crop->next_crop,n++) {
            list[count].good=good_for_crop(crop);list[count].yours=0;
            for (farm=tab_game!=NULL&&!watching?tab_game->farms:NULL;farm!=NULL;farm=farm->next_farm) { list[count].yours+=farm->current_crop==n; }
            list[count].amount=crop->rival_farms+list[count].yours;
            if (list[count].good!=NOGOOD&&list[count].amount>0) { count++; }
        }
    } else {
        for (n=0;n<GOODCOUNT&&count<MAXCROPS;n++) {
            if (!good_table[n].is_crop) { continue; }
            list[count].good=n;list[count].yours=0;list[count].amount=place_acres(curve_places[spot],n,year);
            if (list[count].amount>0) { count++; }
        }
    }
    for (n=0;n<count;n++) { for (m=n+1;m<count;m++) { if (list[m].amount>list[n].amount) { move=list[n];list[n]=list[m];list[m]=move; } } }
    return count;
}

int land_total(const struct crop_land* list,int count) { int n,total=0;for (n=0;n<count;n++) { total+=list[n].amount; } return total; }

void land_pie(int x,int y,int radius,const struct crop_land* list,int count) {
    int values[MAXCROPS],n;
    unsigned int colors[MAXCROPS];
    if (!count) { gfx_circle(x,y,radius,GRAY);return; }
    for (n=0;n<count;n++) { values[n]=list[n].amount;colors[n]=good_table[list[n].good].color; }
    gfx_pie(x,y,radius,values,count,colors);
}

/* "44%  16 farms, 2 yours" or "71%  1.2 million acres" */
void land_amount(char* t,const struct crop_land* crop,int total,int spot) {
    int percent=part_of(crop->amount,100,bigger(total,1));
    if (percent<1) { text_add(t,"under 1%"); } else { text_add_int(t,percent);text_add(t,"%"); }
    text_add(t,"  ");
    if (spot==0) {
        text_add_int(t,crop->amount);text_add(t,crop->amount==1?" farm":" farms");
        if (crop->yours) { text_add(t,", ");text_add_int(t,crop->yours);text_add(t," yours"); }
    } else if (crop->amount>=1000) { text_add_tenths(t,crop->amount/100);text_add(t," million acres"); }
    else { text_add_int(t,crop->amount);text_add(t,",000 acres"); }
}

const char* land_place(int spot) { return spot==0?spot_town():places[curve_places[spot]].name; }

void gui_crop_land(struct crop* crops,int year) {
    struct crop_land list[MAXCROPS];
    int n,x,y,count,total;
    char t[160];
    count=land_list(curve_spot,crops,year,list);total=land_total(list,count);
    x=gfx_draw_string(GRIDLEFT,GRAPHTOP-15,"What grows on the farmland:",WHITE);
    gfx_draw_string(x+8,GRAPHTOP-15,land_place(curve_spot),YELLOW);
    land_pie(PIEX,PIEY+14,PIER,list,count);
    if (!count) { gfx_draw_raw(PIEX-60,PIEY+10,"No farms here yet",GRAY); }
    for (n=0;n<count;n++) {
        y=GRAPHTOP+8+n*19;
        gfx_rect_fill(504,y,10,10,good_table[list[n].good].color);
        gfx_draw_string(520,y+1,good_table[list[n].good].name,good_table[list[n].good].color);
        t[0]='\0';land_amount(t,&list[n],total,curve_spot);gfx_draw_raw(600,y+1,t,WHITE);
    }
    gfx_draw_string(GRIDLEFT,SMALLPIEY-60,"Click a place to see it up close",GRAY);
    for (n=0;n<CURVESPOTS;n++) {
        x=GRIDLEFT+LANDCOLS*n;
        count=land_list(n,crops,year,list);
        gfx_rect_fill(x,SMALLPIEY-42,LANDCOLS-4,88,n==curve_spot?COLRGB(70,64,20):NAVY);
        gfx_rect(x,SMALLPIEY-42,LANDCOLS-4,88,n==curve_spot?YELLOW:BLUE);
        land_pie(x+LANDCOLS/2-2,SMALLPIEY-10,SMALLPIER,list,count);
        copy_string(t,n==0?"Town":n==1?"East":tr(curve_spot_names[n]));if (my_strlen(t)>9) { t[7]='\0'; }
        gfx_draw_raw(x+LANDCOLS/2-2-3*(int)my_strlen(t)-(int)my_strlen(t),SMALLPIEY+28,t,n==curve_spot?YELLOW:WHITE);
        add_hitbox(x,SMALLPIEY-42,LANDCOLS-4,88,ui_tab==TABHOME?SPOTCODE+n:CURVESPOTCODE-n);
    }
    gfx_draw_wrapped(GRIDLEFT,SMALLPIEY+60,58,curve_spot==0?
        "Every farm in town and what it's planting next year. Rival farmers chase whatever paid the best, so a crop with a big slice usually gets cheap. Plant the small slice.":
        "Out of the land with crops on it. What a place grows depends on its soil and weather, and there's more of it once more people move there.",WHITE);
}

void print_crop_land(struct crop* crops,int year) {
    struct crop_land list[MAXCROPS];
    int spot,n,count,total;
    char t[160];
    print_text("\nWhat grows on the farmland\n");
    for (spot=0;spot<CURVESPOTS;spot++) {
        count=land_list(spot,crops,year,list);total=land_total(list,count);
        print_text(land_place(spot));print_text(count?":\n":": no farms yet\n");
        for (n=0;n<count;n++) { copy_string(t,"  ");text_add(t,good_table[list[n].good].name);text_add(t," ");land_amount(t,&list[n],total,spot);text_add(t,"\n");print_text(t); }
    }
}

#endif
