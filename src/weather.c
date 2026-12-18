#ifndef WEATHER
#define WEATHER

#include "initfarmsetup.c"
#include "bank.c"

/*
The weather around the country. Every year each of the 8 parts of the country gets its own rain, and the Pacific swings
back and forth between El Nino and La Nina every few years.
- El Nino: the Pacific is warm. The South and the West get wetter, the Plains a bit wetter, and Ohio a little better.
- La Nina: the Pacific is cold. The Plains and the South go dry, and the Plains go drier than the rest. Droughts on the
  Plains last, since dry ground makes the next year drier too.
- Next year's weather is already decided at the harvest, so the Almanac can tell you about it. Ohio's rain is your
  harvest: more rain is a better year, but a drought or a flood is a bad one.
- Rain on the Plains moves what Wheat and Corn sell for back east, and rain in the Deep South moves Cotton.
- The Plains get plowed up as they fill with farms, and a lot faster when wheat sells high, like in a war in Europe.
  Plowed-up Plains plus two dry years in a row is dust storms: the dirt blows away. Wheat gets pricey back east, families
  from the Plains come to town looking for work, and now and then a black blizzard of dirt makes it all the way here.
- Soil keeps its minerals in a drought or a flood only if it has plenty of C (the stuff that holds dirt together).
  Otherwise a dry year blows a mineral away and a flood washes the N out. Farms taking the year off are covered in
  grass and don't lose anything.
events.c has the news and the pop-ups. The Weather view on the Nation screen has the map.
*/

#define LASTYEAR 1921       /* the last year of the longest game. It's 1922 when you retire */
#define GAMEYEARS (LASTYEAR-1800+2) /* 1800 to the year you retire */
#define AREAS 8             /* the same parts of the country as the SEC numbers in politics.c */
#define AREAHOME 2          /* the Northwest, with Ohio and your farm in it */
#define AREAPLAINS 3
#define AREADEEP 7
#define ENSOON 10           /* El Nino at this or more, La Nina at minus this or less */
#define ENSOSTRONG 20
#define ENSOMAX 30
#define DROUGHTRAIN 75      /* a drought under this percent of the usual rain */
#define FLOODRAIN 135       /* a flood over it */
#define SOILHOLD 5          /* C at 50% or more holds on to the soil */
#define PLOWDUST 55         /* percent of the Plains plowed up before they can blow away */
#define PLOWMAX 90

struct weather {
    int enso;               /* the Pacific this year: El Nino above 0, La Nina under */
    int enso_last;          /* and last year, since it swings like a pendulum */
    int next_enso;          /* next year, already decided */
    int rain[AREAS];        /* percent of the usual rain this year */
    int next_rain[AREAS];
    int plowed;             /* percent of the Plains plowed up */
    int dry_years;          /* years in a row the Plains got under DROUGHTRAIN */
    int dust;               /* years of dust storms left, or 0 */
    int dust_count;         /* times the dust storms came this game */
    int past_enso[GAMEYEARS];
    int past_home[GAMEYEARS];
    int past_plains[GAMEYEARS];
    int past_plowed[GAMEYEARS];
    int past_dust[GAMEYEARS];
};
struct weather weather;

const char* area_names[AREAS]={ "New England","Middle States","Northwest","Plains","West","Border States","Upper South","Deep South" };

/* percent more rain El Nino brings each part of the country at ENSOSTRONG. La Nina takes it away, half again as much on
the Plains */
const int enso_rain[AREAS]={ 3,3,6,10,12,4,5,12 };

/* a year's rain: usually close to normal, now and then a dry spell or a soaking */
int rain_roll() {
    int rain=100+rand_range(-18,18);
    if (rand_range(1,100)<=8) { rain-=rand_range(15,30); }
    if (rand_range(1,100)<=6) { rain+=rand_range(15,35); }
    return rain;
}

int enso_effect(int enso,int area) {
    int effect=enso*enso_rain[area]/ENSOSTRONG;
    if (enso<0&&area==AREAPLAINS) { effect=effect*3/2; }
    return effect;
}

/* what next year's rain in Ohio does to the harvest, in percent. It averages 100 like it always did */
int harvest_from_rain(int rain) {
    int harvest=100+(rain-100)*2/3+rand_range(-7,7);
    if (rain>FLOODRAIN) { harvest-=(rain-FLOODRAIN)*2; }
    return keep_between(harvest,55,125);
}

/* decides next year: the Pacific swings, and every part of the country gets its rain. Dry ground on the Plains stays dry */
void weather_plan() {
    int area,carry;
    weather.next_enso=keep_between((50*weather.enso-64*weather.enso_last)/100+rand_range(-16,16),-ENSOMAX,ENSOMAX);
    for (area=0;area<AREAS;area++) {
        carry=(area==AREAPLAINS)?(weather.rain[area]-100)*35/100:0;
        weather.next_rain[area]=keep_between(rain_roll()+enso_effect(weather.next_enso,area)+carry,30,180);
    }
}

void weather_defaults() {
    int area;
    mem_set(&weather,0,sizeof(weather));
    for (area=0;area<AREAS;area++) { weather.rain[area]=100;weather.next_rain[area]=100; }
}

/* a new game. Next year is 1800 */
void weather_start() {
    weather_defaults();
    weather_plan();
}

/* the year turns over: next year's weather is this year's now */
void weather_turn(int year) {
    int area,index=year-1800;
    weather.enso_last=weather.enso;
    weather.enso=weather.next_enso;
    for (area=0;area<AREAS;area++) { weather.rain[area]=weather.next_rain[area]; }
    if (weather.rain[AREAPLAINS]<DROUGHTRAIN) { weather.dry_years++; } else { weather.dry_years=0; }
    /* the second dry year in a row on plowed-up Plains, the dirt starts blowing */
    if (weather.dust>0) { weather.dust--; }
    if (weather.dust==0&&weather.plowed>=PLOWDUST&&weather.dry_years>=2) { weather.dust=rand_range(3,6);weather.dust_count++; }
    if (index>=0&&index<GAMEYEARS) {
        weather.past_enso[index]=weather.enso;
        weather.past_home[index]=weather.rain[AREAHOME];
        weather.past_plains[index]=weather.rain[AREAPLAINS];
        weather.past_plowed[index]=weather.plowed;
        weather.past_dust[index]=weather.dust;
    }
}

/* farms on the Plains break the sod. More farms out there means more plowing, and high wheat prices or a war in Europe
plow up a lot more. Dust storms and droughts make people give up */
void weather_plow(int settled,int europe_war) {
    int target=settled*8,change=0;
    if (weather.plowed<target) { change+=2; }
    else if (!europe_war&&east_extra[GOODWHEAT]<=10) { change-=1; }
    if (east_extra[GOODWHEAT]>10) { change+=2; }
    if (europe_war) { change+=6; }
    if (weather.dry_years>=2) { change-=2; }
    if (weather.dust>0) { change-=6; }
    weather.plowed=keep_between(weather.plowed+change,0,PLOWMAX);
}

/* what the weather does to prices back east this year. politics.c sets east_extra first. The Plains only count once
they're plowed up, since nobody back east buys wheat from grass. Cotton goes up in a drought or a flood in the Deep South,
and stays put in an ordinary year */
void weather_prices() {
    int plowed=smaller(weather.plowed,PLOWDUST);
    int dry_plains=(100-weather.rain[AREAPLAINS])*plowed/PLOWDUST,dry_home=100-weather.rain[AREAHOME];
    int odd_cotton=weather.rain[AREADEEP]-100;
    if (odd_cotton<0) { odd_cotton=-odd_cotton; }
    east_extra[GOODWHEAT]+=keep_between(dry_plains/4,-10,15);
    east_extra[GOODCORN]+=keep_between((dry_plains+dry_home)/10,-8,12);
    east_extra[GOODCOTTON]+=keep_between((odd_cotton-20)/3,0,10);
    if (weather.dust>0) { east_extra[GOODWHEAT]+=25;east_extra[GOODCORN]+=8; }
}

/* 1 if this year's rain at home counts as a drought, or a flood */
int home_drought() { return weather.rain[AREAHOME]<DROUGHTRAIN; }
int home_flood() { return weather.rain[AREAHOME]>FLOODRAIN; }

/* after the harvest: dry wind and floods take minerals from planted farms that don't have the C to hold them.
Returns how many farms lost some */
int weather_soil(struct farm* farms) {
    struct farm *farm_iter;
    int lost=0;
    if (!home_drought()&&!home_flood()) { return 0; }
    for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        if (farm_iter->current_crop==FARMRESTING||farm_iter->minerals[MINERALCOUNT-1]>=SOILHOLD) { continue; }
        if (home_flood()) { add_mineral(farm_iter,0,-1); }
        else { add_mineral(farm_iter,rand_range(0,MINERALCOUNT-2),-1); }
        lost++;
    }
    return lost;
}

/* "El Nino", "La Nina", or "" */
const char* enso_name(int enso) {
    if (enso>=ENSOON) { return "El Nino"; }
    if (enso<=-ENSOON) { return "La Nina"; }
    return "";
}

#endif
