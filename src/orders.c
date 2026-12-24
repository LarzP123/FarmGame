#ifndef ORDERSFILE
#define ORDERSFILE

/*
A law needs a reason. A sign on a wall doesn't, and nobody's ever stopped a mayor from putting one up. What it says goes by what
the mayor's like. People follow it, mostly, and somebody makes a lot of money selling hats.
*/

struct order_info { const char* what;const char* why;int nature,high,stuff,more,stress,need,feeds; }; /* it takes a mayor with a lot of nature, or not much when high is 0. more is percent more of stuff that everybody needs */
/* Begin comma spacing override so lots of rows fit on a line */
#define ORDERS 16
const struct order_info order_table[ORDERS]={
    { "everybody wears a hat to the pump","A town's only as good as its hats.",NATUREPROUD,1,STUFFCLOTH,60,2,NEEDQUIET,-3 },
    { "every door gets painted blue","The mayor saw one once.",NATUREPROUD,1,STUFFBOARDS,25,2,NEEDWORK,3 },
    { "no whistling after supper","The mayor thinks it's about the mayor.",NATURETEMPER,1,-1,0,3,NEEDCOMPANY,-6 },
    { "everybody brings the mayor a pie on Mondays","It's for the town. The town's at the mayor's house.",NATUREGREED,1,STUFFFLOUR,25,4,NEEDFAMILY,-3 },
    { "nobody buys shoes from out of town","Why's our money going for a walk?",NATUREGREED,1,STUFFSHOES,50,2,NEEDWORK,4 },
    { "all geese walk on the left","There was an incident.",NATUREWONDER,1,-1,0,1,NEEDQUIET,4 },
    { "every house keeps a barrel of water by the door","It burned down once. It can do it again.",NATUREBRAVE,0,STUFFBARRELS,120,1,NEEDQUIET,2 },
    { "church twice on Sunday","Once didn't do it.",NATUREFAITH,1,STUFFFIREWOOD,8,3,NEEDCHURCH,14 },
    { "no church on Sunday","Sundays are for the mayor's nap.",NATUREFAITH,0,-1,0,3,NEEDCHURCH,-14 },
    { "everybody says something nice before noon","It has to be to a person.",NATUREKIND,1,-1,0,-5,NEEDCOMPANY,8 },
    { "the tavern shuts at eight","And opens at nine.",NATUREHONEST,1,STUFFWHISKEY,-25,3,NEEDDRINK,-12 },
    { "a free drink on the mayor's birthday","It's the mayor's birthday a lot.",NATUREHONEST,0,STUFFWHISKEY,50,-4,NEEDDRINK,14 },
    { "nobody says the word turnip","The mayor won't say why.",NATURETEMPER,1,-1,0,2,NEEDQUIET,-2 },
    { "every kid learns the tuba","It'll be over in ten years.",NATUREWONDER,1,STUFFIRON,60,6,NEEDQUIET,-14 },
    { "all lamps out by nine","The mayor likes the dark. The mayor was scared of it.",NATUREBRAVE,0,STUFFFIREWOOD,-12,1,NEEDFAMILY,6 },
    { "a statue's worth of iron goes to the mayor's fence","It's a very tall fence.",NATUREPROUD,1,STUFFIRON,150,3,NEEDWORK,-3 }
};
/* End comma spacing override */
void add_order(char* text,int x) { if (in_range(x,ORDERS)) { text_add(text,order_table[x].what); } }
/* what the sign does to how much of something everybody needs, in percent */
int order_needs(int stuff) { return world.decree.used&&order_table[world.decree.used-1].stuff==stuff?100+order_table[world.decree.used-1].more:100; }

void order_given(int kind,int by,int year) { int was=world.decree.last;mem_set(&world.decree,0,sizeof(world.decree));world.decree.last=was;world.decree.used=kind+1;world.decree.year=year;world.decree.until=year+rand_range(3,9);world.decree.by=by;deed_add(DEEDORDER,by,0,kind); }
void order_over(int year) { int kind=world.decree.used-1,by=world.decree.by;mem_set(&world.decree,0,sizeof(world.decree));world.decree.last=year;deed_add(DEEDORDEROVER,by,0,kind); }

void orders_year(int year) {
    struct decree *d=&world.decree;
    const struct order_info *o;
    int i,k,kind,mayor=town.mayor;
    if (!d->used) {
        if (mayor<0||year-d->last<3||rand_range(1,100)>13) { return; }
        for (k=0;k<6;k++) { kind=rand_range(0,ORDERS-1);i=world.soul[mayor].nature[order_table[kind].nature];if (order_table[kind].high?i>=60:i<=38) { order_given(kind,rec_of(mayor),year);return; } }
        return;
    }
    o=&order_table[d->used-1];
    /* nobody new wants the last one's sign up */
    if (year>=d->until||(mayor!=NOBODY&&rec_of(mayor)!=d->by&&rand_range(0,1))) { order_over(year);return; }
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        if (!town.who[i].used||i==mayor||resident_age(i,year)<8) { continue; }
        s->stress=keep_between(s->stress+o->stress,0,100);s->need[o->need]=keep_between(s->need[o->need]+o->feeds,0,100);
        if (mayor>=0&&o->stress>0) { feel_add(i,mayor,-o->stress); } else if (mayor>=0) { feel_add(i,mayor,3); }
        /* and there's always one */
        if (o->stress>0&&!s->jail&&resident_age(i,year)>=16&&rand_range(1,1000)<=6+s->nature[NATUREPROUD]/8+s->nature[NATURETEMPER]/8-s->nature[NATUREFAITH]/12) {
            k=smaller(town.who[i].money,2);town.who[i].money-=k;if (mayor>=0) { town.who[mayor].money+=k;feel_add(i,mayor,-20); } d->broke++;
            if (d->broke%5==4) { deed_add(DEEDORDERJAIL,s->rec,0,d->used-1);s->jail=year+1;d->jailed++;soul_memory(i,MEMJAIL,mayor>=0?rec_of(mayor):0,-35); }
        }
    }
}
int orders_fine() { const struct decree *d=&world.decree;return in_range(d->used,ORDERS+1)&&in_range(d->by,RECORDS); }

#endif
