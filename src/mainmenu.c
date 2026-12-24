#ifndef MAINMENU
#define MAINMENU

#include "store.c"

extern void print_bytes(const char* buf,int size);
extern void log_bytes(const char* buf,int size);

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
            feedback_update("Num too large.\n");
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
const char* howto_pages[HOWTOPAGES]={
    "You start alone on one farm in 1800. You cover two of its four jobs.\n"
    "1. Something might happen. Bandits, droughts, rich uncles, who knows.\n"
    "2. Your farms harvest and you get paid for whatever they grew.\n"
    "3. You pay to run your farms. Income & costs at the Farmhouse shows every dollar in and out.\n"
    "4. At the Farmhouse, compare your harvest with costs and see how prices changed.\n"
    "5. Post a flier in Workers. Spend each season at home, in Town, fishing, at Market or in the Tavern.\n"
    "6. You pick what every farm plants next year, or hit Plant for Me and it picks the best crop for you.\n\n"
    "Your 12 places are shared by kids and hired workers. Click someone to visit or set a child's school and work plan. "
    "You can buy up to seven farms. Get a reaper and a tractor to save two jobs per farm. "
    "Use the Workers tab during an event to check your crew before deciding. "
    "F11, or the little square in the top corner, makes the game fill your screen. "
    "Esc closes More or takes you back. In planting, it undoes a pick until the last farm starts the next harvest. "
    "When the game is over you get a rank for how rich you are.\n\n"
    "The game saves itself at the start of every year. Load Game on the main menu picks up where you left off "
    "and prints everything that happened back out in the terminal.",

    "Every farm has 5 minerals: N, K, Mo, P and C. Every crop adds 10% of one and uses up 10% of another. "
    "You can't plant a crop on a farm that is out of what it uses up.\n\n"
    "Beans, Corn, Squash and Potatoes go in a circle, so if you rotate them a farm can go forever. Tobacco wears the soil out. "
    "Corn pays the best but eats Nitrogen, and only Beans put it back.\n\n"
    "Minerals let you plant. Each crop has a preferred soil moisture. Rest restores water. "
    "If nothing will grow, let the farm rest for a year.",

    "Crop prices come from supply and demand. Everybody in town eats, and rival farmers grow crops too. "
    "Your farms count, so if every farm you have grows Corn you will crash the Corn price yourself.\n\n"
    "Rival farmers chase last year's prices. Whatever paid great this year will have lots of farmers next year, "
    "and then the price drops. Check Crop Land in the Year Report to see what they're planting.\n\n"
    "Every farm you own makes the next one cost $10 more.",

    "Lots of things can happen: droughts, locusts, card games, snake oil, new crops showing up, "
    "and real history like the Gold Rush. Some events ask you what to do, and then a screen shows what came of it. The rest wait for you as News in the Year Report.\n\n"
    "Some things stick around for a while. They show up as Ongoing in the Year Report. "
    "A few stay until you do something about them, like a Dry Creek that needs an Aqueduct.",

    "Pick Equipment & supplies at the Farmhouse. New things show up as the years go by, "
    "and every game gets a different set.\n\n"
    "Tools make harvests bigger. Fertilizer keeps minerals up. Mills and kitchens make one crop sell for more. "
    "A Guard Dog keeps the bandits away.\n\n"
    "Traveling salesmen sometimes come by with a deal on something the store doesn't have."
};

/* the same pages in Spanish, French and German. Pig Latin and Pirate just change the English ones */
const char* howto_translated[TABLELANGS][HOWTOPAGES]={
    {
        "Es 1800 y acabas de conseguir tu primera granja. Cada temporada va asi:\n"
        "1. Puede pasar algo. Bandidos, sequias, tios ricos, quien sabe.\n"
        "2. Tus granjas cosechan y te pagan por lo que crecio.\n"
        "3. Pagas para mantener tus granjas.\n"
        "4. El Informe Anual muestra lo que ganaron tus granjas, las noticias y lo que pasa en el pueblo.\n"
        "5. En el Pueblo puedes comprar una granja, vender una, ir a la Tienda General o guardar.\n"
        "6. Eliges lo que cada granja planta la proxima temporada, o tocas Planta por Mi y elige el mejor cultivo.\n\n"
        "Escribe el numero de lo que quieres en la terminal, o haz clic en un boton. "
        "Las pestanas de arriba te dejan ver Esta Temporada, tus Granjas, el Mercado y tu Historia desde cualquier pantalla. "
        "La primera pestana te devuelve a lo que estabas haciendo. "
        "Al final del juego te dan un rango segun lo rico que seas.\n\n"
        "El juego se guarda solo al inicio de cada temporada. Cargar Juego en el menu principal sigue donde lo dejaste "
        "y vuelve a imprimir todo lo que paso en la terminal.",

        "Cada granja tiene 5 minerales: N, K, Mo, P y C. Cada cultivo agrega 10% de uno y gasta 10% de otro. "
        "No puedes plantar un cultivo en una granja que no tiene lo que gasta.\n\n"
        "Frijoles, Maiz, Calabacin y Papas van en circulo, asi que si los rotas una granja puede durar para siempre. "
        "El Maiz paga mejor pero se come el Nitrogeno, y solo los Frijoles lo devuelven.\n\n"
        "Los cultivos crecen mejor cuando hay mucho de lo que gastan, de 90% hasta 120%. "
        "Si nada crece, deja descansar la granja una temporada.",

        "Los precios vienen de la oferta y la demanda. Todo el pueblo come, y los granjeros rivales tambien cultivan. "
        "Tus granjas cuentan, asi que si todas tus granjas plantan Maiz tu mismo vas a hundir el precio del Maiz.\n\n"
        "Los rivales persiguen los precios de la temporada pasada. Lo que pago bien esta temporada tendra muchos granjeros la proxima, "
        "y luego el precio baja. Mira Planes Rivales en el Informe Anual para ver que van a plantar.\n\n"
        "Cada granja que tienes hace que la siguiente cueste $10 mas.",

        "Pueden pasar muchas cosas: sequias, langostas, partidas de cartas, remedios milagrosos, cultivos nuevos, "
        "e historia de verdad como la Fiebre del Oro. Algunos eventos te preguntan que hacer. Los demas te esperan como Noticias en el Informe Anual.\n\n"
        "Algunas cosas duran un tiempo. Salen como En curso en el Informe Anual. "
        "Unas pocas se quedan hasta que hagas algo, como un Arroyo Seco que necesita un Acueducto.",

        "Elige Tienda General en el Pueblo. Llegan cosas nuevas con el tiempo, "
        "y cada juego tiene cosas distintas.\n\n"
        "Las herramientas agrandan las cosechas. El abono mantiene los minerales. Los molinos y cocinas hacen que un cultivo "
        "se venda por mas. Un Perro Guardian espanta a los bandidos.\n\n"
        "A veces pasan vendedores ambulantes con una oferta de algo que la tienda no tiene."
    },
    {
        "C'est 1800 et vous venez d'avoir votre premiere ferme. Chaque annee se passe comme ca:\n"
        "1. Il peut arriver quelque chose. Bandits, secheresses, oncles riches, qui sait.\n"
        "2. Vos fermes recoltent et on vous paie pour ce qui a pousse.\n"
        "3. Vous payez pour faire tourner vos fermes.\n"
        "4. Le Bilan de l'Annee montre ce que vos fermes ont gagne, les nouvelles et ce qui se passe en ville.\n"
        "5. En Ville vous pouvez acheter une ferme, en vendre une, aller au Bazar ou sauvegarder.\n"
        "6. Vous choisissez ce que chaque ferme plante l'annee prochaine, ou Plantez pour Moi choisit la meilleure culture.\n\n"
        "Tapez le numero de ce que vous voulez dans le terminal, ou cliquez sur un bouton. "
        "Les onglets en haut montrent Cette Annee, vos Fermes, le Marche et votre Historique depuis n'importe quel ecran. "
        "Le premier onglet vous ramene a ce que vous faisiez. "
        "A la fin de la partie vous recevez un rang selon votre richesse.\n\n"
        "La partie se sauvegarde toute seule au debut de chaque annee. Charger dans le menu principal reprend ou vous en etiez "
        "et reaffiche tout ce qui s'est passe dans le terminal.",

        "Chaque ferme a 5 mineraux: N, K, Mo, P et C. Chaque culture ajoute 10% de l'un et consomme 10% d'un autre. "
        "Vous ne pouvez pas planter une culture sur une ferme qui n'a plus ce qu'elle consomme.\n\n"
        "Haricots, Mais, Courge et Patates tournent en cercle, donc si vous les alternez une ferme peut durer toujours. "
        "Le Mais rapporte le plus mais mange l'Azote, et seuls les Haricots le remettent.\n\n"
        "Les cultures poussent mieux avec beaucoup de ce qu'elles consomment, de 90% a 120%. "
        "Si rien ne pousse, laissez la ferme se reposer un an.",

        "Les prix viennent de l'offre et de la demande. Toute la ville mange, et les fermiers rivaux cultivent aussi. "
        "Vos fermes comptent, donc si toutes vos fermes font du Mais vous ferez vous-meme chuter le prix du Mais.\n\n"
        "Les rivaux courent apres les prix de l'an dernier. Ce qui a bien paye cette annee aura plein de fermiers l'an prochain, "
        "et puis le prix baisse. Regardez Plans Rivaux dans le Bilan de l'Annee pour voir ce qu'ils plantent.\n\n"
        "Chaque ferme que vous avez rend la suivante $10 plus chere.",

        "Plein de choses peuvent arriver: secheresses, sauterelles, parties de cartes, remedes miracles, nouvelles cultures, "
        "et de la vraie histoire comme la Ruee vers l'Or. Certains evenements vous demandent quoi faire. Les autres vous attendent dans les Nouvelles du Bilan de l'Annee.\n\n"
        "Certaines choses durent un moment. Elles apparaissent comme En cours dans le Bilan de l'Annee. "
        "Quelques-unes restent jusqu'a ce que vous agissiez, comme un Ruisseau a Sec qui a besoin d'un Aqueduc.",

        "Choisissez Bazar en Ville. De nouvelles choses arrivent au fil des ans, "
        "et chaque partie en a des differentes.\n\n"
        "Les outils agrandissent les recoltes. L'engrais garde les mineraux. Les moulins et cuisines font mieux vendre "
        "une culture. Un Chien de Garde eloigne les bandits.\n\n"
        "Des colporteurs passent parfois avec une affaire sur quelque chose que le bazar n'a pas."
    },
    {
        "Es ist 1800 und du hast gerade deinen ersten Hof bekommen. Jedes Jahr laeuft so ab:\n"
        "1. Vielleicht passiert etwas. Banditen, Duerren, reiche Onkel, wer weiss.\n"
        "2. Deine Hoefe ernten und du bekommst Geld fuer alles, was gewachsen ist.\n"
        "3. Du bezahlst, um deine Hoefe zu betreiben.\n"
        "4. Der Jahresbericht zeigt, was deine Hoefe verdient haben, die Neuigkeiten und was in der Stadt los ist.\n"
        "5. In der Stadt kannst du einen Hof kaufen, einen verkaufen, in den Gemischtwarenladen gehen oder speichern.\n"
        "6. Du waehlst, was jeder Hof naechstes Jahr anpflanzt, oder Pflanz fuer Mich nimmt die beste Pflanze.\n\n"
        "Tipp die Nummer von dem, was du willst, ins Terminal, oder klick auf einen Knopf. "
        "Mit den Reitern oben siehst du von jedem Bildschirm aus Dieses Jahr, deine Hoefe, den Markt und deine Chronik. "
        "Der erste Reiter bringt dich zurueck zu dem, was du gerade gemacht hast. "
        "Am Ende bekommst du einen Rang, je nachdem wie reich du bist.\n\n"
        "Das Spiel speichert sich am Anfang jedes Jahres selbst. Spiel Laden im Hauptmenu macht da weiter, wo du aufgehoert hast, "
        "und gibt alles, was passiert ist, wieder im Terminal aus.",

        "Jeder Hof hat 5 Mineralien: N, K, Mo, P und C. Jede Pflanze gibt 10% von einem und verbraucht 10% von einem anderen. "
        "Du kannst nichts auf einem Hof anpflanzen, dem fehlt, was die Pflanze verbraucht.\n\n"
        "Bohnen, Mais, Zucchini und Kartoffeln gehen im Kreis, also kann ein Hof ewig laufen, wenn du sie abwechselst. "
        "Mais bringt am meisten, frisst aber Stickstoff, und nur Bohnen bringen ihn zurueck.\n\n"
        "Pflanzen wachsen besser, wenn viel von dem da ist, was sie verbrauchen, von 90% bis 120%. "
        "Wenn nichts waechst, lass den Hof ein Jahr ruhen.",

        "Preise kommen von Angebot und Nachfrage. Die ganze Stadt isst, und rivalisierende Bauern pflanzen auch. "
        "Deine Hoefe zaehlen mit, also wenn alle deine Hoefe Mais anbauen, ruinierst du den Maispreis selbst.\n\n"
        "Die Rivalen jagen den Preisen vom letzten Jahr hinterher. Was dieses Jahr gut bezahlt hat, hat naechstes Jahr viele Bauern, "
        "und dann faellt der Preis. Schau dir Rivalenplaene im Jahresbericht an, um zu sehen, was sie pflanzen.\n\n"
        "Jeder Hof, den du hast, macht den naechsten $10 teurer.",

        "Vieles kann passieren: Duerren, Heuschrecken, Kartenspiele, Wundermittel, neue Pflanzen, "
        "und echte Geschichte wie der Goldrausch. Manche Ereignisse fragen dich, was du tun willst. Der Rest wartet als Neuigkeiten im Jahresbericht.\n\n"
        "Manches bleibt eine Weile. Es steht als Laufend im Jahresbericht. "
        "Ein paar Sachen bleiben, bis du etwas dagegen tust, wie ein Ausgetrockneter Bach, der ein Aquaedukt braucht.",

        "Waehle Gemischtwarenladen in der Stadt. Mit den Jahren kommen neue Sachen, "
        "und jedes Spiel hat andere.\n\n"
        "Werkzeuge machen die Ernte groesser. Duenger haelt die Mineralien oben. Muehlen und Kuechen lassen eine Pflanze "
        "teurer verkaufen. Ein Wachhund haelt die Banditen fern.\n\n"
        "Manchmal kommen Hausierer mit einem Angebot fuer etwas, das der Laden nicht hat."
    }
};

/* the page in the current language */
const char* howto_text(int page) {
    if (language>=LANGSPANISH&&language<=LANGGERMAN) { return howto_translated[language-LANGSPANISH][page]; }
    return howto_pages[page];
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
const char* play_abouts[]={ "You make every choice","Observe world events and markets without a farm or family." };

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
            feedback_update("Num too large.\n");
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
        "Play a family through the seasons or follow the world and its markets year by year.",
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
    text_add(text,tr("Money"));text_add(text,": $");text_add_int(text,game->money);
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

#endif
