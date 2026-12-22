#ifndef GENEFILE
#define GENEFILE

/*
What people are born with, besides their looks. Everybody has two copies of every gene, one from each parent.
- Strength, wits, health and long life come from three genes each. More good copies, more of it.
- Deafness, weak eyes, a club foot, a weak chest and fits only show up when both copies have it. Somebody with one copy
  never knows, but they can pass it on. Bleeding sits on the mother's side of a son, so sons get it from mothers who don't.
- Being very short or having six fingers takes one copy.
- Going bald, how a beard grows in and how broad somebody is built run in families too. Only the first two are for men.
- How full a grown woman's figure is comes from both parents too. Men carry it and pass it on, but it never shows on them.
- Everybody carries a couple of small flaws that do nothing alone. Get both copies of enough of them and you're frail.
Genes next to each other on the same chromosome mostly get passed on together. Now and then one changes on its own.
- There's a second set that no page ever shows: temper, good cheer, itchy feet, big families, going gray early, a heart
  that gives out, noses, ears, eyebrows, gap teeth, left hands, a green thumb, telling red from green, drink, twins, the shape of a face, who the
  cholera, the ague, the flu and consumption leave alone, and how hard a body fights. A body that fights hard gets sick
  less, but it can also turn on a baby whose blood isn't like the mother's.
  You can only guess at those from how people look and what they do.
Only beards go by where somebody's family is from. Nothing about health or work does. It's a game, not a medical book.
*/

#define GENEMUSCLE 0  /* three of each of these in a row */
#define GENEWITS 3
#define GENEHARDY 6
#define GENELONG 9
#define GENEDEAF 12
#define GENEEYES 13
#define GENEFOOT 14
#define GENECHEST 15
#define GENEBLOOD 16
#define GENEFITS 17
#define GENESHORT 18
#define GENEFINGERS 19
#define GENEFLAWS 20  /* seven of these */
#define FLAWS 7
#define GENEFIGURE 27
#define GENEBALD 28
#define GENEBEARD 29
#define GENEBUILD 30
#define GENECOUNT 31
#define MASKGENE 2147483647
#define CHROMOSOMES 4
#define NOGENE -1

/* the order they sit in, a chromosome a line */
const int gene_order[GENECOUNT+CHROMOSOMES]={
    0,20,12,1,30,2,21,NOGENE,
    3,13,22,4,17,5,23,NOGENE,
    6,15,7,24,28,14,8,25,NOGENE,
    9,18,10,26,19,11,27,29,16,NOGENE
};

/* how many people out of 1000 founders' copies have it, for the ones that aren't common */
const int gene_odds[GENECOUNT]={
    450,450,450,400,400,400,500,500,500,400,400,400,
    50,170,45,50,25,40,4,8,
    275,275,275,275,275,275,275,450,
    300,550,450
};

int new_gene_side() {
    int n,side=0;
    for (n=0;n<GENECOUNT;n++) { if (rand_range(1,1000)<=gene_odds[n]) { side|=1<<n; } }
    return side;
}

/* one copy of everything from a parent. It switches between the parent's two sides now and then along the way */
int passed_genes(const struct person* p) {
    int n,side=rand_range(0,1),out=0;
    for (n=0;n<GENECOUNT+CHROMOSOMES;n++) {
        if (gene_order[n]==NOGENE) { side=rand_range(0,1);continue; }
        if (rand_range(1,100)<=12) { side=!side; }
        out|=p->gene[side]&(1<<gene_order[n]);
    }
    if (rand_range(1,400)==1) { out^=1<<rand_range(GENEDEAF,GENECOUNT-1); }
    return out;
}

int passed_hidden(const struct person* p);
#define HIDCOLORS 21   /* like bleeding, sons get it from their mothers */
void inherit_genes(struct person* baby,const struct person* father,const struct person* mother) {
    baby->gene[0]=passed_genes(father);baby->gene[1]=passed_genes(mother);
    /* a man only has the one from his mother. His daughters all get it and his sons never do */
    baby->gene[0]&=~(1<<GENEBLOOD);
    if (baby->female) { baby->gene[0]|=father->gene[1]&(1<<GENEBLOOD); }
    baby->hidden[0]=passed_hidden(father);baby->hidden[1]=passed_hidden(mother);
    baby->hidden[0]&=~(1<<HIDCOLORS);
    if (baby->female) { baby->hidden[0]|=father->hidden[1]&(1<<HIDCOLORS); }
}

/* the hidden set. Three in a row add up, and the rest say how many copies it takes */
#define HIDTEMPER 0
#define HIDCHEER 3
#define HIDROAM 6
#define HIDTHUMB 9
#define HIDKIDS 12     /* two of these */
#define HIDGRAY 14     /* one copy */
#define HIDHEART 15    /* one copy */
#define HIDNOSE 16     /* one copy */
#define HIDEARS 17     /* two */
#define HIDBROWS 18    /* two */
#define HIDGAP 19      /* two */
#define HIDLEFT 20     /* two */
#define HIDDRINK 22    /* two */
#define HIDTWINS 23    /* only counts in the mother */
#define HIDFACE 24     /* two of these. Narrow to wide */
#define HIDCHOLERA 26  /* one copy helps, two help a lot */
#define HIDAGUE 27
#define HIDFLU 28
#define HIDLUNGS 29
#define HIDDEFENSE 30  /* the same, for everything */
#define HIDCOUNT 31
#define HIDCHROMOSOME 6 /* this many in a row get passed on together, mostly */
const int hidden_odds[HIDCOUNT]={
    500,500,500,500,500,500,500,500,500,450,450,450,
    500,500,140,70,170,450,480,400,320,80,350,
    200,500,500,280,300,300,260,300
};
int new_hidden_side() {
    int n,side=0;
    for (n=0;n<HIDCOUNT;n++) { if (rand_range(1,1000)<=hidden_odds[n]) { side|=1<<n; } }
    return side;
}
int passed_hidden(const struct person* p) {
    int n,side=0,out=0;
    for (n=0;n<HIDCOUNT;n++) {
        if (n%HIDCHROMOSOME==0) { side=rand_range(0,1); } else if (rand_range(1,100)<=12) { side=!side; }
        out|=p->hidden[side]&(1<<n);
    }
    if (rand_range(1,400)==1) { out^=1<<rand_range(0,HIDCOUNT-1); }
    return out;
}
int hidden_copies(const struct person* p,int gene) { return ((p->hidden[0]>>gene)&1)+((p->hidden[1]>>gene)&1); }
int hidden_sum(const struct person* p,int first) { return hidden_copies(p,first)+hidden_copies(p,first+1)+hidden_copies(p,first+2); }
/* a man only has the one from his mother */
int mixes_colors(const struct person* p) { return p->female?hidden_copies(p,HIDCOLORS)==2:(p->hidden[1]>>HIDCOLORS)&1; }
/* percent more or less somebody gets done, that nobody can explain */
int hidden_work(const struct person* p) { return hidden_sum(p,HIDTHUMB)-3-2*mixes_colors(p); }
/* and how happy they are for no reason at all */
int hidden_mood(const struct person* p) { return (hidden_sum(p,HIDCHEER)-3)*3-(hidden_copies(p,HIDDRINK)==2?5:0); }
int gray_age(const struct person* p) { return hidden_copies(p,HIDGRAY)?42:65; }
/* how likely somebody is to catch something in percent of the usual. gene is the one that helps against it, or NOGENE */
int catches(const struct person* p,int gene) {
    int odds=100-15*hidden_copies(p,HIDDEFENSE);
    if (gene!=NOGENE) { odds=odds*(hidden_copies(p,gene)==2?15:hidden_copies(p,gene)?50:100)/100; }
    return odds;
}
/* out of 1000 births */
int twin_odds(const struct person* mother) { return hidden_copies(mother,HIDTWINS)==2?90:hidden_copies(mother,HIDTWINS)?30:10; }
/* how likely a baby is in percent of the usual */
int big_family(const struct person* mother) { return 70+15*(hidden_copies(mother,HIDKIDS)+hidden_copies(mother,HIDKIDS+1)); }

int gene_copies(const struct person* p,int gene) { return ((p->gene[0]>>gene)&1)+((p->gene[1]>>gene)&1); }
int gene_sum(const struct person* p,int first) { return gene_copies(p,first)+gene_copies(p,first+1)+gene_copies(p,first+2); }
/* 0 never went bald, 1 thin on top, 2 only the sides are left */
int baldness(const struct person* p,int age) {
    int two=gene_copies(p,GENEBALD);
    if (p->female||!two) { return 0; }
    if (two==2) { return age>=42?2:age>=28?1:0; }
    return age>=66?2:age>=46?1:0;
}
#define FACEBARE 0
#define FACEMUSTACHE 1
#define FACEBEARD 2
int face_hair(const struct person* p,int age) {
    int grows=gene_copies(p,GENEBEARD);
    if (p->female||age<20||!grows||p->style%5==0) { return FACEBARE; }
    if (p->born<1745&&p->origin!=SLAVIC&&p->style%6) { return FACEBARE; } /* everybody shaved in the 1700s */
    if (p->origin==FRENCH) { return FACEMUSTACHE; }
    if (p->origin==GERMAN) { return age<24?FACEMUSTACHE:FACEBEARD; }
    return (grows==1||age<26||p->style%5==1)?FACEMUSTACHE:FACEBEARD;
}
/* grown people are slim, average or broad */
int body_build(const struct person* p,int age) { return age<18?1:gene_copies(p,GENEBUILD); }

/* how full a grown woman's figure is, 0 to 2. Always 0 for men and for anybody under 18 */
int figure(const struct person* p,int age) { return (!p->female||age<18)?0:gene_copies(p,GENEFIGURE); }

int gene_flaws(const struct person* p) {
    int n,count=0;
    for (n=0;n<FLAWS;n++) { count+=gene_copies(p,GENEFLAWS+n)==2; }
    return count;
}

#define BORNSTRONG 0
#define BORNSLIGHT 1
#define BORNCLEVER 2
#define BORNHARDY 3
#define BORNLONG 4
#define BORNFINGERS 5
#define BORNSHORT 6
#define BORNDEAF 7
#define BORNEYES 8
#define BORNFOOT 9
#define BORNCHEST 10
#define BORNBLOOD 11
#define BORNFITS 12
#define BORNFRAIL 13
#define BORNCOUNT 14

struct born_trait {
    const char* name;
    int icon;
    unsigned int color;
    int gene;         /* the one behind it, for the ones that take two copies */
    int work;         /* percent more or less they get done */
    int sick;         /* out of 100, how much more often they get sick */
    const char* about;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct born_trait born_table[BORNCOUNT]={
    { "Strong build",ICONMUSCLE,GREEN,NOGENE,10,0,"Lifts a barrel like it's a hat." },
    { "Slight build",ICONFEATHER,GRAY,NOGENE,-6,0,"The wind has opinions about where they go." },
    { "Sharp mind",ICONCANDLE,YELLOW,NOGENE,6,0,"Works out a faster way to do it, then does it that way." },
    { "Hardy",ICONSHIELD,GREEN,NOGENE,0,-4,"Hasn't been sick since the time with the oysters." },
    { "Long-lived family",ICONGLASS,GOLD,NOGENE,0,0,"Half the family made it past 80. They age slower than most." },
    { "Six fingers",ICONHAND,CYAN,NOGENE,2,0,"One extra on each hand. Handy for counting to 12." },
    { "Very short",ICONSHORT,CYAN,NOGENE,0,0,"Under four and a half feet. Finds everything that rolls under the porch." },
    { "Deaf",ICONEAR,ORANGE,GENEDEAF,-4,0,"Talks with their hands. The whole family learned to." },
    { "Weak eyes",ICONSPECS,ORANGE,GENEEYES,-8,0,"Can't tell a cow from a bush past the fence. Glasses help." },
    { "Club foot",ICONCANE,ORANGE,GENEFOOT,-15,0,"Walks with a cane and gets there anyway." },
    { "Weak chest",ICONLUNGS,ORANGE,GENECHEST,-15,8,"Runs out of breath and coughs all winter." },
    { "Bleeder",ICONDROP,RED,GENEBLOOD,-8,4,"A small cut bleeds for days, so no axes. Runs through mothers to sons." },
    { "Fits",ICONBOLT,ORANGE,GENEFITS,-10,2,"Has a fit now and then. Everybody knows to move the chairs." },
    { "Frail",ICONLEAFLESS,RED,NOGENE,-14,10,"Always been poorly. Gets sick a lot and ages early." }
};
/* End comma spacing override */

int born_with(const struct person* p,int trait) {
    switch (trait) {
        case BORNSTRONG: { return gene_sum(p,GENEMUSCLE)>=5; }
        case BORNSLIGHT: { return gene_sum(p,GENEMUSCLE)<=0; }
        case BORNCLEVER: { return gene_sum(p,GENEWITS)>=5; }
        case BORNHARDY: { return gene_sum(p,GENEHARDY)>=5; }
        case BORNLONG: { return gene_sum(p,GENELONG)>=5; }
        case BORNFINGERS: { return gene_copies(p,GENEFINGERS)>0; }
        case BORNSHORT: { return gene_copies(p,GENESHORT)>0; }
        case BORNFRAIL: { return gene_flaws(p)>=3; }
        case BORNBLOOD: { return p->female?gene_copies(p,GENEBLOOD)==2:(p->gene[1]>>GENEBLOOD)&1; }
    }
    return gene_copies(p,born_table[trait].gene)==2;
}

int born_work(const struct person* p) {
    int n,work=0;
    for (n=0;n<BORNCOUNT;n++) { if (born_with(p,n)) { work+=born_table[n].work; } }
    return bigger(work+hidden_work(p),-45);
}
int born_sick(const struct person* p) {
    int n,sick=0;
    for (n=0;n<BORNCOUNT;n++) { if (born_with(p,n)) { sick+=born_table[n].sick; } }
    return sick;
}
/* how old their body is. Some families wear out later */
int body_age(const struct person* p,int year) {
    int age=year-p->born;
    return age<30?age:age-(gene_sum(p,GENELONG)-2)*2+gene_flaws(p)+(age>=45&&hidden_copies(p,HIDHEART)?9:0);
}
void born_text(char* text,int trait) {
    const struct born_trait *info=&born_table[trait];
    text[0]='\0';text_add(text,info->about);
    if (info->work) { text_add(text," Does ");text_add_int(text,abs_val(info->work));text_add(text,info->work>0?"% more work.":"% less work."); }
    if (info->sick) { text_add(text,info->sick>0?" Gets sick more often.":" Gets sick less often."); }
}

#endif
