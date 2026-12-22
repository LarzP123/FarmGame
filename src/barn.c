#ifndef BARN
#define BARN

/*
The deeper end of the farm's money: crops you hold back to sell later, the price of land going up and down, a mortgage,
crop insurance, and what your seeds are made of. The screens for all of it are in barnscreen.c.
*/

#define SEEDLOCI 4      /* genes for each thing a seed can be good at */
#define SEEDTRAITS 3
#define SEEDYIELD 0
#define SEEDDRY 1
#define SEEDTOUGH 2
#define SEEDMASK 4095
#define SEEDLINGS 6
#define ROTPERCENT 12   /* of what's in the barn, every year */
#define INSURERS 5
#define LANDSTART 1750
#define LANDYEARS (GAMEYEARS+1800-LANDSTART)

const char* seed_traits[SEEDTRAITS]={ "Yield","Dry years","Bugs & blight" };
const char* insurer_names[INSURERS]={ "Honest Abner's Crop Insurance","Three Cousins Mutual","The Rain or Shine Company","Prairie Handshake Insurance","Old Reliable (founded Tuesday)" };

struct seed { int side[2]; }; /* two copies of 12 genes, like everybody */

struct barn {
    int keep;               /* percent of the next harvest that goes in the barn */
    int loads[GOODCOUNT];   /* hundredths of a load in it */
    int sold[GOODCOUNT];    /* hundredths you sold since the last harvest. The town still has those next year */
    int land;               /* what land goes for, 100 is normal */
    int land_push;          /* how much it moved last year. People buy what's going up */
    int past_land[LANDYEARS];
    int worth;              /* what the crops on it say it should go for */
    int past_worth[LANDYEARS];
    int crowd;              /* 0 to 100: how many people are only buying to sell it again */
    int boom;               /* the last year the fever came up, or the year it broke */
    int lots,lot_paid;      /* lots you have in a town nobody built yet, and what you paid for them */
    int coins,coin_paid;    /* $10 gold coins under the floor */
    int debt;               /* what's left on the mortgage, in dollars */
    int rate;               /* tenths of a percent a year */
    int years;              /* payments left */
    int missed;
    int insured;            /* 1: the next harvest is */
    int insurer;            /* who with */
    int bred;               /* the last year you picked seeds */
    struct seed seeds[GOODCOUNT];
};
struct barn barn;

/* ─── seeds ─────────────────────────────────────────────────────── */

int new_seed_side() {
    int n,side=0;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) { if (rand_range(1,100)<=38) { side|=1<<n; } }
    return side;
}
int seed_pass(const struct seed* s) { int mask=rand_range(0,SEEDMASK);return (s->side[0]&mask)|(s->side[1]&~mask); }
struct seed cross_seeds(const struct seed* a,const struct seed* b) {
    struct seed out;
    out.side[0]=seed_pass(a);out.side[1]=seed_pass(b);
    if (rand_range(1,25)==1) { out.side[0]^=1<<rand_range(0,SEEDLOCI*SEEDTRAITS-1); }
    return out;
}
/* good copies out of 8 */
int seed_sum(const struct seed* s,int trait) {
    int n,sum=0;
    for (n=trait*SEEDLOCI;n<(trait+1)*SEEDLOCI;n++) { sum+=((s->side[0]>>n)&1)+((s->side[1]>>n)&1); }
    return sum;
}
/* how many genes have two different copies. Seeds with a lot of those grow better, and seeds saved from the same field too
many years in a row run out of them */
int seed_mixed(const struct seed* s) {
    int n,count=0;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) { count+=((s->side[0]>>n)&1)!=((s->side[1]>>n)&1); }
    return count;
}
/* percent more or less than plain seeds */
int seed_yield(const struct seed* s) { return keep_between((seed_sum(s,SEEDYIELD)-3)*2+seed_mixed(s)-5,-12,20); }
/* percent of a bad year's damage they get around */
int seed_dry(const struct seed* s) { return seed_sum(s,SEEDDRY)*7; }
int seed_tough(const struct seed* s) { return seed_sum(s,SEEDTOUGH)*8; }

const struct seed* crop_seed(struct crop* crop) {
    int good=good_for_crop(crop);
    return good==NOGOOD?NULL:&barn.seeds[good];
}

void barn_start() {
    int n;
    mem_set(&barn,0,sizeof(barn));
    barn.land=100;barn.worth=100;
    for (n=0;n<GOODCOUNT;n++) { barn.seeds[n].side[0]=new_seed_side();barn.seeds[n].side[1]=new_seed_side(); }
}

/* ─── holding crops back ────────────────────────────────────────── */

/* puts part of a farm's harvest in the barn. Returns the dollars you still get now */
int barn_fill(struct crop* crop,int profit) {
    int good=good_for_crop(crop),kept;
    if (!barn.keep||good==NOGOOD||profit<=0||crop->price<=0) { return profit; }
    kept=part_of(profit,barn.keep,100);
    barn.loads[good]+=part_of(kept,100,crop->price);
    return profit-kept;
}

int barn_total() { int n,sum=0;for (n=0;n<GOODCOUNT;n++) { sum+=barn.loads[n]; } return sum; }

#endif
