#ifndef PEOPLE
#define PEOPLE

#include "traits.c"

/* A playable approximation, not a medical model. Each side has one copy of
   each feature. The two low bits keep one ABO allele together. The other
   markers assort separately. No inherited state goes to the UI as text. */
#define RHBIT 4
#define WAXBIT 8
#define REDHAIR 16
#define CURL 32
#define FRECKLE 64
#define DIMPLE 128
#define EYES 8
#define HAIR 11
#define HEIGHT 14
#define SKIN 17
#define REST 20
#define MASK23 8388607
#define LOCALS 3
#define NOPERSON -1
#define LOCALFAMILY 0
#define GERMAN 1
#define IRISH 2
#define FRENCH 3
#define OJIBWE 4
#define LAKOTA 5
#define NORDIC 6      /* the last three only live in town. See residents.c */
#define SLAVIC 7
#define BLACKFAMILY 8
#define FAMILIES 9
int is_native(int origin) { return origin==OJIBWE||origin==LAKOTA; }
int french_territory(void);
int near_chicago(int year);

#include "peoples.c"
int town_origin(int year) { return year<PEOPLESTART?LOCALFAMILY:peoples_pick(); }
struct person {
    int born,female,side[2],style,scar,sensitized,origin;
    int quirks[QUIRKSEACH]; /* spots in quirk_table */
    int immune;             /* a bit for every sickness in sickness.c they can't get again */
    int illness,sick_until; /* a spot in illness_table, and the last harvest it slows them down */
    int mood;               /* 0 to 100 */
    int gene[2];            /* what they were born with. See genes.c */
    int hidden[2];          /* and what no page ever tells you about */
    int mark;               /* something about their face. A spot in mark_table, and nearly always 0 */
    int lead,dull;          /* how much lead is in them, 0 to 100, and what it did to their head when they were a kid, 0 to 5 */
};
struct contact {
    struct person person;
    int name,bond;
    int cousin;             /* 0, or one more than the id a cousin had */
    int support_start,child_name,pay_support;
    struct person child;
    int book,child_book;    /* their spots in the family book, or 0 */
};
#define ANIMALMOST 31 /* the last kind of animal there is, in animals.c */
#define PENS 6
#define PENNAMES 32
#define COUSINS 4
/* the farmer's cousins. Their id is what their name goes by, and it stays the same when they come to work for you */
struct cousin {
    struct person person;
    int book;               /* their spot in the family book */
    int id,bond,here,wrote; /* the year they're in town, and the year you wrote to them */
};
struct family_story {
    int season,carry,ad,gear,meat,orchard,clubs,dad;
    int animal[PENS],age[PENS];
    int pen_name[PENS],pen_female[PENS];
    int pen_due[PENS];      /* seasons until there are more of them, or 0 */
    struct seed pen_seed[PENS],pen_mate[PENS]; /* what they're made of, two strands like everybody, and the father's */
    int ribbons,fair_year;
    int sold;               /* portions of meat you sold this season. The butcher pays less and less */
    struct cousin cousins[COUSINS];
    struct person self,applicant;
    struct contact town[LOCALS];
    int pending,trust,widowed,last_outing;
    int last_supper; /* the last year you spent an evening with your wife */
    int generation,heir;
    int other_parent[2],other_gene[2],other_hidden[2],line_ended;
    struct person old[4];   /* your grandparents, your father's first */
    int other_man;          /* the year a baby comes that isn't yours, or 0 */
    int died_of;            /* what's about to get the farmer, or 0 when they're just old */
    int farm_from;          /* whose funeral it is when the farm just changed hands */
    int roomers;            /* who lives in the spare room. 1 is your father and 2 is your mother */
    int social_year;        /* the last year you went to something in town */
    int asked_in;           /* the last year anybody brought it up */
    int dad_hand;           /* one more than his id when your father works for you, or 0 */
    struct person parent[2],uncle,wife; /* your father, your mother, your father's brother, and the last woman you married */
};
struct family_story life;
#include "genes.c"
const char* hand_first_name(int id,int origin);
const char* local_names[][12]={
    { "Clara","Ruth","Nell","June","Pearl","Alice","Helen","Daisy","Ivy","Mae","Louisa","Ada" },
    { "Greta","Lotte","Anna","Marta","Klara","Elsa","Luise","Frieda","Ida","Johanna","Bertha","Hanna" },
    { "Brigid","Nora","Molly","Maeve","Kathleen","Eileen","Rose","Una","Agnes","Peggy","Nell","Moira" },
    { "Jeanne","Marie","Lucie","Yvonne","Louise","Cecile","Rose","Adele","Camille","Odette","Agathe","Colette" }
};
/* what people got called when the 1700s were most of what they knew. Men first, then women */
#define OLDNAMES 14
#define OLDNAMEYEAR 1765 /* anybody born before this has one */
const char* old_names[5][2][OLDNAMES]={
    { { "Ezekiel","Jedediah","Obadiah","Nathaniel","Ebenezer","Josiah","Zebulon","Hezekiah","Silas","Thaddeus","Elijah","Barnabas","Increase","Amos" },
      { "Prudence","Patience","Mehitable","Abigail","Deborah","Submit","Thankful","Dorcas","Bathsheba","Keziah","Hepzibah","Charity","Mercy","Tabitha" } },
    { { "Gottlieb","Balthasar","Johann","Wendelin","Ulrich","Kaspar","Matthias","Leopold","Heinrich","Melchior","Christoph","Valentin","Gottfried","Sebastian" },
      { "Kunigunde","Ursula","Apollonia","Barbara","Walburga","Margarete","Dorothea","Sibylla","Ottilie","Gertrud","Magdalena","Veronika","Regina","Katharina" } },
    { { "Cormac","Fergus","Turlough","Diarmuid","Phelim","Eoghan","Cathal","Lorcan","Murtagh","Tadhg","Conor","Malachy","Niall","Art" },
      { "Grainne","Sorcha","Fionnuala","Siobhan","Sadhbh","Honora","Deirdre","Aoife","Orla","Nuala","Bridget","Ailis","Sile","Roisin" } },
    { { "Etienne","Guillaume","Baptiste","Antoine","Jacques","Toussaint","Hyacinthe","Philibert","Nicolas","Gaspard","Bastien","Ambroise","Honore","Mathurin" },
      { "Margot","Genevieve","Therese","Madeleine","Angelique","Perrine","Catherine","Francoise","Charlotte","Gabrielle","Elisabeth","Veronique","Victoire","Perpetue" } },
    { { "Bogumil","Kazimierz","Wladyslaw","Stanislaw","Zbigniew","Mikolaj","Jedrzej","Wawrzyn","Bartosz","Maciej","Szymon","Ignacy","Walenty","Jacek" },
      { "Jadwiga","Zofia","Agnieszka","Katarzyna","Kunegunda","Barbara","Apolonia","Elzbieta","Marianna","Regina","Salomea","Petronela","Brygida","Dorota" } }
};
/* NULL when they're too young for one, or when nobody here wrote those names down */
const char* old_name(const struct person* p,int n) {
    if (p->born>=OLDNAMEYEAR||(p->origin>FRENCH&&p->origin!=SLAVIC)) { return NULL; }
    return old_names[p->origin==SLAVIC?4:p->origin][p->female!=0][n%OLDNAMES];
}
const char* local_traits[]={ "Spirited","Musical","Quick-witted" };
const char* local_name(int i) {
    if (life.town[i].cousin) { return hand_first_name(life.town[i].cousin-1,life.town[i].person.origin); }
    return local_names[life.town[i].person.origin][life.town[i].name];
}

/* things that just happen to some faces. Nobody gets these from their parents */
#define MARKNONE 0
#define MARKROUND 1
#define MARKCLOUDY 2
#define MARKPATCH 3
#define MARKUNIBROW 4
#define MARKCROOKED 5
#define MARKTEETH 6
#define MARKRASH 7
#define MARKSTAIN 8
#define MARKLAZY 9
#define MARKS 10
struct face_mark { const char* name;int from;const char* about; }; /* from is the age it starts to show */
/* Begin comma spacing override so lots of rows fit on a line */
const struct face_mark mark_table[MARKS]={
    { "",0,"" },
    { "Moon face",12,"Swelled up one winter and stayed that way. The doctor says it's glands. He says that about everything." },
    { "Cloudy eye",20,"One eye went white. They say it can still see the weather." },
    { "Eye patch",18,"Lost an eye. The story is different every time." },
    { "One eyebrow",14,"It goes all the way across. It's very good at being surprised." },
    { "Crooked mouth",16,"Half of their face stopped listening one morning. They still whistle." },
    { "Missing teeth",25,"The barber pulled some and a mule got the rest." },
    { "Skin rash",3,"Red and itchy. It comes and goes, and no soap helps." },
    { "Birthmark",0,"Shaped like Ohio, if you squint." },
    { "Lazy eye",4,"One eye looks at you and the other one watches the door." }
};
/* End comma spacing override */
/* about one person in 11 has something */
int roll_mark(void) { return rand_range(1,100)<=9?rand_range(1,MARKS-1):MARKNONE; }
int odd_face(void) { const int odd[4]={ MARKUNIBROW,MARKCROOKED,MARKTEETH,MARKLAZY };return odd[rand_range(0,3)]; }
/* what you can see this year. A rash comes and goes */
int face_mark(const struct person* p,int year) {
    if (year-p->born<mark_table[p->mark].from||(p->mark==MARKRASH&&(year+p->style)%5>2)) { return MARKNONE; }
    return p->mark;
}

int new_side(void) {
    int v=rand_range(0,4095)*2048+rand_range(0,2047),abo=rand_range(0,9);
    return (v&~3)|(abo<5?0:abo<8?1:2);
}

void new_person(struct person* p,int born,int female) {
    p->born=born;p->female=female;
    p->side[0]=new_side();p->side[1]=new_side();
    p->gene[0]=new_gene_side();p->gene[1]=new_gene_side();
    p->hidden[0]=new_hidden_side();p->hidden[1]=new_hidden_side();
    p->style=rand_range(0,255);p->scar=rand_range(1,9)==1;
    p->sensitized=0;p->origin=LOCALFAMILY;p->mark=roll_mark();
    pick_quirks(p->quirks,NOQUIRK);
    p->illness=0;p->sick_until=0;p->mood=60;p->immune=0;p->lead=0;p->dull=0;
}

/* how often a copy of a looks gene is the darker, curlier, taller, hairier one, in percent. It only changes looks */
struct family_looks { int hair,eyes,red,freckle,curl,tall,beard; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct family_looks family_looks[FAMILIES]={
    { 48,45,16,15,40,50,45 }, { 24,22,6,10,20,60,92 }, { 34,25,90,88,60,45,60 }, { 74,72,4,10,50,38,75 },
    { 95,95,0,0,5,50,10 }, { 95,95,0,0,5,55,10 }, { 8,8,6,20,15,72,75 }, { 52,45,4,10,25,52,70 }, { 98,96,0,3,100,55,60 }
};
/* End comma spacing override */

int gene_leans(int bits,int bit,int odds) { return rand_range(1,100)<=odds?bits|bit:bits&~bit; }

void new_neighbor(struct person* p,int born,int female,int origin) {
    const struct family_looks *looks=&family_looks[origin];
    int i,n;
    new_person(p,born,female);
    p->origin=origin;
    for (i=0;i<2;i++) {
        for (n=0;n<3;n++) {
            p->side[i]=gene_leans(p->side[i],1<<(HAIR+n),looks->hair);
            p->side[i]=gene_leans(p->side[i],1<<(EYES+n),looks->eyes);
            p->side[i]=gene_leans(p->side[i],1<<(HEIGHT+n),looks->tall);
        }
        p->side[i]=gene_leans(p->side[i],REDHAIR,looks->red);
        p->side[i]=gene_leans(p->side[i],FRECKLE,looks->freckle);
        p->side[i]=gene_leans(p->side[i],CURL,looks->curl);
        p->gene[i]=gene_leans(p->gene[i],1<<GENEBEARD,looks->beard);
    }
}

int passed_side(const struct person* p) {
    int mask=rand_range(0,4095)*2048+rand_range(0,2047);
    mask=(mask&~3)|((mask&1)?3:0);
    return (p->side[0]&mask)|(p->side[1]&~mask);
}

void inherit_person(struct person* baby,const struct person* a,const struct person* b,int born,int female) {
    baby->born=born;baby->female=female;
    baby->side[0]=passed_side(a);baby->side[1]=passed_side(b);
    inherit_genes(baby,a,b);
    baby->style=rand_range(0,255);baby->scar=0;baby->sensitized=0;baby->mark=roll_mark();
    /* both sides too much alike, and it shows on some of them */
    if (!baby->mark&&gene_flaws(baby)>=3&&rand_range(1,4)==1) { baby->mark=odd_face(); }
    /* they go by their father's name, and talk and dress like his side */
    baby->origin=a->origin;baby->immune=0;baby->illness=0;baby->sick_until=0;baby->mood=70;baby->dull=0;baby->lead=b->lead/2;
    /* they pick up one habit from a parent, and the other is all their own */
    pick_quirks(baby->quirks,(rand_range(0,1)?a:b)->quirks[rand_range(0,QUIRKSEACH-1)]);
}

int copies(const struct person* p,int bit) {
    return ((p->side[0]&bit)!=0)+((p->side[1]&bit)!=0);
}
int feature(const struct person* p,int shift) {
    return copies(p,1<<shift)+copies(p,2<<shift)+copies(p,4<<shift);
}
int eye_color(const struct person* p) {
    int depth=feature(p,EYES)+copies(p,1<<EYES);
    if (is_native(p->origin)||p->origin==BLACKFAMILY) { return 3; }
    return depth<3?0:depth<4?1:depth<5?2:3;
}
int hair_color(const struct person* p) {
    int tone=feature(p,HAIR);
    if (is_native(p->origin)||p->origin==BLACKFAMILY) { return 4; }
    if (copies(p,REDHAIR)==2&&tone<5) { return 1; }
    return tone<2?0:tone<4?2:tone<5?3:4;
}
int poor_sleep(const struct person* p) {
    return feature(p,REST)>=5&&(p->style%3)!=0;
}
/* does the mother's blood fight the baby's? Somebody with type O fights A and B */
int blood_clash(const struct person* mother,const struct person* baby) {
    return !(mother->side[0]&3)&&!(mother->side[1]&3)&&((baby->side[0]&3)||(baby->side[1]&3));
}
int pregnancy_loss(struct person* mother,const struct person* baby) {
    /* A mother without the Rh marker can learn to fight a baby who has it. The first baby is mostly safe and the later
       ones aren't. How hard her body fights is in her genes. When their blood types clash too, hers cleans up the
       baby's cells before it learns anything. All odds here are for game balance. */
    int loss=0,fight=hidden_copies(mother,HIDDEFENSE),clash=blood_clash(mother,baby);
    if (!copies(mother,RHBIT)&&copies(baby,RHBIT)) {
        if (mother->sensitized) { loss=rand_range(1,100)<=18+12*fight; }
        if (rand_range(1,100)<=(clash?6:24+14*fight)) { mother->sensitized=1; }
    }
    if (clash&&rand_range(1,100)<=1+2*fight) { loss=1; }
    /* a baby who gets both copies of a lot of flaws might not make it */
    if (gene_flaws(baby)>=4&&rand_range(1,100)<=30) { loss=1; }
    if (mother->lead>=30&&rand_range(1,100)<=mother->lead/4) { loss=1; }
    return loss;
}
int quirk_harvest(const struct person* p) { return quirk_table[p->quirks[0]].harvest+quirk_table[p->quirks[1]].harvest; }
int quirk_morale(const struct person* p) { return quirk_table[p->quirks[0]].morale+quirk_table[p->quirks[1]].morale; }
int quirk_leave(const struct person* p) { return quirk_table[p->quirks[0]].leave+quirk_table[p->quirks[1]].leave; }
int is_sick(const struct person* p,int year) { return p->sick_until>=year; }

/* how much of a normal day's work somebody does, in percent. Being sick and being unhappy both slow you down */
int work_share(const struct person* p,int year) {
    int share=is_sick(p,year)?illness_table[p->illness].left:100;
    share=share*(100+born_work(p))/100;
    if (p->lead>=30) { share-=share*p->lead/250; }
    if (p->mood<MOODLOW) { share-=share/5; }
    if (p->mood>=MOODHIGH) { share+=share/10; }
    return share;
}
int farmer_age(int year) { return bigger(0,year-life.self.born); }
int owner_work(int year) {
    int age=farmer_age(year);
    if (age<18) { return 10; } /* one caretaker works the land */
    return bigger(1,(keep_between(OWNERWORK-bigger(0,age-40)/3,5,OWNERWORK)*work_share(&life.self,year)+50)/100);
}

void new_contact(int i,int year,int name) {
    struct contact* c=&life.town[i];
    int origin=town_origin(year);
    if (i==0&&french_territory()) { origin=FRENCH; }
    if (i==1&&near_chicago(year)) { origin=IRISH; }
    if (i==2) { origin=GERMAN; }
    mem_set(c,0,sizeof(*c));c->name=name;
    new_neighbor(&c->person,year-rand_range(18,25),1,origin);
}
int worker_female(int id) {
    const char* sex="01010010101010101010100101";
    return sex[id%HANDNAMES]=='1';
}
void new_applicant(int id,int year) {
    int origin=town_origin(year);
    new_neighbor(&life.applicant,year-rand_range(18,38),worker_female(id),origin);
}

/* does a cousin already go by this name? */
int cousin_with_id(int id) {
    int i;
    for (i=0;i<COUSINS;i++) { if (life.cousins[i].id==id) { return i; } }
    return NOPERSON;
}
int hand_index(int id);
int name_taken(int id);
int kin_next_cousin(int year);
int kin_lost_cousin(int id,int year);
void kin_cousin_is(struct cousin* c,int book);
void new_cousin(int i,int year) {
    struct cousin* c=&life.cousins[i];
    struct person aunt;
    int id,book=kin_next_cousin(year),born=keep_between(life.self.born+rand_range(-6,7),year-50,year-17);
    if (book) { kin_cousin_is(c,book);return; }
    do { id=rand_range(0,HANDNAMES*26-1); } while (name_taken(id)||cousin_with_id(id)>=0);
    book=kin_lost_cousin(id,year);
    if (book) { kin_cousin_is(c,book);return; }
    mem_set(c,0,sizeof(*c));
    c->id=id;c->bond=rand_range(0,2);
    /* your uncle's kid, so some of what you got from your father they got too */
    new_neighbor(&aunt,born-26,1,life.self.origin);
    inherit_person(&c->person,&life.uncle,&aunt,born,worker_female(id));
    c->person.mood=60;
}
/* the next name for somebody looking for work, that nobody has yet. Only men do */
int next_hand_id(int id) {
    do { id=(id+1)%(HANDNAMES*26); } while (worker_female(id)||hand_index(id)>=0||cousin_with_id(id)>=0);
    return id;
}

void kin_clear(void);
void kin_start(int year);
/* about one game in 25, the family tree goes around in a circle. How much of one:
1 your grandfathers were brothers
2 and your grandmothers were sisters, so there are only four great-grandparents
3 and those four were cousins of each other already, sort of. One pair of them were brother and sister
4 your mother is your father's niece, so his parents are your grandparents and your great-grandparents
5 your father is your mother's father too. Everybody is grown in all of these */
#define CIRCLEODDS 25
#define ROOTSOLD 6
struct person roots_old[ROOTSOLD]; /* two couples, and the couple one of each came from. kin_start puts them in the book */
int circle=0;
/* what somebody was born with that makes a farm harder */
int born_bad(const struct person* p) {
    int n,count=0;
    for (n=BORNDEAF;n<=BORNFRAIL;n++) { count+=born_with(p,n)!=0; }
    return count;
}
void circle_start(int origin) {
    struct person* r=roots_old;
    int n,k,tries,bad=rand_range(1,100)<=85;
    n=rand_range(1,10);circle=n<=3?1:n<=5?2:n<=7?3:n<=9?4:5;
    for (n=0;n<ROOTSOLD;n++) { new_neighbor(&r[n],n<4?1700+n*2:1668+n,n%2,origin); }
    /* everybody carries something. Usually you only get one copy */
    for (n=0;n<ROOTSOLD;n++) { for (k=0;k<2;k++) { r[n].gene[k]|=1<<rand_range(GENEDEAF,GENEFITS);r[n].gene[k]|=1<<rand_range(GENEFLAWS,GENEFLAWS+FLAWS-1); } }
    if (circle==3) { inherit_person(&r[0],&r[4],&r[5],1700,0);inherit_person(&r[3],&r[4],&r[5],1706,1); }
    if (circle>3) {
        /* the generations don't line up in these, so they're made one at a time */
        n=circle==4?1715:1708;
        life.old[0]=r[0];life.old[0].born=n;life.old[1]=r[1];life.old[1].born=n+3;life.old[3]=r[3];life.old[3].born=1737;
        for (tries=0;tries<80;tries++) {
            inherit_person(&life.parent[0],&life.old[0],&life.old[1],circle==4?1752:1735,0);
            if (circle==4) { inherit_person(&life.old[2],&life.old[0],&life.old[1],1736,0); } else { life.old[2]=life.parent[0]; }
            inherit_person(&life.parent[1],&life.old[2],&life.old[3],1757,1);
            inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);
            if (!bad||born_bad(&life.self)) { break; }
        }
    }
    for (tries=0;tries<80&&circle<4;tries++) {
        inherit_person(&life.old[0],&r[0],&r[1],1728,0);inherit_person(&life.old[2],&r[0],&r[1],1732,0);
        if (circle>1) { inherit_person(&life.old[1],&r[2],&r[3],1731,1);inherit_person(&life.old[3],&r[2],&r[3],1735,1); }
        inherit_person(&life.parent[0],&life.old[0],&life.old[1],1755,0);
        inherit_person(&life.parent[1],&life.old[2],&life.old[3],1758,1);
        inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);
        if (!bad||born_bad(&life.self)) { break; }
    }
    if (bad&&!life.self.mark&&rand_range(0,1)) { life.self.mark=odd_face(); }
    inherit_person(&life.uncle,&life.old[0],&life.old[1],circle>3?1747:1757,0);
    life.wife=life.parent[1];life.self.mood=60;
}

/* where your family's from. Mostly Germany */
int family_start(void) {
    int roll=rand_range(1,100);
    return roll<=80?GERMAN:roll<=85?FRENCH:roll<=90?LOCALFAMILY:roll<=95?SLAVIC:IRISH;
}

void story_start(int year,int applicant) {
    struct person grandpa,grandma;
    int i;
    mem_set(&life,0,sizeof(life));kin_clear();
    life.pending=NOPERSON;life.heir=NOPERSON;life.trust=3;
    life.dad=rand_range(0,2);
    /* the town's first 50 years of who lives there */
    peoples_start();
    for (i=PEOPLESTART;i<1800;i++) { peoples_year(i); }
    i=family_start();
    new_neighbor(&grandpa,1728,0,i);new_neighbor(&grandma,1731,1,i);
    /* every family has something in it */
    grandpa.gene[0]|=1<<rand_range(GENEDEAF,GENEFITS);grandma.gene[0]|=1<<rand_range(GENEDEAF,GENEFITS);
    inherit_person(&life.parent[0],&grandpa,&grandma,1755,0);inherit_person(&life.uncle,&grandpa,&grandma,1757,0);
    life.old[0]=grandpa;life.old[1]=grandma;
    new_neighbor(&life.old[2],1732,0,i);new_neighbor(&life.old[3],1735,1,i);
    inherit_person(&life.parent[1],&life.old[2],&life.old[3],1758,1);life.wife=life.parent[1];
    inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);life.self.mood=60;
    circle=0;
    if (rand_range(1,CIRCLEODDS)==1) { circle_start(life.self.origin); }
    for (i=0;i<LOCALS;i++) { new_contact(i,year,i+3*rand_range(0,3)); }
    new_applicant(applicant,year);
    for (i=0;i<COUSINS;i++) { new_cousin(i,year); }
    kin_start(year);
}
#include "residents.c"
#endif
