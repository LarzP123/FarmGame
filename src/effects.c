#ifndef EFFECTS
#define EFFECTS

extern unsigned long my_strlen(const char* s);
extern int print_int(int num);
extern int print_char(char* c);

#include "gfx.c"
#include "initfarmsetup.c"

/*
Effects are things that last a while after a random event, like a drought or a bank loan.
They're kept in a linked list and every year their duration ticks down until they go away.
target says what they hit: a farm's letter, a crop's spot in the crop list, or ALLTARGETS for everything.
Percent effects stack by multiplying, so two 50% harvests makes a 25% harvest.
Effects that last EFFECTFOREVER years never tick down. Something has to end them, like buying an Aqueduct.
*/

#define ALLTARGETS -1
#define EFFECTFOREVER 999
#define EFFECTWAR 99    /* lasts as long as a war goes. politics.c puts it back to 99 every year until the war's over */

/* farm effects. target is a farm's letter */
#define EFFECTDROUGHT 0   /* the farm makes $0 */
#define EFFECTHARVEST 1   /* the farm makes magnitude percent of normal */
/* crop effects. target is the crop's spot in the list */
#define EFFECTBUGS 2      /* nobody can plant it, and rivals only harvest half */
#define EFFECTBLIGHT 3    /* it rots in the field. Your farms make $0 from it and rivals only harvest half */
#define EFFECTDEMAND 4    /* townsfolk want magnitude percent of what they normally do */
#define EFFECTCRASH 5     /* it sells for $0 */
#define EFFECTRIVALS 6    /* rivals and merchants bring in magnitude percent of what they normally do */
/* everything effects */
#define EFFECTLOAN 7      /* pay magnitude every year */
#define EFFECTLANDPRICE 8 /* farms cost magnitude more to buy and sell */
#define EFFECTWEATHER 9   /* everybody's harvest weather is magnitude percent of normal */
#define EFFECTEXPENSES 10 /* every farm costs magnitude more to run each year */
/* another farm effect. It's like a drought, but an Aqueduct fixes it */
#define EFFECTNOWATER 11  /* the farm makes $0 */

#define EFFECTNAMELEN 32

struct effect {
    int category;
    int duration;  /* years left */
    int magnitude;
    int target;
    char name[EFFECTNAMELEN]; /* a copy, not a pointer, so it can be saved and loaded */
    struct effect* next_effect;
};

/* ─── text building, used for event and effect text ─────────────── */

void text_add(char* text,const char* add) {
    copy_string(text+my_strlen(text),(char*)add);
}

void text_add_int(char* text,int num) {
    char num_buf[12];
    int_to_str(num,num_buf);
    text_add(text,num_buf);
}

void text_add_char(char* text,char add) {
    char char_buf[2];
    char_buf[0]=add;char_buf[1]='\0';
    text_add(text,char_buf);
}

/* builds "1-New Game, 2-How to Play. What do: " */
void options_prompt(char* prompt,const char** options,int option_count) {
    int n;
    prompt[0]='\0';
    for (n=0;n<option_count;n++) {
        if (n>0) { text_add(prompt,", "); }
        text_add_int(prompt,n+1);text_add(prompt,"-");text_add(prompt,tr(options[n]));
    }
    text_add(prompt,". ");text_add(prompt,tr("What do"));text_add(prompt,": ");
}

/* ─── effects ──────────────────────────────────────────────────── */

struct effect* add_effect(struct effect* effects,int category,int duration,int magnitude,int target,const char* name) {
    struct effect *new_effect;
    /* the same thing twice just lasts longer. The creek can't dry up while it's dry */
    for (new_effect=effects;new_effect!=NULL;new_effect=new_effect->next_effect) {
        if (new_effect->category!=category||new_effect->target!=target||new_effect->magnitude!=magnitude||!same_text(new_effect->name,name)) { continue; }
        if (new_effect->duration!=EFFECTFOREVER&&(duration==EFFECTFOREVER||duration>new_effect->duration)) { new_effect->duration=duration; }
        return effects;
    }
    new_effect=(struct effect*)mem_alloc(sizeof(struct effect));
    new_effect->category=category;
    new_effect->duration=duration;
    new_effect->magnitude=magnitude;
    new_effect->target=target;
    if (my_strlen(name)<EFFECTNAMELEN) { copy_string(new_effect->name,(char*)name); } else { copy_string(new_effect->name,"Something"); }
    new_effect->next_effect=effects;
    return new_effect;
}

int effect_hits(struct effect* effect,int category,int target) {
    return effect->category==category&&(effect->target==target||effect->target==ALLTARGETS||target==ALLTARGETS);
}

int effect_active(struct effect* effects,int category,int target) {
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { return 1; }
        effects=effects->next_effect;
    }
    return 0;
}

int effect_total(struct effect* effects,int category,int target) {
    int total=0;
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { total+=effects->magnitude; }
        effects=effects->next_effect;
    }
    return total;
}

int effect_percent(struct effect* effects,int category,int target,int value) {
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { value=value*effects->magnitude/100; }
        effects=effects->next_effect;
    }
    return value;
}

int effect_targets_farm(int category) {
    return category==EFFECTDROUGHT||category==EFFECTHARVEST||category==EFFECTNOWATER;
}

int effect_targets_crop(int category) {
    return category>=EFFECTBUGS&&category<=EFFECTRIVALS;
}

struct crop* crop_at(struct crop* crops,int index) {
    while (crops!=NULL&&index-->0) { crops=crops->next_crop; }
    return crops;
}

/* builds something like "Drought on Farm B (2 years left)" */
void effect_description(char* text,struct effect* effect,struct crop* crops) {
    struct crop *target_crop;
    text[0]='\0';
    text_add(text,effect->name);
    if (effect->target!=ALLTARGETS&&effect_targets_farm(effect->category)) {
        text_add(text," ");text_add(text,tr("on Farm"));text_add(text," ");
        text_add_char(text,(char)effect->target);
    }
    target_crop=crop_at(crops,effect->target);
    if (effect->target!=ALLTARGETS&&effect_targets_crop(effect->category)&&target_crop!=NULL) {
        text_add(text," (");text_add(text,tr(target_crop->name));text_add(text,")");
    }
    if (effect->category==EFFECTLOAN) { text_add(text,": $");text_add_int(text,effect->magnitude);text_add(text," ");text_add(text,tr("a year")); }
    if (effect->category==EFFECTLANDPRICE) {
        text_add(text,": ");text_add(text,tr("farms"));text_add(text,(effect->magnitude>=0)?" +$":" -$");text_add_int(text,abs_val(effect->magnitude));
    }
    if (effect->category==EFFECTEXPENSES) {
        text_add(text,": ");text_add(text,(effect->magnitude>=0)?"+$":"-$");text_add_int(text,abs_val(effect->magnitude));text_add(text," ");text_add(text,tr("per farm"));
    }
    if (effect->category==EFFECTDEMAND||effect->category==EFFECTRIVALS||effect->category==EFFECTWEATHER) {
        text_add(text,effect->category==EFFECTDEMAND?": people want ":effect->category==EFFECTRIVALS?": other farms bring in ":": harvests are ");
        text_add_int(text,effect->magnitude);text_add(text,"% of normal");
    }
    if (effect->duration>=EFFECTFOREVER) {
        text_add(text," - ");text_add(text,tr("until you do something about it"));
    } else if (effect->duration>=EFFECTWAR-1) {
        text_add(text," - ");text_add(text,tr("while the war goes on"));
    } else if (effect->duration==1) {
        text_add(text," - ");text_add(text,tr("this year"));
    } else {
        text_add(text," - ");text_add_int(text,effect->duration);text_add(text," ");text_add(text,tr("years left"));
    }
}

void print_effects(struct effect* effects,struct crop* crops) {
    char text[200];
    if (effects!=NULL) { say("Ongoing:\n"); }
    while (effects!=NULL) {
        effect_description(text,effects,crops);
        say(" ~ ");say(text);say("\n");
        effects=effects->next_effect;
    }
}

/* every effect gets one year closer to ending. Returns the new start of the list */
struct effect* tick_effects(struct effect* effects) {
    struct effect *effect_iter=effects,*prev_effect=NULL,*next;
    while (effect_iter!=NULL) {
        next=effect_iter->next_effect;
        if (effect_iter->duration<EFFECTFOREVER) { effect_iter->duration--; }
        if (effect_iter->duration<=0) {
            if (effect_iter->duration==0) {
                say(effect_iter->name);say(" is over.\n");
            }
            if (prev_effect==NULL) { effects=next; } else { prev_effect->next_effect=next; }
            mem_free(effect_iter);
        } else {
            prev_effect=effect_iter;
        }
        effect_iter=next;
    }
    return effects;
}

/* gets rid of every effect in a category that hits target. Returns the new start of the list */
struct effect* remove_effects(struct effect* effects,int category,int target) {
    struct effect *effect_iter=effects,*prev_effect=NULL,*next;
    while (effect_iter!=NULL) {
        next=effect_iter->next_effect;
        if (effect_iter->category==category&&effect_iter->target==target) {
            if (prev_effect==NULL) { effects=next; } else { prev_effect->next_effect=next; }
            mem_free(effect_iter);
        } else {
            prev_effect=effect_iter;
        }
        effect_iter=next;
    }
    return effects;
}

/* a farm got sold or wrecked. Its letter might get used again, so nothing should stick around for it */
struct effect* forget_farm(struct effect* effects,char name) {
    effects=remove_effects(effects,EFFECTDROUGHT,name);
    effects=remove_effects(effects,EFFECTHARVEST,name);
    return remove_effects(effects,EFFECTNOWATER,name);
}

/* forever effects in a category start counting down. Returns how many there were */
int end_forever_effects(struct effect* effects,int category,int duration) {
    int count=0;
    for (;effects!=NULL;effects=effects->next_effect) {
        if (effects->category==category&&effects->duration>=EFFECTFOREVER) { effects->duration=duration;count++; }
    }
    return count;
}

#endif
