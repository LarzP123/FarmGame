#ifndef SAVE
#define SAVE

#include "trade.c"

/* The menus before and after a game, and saving it */

/* ═══ the menus before and after a game ═════════════════════════════════ */

extern void print_bytes(const char* buf,int size);

/*
The title screen, setting up a new game, How to Play, and the end of the game.
*/

#define MENUNEWGAME 1
#define MENULOAD 2
#define MENUHOWTO 3
#define MENUSETTINGS 4
#define MENUQUIT 5
#define MENUCOUNT 5

#define HOWTOPAGES 5
#define HOWTOPARTS 4        /* C only promises 509 letters in one string, so long pages come in parts */
#define RANKCOUNT 7

/* clears the terminal. The log just gets a blank line, so it reads top to bottom when it's printed back out */
void clear_screen() {
    print_bytes("\033[2J\033[H",7);
    log_bytes("\n",1);
}

/* waits for them to pick 1 to option_count from the terminal or a button. Draw the buttons first */
int wait_for_pick(const char* prompt,int option_count,int* ans) {
    say(prompt);
    *ans=0;
    while (*ans==0) {
        ui_wait(ans);
        if (*ans>option_count||*ans<0) {
            feedback_update("That number isn't one of the choices.\n");
            *ans=0;
            say(prompt);
        }
    }
    free_buttons();
    return *ans;
}

/* ─── the title screen ──────────────────────────────────────────── */

const char* title_art[]={
    "  _____                        ____",
    " |  ___|_ _ _ __ _ __ ___     / ___| __ _ _ __ ___   ___",
    " | |_ / _` | '__| '_ ` _ \\   | |  _ / _` | '_ ` _ \\ / _ \\",
    " |  _| (_| | |  | | | | | |  | |_| | (_| | | | | | |  __/",
    " |_|  \\__,_|_|  |_| |_| |_|   \\____|\\__,_|_| |_| |_|\\___|",
    ""
};

void gui_barn(int left_x,int top_y) {
    int row,half;
    /* the roof is a triangle drawn one line at a time */
    for (row=0;row<70;row+=2) {
        half=row*110/70;
        gfx_hline(left_x+90-half,left_x+90+half,top_y+row,BROWN);
    }
    gfx_line(left_x+90,top_y,left_x-20,top_y+70,WHITE);
    gfx_line(left_x+90,top_y,left_x+200,top_y+70,WHITE);
    /* walls, hay loft, and the big door with an X on it */
    gfx_rect_hatch(left_x,top_y+70,180,130,RED,4);
    gfx_rect(left_x,top_y+70,180,130,RED);
    gfx_rect_hatch(left_x+75,top_y+80,30,25,YELLOW,3);
    gfx_rect(left_x+75,top_y+80,30,25,WHITE);
    gfx_rect_fill(left_x+60,top_y+120,60,80,BLACK);
    gfx_rect(left_x+60,top_y+120,60,80,WHITE);
    gfx_line(left_x+60,top_y+120,left_x+120,top_y+199,WHITE);
    gfx_line(left_x+120,top_y+120,left_x+60,top_y+199,WHITE);
}

void gui_title_screen(const char** options,int option_count) {
    int n,x;
    int one_slice[1]={ 1 };
    const unsigned int sun_color[1]={ YELLOW };
    const unsigned int silo_color[1]={ GRAY };

    if (!gfx_ready()) { return; }
    gfx_clear(0);

    /* sun with rays */
    gfx_pie(700,90,40,one_slice,1,sun_color);
    gfx_line(700,30,700,16,YELLOW);gfx_line(700,150,700,170,YELLOW);
    gfx_line(640,90,620,90,YELLOW);gfx_line(760,90,780,90,YELLOW);
    gfx_line(658,48,644,34,YELLOW);gfx_line(742,48,756,34,YELLOW);
    gfx_line(658,132,644,146,YELLOW);gfx_line(742,132,756,146,YELLOW);

    /* the name with a shadow */
    gfx_draw_big_string(188,44,"FARM GAME",6,RED);
    gfx_draw_big_string(184,40,"FARM GAME",6,YELLOW);
    gfx_draw_string(224,104,"Grow crops. Get rich. Watch out for locusts.",GREEN);

    /* silo, then the barn in front of it */
    gfx_pie(300,230,25,one_slice,1,silo_color);
    gfx_rect_fill(275,230,50,200,BLACK);
    gfx_rect_hatch(275,230,50,200,GRAY,4);
    gfx_rect(275,230,50,200,WHITE);
    gui_barn(70,230);

    /* fence */
    gfx_hline(0,799,412,WHITE);
    gfx_hline(0,799,424,WHITE);
    for (x=10;x<800;x+=40) { gfx_vline(x,404,436,WHITE); }

    /* rows of crops */
    for (n=0;n<5;n++) {
        gfx_rect_hatch(0,440+n*32,800,28,(n%2==0)?GREEN:YELLOW,6);
    }

    full_button();gfx_draw_string(FULLX-176,4,"Full screen (F11)  >",GRAY);
    for (n=0;n<option_count;n++) {
        add_button(480,180+n*UIROW,UIBUTTONW,UIBUTTONH,(char*)options[n],n+1,0,0);
    }
}

const char* title_options[MENUCOUNT]={ "New Game","Load Game","How to Play","Settings","Quit" };

int main_menu(int* ans) {
    char prompt[300];
    int n;
    clear_screen();
    for (n=0;title_art[n][0]!='\0';n++) { print_text(title_art[n]);print_text("\n"); }
    say("\nGrow crops. Get rich. Watch out for locusts.\n\n");
    options_prompt(prompt,title_options,MENUCOUNT);
    gui_title_screen(title_options,MENUCOUNT);
    ui_back=0;
    return wait_for_pick(prompt,MENUCOUNT,ans);
}

/* ─── a plain menu screen ───────────────────────────────────────── */

/* big title, some words, then buttons with a note next to each one */
void gui_menu(const char* title,const char* text,const char** options,const char** abouts,int option_count) {
    int n,text_bottom;

    if (!gfx_ready()) { return; }
    ui_screen(title,YELLOW);
    text_bottom=(text[0]!='\0')?gfx_draw_wrapped(UILEFT,UITOP,92,text,WHITE)+8:UITOP;
    for (n=0;n<option_count;n++) { ui_button(text_bottom,n,options[n],(abouts!=NULL)?abouts[n]:NULL,0); }
}

int menu_screen(const char* title,const char* text,const char** options,const char** abouts,int option_count,int* ans) {
    char prompt[400];
    int n;
    say("\n=== ");say(title);say(" ===\n");
    if (text[0]!='\0') { say(text);say("\n"); }
    if (abouts!=NULL) {
        for (n=0;n<option_count;n++) {
            print_int(n+1);say("-");say(options[n]);
            if (abouts[n][0]!='\0') { say(": ");say(abouts[n]); }
            say("\n");
        }
    }
    options_prompt(prompt,options,option_count);
    gui_menu(title,text,options,abouts,option_count);
    if (same_text(options[0],"Back")||same_text(options[0],"Main Menu")) { ui_back=1; }
    return wait_for_pick(prompt,option_count,ans);
}

/* ─── how to play ───────────────────────────────────────────────── */

const char* howto_titles[HOWTOPAGES]={ "The Basics","Crops and Minerals","The Market","Random Events","The General Store" };
const char* howto_pages[HOWTOPAGES][HOWTOPARTS]={
    {
        "It's 1800 and you have one farm. A farm is four jobs, and you can only do about two of them yourself. Every year goes like this:\n"
        "1. Something might happen. Bandits, droughts, rich uncles, who knows.\n"
        "2. Your farms harvest and you get paid for whatever they grew.\n"
        "3. You pay to run your farms. Income & costs at the Farmhouse shows every dollar in and out.\n"
        "4. At the Farmhouse, compare your harvest with costs and see how prices changed.\n",
        "5. You get four seasons. Hire somebody with a flier in Workers, go to Town, fish, go to Market or sit in the Tavern.\n"
        "6. You pick what every farm plants next year, or hit Plant for Me and it picks the best crop for you.\n\n"
        "There's room for 12 kids and hired workers. Click one to visit them, or to pick school or work for a kid. "
        "You can buy up to seven farms. A reaper and a tractor save a job each on every farm. "
        "You can look at any tab while somebody waits for an answer. ",
        "F11, or the little square in the top corner, makes the game fill your screen. "
        "Esc closes More or takes you back. In planting, it undoes a pick until the last farm starts the next harvest. "
        "When the game is over you get a rank for how rich you are.\n\n"
        "The game saves itself at the start of every year. Load Game on the main menu picks up where you left off "
        "and prints everything that happened back out in the terminal."
    },
    {
        "Every farm has 5 minerals: N, K, Mo, P and C. Every crop adds 10% of one and uses up 10% of another. "
        "You can't plant a crop on a farm that is out of what it uses up.\n\n"
        "Beans, Corn, Squash and Potatoes go in a circle, so if you rotate them a farm can go forever. Tobacco wears the soil out. "
        "Corn pays the best but eats Nitrogen, and only Beans put it back.\n\n"
        "Minerals let you plant. Each crop has a preferred soil moisture. Rest restores water. "
        "If nothing will grow, let the farm rest for a year."
    },
    {
        "Crop prices come from supply and demand. Everybody in town eats, and rival farmers grow crops too. "
        "Your farms count, so if every farm you have grows Corn you will crash the Corn price yourself.\n\n"
        "Rival farmers chase last year's prices. Whatever paid great this year will have lots of farmers next year, "
        "and then the price drops. Check Crop Land in the Year Report to see what they're planting.\n\n"
        "Every farm you own makes the next one cost more, and so does running them."
    },
    {
        "Lots of things can happen: droughts, locusts, card games, snake oil, new crops showing up, "
        "and real history like the Gold Rush. Some events ask you what to do, and then a screen shows what came of it. The rest wait for you as News in the Year Report.\n\n"
        "Some things stick around for a while. They show up as Ongoing in the Year Report. "
        "A few stay until you do something about them, like a Dry Creek that needs an Aqueduct."
    },
    {
        "Pick Equipment & supplies at the Farmhouse. New things show up as the years go by, "
        "and every game gets a different set.\n\n"
        "Tools make harvests bigger. Fertilizer keeps minerals up. Mills and kitchens make one crop sell for more. "
        "A Guard Dog keeps the bandits away.\n\n"
        "Traveling salesmen sometimes come by with a deal on something the store doesn't have."
    }
};

/* the same pages in Spanish, French and German. Pig Latin and Pirate just change the English ones */
const char* howto_translated[TABLELANGS][HOWTOPAGES][HOWTOPARTS]={
    {
        {
            "Es 1800 y acabas de conseguir tu primera granja. Cada temporada va asi:\n"
            "1. Puede pasar algo. Bandidos, sequias, tios ricos, quien sabe.\n"
            "2. Tus granjas cosechan y te pagan por lo que crecio.\n"
            "3. Pagas para mantener tus granjas.\n"
            "4. El Informe Anual muestra lo que ganaron tus granjas, las noticias y lo que pasa en el pueblo.\n"
            "5. En el Pueblo puedes comprar una granja, vender una, ir a la Tienda General o guardar.\n",
            "6. Eliges lo que cada granja planta la proxima temporada, o tocas Planta por Mi y elige el mejor cultivo.\n\n"
            "Escribe el numero de lo que quieres en la terminal, o haz clic en un boton. "
            "Las pestanas de arriba te dejan ver Esta Temporada, tus Granjas, el Mercado y tu Historia desde cualquier pantalla. "
            "La primera pestana te devuelve a lo que estabas haciendo. "
            "Al final del juego te dan un rango segun lo rico que seas.\n\n",
            "El juego se guarda solo al inicio de cada temporada. Cargar Juego en el menu principal sigue donde lo dejaste "
            "y vuelve a imprimir todo lo que paso en la terminal."
        },
        {
            "Cada granja tiene 5 minerales: N, K, Mo, P y C. Cada cultivo agrega 10% de uno y gasta 10% de otro. "
            "No puedes plantar un cultivo en una granja que no tiene lo que gasta.\n\n"
            "Frijoles, Maiz, Calabacin y Papas van en circulo, asi que si los rotas una granja puede durar para siempre. "
            "El Maiz paga mejor pero se come el Nitrogeno, y solo los Frijoles lo devuelven.\n\n"
            "Los cultivos crecen mejor cuando hay mucho de lo que gastan, de 90% hasta 120%. "
            "Si nada crece, deja descansar la granja una temporada."
        },
        {
            "Los precios vienen de la oferta y la demanda. Todo el pueblo come, y los granjeros rivales tambien cultivan. "
            "Tus granjas cuentan, asi que si todas tus granjas plantan Maiz tu mismo vas a hundir el precio del Maiz.\n\n"
            "Los rivales persiguen los precios de la temporada pasada. Lo que pago bien esta temporada tendra muchos granjeros la proxima, "
            "y luego el precio baja. Mira Planes Rivales en el Informe Anual para ver que van a plantar.\n\n"
            "Cada granja que tienes hace que la siguiente cueste $10 mas."
        },
        {
            "Pueden pasar muchas cosas: sequias, langostas, partidas de cartas, remedios milagrosos, cultivos nuevos, "
            "e historia de verdad como la Fiebre del Oro. Algunos eventos te preguntan que hacer. Los demas te esperan como Noticias en el Informe Anual.\n\n"
            "Algunas cosas duran un tiempo. Salen como En curso en el Informe Anual. "
            "Unas pocas se quedan hasta que hagas algo, como un Arroyo Seco que necesita un Acueducto."
        },
        {
            "Elige Tienda General en el Pueblo. Llegan cosas nuevas con el tiempo, "
            "y cada juego tiene cosas distintas.\n\n"
            "Las herramientas agrandan las cosechas. El abono mantiene los minerales. Los molinos y cocinas hacen que un cultivo "
            "se venda por mas. Un Perro Guardian espanta a los bandidos.\n\n"
            "A veces pasan vendedores ambulantes con una oferta de algo que la tienda no tiene."
        }
    },
    {
        {
            "C'est 1800 et vous venez d'avoir votre premiere ferme. Chaque annee se passe comme ca:\n"
            "1. Il peut arriver quelque chose. Bandits, secheresses, oncles riches, qui sait.\n"
            "2. Vos fermes recoltent et on vous paie pour ce qui a pousse.\n"
            "3. Vous payez pour faire tourner vos fermes.\n"
            "4. Le Bilan de l'Annee montre ce que vos fermes ont gagne, les nouvelles et ce qui se passe en ville.\n"
            "5. En Ville vous pouvez acheter une ferme, en vendre une, aller au Bazar ou sauvegarder.\n",
            "6. Vous choisissez ce que chaque ferme plante l'annee prochaine, ou Plantez pour Moi choisit la meilleure culture.\n\n"
            "Tapez le numero de ce que vous voulez dans le terminal, ou cliquez sur un bouton. "
            "Les onglets en haut montrent Cette Annee, vos Fermes, le Marche et votre Historique depuis n'importe quel ecran. "
            "Le premier onglet vous ramene a ce que vous faisiez. "
            "A la fin de la partie vous recevez un rang selon votre richesse.\n\n",
            "La partie se sauvegarde toute seule au debut de chaque annee. Charger dans le menu principal reprend ou vous en etiez "
            "et reaffiche tout ce qui s'est passe dans le terminal."
        },
        {
            "Chaque ferme a 5 mineraux: N, K, Mo, P et C. Chaque culture ajoute 10% de l'un et consomme 10% d'un autre. "
            "Vous ne pouvez pas planter une culture sur une ferme qui n'a plus ce qu'elle consomme.\n\n"
            "Haricots, Mais, Courge et Patates tournent en cercle, donc si vous les alternez une ferme peut durer toujours. "
            "Le Mais rapporte le plus mais mange l'Azote, et seuls les Haricots le remettent.\n\n"
            "Les cultures poussent mieux avec beaucoup de ce qu'elles consomment, de 90% a 120%. ",
            "Si rien ne pousse, laissez la ferme se reposer un an."
        },
        {
            "Les prix viennent de l'offre et de la demande. Toute la ville mange, et les fermiers rivaux cultivent aussi. "
            "Vos fermes comptent, donc si toutes vos fermes font du Mais vous ferez vous-meme chuter le prix du Mais.\n\n"
            "Les rivaux courent apres les prix de l'an dernier. Ce qui a bien paye cette annee aura plein de fermiers l'an prochain, "
            "et puis le prix baisse. Regardez Plans Rivaux dans le Bilan de l'Annee pour voir ce qu'ils plantent.\n\n",
            "Chaque ferme que vous avez rend la suivante $10 plus chere."
        },
        {
            "Plein de choses peuvent arriver: secheresses, sauterelles, parties de cartes, remedes miracles, nouvelles cultures, "
            "et de la vraie histoire comme la Ruee vers l'Or. Certains evenements vous demandent quoi faire. Les autres vous attendent dans les Nouvelles du Bilan de l'Annee.\n\n"
            "Certaines choses durent un moment. Elles apparaissent comme En cours dans le Bilan de l'Annee. "
            "Quelques-unes restent jusqu'a ce que vous agissiez, comme un Ruisseau a Sec qui a besoin d'un Aqueduc."
        },
        {
            "Choisissez Bazar en Ville. De nouvelles choses arrivent au fil des ans, "
            "et chaque partie en a des differentes.\n\n"
            "Les outils agrandissent les recoltes. L'engrais garde les mineraux. Les moulins et cuisines font mieux vendre "
            "une culture. Un Chien de Garde eloigne les bandits.\n\n"
            "Des colporteurs passent parfois avec une affaire sur quelque chose que le bazar n'a pas."
        }
    },
    {
        {
            "Es ist 1800 und du hast gerade deinen ersten Hof bekommen. Jedes Jahr laeuft so ab:\n"
            "1. Vielleicht passiert etwas. Banditen, Duerren, reiche Onkel, wer weiss.\n"
            "2. Deine Hoefe ernten und du bekommst Geld fuer alles, was gewachsen ist.\n"
            "3. Du bezahlst, um deine Hoefe zu betreiben.\n"
            "4. Der Jahresbericht zeigt, was deine Hoefe verdient haben, die Neuigkeiten und was in der Stadt los ist.\n"
            "5. In der Stadt kannst du einen Hof kaufen, einen verkaufen, in den Gemischtwarenladen gehen oder speichern.\n",
            "6. Du waehlst, was jeder Hof naechstes Jahr anpflanzt, oder Pflanz fuer Mich nimmt die beste Pflanze.\n\n"
            "Tipp die Nummer von dem, was du willst, ins Terminal, oder klick auf einen Knopf. "
            "Mit den Reitern oben siehst du von jedem Bildschirm aus Dieses Jahr, deine Hoefe, den Markt und deine Chronik. "
            "Der erste Reiter bringt dich zurueck zu dem, was du gerade gemacht hast. "
            "Am Ende bekommst du einen Rang, je nachdem wie reich du bist.\n\n",
            "Das Spiel speichert sich am Anfang jedes Jahres selbst. Spiel Laden im Hauptmenu macht da weiter, wo du aufgehoert hast, "
            "und gibt alles, was passiert ist, wieder im Terminal aus."
        },
        {
            "Jeder Hof hat 5 Mineralien: N, K, Mo, P und C. Jede Pflanze gibt 10% von einem und verbraucht 10% von einem anderen. "
            "Du kannst nichts auf einem Hof anpflanzen, dem fehlt, was die Pflanze verbraucht.\n\n"
            "Bohnen, Mais, Zucchini und Kartoffeln gehen im Kreis, also kann ein Hof ewig laufen, wenn du sie abwechselst. "
            "Mais bringt am meisten, frisst aber Stickstoff, und nur Bohnen bringen ihn zurueck.\n\n"
            "Pflanzen wachsen besser, wenn viel von dem da ist, was sie verbrauchen, von 90% bis 120%. ",
            "Wenn nichts waechst, lass den Hof ein Jahr ruhen."
        },
        {
            "Preise kommen von Angebot und Nachfrage. Die ganze Stadt isst, und rivalisierende Bauern pflanzen auch. "
            "Deine Hoefe zaehlen mit, also wenn alle deine Hoefe Mais anbauen, ruinierst du den Maispreis selbst.\n\n"
            "Die Rivalen jagen den Preisen vom letzten Jahr hinterher. Was dieses Jahr gut bezahlt hat, hat naechstes Jahr viele Bauern, "
            "und dann faellt der Preis. Schau dir Rivalenplaene im Jahresbericht an, um zu sehen, was sie pflanzen.\n\n"
            "Jeder Hof, den du hast, macht den naechsten $10 teurer."
        },
        {
            "Vieles kann passieren: Duerren, Heuschrecken, Kartenspiele, Wundermittel, neue Pflanzen, "
            "und echte Geschichte wie der Goldrausch. Manche Ereignisse fragen dich, was du tun willst. Der Rest wartet als Neuigkeiten im Jahresbericht.\n\n"
            "Manches bleibt eine Weile. Es steht als Laufend im Jahresbericht. "
            "Ein paar Sachen bleiben, bis du etwas dagegen tust, wie ein Ausgetrockneter Bach, der ein Aquaedukt braucht."
        },
        {
            "Waehle Gemischtwarenladen in der Stadt. Mit den Jahren kommen neue Sachen, "
            "und jedes Spiel hat andere.\n\n"
            "Werkzeuge machen die Ernte groesser. Duenger haelt die Mineralien oben. Muehlen und Kuechen lassen eine Pflanze "
            "teurer verkaufen. Ein Wachhund haelt die Banditen fern.\n\n"
            "Manchmal kommen Hausierer mit einem Angebot fuer etwas, das der Laden nicht hat."
        }
    }
};

/* the page in the current language */
const char* howto_text(int page) {
    static char text[HOWTOPARTS*510];
    const char* const* parts=howto_pages[page];
    int n;
    if (language>=LANGSPANISH&&language<=LANGGERMAN) { parts=howto_translated[language-LANGSPANISH][page]; }
    text[0]='\0';
    for (n=0;n<HOWTOPARTS&&parts[n]!=NULL;n++) { text_add(text,parts[n]); }
    return text;
}

const char* howto_options[]={ "Main Menu","Next Page","Previous Page" };

void how_to_play(int* ans) {
    char title[120];
    int page=0,pick;
    while (1) {
        title[0]='\0';
        text_add(title,tr("How to Play"));text_add(title," ");text_add_int(title,page+1);text_add(title,"/");text_add_int(title,HOWTOPAGES);
        text_add(title,": ");text_add(title,tr(howto_titles[page]));
        pick=menu_screen(title,howto_text(page),howto_options,NULL,3,ans);
        if (pick==1) { return; }
        page=(pick==2)?(page+1)%HOWTOPAGES:(page+HOWTOPAGES-1)%HOWTOPAGES;
    }
}

/* ─── starting a game ───────────────────────────────────────────── */

const char* play_options[]={ "Play","Just Watch" };
const char* play_abouts[]={ "You make every choice","Watch the town, the country and the prices go by. No farm, no family." };

/* everybody starts about the same: around $50 and a farm with a little of every mineral. Every game goes from 1800 to 1922 */
/* ─── before you came ───────────────────────────────────────────── */

#define WARMYEARS 50        /* the town gets along without you for this many years before 1800 */
#define WARMPOPULATION 430  /* and starts out this small, so it's about its usual 1000 by the time you get there */
#define BEFOREOPTIONS 4

const char* before_labels[BEFOREOPTIONS]={ "Start Watching","Crop Prices","Food Prices","Town Population" };

/* the town runs on its own the way it will once you're there: the weather, the harvests, the prices, people moving in
and out. That way the graphs have the years from before you came in them */
void warm_up(struct game* game) {
    struct market *market=game->market;
    int year;
    market->population=WARMPOPULATION;
    market_settle(market,game->crops);
    barn_start();mem_set(&money_past,0,sizeof(money_past));
    town_start(1800-WARMYEARS);sick_start();
    for (year=1800-WARMYEARS;year<1800;year++) {
        weather_turn(year);
        market_harvest(market,NULL,game->crops,NULL,year);
        market_plan_next_year(market,game->crops);
        market_record_year(market,game->money,year);
        town_turn(NULL,year,NULL);land_year(market,year);
    }
    barn.land=keep_between(barn.land,85,120);
    market->news_count=0;market->county.news_count=0;
}

/* "Fifty years of the town before you came. People then: 700. People now: 1012. Food cost the most in 1791." */
void before_text(struct game* game,char* text) {
    struct market_year *year_iter;
    int first=0,worst=0,worst_year=1800;
    for (year_iter=game->market->history;year_iter!=NULL;year_iter=year_iter->next_year) {
        first=year_iter->population;
        if (year_iter->food_index>worst) { worst=year_iter->food_index;worst_year=year_iter->year; }
    }
    text[0]='\0';
    text_add(text,"Fifty years of the town before you came, back to 1750.");text_add(text," ");
    text_add(text,tr("People then"));text_add(text,": ");text_add_int(text,first);text_add(text,". ");
    text_add(text,tr("People now"));text_add(text,": ");text_add_int(text,game->market->population);text_add(text,". ");
    text_add(text,tr("Food cost the most in"));text_add(text," ");text_add_int(text,worst_year);text_add(text,".");
}

void gui_before(struct game* game,int view) {
    int values[MAXCROPS*GRAPHYEARS],count,series=0,n;
    unsigned int colors[MAXCROPS],line_color[1];
    struct crop *crop_iter;
    char text[400];
    if (!gfx_ready()) { return; }
    ui_screen("Before You Came",GOLD);
    watch_next_button();
    for (n=0;n<BEFOREOPTIONS;n++) { ui_button(UITOP,n,before_labels[n],NULL,view==n); }
    switch (view) {
        case 2: {
            count=market_history(game->market,FIELDFOOD,values);line_color[0]=RED;
            gui_line_graph(values,1,count,line_color,"Food Price Index (100 is normal)","",first_graph_year(game->market,count));
            break;
        }
        case 3: {
            count=market_history(game->market,FIELDPOPULATION,values);line_color[0]=CYAN;
            gui_line_graph(values,1,count,line_color,"Town Population","",first_graph_year(game->market,count));
            break;
        }
        default: {
            count=all_crop_history(game->crops,FIELDPRICE,values,&series);
            for (crop_iter=game->crops,n=0;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) { colors[n++]=crop_iter->color; }
            gui_line_graph(values,series,count,colors,"Crop Prices","$",first_graph_year(game->market,count));
            gui_crop_legend(game->crops,GRAPHTOP+GRAPHH+20);
            break;
        }
    }
    before_text(game,text);
    gfx_draw_wrapped(GRAPHLEFT,GRAPHTOP+GRAPHH+40,52,text,WHITE);
    ui_hint("The town was here before you were. The Market's graphs go back to then too.");
}

/* Keep the selected historical chart as the observer enters 1800. */
void before_you_came(struct game* game,int* ans) {
    char prompt[300],text[400];
    int view=1;
    const int report_view[BEFOREOPTIONS]={ VIEWTHISYEAR,3,8,6 };
    const int graphs[BEFOREOPTIONS]={ 2,2,1,5 }; /* print_market_graph's numbers for the terminal */
    say("\n=== ");say(tr("Before You Came"));say(" ===\n");
    before_text(game,text);say(text);say("\n");
    print_market_graph(game->market,game->crops,graphs[view]);
    options_prompt(prompt,before_labels,BEFOREOPTIONS);
    gui_before(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans==ANSEND) { watch_to_end=watching;break; }
        if (*ans==ANSMENU) { watch_quit=watching;break; }
        if (*ans<1||*ans>BEFOREOPTIONS) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            view=*ans-1;
            print_market_graph(game->market,game->crops,graphs[view]);
            free_buttons();
            gui_before(game,view);
        }
        *ans=0;
        say(prompt);
    }
    watch_report_view=report_view[view];
    free_buttons();
}

void new_game_setup(struct game* game,int* ans) {
    int pick,n;
    home_pick=roll_home();
    nation_start();
    nation_prices(1799);
    labor_start();
    freight_start();
    exchange_start();
    new_game(game);
    game->last_year=LASTYEAR;
    pick=menu_screen("How do you want to play?",
        "Run a farm and a family, or sit back and watch the years go by.",
        play_options,play_abouts,2,ans);
    watching=(pick==2);
    game->money=rand_range(35,65);
    for (n=0;n<MINERALCOUNT;n++) { game->farms->minerals[n]=rand_range(1,3); }
    warm_up(game);
    coin=watching?COINDOLLARS:home_coin(1800);
    /* Interactive games go straight to the first season. Market keeps the history. */
    if (watching) { before_you_came(game,ans); }
}

/* ─── the end of the game ───────────────────────────────────────── */

const char* rank_names[RANKCOUNT]={ "Flat Broke","Dirt Farmer","Homesteader","Gentleman Farmer","Land Baron","Crop Tycoon","Emperor of Agriculture" };
const char* rank_jokes[RANKCOUNT]={
    "The bank owns the cows now.",
    "At least you have dirt.",
    "A nice little spread. The neighbors wave.",
    "You own a top hat now.",
    "People take their hats off when you walk by.",
    "They named a town after you.",
    "There's a statue of you in the square. A pigeon lives on it."
};
const int rank_worth[RANKCOUNT]={ 0,300,1500,6000,20000,50000,0 }; /* for a whole century. Shorter games need less */

/* war bonds the government hasn't paid back yet count too */
int net_worth(struct game* game) {
    int parts[WORTHPARTS];
    return worth_parts(game,parts);
}

int game_rank(struct game* game) {
    int rank,years=game->last_year-1799,worth=net_worth(game);
    if (worth<0) { return 0; }
    for (rank=1;rank<RANKCOUNT-1;rank++) {
        if (worth<rank_worth[rank]*years/100) { return rank; }
    }
    return RANKCOUNT-1;
}

int best_money(struct market* market,int* best_year) {
    struct market_year *year_iter=market->history;
    int best=0;
    *best_year=1800;
    for (;year_iter!=NULL;year_iter=year_iter->next_year) {
        if (year_iter->year>=1800&&year_iter->money>best) { best=year_iter->money;*best_year=year_iter->year; }
    }
    return best;
}

/* builds the list of how the game went */
void game_stats(char* text,struct game* game) {
    int n,count=0,best,best_year;
    text[0]='\0';
    text_add(text,tr("Money"));text_add(text,game->money<0?": -$":": $");text_add_int(text,abs_val(game->money));
    text_add(text,"\n");text_add(text,tr("Farms"));text_add(text,": ");text_add_int(text,count_farms(game->farms));
    text_add(text," (");text_add(text,tr("worth about $50 each"));text_add(text,")");
    text_add(text,"\n");text_add(text,tr("Net worth"));text_add(text,": $");text_add_int(text,net_worth(game));
    best=best_money(game->market,&best_year);
    text_add(text,"\n");text_add(text,tr("Most money"));text_add(text,": $");text_add_int(text,best);
    text_add(text," ");text_add(text,tr("in"));text_add(text," ");text_add_int(text,best_year);
    for (n=0;n<EVENTCOUNT;n++) { count+=game->event_counts[n]; }
    text_add(text,"\n");text_add(text,tr("Things that happened"));text_add(text,": ");text_add_int(text,count);
    count=0;
    for (n=0;n<ITEMCOUNT;n++) { count+=has_item(&game->items,game->farms,n); }
    text_add(text,"\n");text_add(text,tr("Things from the store"));text_add(text,": ");text_add_int(text,count);
    text_add(text,"\n");text_add(text,tr("Crops in the county"));text_add(text,": ");text_add_int(text,count_crops(game->crops));
    text_add(text,"\n");text_add(text,tr("Population"));text_add(text,": ");text_add_int(text,game->market->population);
}

const char* over_options[]={ "Main Menu","Quit" };

/* Returns 1 to go back to the main menu, 2 to quit */
int game_over(struct game* game,int* ans) {
    char stats[800],prompt[200],year_text[100];
    int values[GRAPHYEARS],count,rank=game_rank(game);
    const unsigned int money_color[1]={ GREEN };

    year_text[0]='\0';
    if (life.line_ended) {
        text_add(year_text,"No son to inherit  /  ");text_add_int(year_text,game->year);
    } else {
        text_add(year_text,tr("It's"));text_add(year_text," ");text_add_int(year_text,game->last_year+1);
        text_add(year_text,". ");text_add(year_text,tr("Time to retire"));text_add(year_text,"!");
    }
    game_stats(stats,game);
    if (life.line_ended) {
        text_add(stats,"\n\nYou died at age ");text_add_int(stats,farmer_age(game->year));
        text_add(stats,".\nGenerations played  ");text_add_int(stats,life.generation+1);
    }

    clear_screen();
    say("\n=== ");say(year_text);say(" ===\n");
    say(stats);say("\n\nYou are a... ");say(rank_names[rank]);say("!\n");
    say(rank_jokes[rank]);say("\n");
    print_market_graph(game->market,game->crops,6);
    options_prompt(prompt,over_options,2);

    gui_basic_utils(game->money,game->last_year+!life.line_ended);
    if (gfx_ready()) {
        ui_screen(year_text,YELLOW);
        gfx_draw_wrapped(UILEFT,UITOP,30,stats,WHITE);
        count=market_history(game->market,FIELDMONEY,values);
        if (count>1) { gui_line_graph(values,1,count,money_color,"Your Money","$",first_graph_year(game->market,count)); }
        gfx_draw_string(UILEFT,416,"You are a...",WHITE);
        gfx_draw_big_string(UILEFT,430,rank_names[rank],3,GOLD);
        gfx_draw_wrapped(UILEFT,460,92,rank_jokes[rank],WHITE);
        ui_button(482,0,over_options[0],NULL,0);
        ui_button(482,1,over_options[1],NULL,0);
    }
    return wait_for_pick(prompt,2,ans);
}

/* gives back all the memory a game used, so the next game starts clean */
void end_game(struct game* game) {
    struct farm *farm_next;
    struct crop *crop_iter,*crop_next;
    struct crop_year *crop_year_next;
    struct market_year *market_year_next;
    struct effect *effect_next;
    int crop_n=0;

    while (game->farms!=NULL) { farm_next=game->farms->next_farm;mem_free(game->farms);game->farms=farm_next; }
    while (game->effects!=NULL) { effect_next=game->effects->next_effect;mem_free(game->effects);game->effects=effect_next; }
    while (game->market->history!=NULL) {
        market_year_next=game->market->history->next_year;mem_free(game->market->history);game->market->history=market_year_next;
    }
    mem_free(game->market);
    /* the first crops were made together in one block. New crops from events were made one at a time */
    for (crop_iter=game->crops;crop_iter!=NULL;crop_iter=crop_next) {
        crop_next=crop_iter->next_crop;
        while (crop_iter->history!=NULL) { crop_year_next=crop_iter->history->next_year;mem_free(crop_iter->history);crop_iter->history=crop_year_next; }
        if (crop_n>=FIRSTCROPS) { mem_free(crop_iter); }
        crop_n++;
    }
    mem_free(game->crops);
    game->crops=NULL;
}

/* ═══ the data file ═════════════════════════════════════════════════════ */

extern void* file_open(const char* path,int mode);
extern int file_read(void* file,char* buf,int size);
extern int file_write(void* file,const char* buf,int size);
extern void file_close(void* file);

/*
The data file. Every year of a game goes into farmgame_data.csv as one row, with a column for just about everything:
your money and farms, the town, every crop, every good and job, the bank and the machine makers. Open it in a
spreadsheet or have a program read it. It works like the log: every save gets a copy of it, and loading a game
brings that copy back, so the rows always go with the game you're playing.
Money is in dollars, prices are $ a load like the Goods table, amounts are bushels and rates are percents.
*/

#define FILEREAD 0
#define FILEWRITE 1
#define FILEAPPEND 2
#define DATALINE 16000

#define DATAINT 0
#define DATATENTHS 1     /* 25 is 2.5 */
#define DATAHUNDREDTHS 2 /* 1234 cents is 12.34 dollars */

const char* data_path="farmgame_data.csv";

/* one cell, with a comma in front of it unless it's the first one */
void data_cell(char* line,const char* text) {
    if (line[0]!='\0') { text_add(line,","); }
    text_add(line,text);
}

/* a number cut into its whole part and its tenths or hundredths */
void data_number(char* line,int value,int kind) {
    int one=(kind==DATAHUNDREDTHS)?100:10;
    data_cell(line,"");
    if (kind==DATAINT) { text_add_int(line,value);return; }
    if (value<0) { text_add(line,"-");value=-value; }
    text_add_int(line,value/one);text_add(line,".");
    if (kind==DATAHUNDREDTHS&&value%100<10) { text_add(line,"0"); }
    text_add_int(line,value%one);
}

/* one column. The header gets "Wheat Price", every row after it gets the number */
void data_column(char* line,int names,const char* name,const char* what,int kind,int value) {
    if (!names) { data_number(line,value,kind);return; }
    data_cell(line,name);
    if (what[0]!='\0') { text_add(line," ");text_add(line,what); }
}

/* the header when names is 1, otherwise this year's row. Both go through the same list so they always line up */
void data_columns(char* line,struct game* game,int names) {
    struct county *county=&game->market->county;
    struct bank *bank=&county->bank;
    struct crop *crop;
    struct farm *farm;
    int n,good,job,crop_n,mine,newest=(bank->past_count>0),index,shipped;
    char maker_label[8]="Maker 1";

    line[0]='\0';
    data_column(line,names,"Year","",DATAINT,game->year);
    data_column(line,names,"Money","",DATAINT,game->money);
    data_column(line,names,"Net Worth","",DATAINT,net_worth(game));
    data_column(line,names,"Farms","",DATAINT,count_farms(game->farms));
    data_column(line,names,"You Owe the Bank","",DATAHUNDREDTHS,bank->player_debt);
    data_column(line,names,"Made This Year","",DATAINT,this_year.income);
    data_column(line,names,"Spent This Year","",DATAINT,this_year.expenses);
    data_column(line,names,"Town Population","",DATAINT,game->market->population);
    data_column(line,names,"Rival Farms","",DATAINT,game->market->rival_total);
    data_column(line,names,"Weather","",DATAINT,game->market->weather);
    data_column(line,names,"Food Prices","",DATAINT,game->market->food_index);
    data_column(line,names,"Price Level","",DATATENTHS,bank->level);
    data_column(line,names,"Prices Back East","",DATATENTHS,bank->world);
    data_column(line,names,"Inflation","",DATATENTHS,bank->inflation);
    data_column(line,names,"Bank Rate","",DATATENTHS,bank->rate);
    data_column(line,names,"Deposit Rate","",DATATENTHS,bank->deposit_rate);
    data_column(line,names,"M0","",DATAINT,newest?bank->past_m0[0]:0);
    data_column(line,names,"M1","",DATAINT,newest?bank->past_m1[0]:0);
    data_column(line,names,"M2","",DATAINT,newest?bank->past_m2[0]:0);
    data_column(line,names,"M3","",DATAINT,newest?bank->past_money[0]:0);
    data_column(line,names,"Velocity","",DATAHUNDREDTHS,bank->velocity);
    data_column(line,names,"Spending","",DATAHUNDREDTHS,bank->spending);
    data_column(line,names,"Output at 1800 Prices","",DATAINT,newest?bank->past_output[0]:0);
    data_column(line,names,"New Loans","",DATAHUNDREDTHS,bank->new_loans);
    data_column(line,names,"All Loans","",DATAHUNDREDTHS,bank->loans);
    data_column(line,names,"Bank Capital","",DATAHUNDREDTHS,bank->capital);
    data_column(line,names,"Loans Gone Bad","",DATATENTHS,bank->defaults);
    data_column(line,names,"Bank Failures","",DATAINT,bank->failures);
    data_column(line,names,"Confidence","",DATAINT,bank->confidence);
    data_column(line,names,"Long Rate","",DATATENTHS,newest?bank->eco.long_rate[0]:0);
    data_column(line,names,"Cost of Living","",DATAHUNDREDTHS,newest?bank->eco.living[0]/100:0);
    data_column(line,names,"Worker Pay","",DATAHUNDREDTHS,newest?bank->eco.pay[0]/100:0);
    data_column(line,names,"Gini Pay","",DATATENTHS,newest?bank->eco.gini[0]:0);
    data_column(line,names,"Gini Savings","",DATATENTHS,newest?bank->eco.gini_cash[0]:0);
    data_column(line,names,"Machines","",DATAINT,newest?bank->eco.machines[0]:0);
    data_column(line,names,"Cobweb Years Left","",DATAINT,bank->eco.cob_left);
    data_column(line,names,"Tension","",DATAINT,nation.tension);
    data_column(line,names,"Free States","",DATAINT,count_states(0));
    data_column(line,names,"Slave States","",DATAINT,count_states(1));
    data_column(line,names,"Territories","",DATAINT,count_frontier());
    data_column(line,names,"Seceded States","",DATAINT,count_owned(OWNERSOUTH)+count_owned(OWNERNORTH)+count_owned(OWNERPACIFIC));
    data_column(line,names,"Wars Going","",DATAINT,wars_going());
    data_column(line,names,"War Prices","",DATATENTHS,nation.war_extra);
    data_column(line,names,"Tariff","",DATAINT,nation.tariff);
    data_column(line,names,"Taxes a Farm","",DATATENTHS,nation.tax);
    data_column(line,names,"Going Wage","",DATAHUNDREDTHS,labor.going);
    data_column(line,names,"Your Pay","",DATAINT,pay_steps[labor.pay]);
    data_column(line,names,"Morale","",DATAINT,labor.morale);
    data_column(line,names,"Workers Hired","",DATATENTHS,labor.hired);
    data_column(line,names,"Family Workers","",DATATENTHS,family_tenths(game->year));
    data_column(line,names,"Crew Work","",DATAINT,labor.work);
    data_column(line,names,"Kids at Home","",DATAINT,kids_at_home());
    data_column(line,names,"Town Farm Workers","",DATATENTHS,game->market->county.people[JOBFARMHANDS]);
    data_column(line,names,"Farm Worker Wealth","",DATAINT,game->market->county.wealth[JOBFARMHANDS]);
    /* what shipping a harvest cost every way, at 1800 prices. 0 when it wasn't running */
    index=keep_between(game->year-1800,0,FREIGHTYEARS-1);
    for (n=0;n<ROUTES;n++) { data_column(line,names,route_table[n].name,"Freight",DATAHUNDREDTHS,freight.past_cost[n][index]); }
    data_column(line,names,"Ship How","",DATAINT,freight.how);
    data_column(line,names,"Team","",DATAINT,freight.team);
    data_column(line,names,"Ship In Percent","",DATAINT,ship_in_pct);
    data_column(line,names,"Ship Out Percent","",DATAINT,ship_out_pct);
    shipped=0;
    for (n=0;n<ROUTES;n++) { shipped+=freight.shipped[n]; }
    data_column(line,names,"Shipped","",DATAINT,shipped);
    data_column(line,names,"Lost Shipping","",DATAINT,freight.lost);

    /* every crop there could be, so the columns stay put when a new one shows up. One nobody has found yet is all 0 */
    for (good=0;good<GOODCOUNT;good++) {
        if (!good_table[good].is_crop) { continue; }
        for (crop=game->crops,crop_n=0;crop!=NULL&&!same_text(crop->name,good_table[good].name);crop=crop->next_crop) { crop_n++; }
        mine=0;
        for (farm=game->farms;farm!=NULL&&crop!=NULL;farm=farm->next_farm) {
            if (farm->current_crop==crop_n) { mine++; }
        }
        data_column(line,names,good_table[good].name,"Price",DATAINT,(crop!=NULL)?crop->price:0);
        data_column(line,names,good_table[good].name,"Supply",DATAINT,(crop!=NULL)?crop->supply:0);
        data_column(line,names,good_table[good].name,"Demand",DATAINT,(crop!=NULL)?crop->demand:0);
        data_column(line,names,good_table[good].name,"Rival Farms",DATAINT,(crop!=NULL)?crop->rival_farms:0);
        data_column(line,names,good_table[good].name,"Your Farms",DATAINT,mine);
    }
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        data_column(line,names,good_table[good].name,"Price",DATAINT,county->price[good]);
        data_column(line,names,good_table[good].name,"Made",DATAINT,county->made[good]);
        data_column(line,names,good_table[good].name,"Wanted",DATAINT,county->wanted[good]);
        data_column(line,names,good_table[good].name,"Shipped In",DATAINT,county->shipped[good]);
    }
    for (n=0;n<JOBCOUNT;n++) {
        job=job_order[n];
        data_column(line,names,job_table[job].name,"People",DATATENTHS,county->people[job]);
        data_column(line,names,job_table[job].name,"Pay",DATAINT,county->pay[job]);
        data_column(line,names,job_table[job].name,"Wealth",DATAINT,county->wealth[job]);
    }
    /* the makers are different every game, so they go by number: 1 usually uses cheap stuff, 2 regular and 3 the best */
    for (n=0;n<MAKERCOUNT;n++) {
        maker_label[6]=(char)('1'+n);
        data_column(line,names,maker_label,"Reputation",DATAINT,game->items.rep[n]);
        data_column(line,names,maker_label,"Materials",DATAINT,game->items.grade[n]);
        data_column(line,names,maker_label,"Profit",DATAINT,maker_profit(&game->items,n));
    }
    /* the weather around the country. El Nino is above 0, La Nina under. Rain is percent of a usual year */
    data_column(line,names,"El Nino","",DATAINT,weather.enso);
    data_column(line,names,"Money","Law",DATAINT,mint.law);
    data_column(line,names,"Money","Price Change From It",DATAINT,mint_extra);
    data_column(line,names,"Money","Gold Backing",DATAINT,mint.backing);
    data_column(line,names,"Money","Pound",DATAHUNDREDTHS,mint.pound);
    data_column(line,names,"Trade","Sold Abroad",DATAINT,mint.sold);
    data_column(line,names,"Trade","Bought Abroad",DATAINT,mint.bought);
    data_column(line,names,"Trade","Tax On Our Crops",DATAINT,duty_total());
    data_column(line,names,"Land","Price",DATAINT,barn.land);
    data_column(line,names,"Land","Worth",DATAINT,barn.worth);
    data_column(line,names,"Land","Speculators",DATAINT,barn.crowd);
    data_column(line,names,"Sickness","Cases",DATAINT,sick.count&&sick.log[sick.count-1].year==game->year?sick.log[sick.count-1].cases:0);
    data_column(line,names,"Sickness","Died",DATAINT,sick.count&&sick.log[sick.count-1].year==game->year?sick.log[sick.count-1].dead:0);
    data_column(line,names,"Family","Alive",DATAINT,kin.alive[keep_between(game->year-KINSTART,0,KINYEARS-1)]);
    data_column(line,names,"Family","Not Speaking",DATAINT,kin_feuds());
    data_column(line,names,"Family","Secrets Out",DATAINT,kin.secrets_told);
    for (n=0;n<AREAS;n++) { data_column(line,names,area_names[n],"Rain",DATAINT,weather.rain[n]); }
    data_column(line,names,"Plains Plowed","",DATAINT,weather.plowed);
    data_column(line,names,"Dust Storms","",DATAINT,weather.dust>0);
    /* the exchange. Companies go by what they are, since their names are different every game. 0 before it opens */
    for (n=0;n<STOCKCOUNT;n++) {
        data_column(line,names,stock_table[n].kind,"Share Price",DATAHUNDREDTHS,exchange.price[n]);
        data_column(line,names,stock_table[n].kind,"Dividend",DATAHUNDREDTHS,exchange.dividend[n]);
        data_column(line,names,stock_table[n].kind,"Your Shares",DATAINT,exchange.owned[n]);
    }
    data_column(line,names,"Shares Worth","",DATAINT,shares_worth());
    data_column(line,names,"Futures Loads","",DATAINT,futures_loads());
    data_column(line,names,"Exchange Crash","",DATAINT,exchange.crash_year==game->year);
    text_add(line,"\n");
}

void data_write(struct game* game,int names,int mode) {
    char line[DATALINE];
    void *file=file_open(data_path,mode);
    if (file==0) { return; }
    data_columns(line,game,names);
    file_write(file,line,(int)my_strlen(line));
    file_close(file);
}

/* a new data file with just the header, for a new game */
void data_start(struct game* game) {
    data_write(game,1,FILEWRITE);
}

/* this year's row, after the harvest */
void data_add_year(struct game* game) {
    data_write(game,0,FILEAPPEND);
}

/* ═══ saving and loading ════════════════════════════════════════════════ */

extern void set_log_file(void* file);

/*
Saving and loading.
The game autosaves at the start of every year. Save Game copies that autosave into one of the slots,
so loading a game always starts at the beginning of a year.
Everything printed in the terminal also goes into a log. Every save gets a copy of the log,
and loading a game prints the whole thing back out so you can scroll up and see what happened.
Saves are plain text with one thing per line, so you can open them up and look (or cheat).
The data file (save.c) goes along with every save the same way the log does.
*/

#define SAVEVERSION 23 /* goes up when what's in a save changes. Only saves with this number load */
#define LABORNUMS 24
#define FREIGHTNUMS 29
#define BANKNUMBERS 35
#define ECONOMYINTS ((int)(sizeof(struct economy)/sizeof(int)))
#define ECONOMYLINE 50
#define SAVESLOTS 3
#define SAVELINELEN 2048
/* a save is one .csv: every year so far, one row a year like farmgame_data.csv, and the game itself under it on lines
   that start with SAVEMARK. A spreadsheet can graph the rows on top, and loading reads the lines underneath */
#define SAVEMARK '#'
const char* save_paths[SAVESLOTS+1]={ "farmgame_autosave.csv","farmgame_save1.csv","farmgame_save2.csv","farmgame_save3.csv" };
const char* log_paths[SAVESLOTS+1]={ "farmgame_autosave_log.txt","farmgame_save1_log.txt","farmgame_save2_log.txt","farmgame_save3_log.txt" };
const char* current_log_path="farmgame_log.txt";
int save_marking=0; /* 1 while a save is being written, so every line gets SAVEMARK in front */
void* current_log=0;

/* colors are saved as a spot in this list, since the numbers are different on Windows and Linux */
#define PALETTECOUNT 13
const unsigned int palette[PALETTECOUNT]={ WHITE,RED,GREEN,BLUE,YELLOW,CYAN,MAGENTA,ORANGE,GOLD,BROWN,OLIVE,GRAY,BLACK };

int color_spot(unsigned int color) {
    int n;
    for (n=0;n<PALETTECOUNT;n++) {
        if (palette[n]==color) { return n; }
    }
    return 0;
}

/* ─── files ─────────────────────────────────────────────────────── */

void write_text(void* file,const char* text) {
    file_write(file,text,(int)my_strlen(text));
}

/* copies a whole file. Returns 0 if it couldn't */
int copy_file(const char* from_path,const char* to_path) {
    char buf[4096];
    int got;
    void *from=file_open(from_path,FILEREAD),*to;
    if (from==0) { return 0; }
    to=file_open(to_path,FILEWRITE);
    if (to==0) { file_close(from);return 0; }
    while ((got=file_read(from,buf,sizeof(buf)))>0) { file_write(to,buf,got); }
    file_close(from);
    file_close(to);
    return 1;
}

/* reads a whole file into memory. Free it when you're done. Returns NULL if there's no file */
char* read_whole_file(const char* path) {
    char buf[4096];
    char *text,*bigger;
    int got,size=0,room=4096,n;
    void *file=file_open(path,FILEREAD);
    if (file==0) { return NULL; }
    text=(char*)mem_alloc(room+1);
    while ((got=file_read(file,buf,sizeof(buf)))>0) {
        if (size+got>room) {
            room*=2;
            bigger=(char*)mem_alloc(room+1);
            for (n=0;n<size;n++) { bigger[n]=text[n]; }
            mem_free(text);
            text=bigger;
        }
        for (n=0;n<got;n++) { text[size+n]=buf[n]; }
        size+=got;
    }
    text[size]='\0';
    file_close(file);
    return text;
}

/* where the game starts in a .csv save: the first line that starts with SAVEMARK. NULL if there isn't one */
char* save_start(char* text) {
    char *at=text;
    while (*at!='\0') {
        if (*at==SAVEMARK) { return at; }
        while (*at!='\0'&&*at!='\n') { at++; }
        if (*at=='\n') { at++; }
    }
    return NULL;
}

/* turns the game part of a .csv save back into a plain save, in place, by taking the SAVEMARK off every line */
char* save_part(char* text) {
    char *start=save_start(text),*at,*out;
    int line_start=1;
    if (start==NULL) { return text; }
    at=start;out=start;
    while (*at!='\0') {
        if (line_start&&*at==SAVEMARK) { at++;line_start=0;continue; }
        line_start=(*at=='\n');
        *out++=*at++;
    }
    *out='\0';
    return start;
}

/* the rows on top of a save become the data file again */
int restore_data(const char* from_path) {
    char *rows=read_whole_file(from_path),*end;
    void *file;
    if (rows==NULL) { return 0; }
    end=save_start(rows);
    if (end!=NULL) { *end='\0'; }
    file=rows[0]?file_open(data_path,FILEWRITE):0;
    if (file!=0) { write_text(file,rows);file_close(file); }
    mem_free(rows);
    return file!=0;
}

/* prints a whole file in the terminal, a chunk at a time */
void print_file(const char* path) {
    char buf[4096];
    int got;
    void *file=file_open(path,FILEREAD);
    if (file==0) { return; }
    while ((got=file_read(file,buf,sizeof(buf)))>0) { print_bytes(buf,got); }
    file_close(file);
}

/* ─── the log ───────────────────────────────────────────────────── */

/* start writing everything printed into the log. A new game starts a new log, a loaded game keeps adding to its old one */
void start_log(int new_log) {
    if (current_log!=0) { set_log_file(0);file_close(current_log); }
    current_log=file_open(current_log_path,new_log?FILEWRITE:FILEAPPEND);
    set_log_file(current_log);
}

void stop_log() {
    set_log_file(0);
    if (current_log!=0) { file_close(current_log); }
    current_log=0;
}

/* ─── writing a save ────────────────────────────────────────────── */

void line_int(char* line,int num) {
    text_add(line," ");text_add_int(line,num);
}

void write_line(void* file,char* line) {
    char mark[2];
    int n;
    if (save_marking) {
        mark[0]=SAVEMARK;mark[1]='\0';
        write_text(file,mark);
        /* so a spreadsheet doesn't think a quote starts a cell that runs on for lines */
        for (n=0;line[n]!='\0';n++) { if (line[n]=='"') { line[n]='\''; } }
    }
    text_add(line,"\n");
    write_text(file,line);
    line[0]='\0';
}

void write_ints(void* file,char* line,const char* tag,const int* nums,int count) {
    int n;
    text_add(line,tag);
    line_int(line,count);
    for (n=0;n<count;n++) { line_int(line,nums[n]); }
    write_line(file,line);
}

/* everybody in town and what they've been up to. */
void write_county(void* file,char* line,struct county* county) {
    int n;
    text_add(line,"COUNTY");line_int(line,county->settled);line_int(line,county->farmhands_per_farm);
    line_int(line,county->base_food_cost);line_int(line,county->curves_ready);line_int(line,county->past_count);
    write_line(file,line);
    write_ints(file,line,"PRICE",county->price,GOODCOUNT);
    write_ints(file,line,"LASTPRICE",county->last_price,GOODCOUNT);
    write_ints(file,line,"MADE",county->made,GOODCOUNT);
    write_ints(file,line,"WANTED",county->wanted,GOODCOUNT);
    write_ints(file,line,"SHIPPED",county->shipped,GOODCOUNT);
    write_ints(file,line,"PEOPLE",county->people,JOBCOUNT);
    write_ints(file,line,"WEALTH",county->wealth,JOBCOUNT);
    write_ints(file,line,"OUTPUT",county->output,JOBCOUNT);
    write_ints(file,line,"RUN",county->run,JOBCOUNT);
    write_ints(file,line,"FED",county->fed,JOBCOUNT);
    write_ints(file,line,"FUN",county->fun,JOBCOUNT);
    write_ints(file,line,"PAY",county->pay,JOBCOUNT);
    write_ints(file,line,"MOVED",county->moved,JOBCOUNT);
    write_ints(file,line,"OPEN",county->open,JOBCOUNT);
    write_ints(file,line,"MONOPOLY",county->monopoly,JOBCOUNT);
    write_ints(file,line,"HOLD",county->hold,JOBCOUNT);
    write_ints(file,line,"PASTYEAR",county->past_year,PASTYEARS);
    /* the curves and past years go one good to a line so no line gets too long */
    for (n=0;n<GOODCOUNT;n++) {
        write_ints(file,line,"CURVEBUY",county->curve_buy[n],CURVEPOINTS);
        write_ints(file,line,"CURVESELL",county->curve_sell[n],CURVEPOINTS);
        write_ints(file,line,"TRIED",county->round_price[n],CLEARROUNDS);
        write_ints(file,line,"TRIEDBUY",county->round_buy[n],CLEARROUNDS);
    }
    for (n=0;n<PASTYEARS;n++) {
        write_ints(file,line,"PASTPRICE",county->past_price[n],GOODCOUNT);
        write_ints(file,line,"PASTSOLD",county->past_sold[n],GOODCOUNT);
        write_ints(file,line,"PASTEAST",county->past_east[n],GOODCOUNT);
    }
}

/* every number the bank keeps that isn't a list, in the order they're saved. New ones go on the end */
void bank_numbers(struct bank* bank,int** at) {
    at[0]=&bank->capital;at[1]=&bank->player_debt;at[2]=&bank->player_debt_last;at[3]=&bank->rate;
    at[4]=&bank->deposit_rate;at[5]=&bank->level;at[6]=&bank->norm_velocity;at[7]=&bank->real_trend;
    at[8]=&bank->output_price;at[9]=&bank->expected;at[10]=&bank->inflation;at[11]=&bank->surprise;
    at[12]=&bank->world;at[13]=&bank->confidence;at[14]=&bank->velocity;at[15]=&bank->money;
    at[16]=&bank->start_money;at[17]=&bank->loans;at[18]=&bank->new_loans;at[19]=&bank->equity;
    at[20]=&bank->spending;at[21]=&bank->output;at[22]=&bank->defaults;at[23]=&bank->failures;
    at[24]=&bank->panic;at[25]=&bank->failed;at[26]=&bank->east_share;at[27]=&bank->past_count;
    at[28]=&bank->player_lent;at[29]=&bank->player_charged;at[30]=&bank->coins;at[31]=&bank->checking;
    at[32]=&bank->savings;at[33]=&bank->certificates;at[34]=&bank->vault;
}

/* the town's money and its bank */
void write_bank(void* file,char* line,struct bank* bank) {
    int *at[BANKNUMBERS],nums[BANKNUMBERS],n;
    bank_numbers(bank,at);
    for (n=0;n<BANKNUMBERS;n++) { nums[n]=*at[n]; }
    write_ints(file,line,"BANK",nums,BANKNUMBERS);
    write_ints(file,line,"CASH",bank->cash,JOBCOUNT);
    write_ints(file,line,"DEBT",bank->debt,JOBCOUNT);
    write_ints(file,line,"EARNED",bank->last_earned,JOBCOUNT);
    write_ints(file,line,"PLAYERIN",bank->player_in,JOBCOUNT);
    write_ints(file,line,"LEDGER",bank->ledger,LEDGERLINES);
    write_ints(file,line,"LOANWANT",bank->curve_want,RATEPOINTS);
    write_ints(file,line,"LOANOFFER",bank->curve_offer,RATEPOINTS);
    write_ints(file,line,"BANKYEAR",bank->past_year,MONEYYEARS);
    write_ints(file,line,"BANKLEVEL",bank->past_level,MONEYYEARS);
    write_ints(file,line,"BANKINFLATION",bank->past_inflation,MONEYYEARS);
    write_ints(file,line,"BANKDRIFTERS",bank->past_drifters,MONEYYEARS);
    write_ints(file,line,"BANKRATE",bank->past_rate,MONEYYEARS);
    write_ints(file,line,"BANKMONEY",bank->past_money,MONEYYEARS);
    write_ints(file,line,"BANKVELOCITY",bank->past_velocity,MONEYYEARS);
    write_ints(file,line,"BANKOUTPUT",bank->past_output,MONEYYEARS);
    write_ints(file,line,"BANKLOANS",bank->past_loans,MONEYYEARS);
    write_ints(file,line,"BANKWORLD",bank->past_world,MONEYYEARS);
    write_ints(file,line,"BANKM0",bank->past_m0,MONEYYEARS);
    write_ints(file,line,"BANKM1",bank->past_m1,MONEYYEARS);
    write_ints(file,line,"BANKM2",bank->past_m2,MONEYYEARS);
    /* the Economy charts, 50 numbers a line */
    for (n=0;n<ECONOMYINTS;n+=ECONOMYLINE) { write_ints(file,line,"ECONOMY",(int*)&bank->eco+n,smaller(ECONOMYLINE,ECONOMYINTS-n)); }
}

/* who makes the machines, and who made yours */
void write_makers(void* file,char* line,struct items* items) {
    text_add(line,"MAKERS");line_int(line,items->past_count);
    write_line(file,line);
    write_ints(file,line,"MADEBY",items->made_by,ITEMCOUNT);
    write_ints(file,line,"MADEGRADE",items->made_grade,ITEMCOUNT);
    write_ints(file,line,"MAKERREP",items->rep,MAKERCOUNT);
    write_ints(file,line,"MAKERGRADE",items->grade,MAKERCOUNT);
    write_ints(file,line,"MAKERUSE",items->in_use,MAKERCOUNT);
    write_ints(file,line,"MAKERSOLD",items->sold,MAKERCOUNT);
    write_ints(file,line,"MAKERBROKE",items->broke,MAKERCOUNT);
    write_ints(file,line,"MAKERYEAR",items->past_year,MAKERYEARS);
    write_ints(file,line,"MAKERPAST",items->past_rep,MAKERCOUNT*MAKERYEARS);
}

/* who the makers, the trusts and the bank are this game */
void write_businesses(void* file,char* line,struct game* game) {
    struct county *county=&game->market->county;
    int bank[2];
    bank[0]=county->bank_pick;bank[1]=county->bank_way;
    text_add(line,"BUSINESS");
    write_line(file,line);
    write_ints(file,line,"MAKERPICK",game->items.maker_pick,MAKERCOUNT);
    write_ints(file,line,"MAKERWAY",game->items.maker_way,MAKERCOUNT);
    write_ints(file,line,"TRUSTPICK",county->trust_pick,JOBCOUNT);
    write_ints(file,line,"TRUSTWAY",county->trust_way,JOBCOUNT);
    write_ints(file,line,"BANKNAME",bank,2);
}

/* the whole country: who owns what, the wars and how it's been going */
void labor_nums(int* nums,int writing) {
    int *fields[LABORNUMS],n;
    fields[0]=&labor.pay;fields[1]=&labor.morale;fields[2]=&labor.farmer;fields[3]=&labor.going;
    fields[4]=&labor.per_farm;fields[5]=&labor.wanted;fields[6]=&labor.hired;fields[7]=&labor.quit;
    fields[8]=&labor.drafted;fields[9]=&labor.work;fields[10]=&labor.bonus;fields[11]=&labor.farm_value;
    fields[12]=&labor.farm_age;fields[13]=&labor.school_year;fields[14]=&labor.bunkhouse;fields[15]=&labor.helped;
    fields[16]=&labor.threat_year;fields[17]=&labor.wave;fields[18]=&labor.baby_due;fields[19]=&labor.once;
    fields[20]=&labor.news_year;fields[21]=&labor.union_deal;fields[22]=&labor.kid_count;
    fields[23]=&labor.black;
    for (n=0;n<LABORNUMS;n++) {
        if (writing) { nums[n]=*fields[n]; } else { *fields[n]=nums[n]; }
    }
}

/* the kids go one field at a time, so each line is one kind of number */
void kid_fields(int field,int* nums,int writing) {
    int n,*value;
    for (n=0;n<MAXKIDS;n++) {
        switch (field) {
            case 0: { value=&labor.kids[n].name;break; }
            case 1: { value=&labor.kids[n].born;break; }
            case 2: { value=&labor.kids[n].trait;break; }
            case 3: { value=&labor.kids[n].status;break; }
            case 4: { value=&labor.kids[n].left;break; }
            case 5: { value=&labor.kids[n].school;break; }
            case 6: { value=&labor.kids[n].college;break; }
            default: { value=&labor.kids[n].place;break; }
        }
        if (writing) { nums[n]=*value; } else { *value=nums[n]; }
    }
}

const char* kid_tags[8]={ "KIDNAME","KIDBORN","KIDTRAIT","KIDSTATUS","KIDLEFT","KIDSCHOOL","KIDCOLLEGE","KIDPLACE" };

void write_labor(void* file,char* line) {
    int nums[LABORNUMS],kid_nums[MAXKIDS],n;
    labor_nums(nums,1);
    text_add(line,"LABOR");
    write_line(file,line);
    write_ints(file,line,"LABORNUMS",nums,LABORNUMS);
    for (n=0;n<8;n++) {
        kid_fields(n,kid_nums,1);
        write_ints(file,line,kid_tags[n],kid_nums,MAXKIDS);
    }
    write_ints(file,line,"PULLS",labor.pull,LABORPULLS);
    write_ints(file,line,"PASTGOING",labor.past_going,LABORYEARS);
    write_ints(file,line,"PASTPAID",labor.past_paid,LABORYEARS);
    write_ints(file,line,"PASTCREW",labor.past_crew,LABORYEARS);
    write_ints(file,line,"PASTFAMILY",labor.past_family,LABORYEARS);
    write_ints(file,line,"PASTMORALE",labor.past_morale,LABORYEARS);
}

void freight_nums(int* nums,int writing) {
    int *fields[FREIGHTNUMS],n;
    fields[0]=&freight.how;fields[1]=&freight.team;fields[2]=&freight.grange;fields[3]=&freight.road_year;
    fields[4]=&freight.erie_year;fields[5]=&freight.canal_vote;fields[6]=&freight.canal_year;fields[7]=&freight.canal_gone;
    fields[8]=&freight.steam_year;fields[9]=&freight.coal_year;fields[10]=&freight.flat_last;fields[11]=&freight.rail_year;
    fields[12]=&freight.rail2_year;fields[13]=&freight.trust_year;fields[14]=&freight.granger_year;fields[15]=&freight.icc_year;
    fields[16]=&freight.reefer_year;fields[17]=&freight.steamwagon_year;fields[18]=&freight.motor_year;fields[19]=&freight.markup;
    fields[20]=&freight.rail_name;fields[21]=&freight.rail2_name;fields[22]=&freight.motor_name;fields[23]=&freight.river_closed;
    fields[24]=&freight.canal_closed;fields[25]=&freight.gas;fields[26]=&freight.epizootic;fields[27]=&freight.paved_year;fields[28]=&freight.horses;
    for (n=0;n<FREIGHTNUMS;n++) {
        if (writing) { nums[n]=*fields[n]; } else { *fields[n]=nums[n]; }
    }
}

const char* freight_tags[ROUTES]={ "PASTWAGON","PASTFLATBOAT","PASTSTEAMBOAT","PASTCANAL","PASTRAIL" };

void write_freight(void* file,char* line) {
    int nums[FREIGHTNUMS],route;
    freight_nums(nums,1);
    text_add(line,"FREIGHT");
    write_line(file,line);
    write_ints(file,line,"FREIGHTNUMS",nums,FREIGHTNUMS);
    for (route=0;route<ROUTES;route++) { write_ints(file,line,freight_tags[route],freight.past_cost[route],FREIGHTYEARS); }
    write_ints(file,line,"PASTBAND",freight.past_band,FREIGHTYEARS);
}

#define WEATHERNUMS 7

void weather_nums(int* nums,int writing) {
    int *fields[WEATHERNUMS];
    int n;
    fields[0]=&weather.enso;fields[1]=&weather.enso_last;fields[2]=&weather.next_enso;fields[3]=&weather.plowed;
    fields[4]=&weather.dry_years;fields[5]=&weather.dust;fields[6]=&weather.dust_count;
    for (n=0;n<WEATHERNUMS;n++) {
        if (writing) { nums[n]=*fields[n]; } else { *fields[n]=nums[n]; }
    }
}

void write_weather(void* file,char* line) {
    int nums[WEATHERNUMS];
    weather_nums(nums,1);
    text_add(line,"WEATHER");
    write_line(file,line);
    write_ints(file,line,"WEATHERNUMS",nums,WEATHERNUMS);
    write_ints(file,line,"RAIN",weather.rain,AREAS);
    write_ints(file,line,"NEXTRAIN",weather.next_rain,AREAS);
    write_ints(file,line,"PASTENSO",weather.past_enso,GAMEYEARS);
    write_ints(file,line,"PASTHOME",weather.past_home,GAMEYEARS);
    write_ints(file,line,"PASTPLAINS",weather.past_plains,GAMEYEARS);
    write_ints(file,line,"PASTPLOWED",weather.past_plowed,GAMEYEARS);
    write_ints(file,line,"PASTDUST",weather.past_dust,GAMEYEARS);
}

#define EXCHANGENUMS 9

void exchange_nums(int* nums,int writing) {
    int *fields[EXCHANGENUMS];
    int n;
    fields[0]=&exchange.steel_name;fields[1]=&exchange.oil_name;fields[2]=&exchange.crash_year;fields[3]=&exchange.dividends;
    fields[4]=&exchange.futures_made;fields[5]=&exchange.pick_stock;fields[6]=&exchange.pick_good;fields[7]=&exchange.market;fields[8]=&exchange.long_rate;
    for (n=0;n<EXCHANGENUMS;n++) {
        if (writing) { nums[n]=*fields[n]; } else { *fields[n]=nums[n]; }
    }
}

const char* stock_tags[STOCKCOUNT]={ "PASTBANKSHARE","PASTRAILSHARE","PASTMAKER1SHARE","PASTMAKER2SHARE","PASTMAKER3SHARE","PASTSTEELSHARE","PASTOILSHARE","PASTMOTORSHARE" };

void write_exchange(void* file,char* line) {
    int nums[EXCHANGENUMS],n;
    exchange_nums(nums,1);
    text_add(line,"EXCHANGE");
    write_line(file,line);
    write_ints(file,line,"EXCHANGENUMS",nums,EXCHANGENUMS);
    write_ints(file,line,"SHAREPRICE",exchange.price,STOCKCOUNT);
    write_ints(file,line,"SHAREDIVIDEND",exchange.dividend,STOCKCOUNT);
    write_ints(file,line,"SHARESTEADY",exchange.steady,STOCKCOUNT);
    write_ints(file,line,"SHAREMOOD",exchange.mood,STOCKCOUNT);
    write_ints(file,line,"SHARESOWNED",exchange.owned,STOCKCOUNT);
    write_ints(file,line,"SHARESPAID",exchange.paid,STOCKCOUNT);
    write_ints(file,line,"SHAREOPEN",exchange.open,STOCKCOUNT);
    write_ints(file,line,"FUTUREGOOD",exchange.fut_good,FUTURES);
    write_ints(file,line,"FUTURELOADS",exchange.fut_loads,FUTURES);
    write_ints(file,line,"FUTUREPRICE",exchange.fut_price,FUTURES);
    write_ints(file,line,"FUTUREYEAR",exchange.fut_year,FUTURES);
    write_ints(file,line,"FUTUREMARGIN",exchange.fut_margin,FUTURES);
    for (n=0;n<STOCKCOUNT;n++) { write_ints(file,line,stock_tags[n],exchange.past_price[n],GAMEYEARS); }
}

void write_nation(void* file,char* line) {
    int nums[24];
    nums[0]=nation.tension;nums[1]=nation.britain;nums[2]=nation.mexico;nums[3]=nation.tariff;
    nums[4]=nation.war_extra;nums[5]=nation.war_slow;nums[6]=nation.debt;nums[7]=nation.tax;
    nums[8]=nation.split;nums[9]=nation.lean;nums[10]=nation.embargo;nums[11]=nation.conflict_count;nums[12]=nation.bonds;nums[13]=nation.bond_war;
    nums[14]=nation.up_to;nums[15]=nation.shore_to;nums[16]=nation.canada;nums[17]=nation.nueces;nums[18]=nation.gila_mexico;
    nums[19]=nation.notch_to;nums[20]=nation.texas_cut;nums[21]=nation.baja;
    nums[22]=nation.cuba;nums[23]=nation.settlement_route;
    text_add(line,"NATION");
    write_line(file,line);
    write_ints(file,line,"NATIONNUMS",nums,24);
    write_ints(file,line,"OWNER",nation.owner,REGIONS);
    write_ints(file,line,"STATUS",nation.status,REGIONS);
    write_ints(file,line,"SLAVE",nation.slave,REGIONS);
    write_ints(file,line,"SLIP",nation.slip,REGIONS);
    write_ints(file,line,"PARTOF",nation.part_of,REGIONS);
    write_ints(file,line,"JOINED",nation.joined,REGIONS);
    write_ints(file,line,"FIGHTING",nation.fighting,REGIONS);
    write_ints(file,line,"HAPPENED",nation.happened,THINGS);
    write_ints(file,line,"TRIED",nation.tried,CONFLICTKINDS);
    write_ints(file,line,"WARKIND",nation.conflict_kind,MAXCONFLICTS);
    write_ints(file,line,"WARSTART",nation.conflict_start,MAXCONFLICTS);
    write_ints(file,line,"WAREND",nation.conflict_end,MAXCONFLICTS);
    write_ints(file,line,"WARFRONT",nation.conflict_front,MAXCONFLICTS);
    write_ints(file,line,"WAROUT",nation.conflict_out,MAXCONFLICTS);
    write_ints(file,line,"WARASKED",nation.asked,MAXCONFLICTS);
    write_ints(file,line,"PASTTENSION",nation.past_tension,NATIONYEARS);
    write_ints(file,line,"PASTTARIFF",nation.past_tariff,NATIONYEARS);
    write_ints(file,line,"PASTFREE",nation.past_free,NATIONYEARS);
    write_ints(file,line,"PASTSLAVE",nation.past_slave,NATIONYEARS);
    write_ints(file,line,"PASTTAX",nation.past_tax,NATIONYEARS);
    write_ints(file,line,"PASTWAR",nation.past_war,NATIONYEARS);
}

void write_friend(char* line,struct friendship* f) {
    line_int(line,f->bond);line_int(line,f->memory);line_int(line,f->year);
}

void write_more(char* line,const struct person* p) { int n;for (n=0;n<MOREWORDS*2;n++) { line_int(line,p->more[n/MOREWORDS][n%MOREWORDS]); } }
void write_person(char* line,const struct person* p) {
    line_int(line,p->born);line_int(line,p->female);line_int(line,p->side[0]);line_int(line,p->side[1]);
    line_int(line,p->style);line_int(line,p->scar);line_int(line,p->sensitized);
    line_int(line,p->origin);line_int(line,p->quirks[0]);line_int(line,p->quirks[1]);
    line_int(line,p->illness);line_int(line,p->sick_until);line_int(line,p->mood);line_int(line,p->gene[0]);line_int(line,p->gene[1]);
    line_int(line,p->hidden[0]);line_int(line,p->hidden[1]);line_int(line,p->mark);line_int(line,p->immune);line_int(line,p->lead);line_int(line,p->dull);
    line_int(line,p->rare[0]);line_int(line,p->rare[1]);line_int(line,p->dads);line_int(line,p->moms);line_int(line,p->line);
    write_more(line,p);
}

#define BARNNUMBERS 17

/* the barn's numbers that aren't lists, in the order they're saved */
void barn_numbers(int** at) {
    at[0]=&barn.keep;at[1]=&barn.land;at[2]=&barn.land_push;at[3]=&barn.debt;at[4]=&barn.rate;
    at[5]=&barn.years;at[6]=&barn.missed;at[7]=&barn.insured;at[8]=&barn.insurer;at[9]=&barn.bred;
    at[10]=&barn.worth;at[11]=&barn.crowd;at[12]=&barn.boom;at[13]=&barn.lots;at[14]=&barn.lot_paid;at[15]=&barn.coins;at[16]=&barn.coin_paid;
}

void write_world(void* file,char* line);
void write_town(void* file,char* line) {
    int n,*at[BARNNUMBERS];
    struct resident *r;
    barn_numbers(at);
    text_add(line,"BARN");for (n=0;n<BARNNUMBERS;n++) { line_int(line,*at[n]); } write_line(file,line);
    write_ints(file,line,"BARNLOADS",barn.loads,GOODCOUNT);write_ints(file,line,"BARNSOLD",barn.sold,GOODCOUNT);
    write_ints(file,line,"LANDPRICE",barn.past_land,LANDYEARS);write_ints(file,line,"LANDWORTH",barn.past_worth,LANDYEARS);
    write_ints(file,line,"PASTIN",money_past.in,GAMEYEARS);write_ints(file,line,"PASTOUT",money_past.out,GAMEYEARS);write_ints(file,line,"PASTWORTH",money_past.worth,GAMEYEARS);
    text_add(line,"SEEDS");for (n=0;n<GOODCOUNT;n++) { line_int(line,barn.seeds[n].side[0]);line_int(line,barn.seeds[n].side[1]); } write_line(file,line);
    write_ints(file,line,"PEOPLES",peoples.share,KINDS);write_ints(file,line,"PEOPLEWAVE",peoples.wave,KINDS);
    text_add(line,"PEOPLETOP");line_int(line,peoples.top);write_line(file,line);
    for (n=0;n<PEOPLEYEARS;n++) {
        int i;
        text_add(line,"PEOPLEPAST");for (i=0;i<KINDS;i++) { line_int(line,peoples.past[i][n]); } write_line(file,line);
    }
    for (n=0;n<TOWNSPOTS;n++) {
        r=&town.who[n];
        text_add(line,"RESIDENT");line_int(line,r->used);
        if (r->used) {
            line_int(line,r->name);line_int(line,r->family);line_int(line,r->job);line_int(line,r->spouse);
            line_int(line,r->father);line_int(line,r->mother);line_int(line,r->foe);line_int(line,r->pal);line_int(line,r->bond);
            line_int(line,r->money);line_int(line,r->owes);line_int(line,r->due);write_person(line,&r->person);
        }
        write_line(file,line);
    }
    write_ints(file,line,"LAWS",town.laws,LAWCOUNT);
    text_add(line,"TOWNHALL");line_int(line,town.mayor);line_int(line,town.standing);line_int(line,town.asked);line_int(line,town.law_year);line_int(line,town.log_count);write_line(file,line);
    for (n=0;n<town.log_count;n++) {
        struct town_line *said=&town.log[(town.log_first+n)%TOWNLOG];
        text_add(line,"SAID");line_int(line,said->year);line_int(line,(int)said->color);text_add(line," ");text_add(line,said->text);write_line(file,line);
    }
    write_world(file,line);
}

/* a table where every row is only ints. The empty rows (where the first number is 0) get left out */
/* a row with nothing in it at all doesn't need saving */
int row_empty(const int* row,int wide) { int k;for (k=0;k<wide;k++) { if (row[k]) { return 0; } } return 1; }
void write_rows(void* file,char* line,const char* tag,const int* rows,int wide,int count) {
    int n,k,used=0;
    for (n=0;n<count;n++) { used+=!row_empty(rows+n*wide,wide); }
    text_add(line,tag);line_int(line,used);write_line(file,line);
    for (n=0;n<count;n++) {
        if (row_empty(rows+n*wide,wide)) { continue; }
        text_add(line,"R");line_int(line,n);for (k=0;k<wide;k++) { line_int(line,rows[n*wide+k]); } write_line(file,line);
    }
}
#define DEEDROW 10
void write_world(void* file,char* line) {
    int n,k,row[TOWNSPOTS],first=bigger(world.deeds-DEEDS,0);
    text_add(line,"WORLD");line_int(line,world.deeds);line_int(line,world.your_club);line_int(line,world.contest);line_int(line,world.now);line_int(line,world.loud);write_line(file,line);
    write_rows(file,line,"SOULS",(const int*)world.soul,SOULINTS,TOWNSPOTS);
    for (n=0;n<TOWNSPOTS;n++) { for (k=0;k<TOWNSPOTS;k++) { row[k]=world.feel[n][k]; } write_ints(file,line,"FEEL",row,TOWNSPOTS); }
    write_rows(file,line,"RECORDS",(const int*)world.rec,RECORDINTS,RECORDS);
    for (n=first;n<world.deeds;n+=DEEDROW) {
        text_add(line,"DEEDS");
        for (k=n;k<n+DEEDROW&&k<world.deeds;k++) { const struct deed *d=&world.deed[k%DEEDS];line_int(line,d->year);line_int(line,d->kind);line_int(line,d->a);line_int(line,d->b);line_int(line,d->thing); }
        write_line(file,line);
    }
    write_rows(file,line,"THINGS",(const int*)world.thing,sizeof(struct thing)/sizeof(int),RELICS);
    write_rows(file,line,"BEASTS",(const int*)world.beast,sizeof(struct beast)/sizeof(int),BEASTS);
    write_rows(file,line,"CRIMES",(const int*)world.crime,sizeof(struct crime)/sizeof(int),CRIMES);
    write_rows(file,line,"RUMORS",(const int*)world.rumor,sizeof(struct rumor)/sizeof(int),RUMORS);
    write_rows(file,line,"CLUBS",(const int*)world.club,sizeof(struct club)/sizeof(int),CLUBS);
    write_ints(file,line,"WILDNOW",world.wild.now,WILDS);write_ints(file,line,"WILDRULE",world.wild.rule,WILDS);write_ints(file,line,"WILDGONE",world.wild.gone,WILDS);write_ints(file,line,"WILDBAG",world.wild.bag,WILDS);
    for (n=0;n<WILDS;n++) { write_ints(file,line,"WILDPAST",world.wild.past[n],WILDYEARS); }
    for (n=0;n<DIGROWS;n++) { write_ints(file,line,"GROUNDROW",world.digs.ground[n],DIGCOLS); }
    text_add(line,"DIGS");line_int(line,world.digs.picks);line_int(line,world.digs.bird);line_int(line,world.digs.found);line_int(line,world.digs.caved);line_int(line,world.digs.deepest);line_int(line,world.digs.door);write_line(file,line);
    write_rows(file,line,"NEARS",(const int*)world.near,NEARINTS,NEARS);write_rows(file,line,"NEARNEWS",(const int*)world.near_log,4,NEARNEWS);
    write_ints(file,line,"BENDS",world.bends,NEARBENDS);write_rows(file,line,"PLOTS",(const int*)world.plot,PLOTINTS,PLOTS);
    write_rows(file,line,"SECTS",(const int*)world.sect,SECTINTS,SECTS);write_rows(file,line,"SONGS",(const int*)world.song,SONGINTS,SONGS);
    write_rows(file,line,"FEASTS",(const int*)world.feast,FEASTINTS,FEASTS);write_rows(file,line,"FIGHTS",(const int*)world.fight,FIGHTINTS,FIGHTLOG);
    text_add(line,"BELIEFS");line_int(line,world.your_sect);line_int(line,world.fights);write_line(file,line);
    write_rows(file,line,"GHOSTS",(const int*)world.ghost,GHOSTINTS,GHOSTS);write_rows(file,line,"SCHEMES",(const int*)world.scheme,SCHEMEINTS,SCHEMES);
    write_rows(file,line,"PAPERS",(const int*)world.issue,ISSUEINTS,PAPERYEARS);
    write_rows(file,line,"TALES",(const int*)world.tale,TALEINTS,TALES);
    write_rows(file,line,"TOLD",world.told,30,TALEMOST/30);
    write_ints(file,line,"LAND",(const int*)&world.land,LANDINTS);
    write_ints(file,line,"MIND",(const int*)&world.mind,MINDINTS);
    write_rows(file,line,"IDEAS",(const int*)world.idea,IDEAINTS,IDEAS);write_rows(file,line,"BOOKS",(const int*)world.book,BOOKINTS,BOOKS);
    write_rows(file,line,"YARD",world.yard.have,STUFFS,8);for (n=0;n<STUFFS;n++) { write_ints(file,line,"YARDPAST",world.yard.past[n],YARDYEARS); }
    write_rows(file,line,"DEBTS",(const int*)world.debt,DEBTINTS,DEBTS);write_rows(file,line,"WORDS",(const int*)world.word,WORDINTS,WORDS);
    write_rows(file,line,"SITES",(const int*)world.site,WORKSITEINTS,WORKSITES);write_rows(file,line,"PETS",(const int*)world.pet,PETINTS,PETS);
    write_ints(file,line,"GANG",(const int*)&world.gang,GANGINTS);write_ints(file,line,"MINE",(const int*)&world.mine,SHAFTINTS);write_ints(file,line,"NIGHT",(const int*)&world.night,STRANGERINTS);write_ints(file,line,"DECREE",(const int*)&world.decree,DECREEINTS);
    text_add(line,"PURSE");line_int(line,world.your_ideas);line_int(line,world.purse);line_int(line,world.failed);line_int(line,world.panic);line_int(line,world.yard.winter);line_int(line,world.yard.hungry);line_int(line,world.yard.cold);line_int(line,world.yard.wagons);line_int(line,world.yard.robbed);line_int(line,world.yard.hunger_year);line_int(line,world.your_talk);line_int(line,world.your_ride);write_line(file,line);
    text_add(line,"COUNTYSEAT");line_int(line,world.near_told);line_int(line,world.seat);line_int(line,world.bell);line_int(line,world.great_fire);line_int(line,world.great_size);line_int(line,world.left_church);line_int(line,world.paper_title);write_line(file,line);
}

#define KINNUMBERS 11
/* the numbers about somebody in the family book, in the order they're saved */
void kin_numbers_at(struct relative* r,int** at) {
    at[0]=&r->hand;at[1]=&r->last;at[2]=&r->father;at[3]=&r->mother;at[4]=&r->spouse;at[5]=&r->wed;
    at[6]=&r->died;at[7]=&r->cause;at[8]=&r->live;at[9]=&r->job;at[10]=&r->place;
}
#define KINFEELINGS 9
void kin_feelings_at(struct relative* r,int** at) {
    at[0]=&r->money;at[1]=&r->bond;at[2]=&r->mood;at[3]=&r->grudge;at[4]=&r->why;at[5]=&r->mad;at[6]=&r->secret;at[7]=&r->known;at[8]=&r->kids;
}

#define MINTNUMBERS 18
void mint_numbers(int** at) {
    at[0]=&mint.law;at[1]=&mint.since;at[2]=&mint.extra;at[3]=&mint.gold;at[4]=&mint.silver;at[5]=&mint.backing;
    at[6]=&mint.pound;at[7]=&mint.sold;at[8]=&mint.bought;at[9]=&mint.corn_law;at[10]=&mint.scare;at[11]=&mint_extra;
    at[12]=&propane.step;at[13]=&propane.when;at[14]=&propane.skill;at[15]=&propane.tries;at[16]=&propane.works;at[17]=&propane.kits;
}
#define MINTPASTS 8
const char* mint_tags[MINTPASTS]={ "MINTEXTRA","MINTPOUND","MINTSILVER","MINTLAW","MINTSOLD","MINTBOUGHT","MINTDUTY","MINTGOLD" };
void mint_pasts(int** at) {
    at[0]=mint.past_extra;at[1]=mint.past_pound;at[2]=mint.past_silver;at[3]=mint.past_law;at[4]=mint.past_sold;at[5]=mint.past_bought;at[6]=mint.past_duty;at[7]=mint.past_gold;
}
void write_mint(void* file,char* line) {
    int n,*at[MINTNUMBERS];
    mint_numbers(at);text_add(line,"MINT");for (n=0;n<MINTNUMBERS;n++) { line_int(line,*at[n]); } write_line(file,line);
    write_ints(file,line,"DUTIES",mint.duty,PARTNERS);write_ints(file,line,"MADAT",mint.mad,PARTNERS);
    mint_pasts(at);for (n=0;n<MINTPASTS;n++) { write_ints(file,line,mint_tags[n],at[n],NATIONYEARS); }
}

void write_sick(void* file,char* line) {
    int n;
    text_add(line,"SICKNESS");line_int(line,sick.kind);line_int(line,sick.year);line_int(line,sick.home);line_int(line,sick.open);line_int(line,sick.spread);line_int(line,sick.count);write_line(file,line);
    write_ints(file,line,"SICKWEEKS",sick.weeks,SICKWEEKS);write_ints(file,line,"SICKHOUSES",sick.house,TOWNSPOTS);
    for (n=0;n<sick.count;n++) {
        struct outbreak *o=&sick.log[n];
        text_add(line,"OUTBREAK");line_int(line,o->year);line_int(line,o->kind);line_int(line,o->by);line_int(line,o->cases);line_int(line,o->dead);line_int(line,o->home);write_line(file,line);
    }
}

void write_kin(void* file,char* line) {
    int n,i,*at[KINNUMBERS];
    text_add(line,"KINBOOK");line_int(line,kin.count);line_int(line,kin.self);line_int(line,kin.log_count);line_int(line,kin.funeral);
    line_int(line,kin.parties);line_int(line,kin.secrets_told);for (n=0;n<3;n++) { line_int(line,kin.last_drama[n]); } write_line(file,line);
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        text_add(line,"RELATIVE ");text_add(line,r->name);
        kin_numbers_at(r,at);for (i=0;i<KINNUMBERS;i++) { line_int(line,*at[i]); }
        kin_feelings_at(r,at);for (i=0;i<KINFEELINGS;i++) { line_int(line,*at[i]); }
        write_person(line,&r->person);write_line(file,line);
    }
    for (n=0;n<HEIRLOOMS;n++) {
        struct heirloom *h=&kin.things[n];
        text_add(line,"HEIRLOOM");line_int(line,h->kind);line_int(line,h->made);line_int(line,h->maker);line_int(line,h->owner);line_int(line,h->since);line_int(line,h->hands);line_int(line,h->stolen);write_line(file,line);
    }
    for (n=0;n<KINTHREADS;n++) { struct kin_thread *t=&kin.threads[n];text_add(line,"TROUBLE");line_int(line,t->drama);line_int(line,t->a);line_int(line,t->b);line_int(line,t->year);write_line(file,line); }
    write_ints(file,line,"KINALIVE",kin.alive,KINYEARS);write_ints(file,line,"KINBORN",kin.born,KINYEARS);write_ints(file,line,"KINGONE",kin.gone,KINYEARS);
    for (n=0;n<kin.log_count;n++) {
        struct kin_line *said=kin_line_at(n);
        text_add(line,"KINSAID");line_int(line,said->year);line_int(line,(int)said->color);line_int(line,said->a);line_int(line,said->b);text_add(line," ");text_add(line,said->text);write_line(file,line);
    }
}

/* the old families come back from the seed. Everybody after them is a line each */
#define LINENUMBERS 20
void line_numbers(struct line* l,int** at) {
    struct person *p=&l->person;
    at[0]=&p->born;at[1]=&p->female;at[2]=&p->origin;at[3]=&p->style;at[4]=&p->mark;at[5]=&p->side[0];at[6]=&p->side[1];at[7]=&p->gene[0];at[8]=&p->gene[1];
    at[9]=&p->hidden[0];at[10]=&p->hidden[1];at[11]=&p->rare[0];at[12]=&p->rare[1];at[13]=&l->father;at[14]=&l->mother;at[15]=&l->died;at[16]=&l->last;at[17]=&l->took[0];at[18]=&l->took[1];at[19]=&p->dads;
}
void write_lines(void* file,char* line) {
    int n,i,*at[LINENUMBERS];
    text_add(line,"LINES");line_int(line,lines.seed);line_int(line,lines.count-lines.old);write_line(file,line);
    for (n=lines.old;n<lines.count;n++) {
        text_add(line,"L ");text_add(line,lines.who[n].name[0]?lines.who[n].name:"-");
        line_numbers(&lines.who[n],at);for (i=0;i<LINENUMBERS;i++) { line_int(line,*at[i]); }
        line_int(line,lines.who[n].person.moms);write_more(line,&lines.who[n].person);write_line(file,line);
    }
}
int write_save(struct game* game,const char* path) {
    char line[SAVELINELEN];
    struct market_year *market_year;
    struct crop *crop;
    struct crop_year *crop_year;
    struct farm *farm;
    struct effect *effect;
    int count,n;
    char *data;
    void *file=file_open(path,FILEWRITE);
    if (file==0) { return 0; }

    /* every year so far on top, the same as farmgame_data.csv */
    data=read_whole_file(data_path);
    if (data!=NULL) { write_text(file,data);mem_free(data); }
    save_marking=1;

    /* the first line is all the slot list needs */
    line[0]='\0';
    text_add(line,"FARMGAME");line_int(line,SAVEVERSION);line_int(line,game->year);line_int(line,game->money);line_int(line,count_farms(game->farms));
    write_line(file,line);
    text_add(line,"GAME");line_int(line,game->year);line_int(line,game->last_year);line_int(line,game->money);
    write_line(file,line);
    write_ints(file,line,"EVENTS",game->event_counts,EVENTCOUNT);

    text_add(line,"MARKET");line_int(line,game->market->population);line_int(line,game->market->growth);line_int(line,game->market->weather);
    line_int(line,game->market->next_weather);line_int(line,game->market->food_index);line_int(line,game->market->rival_total);
    write_line(file,line);
    count=0;
    for (market_year=game->market->history;market_year!=NULL;market_year=market_year->next_year) { count++; }
    text_add(line,"MARKETYEARS");line_int(line,count);
    write_line(file,line);
    for (market_year=game->market->history;market_year!=NULL;market_year=market_year->next_year) {
        text_add(line,"Y");line_int(line,market_year->year);line_int(line,market_year->population);line_int(line,market_year->money);
        line_int(line,market_year->food_index);line_int(line,market_year->rival_total);
        write_line(file,line);
    }

    write_ints(file,line,"ARRIVE",game->items.arrive_year,ITEMCOUNT);
    write_ints(file,line,"PRICE",game->items.price,ITEMCOUNT);
    write_ints(file,line,"STOCK",game->items.in_stock,ITEMCOUNT);
    write_ints(file,line,"OWNED",game->items.owned,ITEMCOUNT);

    text_add(line,"CROPS");line_int(line,count_crops(game->crops));
    write_line(file,line);
    for (crop=game->crops;crop!=NULL;crop=crop->next_crop) {
        count=0;
        for (crop_year=crop->history;crop_year!=NULL;crop_year=crop_year->next_year) { count++; }
        text_add(line,"CROP ");text_add(line,crop->name);
        line_int(line,crop->price);line_int(line,crop->base_price);line_int(line,crop->mineral_add);line_int(line,crop->mineral_del);
        line_int(line,crop->taste);line_int(line,crop->rival_farms);line_int(line,crop->supply);line_int(line,crop->demand);
        line_int(line,color_spot(crop->color));line_int(line,count);
        write_line(file,line);
        for (crop_year=crop->history;crop_year!=NULL;crop_year=crop_year->next_year) {
            text_add(line,"CY");line_int(line,crop_year->year);line_int(line,crop_year->price);line_int(line,crop_year->supply);
            line_int(line,crop_year->demand);line_int(line,crop_year->rival_farms);
            write_line(file,line);
        }
    }

    text_add(line,"FARMS");line_int(line,count_farms(game->farms));
    write_line(file,line);
    for (farm=game->farms;farm!=NULL;farm=farm->next_farm) {
        text_add(line,"FARM ");text_add_char(line,farm->name);
        line_int(line,farm->current_crop);line_int(line,farm->upgrades);line_int(line,farm->has_oil);
        for (n=0;n<MINERALCOUNT;n++) { line_int(line,farm->minerals[n]); }
        write_line(file,line);
    }

    count=0;
    for (effect=game->effects;effect!=NULL;effect=effect->next_effect) { count++; }
    text_add(line,"EFFECTS");line_int(line,count);
    write_line(file,line);
    for (effect=game->effects;effect!=NULL;effect=effect->next_effect) {
        /* the name goes last since it can have spaces in it */
        text_add(line,"EFFECT");line_int(line,effect->category);line_int(line,effect->duration);line_int(line,effect->magnitude);
        line_int(line,effect->target);text_add(line," ");text_add(line,effect->name);
        write_line(file,line);
    }

    text_add(line,"HISTORY");line_int(line,history_count);
    write_line(file,line);
    for (n=0;n<history_count;n++) {
        text_add(line,"H");line_int(line,history_at(n)->year);line_int(line,color_spot(history_at(n)->color));
        text_add(line," ");text_add(line,history_at(n)->text);
        write_line(file,line);
        text_add(line,"DETAIL ");text_add(line,history_at(n)->detail);
        write_line(file,line);
    }

    write_county(file,line,&game->market->county);
    write_bank(file,line,&game->market->county.bank);
    write_makers(file,line,&game->items);
    write_businesses(file,line,game);
    text_add(line,"HOME");line_int(line,home_pick);
    write_line(file,line);
    write_nation(file,line);
    write_labor(file,line);
    write_freight(file,line);
    write_weather(file,line);
    write_exchange(file,line);
    text_add(line,"HOUSE");
    line_int(line,house.partner);
    line_int(line,house.bond);
    line_int(line,house.married);
    line_int(line,house.evening);
    line_int(line,house.helper);
    line_int(line,house.lead);
    line_int(line,house.request);
    write_line(file,line);
    text_add(line,"ROSTER");line_int(line,roster.next);line_int(line,roster.count);
    line_int(line,roster.visit_year);line_int(line,roster.hire_year);line_int(line,roster.visit_bonus);
    write_line(file,line);
    for (n=0;n<labor.kid_count;n++) {
        text_add(line,"KIN");write_friend(line,&labor.kids[n].friend);line_int(line,labor.kids[n].farm_age);
        line_int(line,labor.kids[n].kin);line_int(line,labor.kids[n].suitor);line_int(line,labor.kids[n].asked);
        write_person(line,&labor.kids[n].person);line_int(line,labor.kids[n].book);
        write_line(file,line);
    }
    for (n=0;n<roster.count;n++) {
        text_add(line,"WORKER");line_int(line,roster.people[n].id);
        line_int(line,roster.people[n].since);line_int(line,roster.people[n].away);
        write_friend(line,&roster.people[n].friend);
        write_person(line,&roster.people[n].person);
        write_line(file,line);
    }
    text_add(line,"OUTINGS");line_int(line,life.ad);line_int(line,life.gear);
    line_int(line,life.sold);line_int(line,life.meat);line_int(line,life.orchard);line_int(line,life.clubs);line_int(line,life.dad);
    line_int(line,life.carry);
    for (n=0;n<PENS;n++) {
        line_int(line,life.animal[n]);line_int(line,life.age[n]);line_int(line,life.pen_name[n]);line_int(line,life.pen_female[n]);line_int(line,life.pen_due[n]);
        line_int(line,life.pen_seed[n].side[0]);line_int(line,life.pen_seed[n].side[1]);line_int(line,life.pen_mate[n].side[0]);line_int(line,life.pen_mate[n].side[1]);
    }
    line_int(line,life.ribbons);line_int(line,life.fair_year);
    write_line(file,line);
    for (n=0;n<COUSINS;n++) {
        struct cousin* c=&life.cousins[n];
        text_add(line,"COUSIN");line_int(line,c->id);line_int(line,c->bond);line_int(line,c->here);line_int(line,c->wrote);line_int(line,c->book);
        write_person(line,&c->person);write_line(file,line);
    }
    text_add(line,"GROUND");for(n=0;n<26;n++) { line_int(line,wetness[n]); } write_line(file,line);
    text_add(line,"LIFE");line_int(line,life.pending);line_int(line,life.trust);line_int(line,life.widowed);
    line_int(line,life.last_outing);line_int(line,life.last_supper);line_int(line,life.generation);line_int(line,life.heir);
    line_int(line,roster.pass_year);line_int(line,life.other_man);line_int(line,life.farm_from);line_int(line,life.roomers);line_int(line,life.asked_in);line_int(line,life.dad_hand);line_int(line,life.social_year);
    write_person(line,&life.self);write_person(line,&life.applicant);write_line(file,line);
    text_add(line,"CARRYING");line_int(line,life.other.born!=0);if (life.other.born) { write_person(line,&life.other); } write_line(file,line);
    text_add(line,"ELDERS");write_person(line,&life.parent[0]);write_person(line,&life.parent[1]);
    write_person(line,&life.uncle);write_person(line,&life.wife);write_line(file,line);
    for (n=0;n<LOCALS;n++) {
        struct contact* c=&life.town[n];
        text_add(line,"LOCAL");line_int(line,c->name);line_int(line,c->bond);line_int(line,c->support_start);
        line_int(line,c->pay_support);line_int(line,c->child_name);line_int(line,c->cousin);line_int(line,c->book);line_int(line,c->child_book);write_person(line,&c->person);
        if (c->support_start) { write_person(line,&c->child); }
        write_line(file,line);
    }
    write_town(file,line);
    write_lines(file,line);write_kin(file,line);write_sick(file,line);write_mint(file,line);
    text_add(line,"END");
    write_line(file,line);
    save_marking=0;
    file_close(file);
    return 1;
}

/* the start of every year. Saves the game and a copy of the log so far */
void autosave(struct game* game) {
    write_save(game,save_paths[0]);
    copy_file(current_log_path,log_paths[0]);
}

/* ─── reading a save ────────────────────────────────────────────── */

struct reader {
    char* at;
    int broken; /* gets set if anything didn't look right */
};

void skip_spaces(struct reader* reader) {
    while (*reader->at==' '||*reader->at=='\n'||*reader->at=='\r') { reader->at++; }
}

int read_int(struct reader* reader) {
    int num=0,negative=0;
    skip_spaces(reader);
    if (*reader->at=='-') { negative=1;reader->at++; }
    if (*reader->at<'0'||*reader->at>'9') { reader->broken=1;return 0; }
    while (*reader->at>='0'&&*reader->at<='9') { num=num*10+(*reader->at-'0');reader->at++; }
    return negative?-num:num;
}

void read_word(struct reader* reader,char* word,int size) {
    int len=0;
    skip_spaces(reader);
    while (*reader->at!=' '&&*reader->at!='\n'&&*reader->at!='\r'&&*reader->at!='\0') {
        if (len<size-1) { word[len++]=*reader->at; }
        reader->at++;
    }
    word[len]='\0';
}

/* the rest of the line, spaces and all */
void read_rest(struct reader* reader,char* text,int size) {
    int len=0;
    while (*reader->at==' ') { reader->at++; }
    while (*reader->at!='\n'&&*reader->at!='\r'&&*reader->at!='\0') {
        if (len<size-1) { text[len++]=*reader->at; }
        reader->at++;
    }
    text[len]='\0';
}

/* every line starts with a tag. If it isn't the one we expect, the save is broken */
void expect(struct reader* reader,const char* tag) {
    char word[20];
    read_word(reader,word,sizeof(word));
    if (!same_text(word,tag)) { reader->broken=1; }
}

/* a list of numbers that starts with how many there are, once its tag has been read. Any past max get
skipped */
void read_numbers(struct reader* reader,int* nums,int max) {
    int n,count;
    count=read_int(reader);
    for (n=0;n<count;n++) {
        if (n<max) { nums[n]=read_int(reader); } else { read_int(reader); }
    }
}

/* and a list that starts with its tag */
void read_ints(struct reader* reader,const char* tag,int* nums,int max) {
    expect(reader,tag);
    read_numbers(reader,nums,max);
}

/* after the MAKERS tag */
void read_makers(struct reader* reader,struct items* items) {
    int n;
    items->past_count=keep_between(read_int(reader),0,MAKERYEARS);
    read_ints(reader,"MADEBY",items->made_by,ITEMCOUNT);
    read_ints(reader,"MADEGRADE",items->made_grade,ITEMCOUNT);
    read_ints(reader,"MAKERREP",items->rep,MAKERCOUNT);
    read_ints(reader,"MAKERGRADE",items->grade,MAKERCOUNT);
    read_ints(reader,"MAKERUSE",items->in_use,MAKERCOUNT);
    read_ints(reader,"MAKERSOLD",items->sold,MAKERCOUNT);
    read_ints(reader,"MAKERBROKE",items->broke,MAKERCOUNT);
    read_ints(reader,"MAKERYEAR",items->past_year,MAKERYEARS);
    read_ints(reader,"MAKERPAST",items->past_rep,MAKERCOUNT*MAKERYEARS);
    for (n=0;n<ITEMCOUNT;n++) {
        items->made_grade[n]=keep_between(items->made_grade[n],0,GRADES-1);
        if (items->made_by[n]<NOMAKER||items->made_by[n]>=MAKERCOUNT) { items->made_by[n]=NOMAKER; }
    }
    for (n=0;n<MAKERCOUNT;n++) { items->grade[n]=keep_between(items->grade[n],0,GRADES-1); }
}

/* after the BUSINESS tag */
void read_businesses(struct reader* reader,struct game* game) {
    struct county *county=&game->market->county;
    int n,bank[2];
    read_ints(reader,"MAKERPICK",game->items.maker_pick,MAKERCOUNT);
    read_ints(reader,"MAKERWAY",game->items.maker_way,MAKERCOUNT);
    read_ints(reader,"TRUSTPICK",county->trust_pick,JOBCOUNT);
    read_ints(reader,"TRUSTWAY",county->trust_way,JOBCOUNT);
    read_ints(reader,"BANKNAME",bank,2);
    county->bank_pick=bank[0];county->bank_way=bank[1];
    for (n=0;n<JOBCOUNT;n++) {
        if (trust_pool[n*TRUSTPOOL]==NULL||county->trust_pick[n]<NOTRUST||county->trust_pick[n]>=TRUSTPOOL) { county->trust_pick[n]=NOTRUST; }
    }
}

/* after the NATION tag */
void read_nation(struct reader* reader) {
    int n,nums[24];
    read_ints(reader,"NATIONNUMS",nums,24);
    nation.tension=nums[0];nation.britain=nums[1];nation.mexico=nums[2];nation.tariff=nums[3];
    nation.war_extra=nums[4];nation.war_slow=nums[5];nation.debt=nums[6];nation.tax=nums[7];
    nation.split=nums[8];nation.lean=nums[9];nation.embargo=nums[10];
    nation.conflict_count=keep_between(nums[11],0,MAXCONFLICTS);
    nation.bonds=bigger(nums[12],0);
    nation.bond_war=keep_between(nums[13],0,nation.conflict_count);
    nation.up_to=(nums[14]==REGWI)?REGWI:REGMI;
    nation.shore_to=(nums[15]==REGMD)?REGMD:REGVA;
    nation.canada=keep_between(nums[16],CANADABRITISH,CANADAFREE);
    nation.nueces=(nums[17]!=0);nation.gila_mexico=(nums[18]!=0);
    nation.notch_to=(nums[19]==REGUT||nums[19]==NOREGION)?nums[19]:REGWY;
    nation.texas_cut=keep_between(nums[20],0,3);nation.baja=(nums[21]!=0);
    read_ints(reader,"OWNER",nation.owner,REGIONS);
    read_ints(reader,"STATUS",nation.status,REGIONS);
    read_ints(reader,"SLAVE",nation.slave,REGIONS);
    read_ints(reader,"SLIP",nation.slip,REGIONS);
    read_ints(reader,"PARTOF",nation.part_of,REGIONS);
    read_ints(reader,"JOINED",nation.joined,REGIONS);
    read_ints(reader,"FIGHTING",nation.fighting,REGIONS);
    read_ints(reader,"HAPPENED",nation.happened,THINGS);
    read_ints(reader,"TRIED",nation.tried,CONFLICTKINDS);
    read_ints(reader,"WARKIND",nation.conflict_kind,MAXCONFLICTS);
    read_ints(reader,"WARSTART",nation.conflict_start,MAXCONFLICTS);
    read_ints(reader,"WAREND",nation.conflict_end,MAXCONFLICTS);
    read_ints(reader,"WARFRONT",nation.conflict_front,MAXCONFLICTS);
    read_ints(reader,"WAROUT",nation.conflict_out,MAXCONFLICTS);
    read_ints(reader,"WARASKED",nation.asked,MAXCONFLICTS);
    read_ints(reader,"PASTTENSION",nation.past_tension,NATIONYEARS);
    read_ints(reader,"PASTTARIFF",nation.past_tariff,NATIONYEARS);
    read_ints(reader,"PASTFREE",nation.past_free,NATIONYEARS);
    read_ints(reader,"PASTSLAVE",nation.past_slave,NATIONYEARS);
    read_ints(reader,"PASTTAX",nation.past_tax,NATIONYEARS);
    read_ints(reader,"PASTWAR",nation.past_war,NATIONYEARS);
    /* so a broken save can't point off the end of a table */
    for (n=0;n<REGIONS;n++) {
        nation.owner[n]=keep_between(nation.owner[n],0,OWNERS-1);
        nation.status[n]=keep_between(nation.status[n],STATUSNATIVE,STATUSSTATE);
        nation.part_of[n]=keep_between(nation.part_of[n],NOREGION,REGIONS-1);
    }
    for (n=0;n<MAXCONFLICTS;n++) { nation.conflict_kind[n]=keep_between(nation.conflict_kind[n],0,CONFLICTKINDS-1); }
    nation.cuba=keep_between(nums[22],CUBASPAIN,CUBACSA);
    nation.settlement_route=keep_between(nums[23],ROUTEUTAH,ROUTEMEXICO);
}

void read_labor(struct reader* reader) {
    int nums[LABORNUMS],kid_nums[MAXKIDS],n;
    mem_set(nums,0,sizeof(nums));
    read_ints(reader,"LABORNUMS",nums,LABORNUMS);
    labor_nums(nums,0);
    if (!valid_farm_age(labor.farm_age)) { reader->broken=1; }
    for (n=0;n<8;n++) {
        mem_set(kid_nums,0,sizeof(kid_nums));
        read_ints(reader,kid_tags[n],kid_nums,MAXKIDS);
        kid_fields(n,kid_nums,0);
    }
    read_ints(reader,"PULLS",labor.pull,LABORPULLS);
    read_ints(reader,"PASTGOING",labor.past_going,LABORYEARS);
    read_ints(reader,"PASTPAID",labor.past_paid,LABORYEARS);
    read_ints(reader,"PASTCREW",labor.past_crew,LABORYEARS);
    read_ints(reader,"PASTFAMILY",labor.past_family,LABORYEARS);
    read_ints(reader,"PASTMORALE",labor.past_morale,LABORYEARS);
    /* so a broken save can't point off the end of a table */
    labor.pay=keep_between(labor.pay,0,PAYSTEPS-1);
    labor.farmer=keep_between(labor.farmer,0,FARMERTRAITS-1);
    labor.kid_count=keep_between(labor.kid_count,0,MAXKIDS);
    labor.morale=keep_between(labor.morale,0,100);
    labor.per_farm=keep_between(labor.per_farm,1,HANDSAFARM);
    labor.going=keep_between(labor.going,BASEWAGE/4,BASEWAGE*4);
    for (n=0;n<MAXKIDS;n++) {
        labor.kids[n].name=keep_between(labor.kids[n].name,0,KIDNAMES-1);
        labor.kids[n].trait=keep_between(labor.kids[n].trait,0,KIDTRAITS-1);
        labor.kids[n].status=keep_between(labor.kids[n].status,KIDHOME,KIDWAR);
        labor.kids[n].place=keep_between(labor.kids[n].place,0,KIDPLACES-1);
    }
}

void read_freight(struct reader* reader) {
    int nums[FREIGHTNUMS],route;
    mem_set(nums,0,sizeof(nums));
    read_ints(reader,"FREIGHTNUMS",nums,FREIGHTNUMS);
    freight_nums(nums,0);
    for (route=0;route<ROUTES;route++) { read_ints(reader,freight_tags[route],freight.past_cost[route],FREIGHTYEARS); }
    read_ints(reader,"PASTBAND",freight.past_band,FREIGHTYEARS);
    /* so a broken save can't point off the end of a table */
    freight.how=keep_between(freight.how,0,SHIPROUTE+ROUTES-1);
    freight.team=keep_between(freight.team,0,TEAMS-1);
    freight.horses=keep_between(freight.horses,0,HORSEMOST);
    freight.markup=keep_between(freight.markup,100,200);
    freight.rail_name=keep_between(freight.rail_name,0,RAILNAMES*RAILNAMES-1);
    freight.rail2_name=keep_between(freight.rail2_name,0,RAILNAMES*RAILNAMES-1);
    freight.motor_name=keep_between(freight.motor_name,0,MOTORNAMES-1);
    freight.gas=keep_between(freight.gas,50,160);
    /* saves from before the game went to 1922 get the paved roads the year they really came */
    if (freight.paved_year<=0) { freight.paved_year=1916; }
}

void read_weather(struct reader* reader) {
    int nums[WEATHERNUMS],area;
    weather_nums(nums,1);
    read_ints(reader,"WEATHERNUMS",nums,WEATHERNUMS);
    weather_nums(nums,0);
    read_ints(reader,"RAIN",weather.rain,AREAS);
    read_ints(reader,"NEXTRAIN",weather.next_rain,AREAS);
    read_ints(reader,"PASTENSO",weather.past_enso,GAMEYEARS);
    read_ints(reader,"PASTHOME",weather.past_home,GAMEYEARS);
    read_ints(reader,"PASTPLAINS",weather.past_plains,GAMEYEARS);
    read_ints(reader,"PASTPLOWED",weather.past_plowed,GAMEYEARS);
    read_ints(reader,"PASTDUST",weather.past_dust,GAMEYEARS);
    /* so a broken save can't make the weather go wild */
    weather.enso=keep_between(weather.enso,-ENSOMAX,ENSOMAX);
    weather.enso_last=keep_between(weather.enso_last,-ENSOMAX,ENSOMAX);
    weather.next_enso=keep_between(weather.next_enso,-ENSOMAX,ENSOMAX);
    weather.plowed=keep_between(weather.plowed,0,PLOWMAX);
    weather.dust=keep_between(weather.dust,0,6);
    for (area=0;area<AREAS;area++) {
        weather.rain[area]=keep_between(weather.rain[area],30,180);
        weather.next_rain[area]=keep_between(weather.next_rain[area],30,180);
    }
}

void read_exchange(struct reader* reader) {
    int nums[EXCHANGENUMS],n;
    exchange_nums(nums,1);
    read_ints(reader,"EXCHANGENUMS",nums,EXCHANGENUMS);
    exchange_nums(nums,0);
    read_ints(reader,"SHAREPRICE",exchange.price,STOCKCOUNT);
    read_ints(reader,"SHAREDIVIDEND",exchange.dividend,STOCKCOUNT);
    read_ints(reader,"SHARESTEADY",exchange.steady,STOCKCOUNT);
    read_ints(reader,"SHAREMOOD",exchange.mood,STOCKCOUNT);
    read_ints(reader,"SHARESOWNED",exchange.owned,STOCKCOUNT);
    read_ints(reader,"SHARESPAID",exchange.paid,STOCKCOUNT);
    read_ints(reader,"SHAREOPEN",exchange.open,STOCKCOUNT);
    read_ints(reader,"FUTUREGOOD",exchange.fut_good,FUTURES);
    read_ints(reader,"FUTURELOADS",exchange.fut_loads,FUTURES);
    read_ints(reader,"FUTUREPRICE",exchange.fut_price,FUTURES);
    read_ints(reader,"FUTUREYEAR",exchange.fut_year,FUTURES);
    read_ints(reader,"FUTUREMARGIN",exchange.fut_margin,FUTURES);
    for (n=0;n<STOCKCOUNT;n++) { read_ints(reader,stock_tags[n],exchange.past_price[n],GAMEYEARS); }
    /* so a broken save can't point off the end of a table */
    exchange.steel_name=keep_between(exchange.steel_name,0,STEELNAMES-1);
    exchange.oil_name=keep_between(exchange.oil_name,0,OILNAMES-1);
    exchange.pick_stock=keep_between(exchange.pick_stock,0,STOCKCOUNT-1);
    exchange.pick_good=keep_between(exchange.pick_good,0,THINGCOUNT-1);
    exchange.market=keep_between(exchange.market,MOODMIN,MOODMAX);
    for (n=0;n<STOCKCOUNT;n++) {
        exchange.owned[n]=bigger(exchange.owned[n],0);
        exchange.mood[n]=keep_between(exchange.mood[n],MOODMIN,MOODMAX);
        exchange.price[n]=bigger(exchange.price[n],0);
    }
    for (n=0;n<FUTURES;n++) {
        if (exchange.fut_good[n]<0||exchange.fut_good[n]>=GOODCOUNT||exchange.fut_loads[n]==0) { exchange.fut_good[n]=NOGOOD;exchange.fut_loads[n]=0; }
    }
}

void read_county(struct reader* reader,struct county* county) {
    int n;
    county->settled=read_int(reader);
    county->farmhands_per_farm=read_int(reader);
    county->base_food_cost=read_int(reader);
    county->curves_ready=read_int(reader);
    county->past_count=read_int(reader);
    read_ints(reader,"PRICE",county->price,GOODCOUNT);
    read_ints(reader,"LASTPRICE",county->last_price,GOODCOUNT);
    read_ints(reader,"MADE",county->made,GOODCOUNT);
    read_ints(reader,"WANTED",county->wanted,GOODCOUNT);
    read_ints(reader,"SHIPPED",county->shipped,GOODCOUNT);
    read_ints(reader,"PEOPLE",county->people,JOBCOUNT);
    read_ints(reader,"WEALTH",county->wealth,JOBCOUNT);
    read_ints(reader,"OUTPUT",county->output,JOBCOUNT);
    read_ints(reader,"RUN",county->run,JOBCOUNT);
    read_ints(reader,"FED",county->fed,JOBCOUNT);
    read_ints(reader,"FUN",county->fun,JOBCOUNT);
    read_ints(reader,"PAY",county->pay,JOBCOUNT);
    read_ints(reader,"MOVED",county->moved,JOBCOUNT);
    read_ints(reader,"OPEN",county->open,JOBCOUNT);
    read_ints(reader,"MONOPOLY",county->monopoly,JOBCOUNT);
    read_ints(reader,"HOLD",county->hold,JOBCOUNT);
    read_ints(reader,"PASTYEAR",county->past_year,PASTYEARS);
    for (n=0;n<GOODCOUNT;n++) {
        read_ints(reader,"CURVEBUY",county->curve_buy[n],CURVEPOINTS);
        read_ints(reader,"CURVESELL",county->curve_sell[n],CURVEPOINTS);
        read_ints(reader,"TRIED",county->round_price[n],CLEARROUNDS);
        read_ints(reader,"TRIEDBUY",county->round_buy[n],CLEARROUNDS);
    }
    for (n=0;n<PASTYEARS;n++) {
        read_ints(reader,"PASTPRICE",county->past_price[n],GOODCOUNT);
        read_ints(reader,"PASTSOLD",county->past_sold[n],GOODCOUNT);
        read_ints(reader,"PASTEAST",county->past_east[n],GOODCOUNT);
    }
    county->past_count=keep_between(county->past_count,0,PASTYEARS);
}

/* after the BANK tag */
void read_bank(struct reader* reader,struct bank* bank) {
    int *at[BANKNUMBERS],nums[BANKNUMBERS],n;
    bank_numbers(bank,at);
    for (n=0;n<BANKNUMBERS;n++) { nums[n]=*at[n]; }
    read_numbers(reader,nums,BANKNUMBERS);
    for (n=0;n<BANKNUMBERS;n++) { *at[n]=nums[n]; }
    read_ints(reader,"CASH",bank->cash,JOBCOUNT);
    read_ints(reader,"DEBT",bank->debt,JOBCOUNT);
    read_ints(reader,"EARNED",bank->last_earned,JOBCOUNT);
    read_ints(reader,"PLAYERIN",bank->player_in,JOBCOUNT);
    read_ints(reader,"LEDGER",bank->ledger,LEDGERLINES);
    read_ints(reader,"LOANWANT",bank->curve_want,RATEPOINTS);
    read_ints(reader,"LOANOFFER",bank->curve_offer,RATEPOINTS);
    read_ints(reader,"BANKYEAR",bank->past_year,MONEYYEARS);
    read_ints(reader,"BANKLEVEL",bank->past_level,MONEYYEARS);
    read_ints(reader,"BANKINFLATION",bank->past_inflation,MONEYYEARS);
    read_ints(reader,"BANKDRIFTERS",bank->past_drifters,MONEYYEARS);
    read_ints(reader,"BANKRATE",bank->past_rate,MONEYYEARS);
    read_ints(reader,"BANKMONEY",bank->past_money,MONEYYEARS);
    read_ints(reader,"BANKVELOCITY",bank->past_velocity,MONEYYEARS);
    read_ints(reader,"BANKOUTPUT",bank->past_output,MONEYYEARS);
    read_ints(reader,"BANKLOANS",bank->past_loans,MONEYYEARS);
    read_ints(reader,"BANKWORLD",bank->past_world,MONEYYEARS);
    read_ints(reader,"BANKM0",bank->past_m0,MONEYYEARS);
    read_ints(reader,"BANKM1",bank->past_m1,MONEYYEARS);
    read_ints(reader,"BANKM2",bank->past_m2,MONEYYEARS);
    for (n=0;n<ECONOMYINTS;n+=ECONOMYLINE) { read_ints(reader,"ECONOMY",(int*)&bank->eco+n,smaller(ECONOMYLINE,ECONOMYINTS-n)); }
    bank->eco.count=keep_between(bank->eco.count,0,ECONOMYYEARS);
    bank->eco.cob_good=keep_between(bank->eco.cob_good,0,GOODCOUNT-1);
    bank->past_count=keep_between(bank->past_count,0,MONEYYEARS);
}

/* the year, money and farms from the first line, for the slot list.
Returns 0 if there's no save there, and -1 if a different Farm Game made it */
int save_summary(const char* path,int* year,int* money,int* farms) {
    struct reader reader;
    int version;
    char *text=read_whole_file(path);
    if (text==NULL) { return 0; }
    reader.at=save_part(text);reader.broken=0;
    expect(&reader,"FARMGAME");
    version=read_int(&reader);
    *year=read_int(&reader);
    *money=read_int(&reader);
    *farms=read_int(&reader);
    mem_free(text);
    if (reader.broken) { return 0; }
    return version==SAVEVERSION?1:-1;
}

void read_friend(struct reader* r,struct friendship* f,int year) {
    f->bond=read_int(r);f->memory=read_int(r);f->year=read_int(r);
    if (f->bond<0||f->bond>5||f->memory<0||f->memory>=MEMCOUNT||f->year>year) { r->broken=1; }
}

int read_under(struct reader* r,int most);
void read_more(struct reader* r,struct person* p) {
    int n,*at;
    for (n=0;n<MOREWORDS*2;n++) { at=&p->more[n/MOREWORDS][n%MOREWORDS];*at=read_int(r);if (*at<0||*at>MASKGENE) { r->broken=1;*at=0; } }
}
void read_person(struct reader* r,struct person* p,int year) {
    p->born=read_int(r);p->female=read_int(r);p->side[0]=read_int(r);p->side[1]=read_int(r);
    p->style=read_int(r);p->scar=read_int(r);p->sensitized=read_int(r);
    p->origin=read_int(r);p->quirks[0]=read_int(r);p->quirks[1]=read_int(r);
    p->illness=read_int(r);p->sick_until=read_int(r);p->mood=read_int(r);p->gene[0]=read_int(r);p->gene[1]=read_int(r);
    p->hidden[0]=read_int(r);p->hidden[1]=read_int(r);p->mark=read_int(r);p->immune=read_int(r);p->lead=read_under(r,101);p->dull=read_under(r,6);
    p->rare[0]=read_int(r);p->rare[1]=read_int(r);p->dads=read_under(r,LINEKINDS);p->moms=read_under(r,LINEKINDS);p->line=read_under(r,LINEOLD+LINENEW);
    read_more(r,p);
    if (p->rare[0]<0||p->rare[1]<0) { r->broken=1; }
    if (p->hidden[0]<0||p->hidden[0]>MASKGENE||p->hidden[1]<0||p->hidden[1]>MASKGENE) { r->broken=1; }
    if (p->mark<0||p->mark>=MARKS) { r->broken=1;p->mark=0; }
    if (p->gene[0]<0||p->gene[0]>MASKGENE||p->gene[1]<0||p->gene[1]>MASKGENE) { r->broken=1; }
    if (p->illness<0||p->illness>=ILLNESSES||p->sick_until>year+10||p->mood<0||p->mood>100) { r->broken=1;p->illness=0; }
    if (p->quirks[0]<0||p->quirks[0]>=QUIRKCOUNT||p->quirks[1]<0||p->quirks[1]>=QUIRKCOUNT) { r->broken=1;p->quirks[0]=p->quirks[1]=0; }
    if (p->born<1600||p->born>year||p->female<0||p->female>1||p->style<0||p->style>255||
        p->origin<LOCALFAMILY||p->origin>=FAMILIES||
        p->side[0]<0||p->side[0]>MASK23||p->side[1]<0||p->side[1]>MASK23||
        p->scar<0||p->scar>1||p->sensitized<0||p->sensitized>1) { r->broken=1; }
}

void read_story(struct reader* r,int year) {
    int i;
    expect(r,"OUTINGS");
    life.ad=read_int(r);life.gear=read_int(r);life.sold=read_int(r);
    life.meat=read_int(r);life.orchard=read_int(r);life.clubs=read_int(r);life.dad=read_int(r);life.carry=read_int(r);
    for (i=0;i<PENS;i++) {
        life.animal[i]=read_int(r);life.age[i]=read_int(r);life.pen_name[i]=read_under(r,PENNAMES);life.pen_female[i]=read_under(r,2);life.pen_due[i]=read_under(r,5);
        life.pen_seed[i].side[0]=read_under(r,SEEDMASK+1);life.pen_seed[i].side[1]=read_under(r,SEEDMASK+1);life.pen_mate[i].side[0]=read_under(r,SEEDMASK+1);life.pen_mate[i].side[1]=read_under(r,SEEDMASK+1);
        if (life.animal[i]<0||life.animal[i]>ANIMALMOST||life.age[i]<0||life.age[i]>500) { r->broken=1;life.animal[i]=0; }
    }
    life.ribbons=read_int(r);life.fair_year=read_int(r);
    if (life.meat<0||life.meat>100||life.sold<0||life.sold>100000||life.carry<-60||life.carry>30) { r->broken=1; }
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        expect(r,"COUSIN");c->id=read_int(r);c->bond=read_int(r);c->here=read_int(r);c->wrote=read_int(r);c->book=read_int(r);
        read_person(r,&c->person,year);
        if (c->id<0||c->id>=HANDIDS||c->bond<0||c->bond>5) { r->broken=1;c->id=0; }
    }
    expect(r,"GROUND");for(i=0;i<26;i++) { wetness[i]=keep_between(read_int(r),0,100); }
    expect(r,"LIFE");
    life.pending=read_int(r);life.trust=read_int(r);life.widowed=read_int(r);
    life.last_outing=read_int(r);life.last_supper=read_int(r);life.generation=read_int(r);life.heir=read_int(r);
    roster.pass_year=read_int(r);
    life.other_man=read_int(r);life.farm_from=read_int(r);life.roomers=read_under(r,4);life.asked_in=read_int(r);life.dad_hand=read_int(r);life.social_year=read_int(r);
    if (life.pending<NOPERSON||life.pending>=LOCALS||life.trust<0||life.trust>5||
        life.heir<NOPERSON||life.heir>=KIDNAMES||life.generation<0||life.generation>10) { r->broken=1; }
    read_person(r,&life.self,year);read_person(r,&life.applicant,year);
    expect(r,"CARRYING");life.other.born=0;if (read_under(r,2)) { read_person(r,&life.other,year); }
    if (life.self.female||year-life.applicant.born<17) { r->broken=1; }
    expect(r,"ELDERS");read_person(r,&life.parent[0],year);read_person(r,&life.parent[1],year);
    read_person(r,&life.uncle,year);read_person(r,&life.wife,year);
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        expect(r,"LOCAL");c->name=read_int(r);c->bond=read_int(r);c->support_start=read_int(r);
        c->pay_support=read_int(r);c->child_name=read_int(r);c->cousin=read_int(r);c->book=read_int(r);c->child_book=read_int(r);
        if (c->cousin<0||c->cousin>HANDIDS) { r->broken=1;c->cousin=0; }
        read_person(r,&c->person,year);
        if (c->support_start) { read_person(r,&c->child,year); }
        if (c->name<0||c->name>=12||c->bond<0||c->bond>5||c->child_name<0||c->child_name>=KIDNAMES||
            c->support_start<0||c->support_start>year||year-c->person.born<18||!c->person.female) { r->broken=1; }
    }
}

/* a spot in the town, or who under it that's allowed */
int read_spot(struct reader* r,int least) {
    int n=read_int(r);
    if (n<least||n>=TOWNSPOTS) { r->broken=1;return NOBODY; }
    return n;
}
int read_under(struct reader* r,int most) {
    int n=read_int(r);
    if (n<0||n>=most) { r->broken=1;return 0; }
    return n;
}

void read_rows(struct reader* r,const char* tag,int* rows,int wide,int count) {
    int n,k,at,used;
    expect(r,tag);used=read_int(r);
    if (used<0||used>count) { r->broken=1;return; }
    for (n=0;n<used&&!r->broken;n++) { expect(r,"R");at=read_under(r,count);for (k=0;k<wide;k++) { rows[at*wide+k]=read_int(r); } }
}
void read_world(struct reader* r) {
    int n,k,row[TOWNSPOTS],first;
    mem_set(&world,0,sizeof(world));
    expect(r,"WORLD");world.deeds=read_int(r);world.your_club=read_under(r,CLUBS+1);world.contest=read_int(r);world.now=read_int(r);world.loud=read_int(r);world.fate=FATELEFT;
    if (world.deeds<0||world.deeds>1000000) { r->broken=1;world.deeds=0; }
    read_rows(r,"SOULS",(int*)world.soul,SOULINTS,TOWNSPOTS);
    for (n=0;n<TOWNSPOTS&&!r->broken;n++) { read_ints(r,"FEEL",row,TOWNSPOTS);for (k=0;k<TOWNSPOTS;k++) { world.feel[n][k]=(signed char)keep_between(row[k],-100,100); } }
    read_rows(r,"RECORDS",(int*)world.rec,RECORDINTS,RECORDS);
    first=bigger(world.deeds-DEEDS,0);
    for (n=first;n<world.deeds&&!r->broken;n+=DEEDROW) {
        expect(r,"DEEDS");
        for (k=n;k<n+DEEDROW&&k<world.deeds;k++) { struct deed *d=&world.deed[k%DEEDS];d->year=read_int(r);d->kind=read_int(r);d->a=read_int(r);d->b=read_int(r);d->thing=read_int(r); }
    }
    read_rows(r,"THINGS",(int*)world.thing,sizeof(struct thing)/sizeof(int),RELICS);
    read_rows(r,"BEASTS",(int*)world.beast,sizeof(struct beast)/sizeof(int),BEASTS);
    read_rows(r,"CRIMES",(int*)world.crime,sizeof(struct crime)/sizeof(int),CRIMES);
    read_rows(r,"RUMORS",(int*)world.rumor,sizeof(struct rumor)/sizeof(int),RUMORS);
    read_rows(r,"CLUBS",(int*)world.club,sizeof(struct club)/sizeof(int),CLUBS);
    read_ints(r,"WILDNOW",world.wild.now,WILDS);read_ints(r,"WILDRULE",world.wild.rule,WILDS);read_ints(r,"WILDGONE",world.wild.gone,WILDS);read_ints(r,"WILDBAG",world.wild.bag,WILDS);
    for (n=0;n<WILDS&&!r->broken;n++) { read_ints(r,"WILDPAST",world.wild.past[n],WILDYEARS); }
    for (n=0;n<DIGROWS&&!r->broken;n++) { read_ints(r,"GROUNDROW",world.digs.ground[n],DIGCOLS); }
    expect(r,"DIGS");world.digs.picks=read_int(r);world.digs.bird=read_int(r);world.digs.found=read_int(r);world.digs.caved=read_int(r);world.digs.deepest=read_int(r);world.digs.door=read_int(r);
    read_rows(r,"NEARS",(int*)world.near,NEARINTS,NEARS);read_rows(r,"NEARNEWS",(int*)world.near_log,4,NEARNEWS);
    read_ints(r,"BENDS",world.bends,NEARBENDS);read_rows(r,"PLOTS",(int*)world.plot,PLOTINTS,PLOTS);
    read_rows(r,"SECTS",(int*)world.sect,SECTINTS,SECTS);read_rows(r,"SONGS",(int*)world.song,SONGINTS,SONGS);
    read_rows(r,"FEASTS",(int*)world.feast,FEASTINTS,FEASTS);read_rows(r,"FIGHTS",(int*)world.fight,FIGHTINTS,FIGHTLOG);
    expect(r,"BELIEFS");world.your_sect=read_int(r);world.fights=read_int(r);
    read_rows(r,"GHOSTS",(int*)world.ghost,GHOSTINTS,GHOSTS);read_rows(r,"SCHEMES",(int*)world.scheme,SCHEMEINTS,SCHEMES);
    read_rows(r,"PAPERS",(int*)world.issue,ISSUEINTS,PAPERYEARS);
    read_rows(r,"TALES",(int*)world.tale,TALEINTS,TALES);
    read_rows(r,"TOLD",world.told,30,TALEMOST/30);
    read_ints(r,"LAND",(int*)&world.land,LANDINTS);
    read_ints(r,"MIND",(int*)&world.mind,MINDINTS);
    read_rows(r,"IDEAS",(int*)world.idea,IDEAINTS,IDEAS);read_rows(r,"BOOKS",(int*)world.book,BOOKINTS,BOOKS);
    read_rows(r,"YARD",world.yard.have,STUFFS,8);for (n=0;n<STUFFS&&!r->broken;n++) { read_ints(r,"YARDPAST",world.yard.past[n],YARDYEARS); }
    read_rows(r,"DEBTS",(int*)world.debt,DEBTINTS,DEBTS);read_rows(r,"WORDS",(int*)world.word,WORDINTS,WORDS);
    read_rows(r,"SITES",(int*)world.site,WORKSITEINTS,WORKSITES);read_rows(r,"PETS",(int*)world.pet,PETINTS,PETS);
    read_ints(r,"GANG",(int*)&world.gang,GANGINTS);read_ints(r,"MINE",(int*)&world.mine,SHAFTINTS);read_ints(r,"NIGHT",(int*)&world.night,STRANGERINTS);read_ints(r,"DECREE",(int*)&world.decree,DECREEINTS);
    expect(r,"PURSE");world.your_ideas=read_int(r);world.purse=read_int(r);world.failed=read_int(r);world.panic=read_int(r);world.yard.winter=read_int(r);world.yard.hungry=read_int(r);world.yard.cold=read_int(r);world.yard.wagons=read_int(r);world.yard.robbed=read_int(r);world.yard.hunger_year=read_int(r);world.your_talk=read_int(r);world.your_ride=read_int(r);
    expect(r,"COUNTYSEAT");world.near_told=read_int(r);world.seat=read_under(r,NEARS);world.bell=read_under(r,NEARS);world.great_fire=read_int(r);world.great_size=read_int(r);world.left_church=read_under(r,2);world.paper_title=read_under(r,1000);
    if (!world_fine()) { r->broken=1;mem_set(&world,0,sizeof(world)); }
}

/* after the BARN tag */
void read_town(struct reader* r,int year) {
    int n,i,count,*at[BARNNUMBERS];
    struct resident *p;
    barn_numbers(at);
    for (n=0;n<BARNNUMBERS;n++) { *at[n]=read_int(r); }
    read_ints(r,"BARNLOADS",barn.loads,GOODCOUNT);read_ints(r,"BARNSOLD",barn.sold,GOODCOUNT);
    read_ints(r,"LANDPRICE",barn.past_land,LANDYEARS);read_ints(r,"LANDWORTH",barn.past_worth,LANDYEARS);
    read_ints(r,"PASTIN",money_past.in,GAMEYEARS);read_ints(r,"PASTOUT",money_past.out,GAMEYEARS);read_ints(r,"PASTWORTH",money_past.worth,GAMEYEARS);
    expect(r,"SEEDS");for (n=0;n<GOODCOUNT;n++) { barn.seeds[n].side[0]=read_int(r);barn.seeds[n].side[1]=read_int(r); }
    if (barn.worth<1||barn.crowd<0||barn.crowd>100||barn.lots<0||barn.coins<0||barn.keep<0||barn.keep>100||barn.land<10||barn.land>1000||barn.debt<0||barn.years<0||barn.insurer<0||barn.insurer>=INSURERS) { r->broken=1;barn.insurer=0;barn.land=100; }
    for (n=0;n<GOODCOUNT;n++) {
        if (barn.loads[n]<0||barn.sold[n]<0||barn.seeds[n].side[0]<0||barn.seeds[n].side[0]>SEEDMASK||barn.seeds[n].side[1]<0||barn.seeds[n].side[1]>SEEDMASK) { r->broken=1; }
    }
    read_ints(r,"PEOPLES",peoples.share,KINDS);read_ints(r,"PEOPLEWAVE",peoples.wave,KINDS);
    expect(r,"PEOPLETOP");peoples.top=read_under(r,KINDS);
    for (n=0;n<KINDS;n++) { if (peoples.share[n]<0||peoples.share[n]>1000) { r->broken=1; } }
    for (n=0;n<PEOPLEYEARS&&!r->broken;n++) { expect(r,"PEOPLEPAST");for (i=0;i<KINDS;i++) { peoples.past[i][n]=(short)read_under(r,1001); } }
    mem_set(&town,0,sizeof(town));
    for (n=0;n<TOWNSPOTS&&!r->broken;n++) {
        p=&town.who[n];
        expect(r,"RESIDENT");p->used=read_under(r,2);
        if (!p->used) { continue; }
        p->name=read_under(r,TOWNNAMES);p->family=read_under(r,SURNAMES);p->job=read_under(r,WORKCOUNT);p->spouse=read_spot(r,NOBODY);
        p->father=read_spot(r,NOBODY);p->mother=read_spot(r,NOBODY);p->foe=read_spot(r,NOBODY);p->pal=read_spot(r,NOBODY);p->bond=read_under(r,6);
        p->money=read_int(r);p->owes=read_int(r);p->due=read_int(r);read_person(r,&p->person,year);
    }
    read_ints(r,"LAWS",town.laws,LAWCOUNT);
    expect(r,"TOWNHALL");town.mayor=read_spot(r,TOWNYOU);town.standing=read_under(r,101);town.asked=read_int(r);town.law_year=read_int(r);count=read_int(r);
    if (count<0||count>TOWNLOG) { r->broken=1;count=0; }
    for (n=0;n<count&&!r->broken;n++) {
        expect(r,"SAID");town.log[n].year=read_int(r);town.log[n].color=(unsigned int)read_int(r);read_rest(r,town.log[n].text,TOWNLOGLEN);
        town.log_count=n+1;
    }
    if (!r->broken) { read_world(r); }
}

int read_kin_spot(struct reader* r) {
    int n=read_int(r);
    if (n<0||n>=RELATIVES) { r->broken=1;return 0; }
    return n;
}
/* after the LINES tag */
void read_lines(struct reader* r) {
    int n,i,seed=read_int(r),count=read_int(r),*at[LINENUMBERS];
    if (seed<1||count<0||count>LINENEW) { r->broken=1;return; }
    lines_start(seed);
    for (n=lines.old;count>0&&!r->broken;n++,count--) {
        struct line *l=&lines.who[n];
        struct person *p=&l->person;
        if (n>=LINEOLD+LINENEW) { r->broken=1;return; }
        expect(r,"L");read_word(r,l->name,LINENAME);if (same_text(l->name,"-")) { l->name[0]='\0'; }
        line_numbers(l,at);for (i=0;i<LINENUMBERS;i++) { *at[i]=read_int(r); }
        p->moms=read_under(r,LINEKINDS);read_more(r,p);p->line=n;p->mood=60;
        if (p->female<0||p->female>1||p->origin<0||p->origin>=FAMILIES||p->style<0||p->style>255||p->mark<0||p->mark>=MARKS||l->last<0||l->last>=SURNAMES||
            l->father<0||l->father>=n||l->mother<0||l->mother>=n||p->dads<0||p->dads>=LINEKINDS) { r->broken=1;mem_set(l,0,sizeof(*l)); }
        lines.count=n+1;
    }
}

/* after the KINBOOK tag */
void read_kin(struct reader* r,int year) {
    int n,i,count,logs,*at[KINNUMBERS];
    mem_set(&kin,0,sizeof(kin));party_count=0;
    count=read_kin_spot(r);kin.self=read_kin_spot(r);logs=read_int(r);kin.funeral=read_kin_spot(r);
    kin.parties=read_int(r);kin.secrets_told=read_int(r);for (n=0;n<3;n++) { kin.last_drama[n]=read_int(r); }
    if (logs<0||logs>KINLOG) { r->broken=1;return; }
    for (n=1;n<=count&&!r->broken;n++) {
        struct relative *w=&kin.who[n];
        expect(r,"RELATIVE");read_word(r,w->name,KINNAME);
        kin_numbers_at(w,at);for (i=0;i<KINNUMBERS;i++) { *at[i]=read_int(r); }
        kin_feelings_at(w,at);for (i=0;i<KINFEELINGS;i++) { *at[i]=read_int(r); }
        read_person(r,&w->person,year);
        if (w->last<0||w->last>=SURNAMES||w->father<0||w->father>=n||w->mother<0||w->mother>=n||w->spouse<0||w->spouse>count||w->grudge<0||w->grudge>count||
            w->job<0||w->job>=KINJOBS||w->place<0||w->place>=KINPLACES||w->why<0||w->why>=GRUDGES||w->secret<0||w->secret>=SECRETS||w->cause<0||w->cause>=CAUSES) { r->broken=1; }
        kin.count=n;
    }
    for (n=0;n<HEIRLOOMS&&!r->broken;n++) {
        struct heirloom *h=&kin.things[n];
        expect(r,"HEIRLOOM");h->kind=read_under(r,HEIRLOOMKINDS);h->made=read_int(r);h->maker=read_kin_spot(r);h->owner=read_kin_spot(r);h->since=read_int(r);h->hands=read_int(r);h->stolen=read_under(r,2);
    }
    for (n=0;n<KINTHREADS&&!r->broken;n++) { struct kin_thread *t=&kin.threads[n];expect(r,"TROUBLE");t->drama=read_under(r,DRAMAS);t->a=read_kin_spot(r);t->b=read_kin_spot(r);t->year=read_int(r); }
    read_ints(r,"KINALIVE",kin.alive,KINYEARS);read_ints(r,"KINBORN",kin.born,KINYEARS);read_ints(r,"KINGONE",kin.gone,KINYEARS);
    for (n=0;n<logs&&!r->broken;n++) {
        struct kin_line *said=&kin.log[n];
        expect(r,"KINSAID");said->year=read_int(r);said->color=(unsigned int)read_int(r);said->a=read_kin_spot(r);said->b=read_kin_spot(r);read_rest(r,said->text,KINLOGLEN);
        kin.log_count=n+1;
    }
}

/* after the MINT tag */
void read_mint(struct reader* r) {
    int n,*at[MINTNUMBERS];
    mint_numbers(at);for (n=0;n<MINTNUMBERS;n++) { *at[n]=read_int(r); }
    if (mint.law<0||mint.law>2||mint.pound<1||mint.silver<1||mint_extra<-900||propane.step<0||propane.step>5) { r->broken=1;mint_start(); }
    read_ints(r,"DUTIES",mint.duty,PARTNERS);read_ints(r,"MADAT",mint.mad,PARTNERS);
    for (n=0;n<PARTNERS;n++) { if (mint.duty[n]<0||mint.duty[n]>1000) { r->broken=1;mint.duty[n]=12; } }
    mint_pasts(at);for (n=0;n<MINTPASTS;n++) { read_ints(r,mint_tags[n],at[n],NATIONYEARS); }
    for (n=0;n<NATIONYEARS;n++) { if (mint.past_law[n]<0||mint.past_law[n]>2) { r->broken=1;mint.past_law[n]=0; } }
}

/* after the SICKNESS tag */
void read_sick(struct reader* r) {
    int n,count;
    sick_start();
    sick.kind=read_under(r,SICKS);sick.year=read_int(r);sick.home=read_under(r,4);sick.open=read_int(r);sick.spread=read_int(r);count=read_under(r,SICKLOG+1);
    read_ints(r,"SICKWEEKS",sick.weeks,SICKWEEKS);read_ints(r,"SICKHOUSES",sick.house,TOWNSPOTS);
    for (n=0;n<TOWNSPOTS;n++) { if (sick.house[n]<0||sick.house[n]>3) { r->broken=1;sick.house[n]=0; } }
    for (n=0;n<count&&!r->broken;n++) {
        struct outbreak *o=&sick.log[n];
        expect(r,"OUTBREAK");o->year=read_int(r);o->kind=read_under(r,SICKS);o->by=read_under(r,3);o->cases=read_int(r);o->dead=read_int(r);o->home=read_int(r);sick.count=n+1;
    }
}

/* after the HOUSE tag */
void read_house(struct reader* r) {
    mem_set(&house,0,sizeof(house));
    house.partner=read_int(r);
    house.bond=read_int(r);
    house.married=read_int(r);
    house.evening=read_int(r);
    house.helper=read_int(r);
    house.lead=read_int(r);
    house.request=read_int(r);
    if (house.partner<0||house.partner>2||house.bond<0||house.bond>5||
        house.married<0||house.married>1||house.evening<0||house.evening>5||
        house.helper<0||house.helper>1||house.lead<0||house.lead>2||
        house.request<0||house.request>=PAYSTEPS) { r->broken=1; }
}

/* after the ROSTER tag: the kids, the crew and everything about your life */
void read_roster(struct reader* r,int year) {
    int n,count;
    roster.next=read_int(r);
    count=read_int(r);
    roster.visit_year=read_int(r);roster.hire_year=read_int(r);roster.visit_bonus=read_int(r);
    if (count<0||count>crew_space()||roster.next<0||roster.next>=HANDIDS||
        roster.visit_year>year||roster.hire_year>year||
        (roster.visit_bonus!=0&&roster.visit_bonus!=3)) { r->broken=1;count=0; }
    for (n=0;n<labor.kid_count;n++) {
        struct kid *k=&labor.kids[n];
        expect(r,"KIN");read_friend(r,&k->friend,year);
        k->farm_age=read_int(r);
        k->kin=read_int(r);k->suitor=read_int(r);k->asked=read_int(r);
        read_person(r,&k->person,year);k->book=read_int(r);
        if (k->person.born!=k->born||k->suitor<-1||k->suitor>24||k->kin<0||k->kin>1) { r->broken=1; }
        if (k->farm_age&&!valid_farm_age(k->farm_age)) { r->broken=1; }
    }
    for (n=0;n<count;n++) {
        struct hand *hand=&roster.people[n];
        expect(r,"WORKER");
        hand->id=read_int(r);hand->since=read_int(r);hand->away=read_int(r);
        read_friend(r,&hand->friend,year);
        read_person(r,&hand->person,year);
        if (hand->id<0||hand->id>=HANDIDS||hand_index(hand->id)>=0||hand->id==roster.next||
            hand->since<1800||hand->since>year||hand->away<0||hand->away>1) { r->broken=1;break; }
        roster.count++;
    }
    read_story(r,year);
}

/* fills in a new game from a save. Returns 0 if the save was broken */
int read_save(struct game* game,const char* path) {
    struct reader reader;
    struct market_year *market_year,*last_market_year=NULL;
    struct crop *crop=NULL,*last_crop=NULL;
    struct crop_year *crop_year,*last_crop_year;
    struct farm *farm,*last_farm=NULL;
    struct effect *effect,*last_effect=NULL;
    char *text,word[20],history_text[HISTORYLEN];
    int count,n,years,crop_n;

    /* make a new game first, even if there's no save, so there's always something for end_game to clean up */
    home_pick=0;
    nation_start();
    nation_prices(1799);
    labor_defaults();
    freight_defaults();
    exchange_start();
    new_game(game);
    text=read_whole_file(path);
    if (text==NULL) { return 0; }
    reader.at=save_part(text);reader.broken=0;

    expect(&reader,"FARMGAME");
    if (read_int(&reader)!=SAVEVERSION) { reader.broken=1; }
    read_int(&reader);read_int(&reader);read_int(&reader);
    expect(&reader,"GAME");
    game->year=read_int(&reader);
    read_int(&reader);game->last_year=LASTYEAR; /* every game goes on to 1922 */
    game->money=read_int(&reader);
    read_ints(&reader,"EVENTS",game->event_counts,EVENTCOUNT);

    expect(&reader,"MARKET");
    game->market->population=read_int(&reader);
    game->market->growth=read_int(&reader);
    game->market->weather=read_int(&reader);
    game->market->next_weather=read_int(&reader);
    game->market->food_index=read_int(&reader);
    game->market->rival_total=read_int(&reader);
    expect(&reader,"MARKETYEARS");
    count=read_int(&reader);
    for (n=0;n<count&&!reader.broken;n++) {
        expect(&reader,"Y");
        market_year=(struct market_year*)mem_alloc(sizeof(struct market_year));
        market_year->year=read_int(&reader);
        market_year->population=read_int(&reader);
        market_year->money=read_int(&reader);
        market_year->food_index=read_int(&reader);
        market_year->rival_total=read_int(&reader);
        market_year->next_year=NULL;
        if (last_market_year==NULL) { game->market->history=market_year; } else { last_market_year->next_year=market_year; }
        last_market_year=market_year;
    }

    read_ints(&reader,"ARRIVE",game->items.arrive_year,ITEMCOUNT);
    read_ints(&reader,"PRICE",game->items.price,ITEMCOUNT);
    read_ints(&reader,"STOCK",game->items.in_stock,ITEMCOUNT);
    read_ints(&reader,"OWNED",game->items.owned,ITEMCOUNT);

    /* new_game already made the first crops in one block, so those get filled in. Crops after that get made one at a time */
    expect(&reader,"CROPS");
    count=read_int(&reader);
    if (count<FIRSTCROPS||count>MAXCROPS) { reader.broken=1; }
    for (crop_n=0;crop_n<count&&!reader.broken;crop_n++) {
        if (crop_n<FIRSTCROPS) {
            crop=crop_at(game->crops,crop_n);
        } else {
            crop=(struct crop*)mem_alloc(sizeof(struct crop));
            crop->next_crop=NULL;
            last_crop->next_crop=crop;
        }
        expect(&reader,"CROP");
        read_word(&reader,crop->name,sizeof(crop->name));
        crop->price=read_int(&reader);
        crop->base_price=read_int(&reader);
        crop->mineral_add=read_int(&reader);
        crop->mineral_del=read_int(&reader);
        crop->taste=read_int(&reader);
        crop->rival_farms=read_int(&reader);
        crop->supply=read_int(&reader);
        crop->demand=read_int(&reader);
        n=read_int(&reader);
        crop->color=palette[(n>=0&&n<PALETTECOUNT)?n:0];
        if (crop->mineral_add<0||crop->mineral_add>=MINERALCOUNT||crop->mineral_del<0||crop->mineral_del>=MINERALCOUNT) { reader.broken=1; }
        if (crop->base_price<1) { reader.broken=1; }
        years=read_int(&reader);
        crop->history=NULL;
        last_crop_year=NULL;
        for (n=0;n<years&&!reader.broken;n++) {
            expect(&reader,"CY");
            crop_year=(struct crop_year*)mem_alloc(sizeof(struct crop_year));
            crop_year->year=read_int(&reader);
            crop_year->price=read_int(&reader);
            crop_year->supply=read_int(&reader);
            crop_year->demand=read_int(&reader);
            crop_year->rival_farms=read_int(&reader);
            crop_year->next_year=NULL;
            if (last_crop_year==NULL) { crop->history=crop_year; } else { last_crop_year->next_year=crop_year; }
            last_crop_year=crop_year;
        }
        last_crop=crop;
    }

    /* new_game made Farm A. Throw it out, the save has all the farms */
    while (game->farms!=NULL) { farm=game->farms->next_farm;mem_free(game->farms);game->farms=farm; }
    expect(&reader,"FARMS");
    count=read_int(&reader);
    if (count<1||count>MAXFARMS) { reader.broken=1; }
    for (n=0;n<count&&!reader.broken;n++) {
        expect(&reader,"FARM");
        farm=(struct farm*)mem_alloc(sizeof(struct farm));
        read_word(&reader,word,sizeof(word));
        farm->name=word[0];
        farm->current_crop=read_int(&reader);
        farm->upgrades=read_int(&reader);
        farm->has_oil=read_int(&reader);
        for (years=0;years<MINERALCOUNT;years++) { farm->minerals[years]=read_int(&reader); }
        if (farm->name<'A'||farm->name>'Z'||farm->current_crop>=count_crops(game->crops)||(farm->current_crop<0&&farm->current_crop!=FARMRESTING)) { reader.broken=1; }
        farm->next_farm=NULL;
        if (last_farm==NULL) { game->farms=farm; } else { last_farm->next_farm=farm; }
        last_farm=farm;
    }

    expect(&reader,"EFFECTS");
    count=read_int(&reader);
    for (n=0;n<count&&!reader.broken;n++) {
        expect(&reader,"EFFECT");
        effect=(struct effect*)mem_alloc(sizeof(struct effect));
        effect->category=read_int(&reader);
        effect->duration=read_int(&reader);
        effect->magnitude=read_int(&reader);
        effect->target=read_int(&reader);
        read_rest(&reader,effect->name,EFFECTNAMELEN);
        effect->next_effect=NULL;
        if (last_effect==NULL) { game->effects=effect; } else { last_effect->next_effect=effect; }
        last_effect=effect;
    }

    expect(&reader,"HISTORY");
    count=read_int(&reader);
    for (n=0;n<count&&!reader.broken;n++) {
        expect(&reader,"H");
        years=read_int(&reader);
        crop_n=read_int(&reader);
        read_rest(&reader,history_text,HISTORYLEN);
        history_add_year(years,palette[(crop_n>=0&&crop_n<PALETTECOUNT)?crop_n:0],history_text);
        expect(&reader,"DETAIL");read_rest(&reader,history_at(history_count-1)->detail,400);
    }
    expect(&reader,"COUNTY");read_county(&reader,&game->market->county);
    county_refresh(&game->market->county,game->crops);
    /* the parts of the bank that aren't in the save get worked out */
    bank_settle(&game->market->county,game->year);
    expect(&reader,"BANK");read_bank(&reader,&game->market->county.bank);
    bank_levels(&game->market->county);
    expect(&reader,"MAKERS");read_makers(&reader,&game->items);
    expect(&reader,"BUSINESS");read_businesses(&reader,game);
    expect(&reader,"HOME");home_pick=keep_between(read_int(&reader),0,HOMES-1);
    expect(&reader,"NATION");read_nation(&reader);
    nation_prices(game->year-1);
    expect(&reader,"LABOR");read_labor(&reader);
    expect(&reader,"FREIGHT");read_freight(&reader);
    freight_loaded(&game->market->county,game->year);
    expect(&reader,"WEATHER");read_weather(&reader);
    expect(&reader,"EXCHANGE");read_exchange(&reader);
    expect(&reader,"HOUSE");read_house(&reader);
    expect(&reader,"ROSTER");read_roster(&reader,game->year);
    if (!reader.broken) {
        expect(&reader,"BARN");read_town(&reader,game->year);
        expect(&reader,"LINES");read_lines(&reader);expect(&reader,"KINBOOK");read_kin(&reader,game->year);
        expect(&reader,"SICKNESS");read_sick(&reader);
        expect(&reader,"MINT");read_mint(&reader);
    }
    sync_hands();
    nation_prices(game->year-1);
    expect(&reader,"END");

    mem_free(text);
    if (game->farms==NULL) { game->farms=add_farm(NULL);reader.broken=1; } /* so end_game has something to clean up */
    return !reader.broken;
}

/* ─── the menus ─────────────────────────────────────────────────── */

/* builds "Year 1823, $345, 5 farms" or "Empty" for a slot */
void slot_about(char* text,int slot) {
    int year,money,farms,found;
    text[0]='\0';
    found=save_summary(save_paths[slot],&year,&money,&farms);
    if (found==0) { text_add(text,tr("Empty"));return; }
    if (found<0) { text_add(text,"From a different version of Farm Game. Can't load it");return; }
    text_add(text,tr("Start of"));text_add(text," ");text_add_int(text,year);text_add(text,money<0?", -$":", $");text_add_int(text,abs_val(money));
    text_add(text,", ");text_add_int(text,farms);text_add(text," ");text_add(text,tr((farms==1)?"farm":"farms"));
}

const char* slot_names[SAVESLOTS+2]={ "Back","Autosave","Slot 1","Slot 2","Slot 3" };
const char* save_options[SAVESLOTS+1]={ "Back","Slot 1","Slot 2","Slot 3" };

void save_menu(struct game* game,int* ans) {
    char about_text[SAVESLOTS+1][120],message[400];
    const char* abouts[SAVESLOTS+1];
    int slot,pick;

    abouts[0]="";
    for (slot=1;slot<=SAVESLOTS;slot++) {
        slot_about(about_text[slot],slot);
        abouts[slot]=about_text[slot];
    }
    message[0]='\0';
    text_add(message,tr("Saves keep the game from the start of"));text_add(message," ");text_add_int(message,game->year);
    text_add(message,", ");text_add(message,tr("so when you load it you'll do this year over again. Saving over a slot replaces what was in it"));
    text_add(message,". ");text_add(message,tr("Every slot is a .csv you can graph in a spreadsheet."));
    pick=menu_screen("Save Game",message,save_options,abouts,SAVESLOTS+1,ans);
    if (pick==1) { return; }
    slot=pick-1; /* Back is 1, so Slot 1 is 2 */
    if (!copy_file(save_paths[0],save_paths[slot])||!copy_file(log_paths[0],log_paths[slot])) {
        copy_string(town_note,"Couldn't save. Is the folder read only?");
        feedback_update("Couldn't save. Is the folder read only?\n");
        return;
    }
    say("Saved to Slot ");print_int(slot);say("!\n");
    message[0]='\0';text_add(message,tr("Saved in"));text_add(message," ");text_add(message,tr(save_options[slot]));
    history_add(CYAN,message);
    copy_string(town_note,"Saved the start of ");text_add_int(town_note,game->year);
    text_add(town_note," in slot ");text_add_int(town_note,slot);text_add(town_note,". Loading it replays this year.");
}

/* Returns 1 if a game got loaded */
int load_menu(struct game* game,int* ans) {
    char about_text[SAVESLOTS+2][120],message[300];
    const char* abouts[SAVESLOTS+2];
    int slot,pick;

    abouts[0]="";
    for (slot=0;slot<=SAVESLOTS;slot++) {
        slot_about(about_text[slot+1],slot);
        abouts[slot+1]=about_text[slot+1];
    }
    pick=menu_screen("Load Game","The Autosave is from the start of the last year you played. Loading prints the whole log of the game back out in the terminal.",
        slot_names,abouts,SAVESLOTS+2,ans);
    if (pick==1) { return 0; }
    slot=pick-2;
    if (!read_save(game,save_paths[slot])) {
        end_game(game);
        message[0]='\0';
        text_add(message,tr("There's no game in"));text_add(message," ");text_add(message,tr(slot_names[pick-1]));
        text_add(message," ");text_add(message,tr("or it's broken"));text_add(message,".\n");
        feedback_update(message);
        return 0;
    }
    /* the slot's log becomes the log for this game, and gets printed back out */
    stop_log();
    copy_file(log_paths[slot],current_log_path);
    if (!restore_data(save_paths[slot])) { data_start(game); }
    clear_screen();
    print_file(current_log_path);
    start_log(0);
    say("\n=== ");say("Loaded");say(" ");say(slot_names[pick-1]);say(". ");say("It's the start of");say(" ");print_int(game->year);say(" ===\n");
    return 1;
}

/* ─── settings ──────────────────────────────────────────────────── */

const char* settings_path="farmgame_settings.txt";

void save_settings() {
    char line[40];
    void *file=file_open(settings_path,FILEWRITE);
    if (file==0) { return; }
    line[0]='\0';
    text_add(line,"LANGUAGE");line_int(line,language);
    write_line(file,line);
    file_close(file);
}

void load_settings() {
    struct reader reader;
    char *text=read_whole_file(settings_path);
    int picked;
    if (text==NULL) { return; } /* first time playing, so it's English */
    reader.at=text;reader.broken=0;
    expect(&reader,"LANGUAGE");
    picked=read_int(&reader);
    if (!reader.broken&&picked>=0&&picked<LANGCOUNT) { language=picked; }
    mem_free(text);
}

void settings_menu(int* ans) {
    const char* options[LANGCOUNT+1];
    const char* abouts[LANGCOUNT+1];
    int n,pick;
    options[0]="Back";abouts[0]="";
    for (n=0;n<LANGCOUNT;n++) { options[n+1]=language_names[n];abouts[n+1]=language_hellos[n]; }
    pick=menu_screen("Language","Pick a language. The game remembers it for next time.",options,abouts,LANGCOUNT+1,ans);
    if (pick==1) { return; }
    language=pick-2;
    save_settings();
}

#endif
