#ifndef OWES
#define OWES

/*
Who owes who. People borrow for a house, a shop, supper or a bad night at cards, from whoever has money and doesn't mind them.
They pay it off a bit at a time. When somebody can't, whoever they owe might not be able to pay either, and so on down the
street. It's all kept as records, since the money's still owed after somebody moves.
*/

/* Begin comma spacing override so lots of rows fit on a line */
#define OWEWHYS 6
const char* owe_whys[OWEWHYS]={ "a house","a shop","food for the winter","cards","a wagon","the doctor" };
#define OWEHOUSE 0
#define OWESHOP 1
#define OWECARDS 3
#define OWEWAGON 4
#define OWEDOCTOR 5
/* End comma spacing override */

int owed_by(int rec) { int n,sum=0;for (n=0;n<DEBTS;n++) { sum+=world.debt[n].used&&world.debt[n].who==rec?world.debt[n].amount:0; } return sum; }
int owed_to(int rec) { int n,sum=0;for (n=0;n<DEBTS;n++) { sum+=world.debt[n].used&&world.debt[n].to==rec?world.debt[n].amount:0; } return sum; }
int new_debt(int who,int to,int dollars,int why) {
    int n;
    struct debt *d;
    for (n=0;n<DEBTS&&world.debt[n].used;n++) { }
    if (n==DEBTS||who==to||!who||!to) { return -1; }
    d=&world.debt[n];mem_set(d,0,sizeof(*d));
    d->used=1;d->who=who;d->to=to;d->amount=dollars;d->year=world.now;d->due=world.now+bigger(3,dollars/2);d->why=why;
    return n;
}
/* finds somebody who'll lend it. 1 when they did */
int borrow(int who,int dollars,int why) {
    int n,k,to=NOBODY;
    if (owed_by(rec_of(who))>=26) { return 0; }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&n!=who&&town.who[n].job==WORKBANKER&&town.who[n].money>=dollars+8&&town_opinion(who)>-14&&why!=OWECARDS) { to=n; } }
    for (k=0;k<8&&to==NOBODY;k++) { n=pick_resident(world.now,0,who);if (n!=NOBODY&&n!=town.who[who].spouse&&town.who[n].money>=dollars+6&&world.feel[n][who]+world.soul[n].nature[NATUREGREED]/4>=20) { to=n; } }
    if (to==NOBODY||new_debt(rec_of(who),rec_of(to),dollars+dollars*(town.who[to].job==WORKBANKER?25:10)/100,why)<0) { return 0; }
    town.who[to].money-=dollars;town.who[who].money+=dollars;
    return 1;
}
/* they can't pay it. depth is how far down the street this has gone already */
void debt_fails(int n,int depth) {
    struct debt *d=&world.debt[n];
    int who=spot_of(d->who),to=spot_of(d->to),k,house,left=d->amount;
    if (!d->used) { return; }
    world.failed++;
    house=house_owned(d->who);
    if (house>=0&&d->amount>=10&&to!=NOBODY&&who!=NOBODY) {
        world.plot[house].owner=house_owned(d->to)>=0?0:d->to;town.who[to].money+=6;left=0;
        deed_add(DEEDTOOKHOUSE,d->to,d->who,-1);soul_memory(who,MEMROBBED,d->to,-60);world.soul[who].stress=smaller(world.soul[who].stress+30,100);
    } else if (rand_range(1,100)<=35||d->to==RECYOU) { deed_add(DEEDCANTPAY,d->who,d->to,d->amount); }
    if (who!=NOBODY&&to!=NOBODY) { feel_add(to,who,-45);feel_add(who,to,-20);if (world.feel[to][who]<=-60&&rand_range(1,3)==1&&!close_kin(to,who)) { start_feud(to,who,world.now); } }
    mem_set(d,0,sizeof(*d));
    /* and now the one who was counting on it can't pay theirs */
    if (to==NOBODY||left<=0||depth>=6) { return; }
    world.soul[to].stress=smaller(world.soul[to].stress+left,100);town.who[to].money=bigger(town.who[to].money-left/2,0);
    for (k=0;k<DEBTS;k++) { if (world.debt[k].used&&world.debt[k].who==rec_of(to)&&town.who[to].money<world.debt[k].amount/3&&rand_range(1,100)<=55) { debt_fails(k,depth+1);return; } }
}
/* somebody died or left. Whatever they were owed goes to the family, and whatever they owed mostly doesn't get paid */
void debts_of_gone(int i,int died) {
    int n,rec=rec_of(i),heir=town.who[i].spouse,pay;
    for (n=0;n<TOWNSPOTS&&heir==NOBODY;n++) { if (town.who[n].used&&n!=i&&(town.who[n].father==i||town.who[n].mother==i)) { heir=n; } }
    for (n=0;n<DEBTS;n++) {
        struct debt *d=&world.debt[n];
        if (!d->used) { continue; }
        if (d->to==rec) { if (heir!=NOBODY&&died&&rec_of(heir)!=d->who) { d->to=rec_of(heir); } else { mem_set(d,0,sizeof(*d)); } }
        else if (d->who==rec) {
            pay=smaller(d->amount,town.who[i].money);town.who[i].money-=pay;
            if (d->to==RECYOU) { world.purse+=pay; } else if (spot_of(d->to)!=NOBODY) { town.who[spot_of(d->to)].money+=pay; }
            mem_set(d,0,sizeof(*d));
        }
    }
}
void debts_year(int year) {
    int n,i,to,pay;
    world.failed=0;
    for (i=0;i<TOWNSPOTS;i++) {
        struct resident *r=&town.who[i];
        if (!r->used||resident_age(i,year)<21||world.soul[i].jail) { continue; }
        if (r->job==WORKGAMBLER&&r->money<4&&rand_range(1,3)==1) { borrow(i,rand_range(3,9),OWECARDS); }
        else if (r->money<16&&!r->person.female&&resident_age(i,year)<50&&!owed_by(world.soul[i].rec)&&rand_range(1,100)<=9) { borrow(i,rand_range(9,14),OWEHOUSE); }
        else if (work_table[r->job].one&&r->money<14&&rand_range(1,100)<=24) { borrow(i,rand_range(7,14),OWESHOP); }
        else if (pain(i)>=60&&r->money<6&&rand_range(0,1)) { borrow(i,3,OWEDOCTOR); }
        else if (r->job==WORKFARMER&&r->money<18&&rand_range(1,100)<=9) { borrow(i,rand_range(5,9),OWEWAGON); }
    }
    for (n=0;n<DEBTS;n++) {
        struct debt *d=&world.debt[n];
        if (!d->used||d->year==year||d->who==RECYOU) { continue; }
        i=spot_of(d->who);to=spot_of(d->to);
        if (i==NOBODY||(to==NOBODY&&d->to!=RECYOU)) { mem_set(d,0,sizeof(*d));continue; }
        if (rand_range(1,100)<=30) { d->amount++; }
        pay=smaller(d->amount,bigger(year>=d->due?d->amount/2+1:d->amount/7+1,1));
        if (world.soul[i].jail||town.who[i].money<pay+1) { d->missed++;if (to!=NOBODY) { feel_add(to,i,-10); } world.soul[i].stress=smaller(world.soul[i].stress+5,100);if (d->missed>=2+(to!=NOBODY&&to==town.who[i].pal)||(year>d->due+2&&d->missed>1)) { debt_fails(n,0); } continue; }
        town.who[i].money-=pay;d->amount-=pay;
        if (d->to==RECYOU) { world.purse+=pay; } else { town.who[to].money+=pay; }
        if (d->amount<=0) { if (to!=NOBODY) { feel_add(to,i,10); } mem_set(d,0,sizeof(*d)); }
    }
    /* enough of those in one year and everybody wants theirs back at once */
    if (world.failed>=3&&year-world.panic>=8) {
        world.panic=year;deed_add(DEEDPANIC,0,0,world.failed);
        for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used) { town.who[i].money=town.who[i].money*4/5;world.soul[i].stress=smaller(world.soul[i].stress+10,100); } }
        for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&plot_table[plot_kind(n)].shop) { world.plot[n].cash-=8; } }
    }
}
int debts_fine() { int n;for (n=0;n<DEBTS;n++) { const struct debt *d=&world.debt[n];if (!in_range(d->used,2)||!in_range(d->who,RECORDS)||!in_range(d->to,RECORDS)||!in_range(d->why,OWEWHYS)||d->amount<0||(d->used&&(!d->who||!d->to))) { return 0; } } return 1; }

#endif
