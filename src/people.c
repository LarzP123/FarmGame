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
int is_native(int origin) { return origin==OJIBWE||origin==LAKOTA; }
int french_territory(void);
int near_chicago(int year);

/* These are casting weights for this fictional town. A person's home
   language stays with them even if the borders on the map change. */
int town_origin(int year) {
    int r=rand_range(1,100);
    if (french_territory()) { return r<=51?GERMAN:r<=89?FRENCH:r<=95?IRISH:LOCALFAMILY; }
    if (near_chicago(year)) { return r<=53?GERMAN:r<=87?IRISH:r<=93?FRENCH:LOCALFAMILY; }
    return r<=68?GERMAN:r<=78?IRISH:r<=84?FRENCH:LOCALFAMILY;
}
struct person {
    int born,female,side[2],style,scar,sensitized,origin;
    int quirks[QUIRKSEACH]; /* spots in quirk_table */
    int illness,sick_until; /* a spot in illness_table, and the last harvest it slows them down */
    int mood;               /* 0 to 100 */
};
struct contact {
    struct person person;
    int name,bond;
    int support_start,child_name,pay_support;
    struct person child;
};
#define PENS 3
#define COUSINS 4
/* the farmer's cousins. Their id is what their name goes by, and it stays the same when they come to work for you */
struct cousin {
    struct person person;
    int id,bond,here,wrote; /* the year they're in town, and the year you wrote to them */
};
struct family_story {
    int season,carry,ad,gear,meat,orchard,clubs,dad;
    int animal[PENS],age[PENS];
    int sold;               /* portions of meat you sold this season. The butcher pays less and less */
    struct cousin cousins[COUSINS];
    struct person self,applicant;
    struct contact town[LOCALS];
    int pending,trust,widowed,last_outing;
    int generation,heir;
    int other_parent[2],line_ended;
};
struct family_story life;
const char* local_names[][12]={
    { "Clara","Ruth","Nell","June","Pearl","Alice","Helen","Daisy","Ivy","Mae","Louisa","Ada" },
    { "Greta","Lotte","Anna","Marta","Klara","Elsa","Luise","Frieda","Ida","Johanna","Bertha","Hanna" },
    { "Brigid","Nora","Molly","Maeve","Kathleen","Eileen","Rose","Una","Agnes","Peggy","Nell","Moira" },
    { "Jeanne","Marie","Lucie","Yvonne","Louise","Cecile","Rose","Adele","Camille","Odette","Agathe","Colette" }
};
const char* local_traits[]={ "Spirited","Musical","Quick-witted" };
const char* local_name(int i) {
    return local_names[life.town[i].person.origin][life.town[i].name];
}

int new_side(void) {
    int v=rand_range(0,4095)*2048+rand_range(0,2047),abo=rand_range(0,9);
    return (v&~3)|(abo<5?0:abo<8?1:2);
}

void new_person(struct person* p,int born,int female) {
    p->born=born;p->female=female;
    p->side[0]=new_side();p->side[1]=new_side();
    p->style=rand_range(0,255);p->scar=rand_range(1,9)==1;
    p->sensitized=0;p->origin=LOCALFAMILY;
    pick_quirks(p->quirks,NOQUIRK);
    p->illness=0;p->sick_until=0;p->mood=60;
}

void new_neighbor(struct person* p,int born,int female,int origin) {
    int i;
    new_person(p,born,female);
    p->origin=origin;
    for (i=0;i<2;i++) {
        p->side[i]&=~REDHAIR;
        if (rand_range(1,100)<=(origin==IRISH?54:18)) { p->side[i]|=REDHAIR; }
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
    baby->style=rand_range(0,255);baby->scar=0;baby->sensitized=0;
    /* The household language is learned, independent of physical traits. */
    baby->origin=b->origin;baby->illness=0;baby->sick_until=0;baby->mood=70;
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
    return depth<3?0:depth<4?1:depth<5?2:3;
}
int hair_color(const struct person* p) {
    int tone=feature(p,HAIR);
    if (copies(p,REDHAIR)==2&&tone<5) { return 1; }
    return tone<2?0:tone<4?2:tone<5?3:4;
}
int poor_sleep(const struct person* p) {
    return feature(p,REST)>=5&&(p->style%3)!=0;
}
int pregnancy_loss(struct person* mother,const struct person* baby) {
    /* Prior exposure can affect a later Rh-positive baby. The maternal
       complication roll is separate. All odds here are for game balance. */
    int loss=0;
    if (!copies(mother,RHBIT)&&copies(baby,RHBIT)) {
        if (mother->sensitized) { loss=rand_range(1,100)<=28; }
        if (rand_range(1,100)<=40) { mother->sensitized=1; }
    }
    return loss;
}
int quirk_harvest(const struct person* p) { return quirk_table[p->quirks[0]].harvest+quirk_table[p->quirks[1]].harvest; }
int quirk_morale(const struct person* p) { return quirk_table[p->quirks[0]].morale+quirk_table[p->quirks[1]].morale; }
int quirk_leave(const struct person* p) { return quirk_table[p->quirks[0]].leave+quirk_table[p->quirks[1]].leave; }
int is_sick(const struct person* p,int year) { return p->sick_until>=year; }

/* how much of a normal day's work somebody does, in percent. Being sick and being unhappy both slow you down */
int work_share(const struct person* p,int year) {
    int share=is_sick(p,year)?illness_table[p->illness].left:100;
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
void new_cousin(int i,int year) {
    struct cousin* c=&life.cousins[i];
    int id,born=keep_between(life.self.born+rand_range(-6,7),year-50,year-17);
    do { id=rand_range(0,HANDNAMES*26-1); } while (name_taken(id)||cousin_with_id(id)>=0);
    mem_set(c,0,sizeof(*c));
    c->id=id;c->bond=rand_range(0,2);
    new_neighbor(&c->person,born,worker_female(id),life.self.origin);
    /* they get half of what they look like from the family's side */
    c->person.side[0]=passed_side(&life.self);
}
/* the next name for somebody looking for work, that nobody has yet */
int next_hand_id(int id) {
    do { id=(id+1)%(HANDNAMES*26); } while (hand_index(id)>=0||cousin_with_id(id)>=0);
    return id;
}

void story_start(int year,int applicant) {
    int i;
    mem_set(&life,0,sizeof(life));
    life.pending=NOPERSON;life.heir=NOPERSON;life.trust=3;
    life.dad=rand_range(0,2);
    new_neighbor(&life.self,1782,0,town_origin(year));
    for (i=0;i<LOCALS;i++) { new_contact(i,year,i+3*rand_range(0,3)); }
    new_applicant(applicant,year);
    for (i=0;i<COUSINS;i++) { new_cousin(i,year); }
}
#endif
