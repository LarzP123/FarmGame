#ifndef PETSFILE
#define PETSFILE

/* Cats pick somebody and then live there. Dogs do too, but they tell you about it. Cats eat the mice that eat the grain */

/* Begin comma spacing override so lots of rows fit on a line */
#define PETNAMES 32
const char* pet_names[PETNAMES]={ "Gravy","Mister","Button","Colonel","Soup","Biscuit","Judge","Pepper","Barrel","Duchess","Turnip","Sunday","Noodle","Governor","Mud","Pickles",
    "Aunt Carol","Boots","Trouble","Deacon","Dumpling","Whiskers","Nobody","Sergeant","Ham","Potato","Lady","The Bishop","Crumb","Rascal","Not Ours","Steve" };
/* End comma spacing override */
void add_pet(char* text,int x) { if (in_range(x%100,PETNAMES)) { text_add(text,pet_names[x%100]);text_add(text,x>=100?" the dog":" the cat"); } }
int pack_pet(int n) { return world.pet[n].name+(world.pet[n].dog?100:0); }
int pets_of(int rec,int dog) { int n,sum=0;for (n=0;n<PETS;n++) { sum+=world.pet[n].used&&world.pet[n].owner==rec&&(dog<0||world.pet[n].dog==dog); } return sum; }
int cat_count() { int n,sum=0;for (n=0;n<PETS;n++) { sum+=world.pet[n].used&&!world.pet[n].dog; } return sum; }
int new_pet(int dog,int owner,int year) {
    int n;
    for (n=0;n<PETS&&world.pet[n].used;n++) { }
    if (n==PETS) { return -1; }
    mem_set(&world.pet[n],0,sizeof(struct pet));world.pet[n].used=1;world.pet[n].dog=dog;world.pet[n].name=rand_range(0,PETNAMES-1);world.pet[n].color=rand_range(0,4);world.pet[n].born=year;world.pet[n].owner=owner;
    return n;
}
void pets_year(int year) {
    int n,i,k,cats=cat_count(),caught=0,house;
    if (cats<2&&rand_range(0,1)) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY) { new_pet(0,rec_of(i),year); } }
    if (rand_range(1,100)<=18) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&!pets_of(rec_of(i),1)) { new_pet(1,rec_of(i),year); } }
    for (n=0;n<PETS;n++) {
        struct pet *p=&world.pet[n];
        if (!p->used) { continue; }
        i=spot_of(p->owner);
        /* nobody home. They walk around until somebody drops something */
        if (p->owner!=RECYOU&&i==NOBODY) {
            i=pick_resident(year,0,NOBODY);p->owner=0;
            if (i!=NOBODY&&world.soul[i].nature[NATUREKIND]>=35) { p->owner=rec_of(i);if (p->dog&&rand_range(1,4)==1) { deed_add(DEEDPETMOVED,rec_of(i),0,pack_pet(n)); } } else { i=NOBODY; }
        }
        if (!p->dog) { k=rand_range(2,9)+(year-p->born<9?3:0);p->catches+=k;caught+=k; }
        if (i!=NOBODY) {
            world.soul[i].stress=bigger(world.soul[i].stress-(p->dog?4:3),0);world.soul[i].need[NEEDCOMPANY]=smaller(world.soul[i].need[NEEDCOMPANY]+10,100);
            if (p->dog&&!p->saved&&rand_range(1,1000)<=6) { p->saved=year;deed_add(DEEDDOGSAVED,p->owner,0,pack_pet(n)); }
        } else if (p->owner==RECYOU) { world.mind.stress=bigger(world.mind.stress-3,0);world.mind.need[NEEDCOMPANY]=smaller(world.mind.need[NEEDCOMPANY]+8,100); }
        if (!p->dog&&cats<16&&year-p->born>=1&&rand_range(1,100)<=smaller(8+world.wild.now[WILDMICE]/40,24)) { for (k=rand_range(1,3);k>0;k--) { if (new_pet(0,k==1?p->owner:0,year)>=0) { cats++; } } }
        if (year-p->born>=rand_range(8,p->dog?15:18)) {
            if (i!=NOBODY) { world.soul[i].stress=smaller(world.soul[i].stress+7,100); }
            if (p->saved||p->catches>=110||(p->owner==RECYOU)) { deed_add(DEEDPETDIED,p->owner==0?0:p->owner,0,pack_pet(n)); }
            if (p->owner==RECYOU) { world.mind.stress=smaller(world.mind.stress+10,100); }
            mem_set(p,0,sizeof(*p));
        }
    }
    world.wild.now[WILDMICE]=bigger(world.wild.now[WILDMICE]-caught/2,20);
    for (n=0;n<PETS;n++) { house=world.pet[n].used?pets_of(world.pet[n].owner,0):0;if (house>=6&&world.pet[n].owner>RECYOU&&rand_range(1,60)==1) { deed_add(DEEDCATHOUSE,world.pet[n].owner,0,house);break; } }
}
int pets_fine() { int n;for (n=0;n<PETS;n++) { if (!in_range(world.pet[n].name,PETNAMES)||!in_range(world.pet[n].owner,RECORDS)||!in_range(world.pet[n].color,5)||!in_range(world.pet[n].dog,2)) { return 0; } } return 1; }

#endif
