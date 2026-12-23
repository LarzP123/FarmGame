#ifndef NIGHTFILE
#define NIGHTFILE

/*
Once in a while somebody moves to town who doesn't get any older. They're polite. People wake up pale with two little holes and
no idea why. The Legends page has the year everybody was born, and nobody ever checks.
*/

void night_ends(int year) { world.night.rec=0;world.night.left=year; }
void night_year(int year) {
    struct stranger *s=&world.night;
    int i,k,n;
    if (!s->rec) {
        if (year-s->left<40||year<1770||rand_range(1,1000)>14) { return; }
        for (k=0;k<8;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&resident_age(i,year)>=28&&resident_age(i,year)<=40&&town.who[i].father==NOBODY&&town.who[i].mother==NOBODY) { n=s->left;mem_set(s,0,sizeof(*s));s->left=n;s->rec=rec_of(i);s->born=town.who[i].person.born;s->since=year;return; } }
        return;
    }
    i=spot_of(s->rec);
    if (i==NOBODY) { night_ends(year);return; }
    if (year>s->since) { town.who[i].person.born++; } /* another birthday, same number */
    world.soul[i].rot=0;
    k=pick_resident(year,0,i);
    if (k!=NOBODY&&resident_age(k,year)>=16&&rand_range(1,100)<=55) {
        s->fed++;world.soul[k].stress=smaller(world.soul[k].stress+9,100);world.soul[k].need[NEEDCHURCH]=bigger(world.soul[k].need[NEEDCHURCH]-10,0);
        if (s->fed%7==1) { deed_add(DEEDPALE,rec_of(k),0,-1); }
        /* nobody ever dies of it. They're polite */
        if (s->fed>=5&&rand_range(1,100)<=5&&!s->tried) {
            /* the town decides it's somebody. It's usually somebody they didn't like anyway */
            int bad=NOBODY,m;
            for (n=0;n<5;n++) { m=pick_resident(year,0,NOBODY);if (m!=NOBODY&&(bad==NOBODY||town_opinion(m)<town_opinion(bad))) { bad=m; } }
            if (bad!=NOBODY) { s->tried=year;s->blamed=rec_of(bad);deed_add(bad==i?DEEDFOUNDOUT:DEEDBLAMED,rec_of(bad),0,-1);world.soul[bad].stress=smaller(world.soul[bad].stress+30,100);if (bad==i) { resident_gone(i);night_ends(year);return; } for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { feel_add(n,bad,-15); } } }
        }
    }
    if (s->tried&&year-s->tried>=12) { s->tried=0; }
    if (year-s->since>=70) { deed_add(DEEDLEFTNIGHT,s->rec,0,year-s->born);resident_gone(i);night_ends(year); }
}
int night_fine() { return in_range(world.night.rec,RECORDS)&&in_range(world.night.blamed,RECORDS)&&in_range(world.night.guess[0],RECORDS); }

#endif
