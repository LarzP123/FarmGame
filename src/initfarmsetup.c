#ifndef INITFARMSETUP
#define INITFARMSETUP

#define NULL ((void *)0)

extern int print_text(const char* s);
extern int print_char(char* c);
extern void copy_string(char* s,const char* d);
extern void* mem_alloc(unsigned long size);
extern void  mem_free(void* ptr);

#define MINERALCOUNT 5
#define MINERALMAX 10    /* 100% */
#define FIRSTCROPS 5      /* a new game makes these together, in one block of memory */
#define FARMRESTING -2   /* current_crop when a farm is taking a year off */
const char mineral_names[MINERALCOUNT][3]={ "N","K","Mo","P","C" };
const unsigned int mineral_colors[MINERALCOUNT]={ RED,GREEN,BLUE,MAGENTA,YELLOW };

struct farm {
    int minerals[MINERALCOUNT];
    int current_crop;
    int upgrades; /* things from the General Store built on this farm. Bit n is item n */
    int has_oil;
    char name;
    struct farm* next_farm;
};

/* One year of a crop's market. These are kept newest first so graphs can look back in time */
struct crop_year {
    int year;
    int price;
    int supply;
    int demand;
    int rival_farms;
    struct crop_year* next_year;
};

struct crop {
    int price;
    int base_price;  /* what it sells for when supply matches demand */
    int mineral_add;
    int mineral_del;
    int taste;       /* how many farms worth of it every 1000 townsfolk want to eat each year */
    int rival_farms; /* how many farms other farmers are growing it on */
    int supply;
    int demand;
    unsigned int color;
    char name[12];
    struct crop_year* history;
    struct crop* next_crop;
};

#define MAXFARMS 7
#define LEGACYFARMS 26 /* keep the land and letters of older saves */

int count_farms(struct farm* farms) {
    int count=0;
    while (farms!=NULL) { count++;farms=farms->next_farm; }
    return count;
}

int farm_name_used(struct farm* farms,char name) {
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farms->name==name) { return 1; }
    }
    return 0;
}

struct farm* add_farm(struct farm* farms) {
    int i;
    char name='A';
    struct farm *new_farm;

    if (count_farms(farms)>=MAXFARMS) { return farms; }
    /* new farms get the first letter nobody is using */
    while (name<='Z'&&farm_name_used(farms,name)) { name++; }
    if (name>'Z') {
        say("No farm name available.\n");
        return farms;
    }

    new_farm=(struct farm*)mem_alloc(sizeof(struct farm));
    if (new_farm==NULL) {
        say("Memory allocation failed\n");
        return farms;
    }

    new_farm->current_crop=0;
    new_farm->upgrades=0;
    new_farm->has_oil=0;
    new_farm->name=name;

    for (i=0;i<MINERALCOUNT;i++) {
        new_farm->minerals[i]=2;
    }

    new_farm->next_farm=farms;
    return new_farm;
}

/* minerals stay between 0% and 100% */
void add_mineral(struct farm* farm,int mineral,int amount) {
    farm->minerals[mineral]+=amount;
    if (farm->minerals[mineral]<0) { farm->minerals[mineral]=0; }
    if (farm->minerals[mineral]>MINERALMAX) { farm->minerals[mineral]=MINERALMAX; }
}

int wetness[26];
int soil_percent(struct farm* farm,struct crop* crop) {
    int gap=wetness[farm->name-'A']-40-crop->mineral_del*8;
    return 110-(gap<0?-gap:gap);
}

/* a farm taking the year off. Its two lowest minerals come back a little */
void rest_farm(struct farm* farm) {
    int n,lowest=0,second;
    for (n=1;n<MINERALCOUNT;n++) {
        if (farm->minerals[n]<farm->minerals[lowest]) { lowest=n; }
    }
    second=(lowest==0)?1:0;
    for (n=0;n<MINERALCOUNT;n++) {
        if (n!=lowest&&farm->minerals[n]<farm->minerals[second]) { second=n; }
    }
    add_mineral(farm,lowest,1);
    add_mineral(farm,second,1);
    say("Farm ");print_char(&farm->name);say(" rested this year. Its ");
    print_text(mineral_names[lowest]);say(" and ");print_text(mineral_names[second]);say(" went up 10%\n");
}

int same_text(const char* text_1,const char* text_2) {
    while (*text_1!='\0'&&*text_1==*text_2) { text_1++;text_2++; }
    return *text_1==*text_2;
}

void set_crop(struct crop* crop_iter,char* name,int mineral_add,int mineral_del,int base_price,unsigned int color) {
    copy_string(crop_iter->name,name);
    crop_iter->mineral_add=mineral_add;
    crop_iter->mineral_del=mineral_del;
    crop_iter->base_price=base_price;
    crop_iter->price=base_price;
    crop_iter->color=color;
    crop_iter->taste=10;
    crop_iter->rival_farms=9;
    crop_iter->supply=0;
    crop_iter->demand=0;
    crop_iter->history=NULL;
}

struct crop* create_initial_crops() {
    int crop_length=FIRSTCROPS;
    struct crop *crops=(struct crop*)mem_alloc(crop_length*sizeof(struct crop));
    struct crop *crop_iter=crops;

    /* The first four go in a circle: Beans make N, Corn turns N into C, Squash turns C into K, Potatoes turn K into P, and Beans need P.
    Corn pays the best but eats Nitrogen, so you need Beans to keep it going */
    set_crop(crop_iter,"Corn",4,0,50,YELLOW);
    crop_iter->taste=12;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Beans",0,3,30,GREEN);
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Squash",1,4,35,RED);
    crop_iter->taste=9;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Potatoes",3,1,45,CYAN);
    crop_iter->taste=11;
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    /* Tobacco sells for a lot, but it wears the soil out and it takes a while before everybody in town smokes */
    set_crop(crop_iter,"Tobacco",2,1,65,OLIVE);
    crop_iter->taste=6;
    crop_iter->next_crop=NULL;

    return crops;
}

#endif
