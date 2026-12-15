#ifndef INITFARMSETUP
#define INITFARMSETUP

#define NULL ((void *)0)

extern int print_text(const char* s);
extern void copy_string(char* s,char* d);
extern void* mem_alloc(unsigned long size);
extern void  mem_free(void* ptr);

#define MINERALCOUNT 5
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

#define MAXFARMS 26 /* one for every letter */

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

    /* new farms get the first letter nobody is using */
    while (name<='Z'&&farm_name_used(farms,name)) { name++; }
    if (name>'Z') {
        print_text("You can't run more than 26 farms. There aren't any letters left.\n");
        return farms;
    }

    new_farm=(struct farm*)mem_alloc(sizeof(struct farm));
    if (new_farm==NULL) {
        print_text("Memory allocation failed\n");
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
    int crop_length=4;
    struct crop *crops=(struct crop*)mem_alloc(crop_length*sizeof(struct crop));
    struct crop *crop_iter=crops;

    set_crop(crop_iter,"Corn",0,1,40,YELLOW);
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Beans",1,2,40,GREEN);
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Squash",3,4,40,RED);
    crop_iter->next_crop=crop_iter+1;
    crop_iter=crop_iter->next_crop;
    set_crop(crop_iter,"Potatoes",4,0,40,CYAN);
    crop_iter->next_crop=NULL;

    return crops;
}

#endif
