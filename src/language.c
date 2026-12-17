#ifndef LANGUAGE
#define LANGUAGE

#define NULL ((void *)0) /* the same as in initfarmsetup.c, which comes after this */

extern int print_text(const char* s);
extern unsigned long my_strlen(const char* s);

/*
Languages.
Everything the game prints goes through say(), and everything it draws goes through tr().
tr() looks the text up in the phrases table and gives back the translation, or the English if there isn't one yet.
To translate more of the game, add a row to the table. It doesn't need the spaces, newlines, colons, dots and dashes
around the outside of a phrase, so "\nMoney: $" just needs "Money".
Pig Latin and Pirate don't need a table. They change every word of everything, so they always cover the whole game.
The font only has ASCII, so there are no accents. Espanol, not Español.
*/

#define LANGENGLISH 0
#define LANGSPANISH 1
#define LANGFRENCH 2
#define LANGGERMAN 3
#define LANGPIGLATIN 4
#define LANGPIRATE 5
#define LANGCOUNT 6
#define TABLELANGS 3 /* Spanish, French and German come from the phrases table */
#define TRBUFFERS 8  /* tr() hands back one of these, so 8 translations can be used at once */
#define TRLEN 2048

int language=LANGENGLISH;
const char* language_names[LANGCOUNT]={ "English","Espanol","Francais","Deutsch","Igpay Atinlay","Pirate" };
const char* language_hellos[LANGCOUNT]={ "Hello, farmer!","Hola, granjero!","Bonjour, fermier!","Hallo, Bauer!","Ellohay, armerfay!","Ahoy, matey!" };

struct phrase {
    const char* english;
    const char* spanish;
    const char* french;
    const char* german;
};

const struct phrase phrases[]={
    /* the main menu and menus everywhere */
    { "New Game","Nuevo Juego","Nouvelle Partie","Neues Spiel" },
    { "Load Game","Cargar Juego","Charger","Spiel Laden" },
    { "How to Play","Como Jugar","Comment Jouer","Spielanleitung" },
    { "Settings","Ajustes","Reglages","Einstellungen" },
    { "Quit","Salir","Quitter","Beenden" },
    { "Grow crops. Get rich. Watch out for locusts","Cultiva. Hazte rico. Cuidado con las langostas","Cultivez. Devenez riche. Gare aux sauterelles","Pflanze an. Werde reich. Pass auf Heuschrecken auf" },
    { "What do","Que haces","Que faire","Was tun" },
    { "Main Menu","Menu Principal","Menu Principal","Hauptmenu" },
    { "Next Page","Pagina Siguiente","Page Suivante","Naechste Seite" },
    { "Previous Page","Pagina Anterior","Page Precedente","Vorherige Seite" },
    { "Back","Volver","Retour","Zurueck" },
    { "OK","Vale","D'accord","OK" },
    { "Language","Idioma","Langue","Sprache" },
    { "Pick a language. The game remembers it for next time","Elige un idioma. El juego lo recuerda para la proxima vez","Choisissez une langue. Le jeu s'en souviendra la prochaine fois","Waehle eine Sprache. Das Spiel merkt sie sich fuer das naechste Mal" },
    { "Num too large","Numero muy grande","Nombre trop grand","Zahl zu gross" },
    { "Invalid Input","Entrada no valida","Entree invalide","Ungueltige Eingabe" },
    { "Not a number. Try again","No es un numero. Intenta otra vez","Ce n'est pas un nombre. Reessayez","Keine Zahl. Versuch es nochmal" },
    { "Num is 0, not valid","El 0 no vale","0 n'est pas valide","0 ist nicht gueltig" },
    { "Num less than 0, not valid","Menos de 0 no vale","Moins de 0 n'est pas valide","Unter 0 ist nicht gueltig" },
    { "Input too many chars. Try again","Demasiadas letras. Intenta otra vez","Trop de caracteres. Reessayez","Zu viele Zeichen. Versuch es nochmal" },
    /* starting a game */
    { "How long do you want to farm","Cuanto tiempo quieres cultivar","Combien de temps voulez-vous cultiver","Wie lange willst du Bauer sein" },
    { "Short","Corto","Court","Kurz" },
    { "Medium","Medio","Moyen","Mittel" },
    { "The Whole Century","Todo el Siglo","Tout le Siecle","Das Ganze Jahrhundert" },
    { "1800 to 1825","1800 a 1825","1800 a 1825","1800 bis 1825" },
    { "1800 to 1850","1800 a 1850","1800 a 1850","1800 bis 1850" },
    { "1800 to 1900","1800 a 1900","1800 a 1900","1800 bis 1900" },
    { "Rich Uncle","Tio Rico","Oncle Riche","Reicher Onkel" },
    /* every year */
    { "Year","Temporada","Annee","Jahr" },
    { "Money","Dinero","Argent","Geld" },
    { "Farm","Granja","Ferme","Hof" },
    { "Farms","Granjas","Fermes","Hoefe" },
    { "farm","granja","ferme","Hof" },
    { "farms","granjas","fermes","Hoefe" },
    { "profits from","gana con","rapporte grace a","verdient mit" },
    { "market price","precio de mercado","prix du marche","Marktpreis" },
    { "Rich soil","Tierra rica","Terre riche","Reicher Boden" },
    { "Tired soil","Tierra cansada","Terre epuisee","Mueder Boden" },
    { "expenses","gastos","depenses","Kosten" },
    { "Coal for the Steam Tractor","Carbon para el Tractor de Vapor","Charbon pour le Tracteur a Vapeur","Kohle fuer den Dampftraktor" },
    { "Do Nothing","No Hacer Nada","Ne Rien Faire","Nichts Tun" },
    { "Purchase Farm","Comprar Granja","Acheter Ferme","Hof Kaufen" },
    { "Buy Farm","Comprar Granja","Acheter Ferme","Hof Kaufen" },
    { "Sell Farm","Vender Granja","Vendre Ferme","Hof Verkaufen" },
    { "General Store","Tienda General","Bazar","Gemischtwarenladen" },
    { "Save Game","Guardar Juego","Sauvegarder","Spiel Speichern" },
    { "Quit to Menu","Salir al Menu","Retour au Menu","Zum Hauptmenu" },
    { "Base farm price","Precio base de granja","Prix de base d'une ferme","Grundpreis fuer einen Hof" },
    { "Total farm price","Precio total de granja","Prix total d'une ferme","Gesamtpreis fuer einen Hof" },
    { "Every farm you own makes the next one cost $10 more","Cada granja que tienes hace que la siguiente cueste $10 mas","Chaque ferme que vous avez rend la suivante $10 plus chere","Jeder Hof, den du hast, macht den naechsten $10 teurer" },
    { "Farm Purchased","Granja Comprada","Ferme Achetee","Hof Gekauft" },
    { "Farm Sold","Granja Vendida","Ferme Vendue","Hof Verkauft" },
    { "Do not have enough money","No tienes suficiente dinero","Vous n'avez pas assez d'argent","Nicht genug Geld" },
    { "You only have one farm, there are no excess to sell","Solo tienes una granja, no hay ninguna de sobra para vender","Vous n'avez qu'une ferme, il n'y en a pas a vendre","Du hast nur einen Hof, es gibt keinen zum Verkaufen" },
    { "You already have 26 farms. There aren't any letters left","Ya tienes 26 granjas. No quedan letras","Vous avez deja 26 fermes. Il ne reste plus de lettres","Du hast schon 26 Hoefe. Es gibt keine Buchstaben mehr" },
    { "Money after purchase","Dinero despues de la compra","Argent apres l'achat","Geld nach dem Kauf" },
    /* planting */
    { "What crop to grow on farm","Que cultivo plantar en la granja","Quelle culture planter sur la ferme","Was waechst auf Hof" },
    { "Crop ID","Numero de cultivo","Numero de culture","Pflanzen-Nr" },
    { "Not enough minerals to grow crop","No hay suficientes minerales para ese cultivo","Pas assez de mineraux pour cette culture","Nicht genug Mineralien fuer diese Pflanze" },
    { "Num greater than crop count, not valid","Ese numero es mas grande que los cultivos","Ce nombre est plus grand que le nombre de cultures","Die Zahl ist groesser als die Anzahl der Pflanzen" },
    { "Bugs are eating all of that crop. Nobody can plant it right now","Los bichos se estan comiendo ese cultivo. Nadie puede plantarlo ahora","Les insectes mangent toute cette culture. Personne ne peut la planter pour l'instant","Kaefer fressen diese Pflanze. Niemand kann sie gerade anpflanzen" },
    { "lets a farm rest. It makes nothing, but its 2 lowest minerals go up 10%","deja descansar una granja. No produce nada, pero sus 2 minerales mas bajos suben 10%","laisse une ferme se reposer. Elle ne produit rien, mais ses 2 mineraux les plus bas montent de 10%","laesst einen Hof ruhen. Er bringt nichts, aber seine 2 niedrigsten Mineralien steigen um 10%" },
    { "Crops grow better when there's lots of what they use up","Los cultivos crecen mejor cuando hay mucho de lo que gastan","Les cultures poussent mieux avec beaucoup de ce qu'elles consomment","Pflanzen wachsen besser, wenn viel von dem da ist, was sie verbrauchen" },
    { "rested this year. Its","descanso esta temporada. Su","s'est reposee cette annee. Son","hat dieses Jahr geruht. Sein" },
    { "and","y","et","und" },
    { "went up 10%","subieron 10%","ont monte de 10%","sind um 10% gestiegen" },
    { "Minerals","Minerales","Mineraux","Mineralien" },
    { "Crop Names","Cultivos","Cultures","Pflanzen" },
    { "Adds","Agrega","Ajoute","Gibt" },
    { "Depletes","Gasta","Consomme","Nimmt" },
    { "Demand","Demanda","Demande","Nachfrage" },
    { "Rivals","Rivales","Rivaux","Rivalen" },
    { "Price","Precio","Prix","Preis" },
    { "Choose to Plant","Que Plantar","A Planter","Zum Anpflanzen" },
    { "Crop Name","Cultivo","Culture","Pflanze" },
    { "Rest","Descansar","Repos","Ruhe" },
    { "Nothing grows. 2 lowest minerals +10%","Nada crece. 2 minerales mas bajos +10%","Rien ne pousse. 2 mineraux les plus bas +10%","Nichts waechst. 2 niedrigste Mineralien +10%" },
    /* crops */
    { "Corn","Maiz","Mais","Mais" },
    { "Beans","Frijoles","Haricots","Bohnen" },
    { "Squash","Calabacin","Courge","Zucchini" },
    { "Potatoes","Papas","Patates","Kartoffeln" },
    { "Wheat","Trigo","Ble","Weizen" },
    { "Tomatoes","Tomates","Tomates","Tomaten" },
    { "Cotton","Algodon","Coton","Baumwolle" },
    { "Peanuts","Cacahuates","Arachides","Erdnuesse" },
    { "Pumpkins","Calabazas","Citrouilles","Kuerbisse" },
    { "Tobacco","Tabaco","Tabac","Tabak" },
    /* the market */
    { "Market Report","Informe del Mercado","Rapport du Marche","Marktbericht" },
    { "1-Continue, 2-Crop Prices, 3-Supply/Demand, 4-Rival Plans, 5-Population, 6-Your Money, 7-Food Prices. What do","1-Continuar, 2-Precios, 3-Oferta/Demanda, 4-Planes Rivales, 5-Poblacion, 6-Tu Dinero, 7-Precio de Comida. Que haces","1-Continuer, 2-Prix, 3-Offre/Demande, 4-Plans Rivaux, 5-Population, 6-Votre Argent, 7-Prix de la Nourriture. Que faire","1-Weiter, 2-Preise, 3-Angebot/Nachfrage, 4-Rivalenplaene, 5-Bevoelkerung, 6-Dein Geld, 7-Essenspreise. Was tun" },
    { "Continue","Continuar","Continuer","Weiter" },
    /* the columns line up, so these keep the same widths */
    { "Crop      Price  Change  Supply  Demand  Rivals Next Year","Cultivo   Precio Cambio  Oferta  Demanda Rivales prox. temporada","Culture   Prix   Ecart   Offre   Demande Rivaux l'an prochain","Pflanze   Preis  Diff.   Angebot Bedarf  Rivalen naechstes Jahr" },
    { "Crop Prices","Precios","Prix","Preise" },
    { "Supply/Demand","Oferta/Demanda","Offre/Demande","Angebot/Nachfrage" },
    { "Rival Plans","Planes Rivales","Plans Rivaux","Rivalenplaene" },
    { "Population","Poblacion","Population","Bevoelkerung" },
    { "Your Money","Tu Dinero","Votre Argent","Dein Geld" },
    { "Food Prices","Precio de Comida","Prix de la Nourriture","Essenspreise" },
    { "News","Noticias","Nouvelles","Neuigkeiten" },
    { "Ongoing","En curso","En cours","Laufend" },
    { "Town Population","Poblacion del Pueblo","Population de la Ville","Einwohner der Stadt" },
    { "Growth","Crecimiento","Croissance","Wachstum" },
    { "Harvest","Cosecha","Recolte","Ernte" },
    { "Supply (hatched) vs Demand (solid) this year","Oferta (rayada) contra Demanda (solida) esta temporada","Offre (hachuree) contre Demande (pleine) cette annee","Angebot (schraffiert) gegen Nachfrage (voll) dieses Jahr" },
    { "What rival farmers are planting next year","Lo que los rivales plantaran la proxima temporada","Ce que les rivaux planteront l'an prochain","Was die Rivalen naechstes Jahr pflanzen" },
    { "News from around the county","Noticias del condado","Nouvelles du comte","Neues aus dem Landkreis" },
    /* effects */
    { "on Farm","en la Granja","sur la Ferme","auf Hof" },
    { "this year","esta temporada","cette annee","dieses Jahr" },
    { "years left","temporadas mas","ans restants","Jahre noch" },
    { "until you do something about it","hasta que hagas algo","jusqu'a ce que vous agissiez","bis du etwas dagegen tust" },
    { "a year","por temporada","par an","im Jahr" },
    { "per farm","por granja","par ferme","pro Hof" },
    { "is over","se acabo","est fini","ist vorbei" },
    /* events that ask you something */
    { "Buy it","Comprarlo","L'acheter","Kaufen" },
    { "No thanks","No, gracias","Non merci","Nein danke" },
    /* the General Store */
    { "OPEN","ABIERTO","OUVERT","OFFEN" },
    { "Leave the Store","Salir de la Tienda","Quitter le Bazar","Laden Verlassen" },
    { "New at the General Store","Nuevo en la Tienda General","Nouveau au Bazar","Neu im Gemischtwarenladen" },
    { "Nothing for sale right now","Nada a la venta ahora","Rien a vendre pour l'instant","Gerade gibt es nichts" },
    { "There's nothing left in this aisle. The shopkeeper says to check back next year","No queda nada en este pasillo. El tendero dice que vuelvas la proxima temporada","Il ne reste rien dans ce rayon. Le marchand dit de revenir l'an prochain","In diesem Regal ist nichts mehr. Der Ladenbesitzer sagt, komm naechstes Jahr wieder" },
    { "You own","Tienes","Vous avez","Du hast" },
    { "Nothing yet","Nada todavia","Rien pour l'instant","Noch nichts" },
    { "thing for sale","cosa a la venta","chose a vendre","Sache zu kaufen" },
    { "things for sale","cosas a la venta","choses a vendre","Sachen zu kaufen" },
    { "Tools and Machines","Herramientas y Maquinas","Outils et Machines","Werkzeuge und Maschinen" },
    { "Soil and Bugs","Tierra y Bichos","Sol et Insectes","Boden und Kaefer" },
    { "Farm Buildings","Edificios","Batiments","Gebaeude" },
    { "Mills and Kitchens","Molinos y Cocinas","Moulins et Cuisines","Muehlen und Kuechen" },
    { "Odds and Ends","Cosas Varias","Bric-a-brac","Krimskrams" },
    /* saving */
    { "Autosave","Autoguardado","Sauvegarde Auto","Autospeicher" },
    { "Slot 1","Ranura 1","Emplacement 1","Platz 1" },
    { "Slot 2","Ranura 2","Emplacement 2","Platz 2" },
    { "Slot 3","Ranura 3","Emplacement 3","Platz 3" },
    { "Empty","Vacio","Vide","Leer" },
    { "Start of","Inicio de","Debut de","Anfang" },
    { "Saved to Slot","Guardado en la Ranura","Sauvegarde dans l'Emplacement","Gespeichert auf Platz" },
    { "Couldn't save. Is the folder read only","No se pudo guardar. La carpeta es de solo lectura","Impossible de sauvegarder. Le dossier est-il en lecture seule","Speichern ging nicht. Ist der Ordner schreibgeschuetzt" },
    { "Saves keep the game from the start of","Las partidas guardan el juego desde el inicio de","Les sauvegardes gardent la partie depuis le debut de","Spielstaende speichern das Spiel vom Anfang von" },
    { "so when you load it you'll do this year over again. Saving over a slot replaces what was in it","asi que al cargar vas a repetir esta temporada. Guardar sobre una ranura reemplaza lo que habia","donc en chargeant vous referez cette annee. Sauvegarder sur un emplacement remplace ce qu'il contenait","also spielst du dieses Jahr nach dem Laden nochmal. Speichern auf einem Platz ersetzt, was dort war" },
    { "The Autosave is from the start of the last year you played. Loading prints the whole log of the game back out in the terminal","El Autoguardado es del inicio de la ultima temporada que jugaste. Al cargar se vuelve a imprimir todo el registro del juego en la terminal","La Sauvegarde Auto date du debut de la derniere annee jouee. Charger reaffiche tout le journal de la partie dans le terminal","Der Autospeicher ist vom Anfang des letzten gespielten Jahres. Beim Laden wird das ganze Protokoll wieder im Terminal ausgegeben" },
    { "There's no game in","No hay juego en","Il n'y a pas de partie dans","Es gibt kein Spiel in" },
    { "or it's broken","o esta roto","ou elle est cassee","oder es ist kaputt" },
    { "From a newer Farm Game. Can't load it","De un Farm Game mas nuevo. No se puede cargar","D'un Farm Game plus recent. Impossible de la charger","Von einem neueren Farm Game. Kann nicht geladen werden" },
    { "Loaded","Cargado","Charge","Geladen" },
    { "It's the start of","Es el inicio de","C'est le debut de","Es ist der Anfang von" },
    { "Back to the main menu. The Autosave has the start of","De vuelta al menu principal. El Autoguardado tiene el inicio de","Retour au menu principal. La Sauvegarde Auto a le debut de","Zurueck zum Hauptmenu. Der Autospeicher hat den Anfang von" },
    /* the end of the game */
    { "It's","Es","C'est","Es ist" },
    { "Time to retire","Hora de jubilarse","L'heure de la retraite","Zeit fuer die Rente" },
    { "You are a","Eres un","Vous etes un","Du bist ein" },
    { "worth about $50 each","valen unos $50 cada una","environ $50 chacune","je etwa $50 wert" },
    { "Net worth","Patrimonio","Valeur nette","Vermoegen" },
    { "Most money","Mas dinero","Le plus d'argent","Meistes Geld" },
    { "in","en","en","im Jahr" },
    { "Things that happened","Cosas que pasaron","Evenements","Ereignisse" },
    { "Things from the store","Cosas de la tienda","Achats au bazar","Sachen aus dem Laden" },
    { "Crops in the county","Cultivos en el condado","Cultures du comte","Pflanzen im Landkreis" },
    { "Flat Broke","Sin un Centavo","Fauche","Pleite" },
    { "Dirt Farmer","Granjero de Tierra","Paysan","Kleinbauer" },
    { "Homesteader","Colono","Colon","Siedler" },
    { "Gentleman Farmer","Hacendado","Gentleman-Farmer","Gutsherr" },
    { "Land Baron","Baron de la Tierra","Baron Terrien","Grossgrundbesitzer" },
    { "Crop Tycoon","Magnate de Cultivos","Magnat des Recoltes","Ernte-Magnat" },
    { "Emperor of Agriculture","Emperador de la Agricultura","Empereur de l'Agriculture","Kaiser der Landwirtschaft" },
    { "The bank owns the cows now","El banco es dueno de las vacas ahora","La banque possede les vaches maintenant","Die Bank besitzt jetzt die Kuehe" },
    { "At least you have dirt","Por lo menos tienes tierra","Au moins vous avez de la terre","Wenigstens hast du Erde" },
    { "A nice little spread. The neighbors wave","Un lindo terrenito. Los vecinos te saludan","Une jolie petite propriete. Les voisins vous saluent","Ein huebsches kleines Anwesen. Die Nachbarn winken" },
    { "You own a top hat now","Ahora tienes sombrero de copa","Vous avez un haut-de-forme maintenant","Du hast jetzt einen Zylinder" },
    { "People take their hats off when you walk by","La gente se quita el sombrero cuando pasas","Les gens enlevent leur chapeau quand vous passez","Die Leute ziehen den Hut, wenn du vorbeigehst" },
    { "They named a town after you","Le pusieron tu nombre a un pueblo","Une ville porte votre nom","Eine Stadt wurde nach dir benannt" },
    { "There's a statue of you in the square. A pigeon lives on it","Hay una estatua tuya en la plaza. Vive una paloma en ella","Il y a une statue de vous sur la place. Un pigeon y habite","Auf dem Platz steht eine Statue von dir. Eine Taube wohnt darauf" },
    /* How to Play page names. The pages are in mainmenu.c */
    { "The Basics","Lo Basico","Les Bases","Die Grundlagen" },
    { "Crops and Minerals","Cultivos y Minerales","Cultures et Mineraux","Pflanzen und Mineralien" },
    { "The Market","El Mercado","Le Marche","Der Markt" },
    { "Random Events","Eventos al Azar","Evenements Aleatoires","Zufallsereignisse" },
    { "The General Store","La Tienda General","Le Bazar","Der Gemischtwarenladen" },
    /* the Year Report, Town and planting screens */
    { "Events","Eventos","Evenements","Ereignisse" },
    { "Report","Informe","Bilan","Bericht" },
    { "Town","Pueblo","Ville","Stadt" },
    { "Plant","Plantar","Planter","Pflanzen" },
    { "Resting","Descansando","En repos","Ruht" },
    { "Ruined","Arruinada","Ruinee","Ruiniert" },
    { "Made","Ganaste","Gagne","Verdient" },
    { "spent","gastaste","depense","ausgegeben" },
    { "Costs","Gastos","Couts","Kosten" },
    { "Oil Derricks","Torres de Petroleo","Derricks","Bohrtuerme" },
    { "more farms","granjas mas","fermes de plus","weitere Hoefe" },
    { "Farm upkeep","Mantener granjas","Entretien des fermes","Hofkosten" },
    { "Tractor coal","Carbon del tractor","Charbon du tracteur","Traktorkohle" },
    { "Bank Loan","Prestamo del Banco","Pret de la Banque","Bankkredit" },
    { "Year Report","Informe Anual","Bilan de l'Annee","Jahresbericht" },
    { "Headlines","Titulares","Gros Titres","Schlagzeilen" },
    { "This Year","Esta Temporada","Cette Annee","Dieses Jahr" },
    { "The buttons on the left show graphs of how things have been going","Los botones de la izquierda muestran graficas de como van las cosas","Les boutons a gauche montrent des graphiques de comment ca se passe","Die Knoepfe links zeigen Grafiken, wie es so laeuft" },
    { "What to Plant","Que Plantar","Quoi Planter","Was Pflanzen" },
    { "Pick a crop","Elige un cultivo","Choisissez une culture","Waehle eine Pflanze" },
    { "Crop","Cultivo","Culture","Pflanze" },
    { "Next year","Siguiente","L'an prochain","Naechstes Jahr" },
    { "Uses","Usa","Utilise","Braucht" },
    { "No minerals","Sin minerales","Sans mineraux","Keine Minerale" },
    { "no minerals","sin minerales","sans mineraux","keine Minerale" },
    { "Bugs","Bichos","Insectes","Kaefer" },
    { "bugs","bichos","insectes","Kaefer" },
    { "best","mejor","meilleur","beste" },
    { "Plant for Me","Planta por Mi","Plantez pour Moi","Pflanz fuer Mich" },
    { "The best crop here and on every farm after this one","El mejor cultivo aqui y en cada granja despues de esta","La meilleure culture ici et sur chaque ferme apres celle-ci","Die beste Pflanze hier und auf jedem Hof danach" },
    { "Nothing grows. 2 lowest minerals +10%","No crece nada. Los 2 minerales mas bajos +10%","Rien ne pousse. Les 2 mineraux les plus bas +10%","Nichts waechst. Die 2 niedrigsten Mineralien +10%" },
    { "Crops grow better when there's lots of what they use up","Los cultivos crecen mejor cuando hay mucho de lo que usan","Les cultures poussent mieux quand il y a beaucoup de ce qu'elles utilisent","Pflanzen wachsen besser, wenn viel von dem da ist, was sie brauchen" },
    { "The farm letters show your other farms. Clicking one just looks, it doesn't change who's planting","Las letras muestran tus otras granjas. Hacer clic solo mira, no cambia quien planta","Les lettres montrent vos autres fermes. Cliquer ne fait que regarder, ca ne change pas qui plante","Die Buchstaben zeigen deine anderen Hoefe. Draufklicken schaut nur, es aendert nicht, wer pflanzt" },
    { "would make","ganaria","rapporterait","wuerde bringen" },
    { "Planted for you","Plantado por ti","Plante pour vous","Fuer dich gepflanzt" },
    { "Farm price","Precio de granja","Prix de la ferme","Hofpreis" },
    { "Sells your newest farm","Vende tu granja mas nueva","Vend votre ferme la plus recente","Verkauft deinen neuesten Hof" },
    { "Go pick what every farm plants next year","Elige lo que cada granja planta la proxima temporada","Choisissez ce que chaque ferme plante l'annee prochaine","Waehle, was jeder Hof naechstes Jahr pflanzt" },
    { "Tools, fertilizer, buildings and more","Herramientas, abono, edificios y mas","Outils, engrais, batiments et plus","Werkzeug, Duenger, Gebaeude und mehr" },
    { "Copy this year's autosave into a save slot","Copia el autoguardado de esta temporada en un espacio","Copiez la sauvegarde auto de cette annee dans un emplacement","Kopiere den Autospeicher von diesem Jahr in einen Platz" },
    { "The autosave keeps the start of this year","El autoguardado tiene el inicio de esta temporada","La sauvegarde auto garde le debut de cette annee","Der Autospeicher hat den Anfang von diesem Jahr" },
    { "Your farms","Tus granjas","Vos fermes","Deine Hoefe" },
    { "Bought","Compraste","Achete","Gekauft" },
    { "New","Nueva","Nouvelle","Neu" },
    { "Upkeep with","Mantener","Entretien avec","Kosten mit" },
    { "Sold","Vendiste","Vendu","Verkauft" },
    { "Market","Mercado","Marche","Markt" },
    { "History","Historia","Historique","Chronik" },
    { "last year","el ano pasado","l'an dernier","letztes Jahr" },
    { "Last year","Ano pasado","L'an dernier","Letztes Jahr" },
    { "This year","Este ano","Cette annee","Dieses Jahr" },
    { "Nothing has been harvested yet. Check back after the first harvest","Todavia no hay cosecha. Vuelve despues de la primera cosecha","Rien n'a encore ete recolte. Revenez apres la premiere recolte","Noch nichts geerntet. Schau nach der ersten Ernte wieder rein" },
    { "No headlines","Sin titulares","Pas de gros titres","Keine Schlagzeilen" },
    { "Upkeep","Mantener","Entretien","Kosten" },
    { "Next farm","Siguiente granja","Ferme suivante","Naechster Hof" },
    { "Growing","Creciendo","En culture","Waechst" },
    { "Built here","Construido aqui","Construit ici","Hier gebaut" },
    { "Picking now","Eligiendo ahora","Choix en cours","Waehlt gerade" },
    { "Not yet","Todavia no","Pas encore","Noch nicht" },
    { "oil","petroleo","petrole","Oel" },
    { "Nothing yet. Everything you do shows up here","Nada todavia. Todo lo que haces aparece aqui","Rien pour l'instant. Tout ce que vous faites apparait ici","Noch nichts. Alles, was du machst, steht hier" },
    { "Older","Anterior","Plus ancien","Aelter" },
    { "Newer","Reciente","Plus recent","Neuer" },
    { "Just looking. Click the first tab to go back to what you were doing","Solo mirando. Haz clic en la primera pestana para volver a lo que hacias","Juste un coup d'oeil. Cliquez sur le premier onglet pour revenir a ce que vous faisiez","Nur gucken. Klick auf den ersten Reiter, um weiterzumachen" },
    { "Planted","Plantado","Plante","Gepflanzt" },
    { "Saved in","Guardado en","Sauvegarde dans","Gespeichert in" },
    { "Goods","Bienes","Marchandises","Waren" },
    { "Jobs","Oficios","Metiers","Berufe" },
    { "Curves","Curvas","Courbes","Kurven" },
    { "Good","Producto","Produit","Ware" },
    { "Normal","Normal","Normal","Normal" },
    { "Wanted","Pedido","Demande","Gewollt" },
    { "Shipped","Enviado","Expedie","Verschifft" },
    { "Job","Oficio","Metier","Beruf" },
    { "People","Gente","Gens","Leute" },
    { "Pay","Paga","Paie","Lohn" },
    { "Fed","Comida","Nourris","Satt" },
    { "Fun","Gusto","Plaisir","Spass" },
    { "Moved","Movidos","Partis","Gezogen" },
    { "Busy","Ocupado","Occupe","Betrieb" },
    { "Milk","Leche","Lait","Milch" },
    { "Fish","Pescado","Poisson","Fisch" },
    { "Timber","Madera","Bois","Holz" },
    { "Coal","Carbon","Charbon","Kohle" },
    { "Iron","Hierro","Fer","Eisen" },
    { "Wool","Lana","Laine","Wolle" },
    { "Flour","Harina","Farine","Mehl" },
    { "Bread","Pan","Pain","Brot" },
    { "Pie","Pastel","Tarte","Kuchen" },
    { "Whiskey","Whisky","Whisky","Whisky" },
    { "Clothes","Ropa","Vetements","Kleidung" },
    { "Furniture","Muebles","Meubles","Moebel" },
    { "Tools","Herramientas","Outils","Werkzeug" },
    { "Cigars","Puros","Cigares","Zigarren" },
    { "Canned Goods","Latas","Conserves","Konserven" },
    { "Peanut Brittle","Turron","Nougat","Erdnusskrokant" },
    { "Farmhands","Peones","Journaliers","Knechte" },
    { "Dairy Maids","Lecheras","Laitieres","Melkerinnen" },
    { "Fishermen","Pescadores","Pecheurs","Fischer" },
    { "Lumberjacks","Lenadores","Bucherons","Holzfaeller" },
    { "Coal Miners","Carboneros","Charbonniers","Kohlekumpel" },
    { "Iron Miners","Mineros hierro","Mineurs de fer","Eisenkumpel" },
    { "Shepherds","Pastores","Bergers","Schaefer" },
    { "Millers","Molineros","Meuniers","Mueller" },
    { "Bakers","Panaderos","Boulangers","Baecker" },
    { "Pie Ladies","Pasteleras","Patissieres","Kuchenfrauen" },
    { "Moonshiners","Destiladores","Bouilleurs","Schwarzbrenner" },
    { "Seamstresses","Costureras","Couturieres","Naeherinnen" },
    { "Carpenters","Carpinteros","Menuisiers","Schreiner" },
    { "Blacksmiths","Herreros","Forgerons","Schmiede" },
    { "Cigar Rollers","Torcedores","Rouleurs","Zigarrenroller" },
    { "Canners","Enlatadores","Conserveurs","Konservierer" },
    { "Candy Makers","Dulceros","Confiseurs","Zuckerbaecker" },
    { "Shopkeepers","Tenderos","Boutiquiers","Kraemer" },
    { "Rich People","Ricos","Riches","Reiche" },
    { "Drifters","Vagabundos","Vagabonds","Landstreicher" },
    { "Everything bought and sold in town this year","Todo lo que se compro y vendio en el pueblo este ano","Tout ce qui s'est achete et vendu en ville cette annee","Alles, was dieses Jahr im Ort gekauft und verkauft wurde" },
    { "Everything bought and sold in town this year. Loads, and $ a load","Todo lo que se compro y vendio en el pueblo este ano. Cargas, y $ por carga","Tout ce qui s'est achete et vendu en ville cette annee. Charges, et $ par charge","Alles, was dieses Jahr im Ort gekauft und verkauft wurde. Ladungen, und $ pro Ladung" },
    { "In loads, and $ a load. Shipped is what merchants from the city brought in (+) or bought up and took away","En cargas, y $ por carga. Enviado es lo que los comerciantes de la ciudad trajeron (+) o compraron y se llevaron","En charges, et $ par charge. Expedie, c'est ce que les marchands de la ville ont apporte (+) ou achete et emporte","In Ladungen, und $ pro Ladung. Verschifft ist, was Haendler aus der Stadt gebracht (+) oder aufgekauft und weggebracht haben" },
    { "Shipped is what merchants from the city brought in (+) or bought up and took away","Enviado es lo que los comerciantes de la ciudad trajeron (+) o compraron y se llevaron","Expedie, c'est ce que les marchands de la ville ont apporte (+) ou achete et emporte","Verschifft ist, was Haendler aus der Stadt gebracht (+) oder aufgekauft und weggebracht haben" },
    { "Every job in town and how it's doing","Cada oficio del pueblo y como le va","Chaque metier en ville et comment ca va","Jeder Beruf im Ort und wie es laeuft" },
    { "Every job in town. Population","Cada oficio del pueblo. Poblacion","Chaque metier en ville. Population","Jeder Beruf im Ort. Bevoelkerung" },
    { "Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford","Paga es lo que ganaron por cada $100 que les cuesta vivir. Gusto es cuantos lujos pudieron pagar","La paie, c'est ce qu'ils gagnent pour chaque $100 que la vie leur coute. Le plaisir, c'est combien de belles choses ils ont pu s'offrir","Lohn ist, was sie fuer jede $100 verdient haben, die das Leben kostet. Spass ist, wie viele schoene Dinge sie sich leisten konnten" },
    { "Busy is how hard the workshop ran. Workshops slow down when what they make sells for less than what it's made of","Ocupado es cuanto trabajo el taller. Los talleres frenan cuando lo que hacen vale menos que lo que cuesta hacerlo","Occupe, c'est combien l'atelier a tourne. Les ateliers ralentissent quand ce qu'ils font se vend moins cher que ce qu'il coute","Betrieb ist, wie viel die Werkstatt gearbeitet hat. Werkstaetten werden langsamer, wenn ihre Ware weniger bringt, als sie kostet" },
    { "Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford. Busy is how hard the workshop ran","Paga es lo que ganaron por cada $100 que les cuesta vivir. Gusto es cuantos lujos pudieron pagar. Ocupado es cuanto trabajo el taller","La paie, c'est ce qu'ils gagnent pour chaque $100 que la vie leur coute. Le plaisir, c'est combien de belles choses ils ont pu s'offrir. Occupe, c'est combien l'atelier a tourne","Lohn ist, was sie fuer jede $100 verdient haben, die das Leben kostet. Spass ist, wie viele schoene Dinge sie sich leisten konnten. Betrieb ist, wie viel die Werkstatt gearbeitet hat" },
    { "supply and demand","oferta y demanda","offre et demande","Angebot und Nachfrage" },
    { "supply and demand. Pick Curves again for the next good","oferta y demanda. Elige Curvas otra vez para el siguiente producto","offre et demande. Choisissez Courbes encore pour le produit suivant","Angebot und Nachfrage. Waehl Kurven nochmal fuer die naechste Ware" },
    { "The curves show up after the next harvest","Las curvas aparecen despues de la proxima cosecha","Les courbes apparaissent apres la prochaine recolte","Die Kurven kommen nach der naechsten Ernte" },
    { "loads","cargas","charges","Ladungen" },
    { "Supply","Oferta","Offre","Angebot" },
    { "Past years","Anos pasados","Annees passees","Fruehere Jahre" },
    { "Prices the town tried","Precios que probo el pueblo","Prix essayes par la ville","Preise, die der Ort probiert hat" },
    { "How the town found the price","Como el pueblo encontro el precio","Comment la ville a trouve le prix","Wie der Ort den Preis gefunden hat" },
    { "< Last Good","< Anterior","< Precedent","< Vorige Ware" },
    { "Next Good >","Siguiente >","Suivant >","Naechste Ware >" },
    { "Very inelastic demand, about 0.1. People buy about the same amount whatever it costs","Demanda muy inelastica, cerca de 0.1. La gente compra casi lo mismo cueste lo que cueste","Demande tres inelastique, environ 0.1. Les gens en achetent autant quel que soit le prix","Sehr unelastische Nachfrage, etwa 0.1. Die Leute kaufen etwa gleich viel, egal was es kostet" },
    { "Inelastic demand, about 0.25. People cut back a little when it gets pricey","Demanda inelastica, cerca de 0.25. La gente compra un poco menos cuando sube el precio","Demande inelastique, environ 0.25. Les gens en achetent un peu moins quand c'est cher","Unelastische Nachfrage, etwa 0.25. Die Leute kaufen etwas weniger, wenn es teuer wird" },
    { "Inelastic demand, about 0.5. People buy less when it's pricey and more when it's cheap","Demanda inelastica, cerca de 0.5. La gente compra menos cuando es caro y mas cuando es barato","Demande inelastique, environ 0.5. Les gens en achetent moins quand c'est cher et plus quand c'est bon marche","Unelastische Nachfrage, etwa 0.5. Die Leute kaufen weniger, wenn es teuer ist, und mehr, wenn es billig ist" },
    { "Unit elastic demand, about 1. People really cut back when it gets pricey","Demanda de elasticidad unitaria, cerca de 1. La gente compra mucho menos cuando sube el precio","Demande d'elasticite unitaire, environ 1. Les gens en achetent beaucoup moins quand c'est cher","Nachfrage mit Elastizitaet etwa 1. Die Leute kaufen viel weniger, wenn es teuer wird" },
    { "Elastic demand, about 1.5. People hardly buy any unless it's cheap","Demanda elastica, cerca de 1.5. La gente casi no compra si no es barato","Demande elastique, environ 1.5. Les gens n'en achetent presque pas sauf quand c'est bon marche","Elastische Nachfrage, etwa 1.5. Die Leute kaufen kaum etwas, ausser es ist billig" },
    { "Derived demand. Workshops buy it to make things, so demand depends on what those sell for","Demanda derivada. Los talleres lo compran para hacer cosas, asi que la demanda depende de lo que esas cosas valen","Demande derivee. Les ateliers l'achetent pour fabriquer des choses, donc la demande depend du prix de ces choses","Abgeleitete Nachfrage. Werkstaetten kaufen es, um Sachen zu machen, also haengt die Nachfrage davon ab, was die bringen" },
    { "People are going hungry. Some of them packed up and left","La gente pasa hambre. Algunos hicieron las maletas y se fueron","Les gens ont faim. Certains ont fait leurs valises et sont partis","Die Leute hungern. Manche haben gepackt und sind gegangen" },
    { "Some rich people went broke and had to go work at the general store","Algunos ricos se arruinaron y tuvieron que trabajar en la tienda","Des riches ont fait faillite et ont du aller travailler au magasin","Ein paar Reiche sind pleite und muessen jetzt im Laden arbeiten" },
    { "Inflation","Inflacion","Inflation","Inflation" },
    { "Interest","Interes","Interet","Zinsen" },
    { "Prices","Precios","Prix","Preise" },
    { "Ledger","Libro de cuentas","Grand livre","Hauptbuch" },
    { "Back to town","Volver al pueblo","Retour en ville","Zurueck in die Stadt" },
    { "The Phillips curve: prices and drifters","La curva de Phillips: precios y vagabundos","La courbe de Phillips : prix et vagabonds","Die Phillips-Kurve: Preise und Landstreicher" },
    { "Interest rates and the loan curves","Las tasas de interes y las curvas de prestamos","Les taux d'interet et les courbes des prets","Die Zinssaetze und die Kreditkurven" },
    { "Prices in town and back east","Precios en el pueblo y en el este","Prix en ville et dans l'Est","Preise in der Stadt und im Osten" },
    { "Where every cent came from and went","De donde vino y a donde fue cada centavo","D'ou vient et ou va chaque centime","Woher jeder Cent kam und wohin er ging" },
    { "Velocity","Velocidad","Vitesse","Umlaufgeschwindigkeit" },
    { "Spending","Gasto","Depenses","Ausgaben" },
    { "Output","Produccion","Production","Produktion" },
    { "Interest rate","Tasa de interes","Taux d'interet","Zinssatz" },
    { "Deposits pay","Los depositos pagan","Les depots rapportent","Einlagen bringen" },
    { "After inflation","Despues de la inflacion","Apres l'inflation","Nach der Inflation" },
    { "Everybody expects","Todos esperan","Tout le monde s'attend a","Alle erwarten" },
    { "next year","la proxima temporada","l'annee prochaine","naechstes Jahr" },
    { "MV = PQ","MV = PQ","MV = PQ","MV = PQ" },
    { "The Phillips curve, a row for every year","La curva de Phillips, una fila por cada temporada","La courbe de Phillips, une ligne par annee","Die Phillips-Kurve, eine Zeile fuer jedes Jahr" },
    { "Stagflation! Prices are going up and so is the number of drifters","Estanflacion! Los precios suben y tambien el numero de vagabundos","Stagflation ! Les prix montent et le nombre de vagabonds aussi","Stagflation! Die Preise steigen und die Zahl der Landstreicher auch" },
    { "Loans: what everybody would borrow and what the bank would lend at every rate","Prestamos: lo que todos pedirian y lo que el banco prestaria a cada tasa","Prets : ce que tout le monde emprunterait et ce que la banque preterait a chaque taux","Kredite: was alle leihen wuerden und was die Bank zu jedem Zinssatz verleihen wuerde" },
    { "Rate","Tasa","Taux","Zins" },
    { "Lent this year","Prestado esta temporada","Prete cette annee","Dieses Jahr verliehen" },
    { "Owed to the bank","Debido al banco","Du a la banque","Der Bank geschuldet" },
    { "Bank failures","Quiebras de bancos","Faillites de banques","Bankpleiten" },
    { "Prices is what the money in town can pay for: the money times how fast it gets spent, over how much the town makes. Every good's normal price goes up and down with it","Los precios son lo que el dinero del pueblo puede pagar: el dinero por lo rapido que se gasta, entre lo que hace el pueblo. El precio normal de cada cosa sube y baja con ellos","Les prix, c'est ce que l'argent de la ville peut payer : l'argent fois la vitesse a laquelle il est depense, divise par ce que la ville produit. Le prix normal de chaque bien monte et descend avec eux","Die Preise sind, was das Geld in der Stadt bezahlen kann: das Geld mal wie schnell es ausgegeben wird, geteilt durch das, was die Stadt herstellt. Der Normalpreis jeder Ware steigt und faellt mit ihnen" },
    { "Prices in town and back east, with 1800 as 1.00","Precios en el pueblo y en el este, con 1800 como 1.00","Prix en ville et dans l'Est, avec 1800 a 1.00","Preise in der Stadt und im Osten, mit 1800 als 1.00" },
    { "Back east","En el este","Dans l'Est","Im Osten" },
    { "Where every cent came from and went this year","De donde vino y a donde fue cada centavo esta temporada","D'ou vient et ou est alle chaque centime cette annee","Woher jeder Cent dieses Jahr kam und wohin er ging" },
    { "Money last year","Dinero la temporada pasada","Argent l'annee derniere","Geld letztes Jahr" },
    { "Money now","Dinero ahora","Argent maintenant","Geld jetzt" },
    { "MV = PQ, with the oldest year as 100","MV = PQ, con la temporada mas vieja como 100","MV = PQ, avec la plus ancienne annee a 100","MV = PQ, mit dem aeltesten Jahr als 100" },
    { "The Phillips curve: a dot for every year","La curva de Phillips: un punto por cada temporada","La courbe de Phillips : un point par annee","Die Phillips-Kurve: ein Punkt fuer jedes Jahr" },
    { "The dots show up after the first harvest","Los puntos aparecen despues de la primera cosecha","Les points apparaissent apres la premiere recolte","Die Punkte erscheinen nach der ersten Ernte" },
    { "Up the side is how much prices went up. Across is how much of the town was drifting","Hacia arriba es cuanto subieron los precios. De lado es cuanta gente del pueblo andaba sin trabajo","En hauteur, c'est de combien les prix ont monte. En largeur, c'est la part de la ville sans travail","Nach oben ist, wie stark die Preise stiegen. Zur Seite ist, wie viele in der Stadt ohne Arbeit waren" },
    { "When prices come in higher than people expected, pay can't keep up, so businesses hire more and drifters go down. When they come in lower, businesses let people go","Cuando los precios salen mas altos de lo esperado, los sueldos no alcanzan, asi que los negocios contratan mas y hay menos vagabundos. Cuando salen mas bajos, los negocios despiden gente","Quand les prix sont plus hauts que prevu, les salaires ne suivent pas, alors les commerces embauchent et il y a moins de vagabonds. Quand ils sont plus bas, les commerces renvoient des gens","Wenn die Preise hoeher ausfallen als erwartet, kommen die Loehne nicht hinterher, also stellen die Betriebe mehr ein und es gibt weniger Landstreicher. Fallen sie niedriger aus, entlassen die Betriebe Leute" },
    { "Loans: supply and demand at every interest rate","Prestamos: oferta y demanda a cada tasa de interes","Prets : offre et demande a chaque taux d'interet","Kredite: Angebot und Nachfrage bei jedem Zinssatz" },
    { "lent","prestado","prete","verliehen" },
    { "People borrow more when their job pays well and when the rate is low next to how fast prices are going up","La gente pide mas prestado cuando su oficio paga bien y cuando la tasa es baja al lado de lo rapido que suben los precios","Les gens empruntent plus quand leur metier paie bien et quand le taux est bas par rapport a la vitesse a laquelle les prix montent","Die Leute leihen mehr, wenn ihr Beruf gut bezahlt und wenn der Zins niedrig ist im Vergleich dazu, wie schnell die Preise steigen" },
    { "Prices in town and back east, with 1800 as 100","Precios en el pueblo y en el este, con 1800 como 100","Prix en ville et dans l'Est, avec 1800 a 100","Preise in der Stadt und im Osten, mit 1800 als 100" },
    { "Merchants come from back east. When prices here are higher, people buy from back east and money leaves town until prices come back down","Los comerciantes vienen del este. Cuando los precios aqui son mas altos, la gente compra en el este y el dinero se va del pueblo hasta que los precios bajan","Les marchands viennent de l'Est. Quand les prix ici sont plus hauts, les gens achetent dans l'Est et l'argent quitte la ville jusqu'a ce que les prix redescendent","Die Haendler kommen aus dem Osten. Wenn die Preise hier hoeher sind, kaufen die Leute im Osten und das Geld verlaesst die Stadt, bis die Preise wieder fallen" },
    { "The bank's own money","El dinero propio del banco","L'argent propre de la banque","Das eigene Geld der Bank" },
    { "A new loan is brand new money. Paying one back makes it go away. Money only comes into town or leaves it on these lines","Un prestamo nuevo es dinero nuevo. Pagarlo lo hace desaparecer. El dinero solo entra o sale del pueblo en estas lineas","Un nouveau pret, c'est de l'argent tout neuf. Le rembourser le fait disparaitre. L'argent n'entre en ville ou n'en sort que sur ces lignes","Ein neuer Kredit ist ganz neues Geld. Ihn zurueckzuzahlen laesst es verschwinden. Geld kommt nur auf diesen Zeilen in die Stadt oder verlaesst sie" },
    { "Bank","Banco","Banque","Bank" },
    { "Every number here comes from everybody in town buying, selling, borrowing and paying back","Cada numero aqui sale de todos en el pueblo comprando, vendiendo, pidiendo prestado y pagando","Chaque nombre ici vient de tout le monde en ville qui achete, vend, emprunte et rembourse","Jede Zahl hier kommt von allen in der Stadt, die kaufen, verkaufen, leihen und zurueckzahlen" },
    { "Sold to merchants","Vendido a comerciantes","Vendu aux marchands","An Haendler verkauft" },
    { "Bought from merchants","Comprado a comerciantes","Achete aux marchands","Von Haendlern gekauft" },
    { "Trade with back east","Comercio con el este","Commerce avec l'Est","Handel mit dem Osten" },
    { "Paid to you for crops","Pagado a ti por cosechas","Paye a vous pour les recoltes","An dich fuer Ernten bezahlt" },
    { "Paid by you","Pagado por ti","Paye par vous","Von dir bezahlt" },
    { "New loans","Prestamos nuevos","Nouveaux prets","Neue Kredite" },
    { "Loans paid back","Prestamos devueltos","Prets rembourses","Zurueckgezahlte Kredite" },
    { "Interest paid","Intereses pagados","Interets payes","Gezahlte Zinsen" },
    { "Interest on deposits","Intereses de depositos","Interets sur les depots","Zinsen auf Einlagen" },
    { "Bank dividends","Dividendos del banco","Dividendes de la banque","Bankdividenden" },
    { "Lost in bank failures","Perdido en quiebras de bancos","Perdu dans les faillites de banques","In Bankpleiten verloren" },
    { "Put into a new bank","Puesto en un banco nuevo","Mis dans une nouvelle banque","In eine neue Bank gesteckt" },
    { "Prices went up a lot this year. Pay is having a hard time keeping up","Los precios subieron mucho esta temporada. A los sueldos les cuesta seguirles el paso","Les prix ont beaucoup monte cette annee. Les salaires ont du mal a suivre","Die Preise sind dieses Jahr stark gestiegen. Die Loehne kommen kaum hinterher" },
    { "Prices fell a lot this year. Dollars buy more, but loans are harder to pay back","Los precios bajaron mucho esta temporada. Los dolares compran mas, pero los prestamos cuestan mas de pagar","Les prix ont beaucoup baisse cette annee. Les dollars achetent plus, mais les prets sont plus durs a rembourser","Die Preise sind dieses Jahr stark gefallen. Dollars kaufen mehr, aber Kredite sind schwerer zurueckzuzahlen" },
    { "Loans are going bad all over town. The bank is getting nervous","Los prestamos se estan perdiendo por todo el pueblo. El banco se esta poniendo nervioso","Les prets tournent mal dans toute la ville. La banque devient nerveuse","Ueberall in der Stadt platzen Kredite. Die Bank wird nervoes" },
    { "Bank interest","Intereses del banco","Interets bancaires","Bankzinsen" },
    { "Bank failure","Quiebra del banco","Faillite de la banque","Bankpleite" },
    { "Take the loan","Tomar el prestamo","Prendre le pret","Den Kredit nehmen" },
    { "Interest rates, inflation and where the town's money went","Tasas de interes, inflacion y a donde fue el dinero del pueblo","Taux d'interet, inflation et ou est passe l'argent de la ville","Zinssaetze, Inflation und wohin das Geld der Stadt ging" },
    { "Bank Panic","Panico Bancario","Panique Bancaire","Bankpanik" },
    { "Money Supply","Oferta de Dinero","Masse Monetaire","Geldmenge" },
    { "Money x velocity = prices x output","Dinero x velocidad = precios x produccion","Argent x vitesse = prix x production","Geld x Umlaufgeschwindigkeit = Preise x Produktion" },
    { "M0, M1, M2 and M3, and velocity","M0, M1, M2 y M3, y la velocidad","M0, M1, M2 et M3, et la vitesse","M0, M1, M2 und M3 und die Umlaufgeschwindigkeit" },
    { "got spent","se gasto","a ete depense","wurde ausgegeben" },
    { "times","veces","fois","Mal" },
    { "Coins in pockets","Monedas en los bolsillos","Pieces dans les poches","Muenzen in den Taschen" },
    { "checking","cuenta corriente","compte courant","Girokonto" },
    { "savings","ahorros","epargne","Ersparnisse" },
    { "certificates","certificados","certificats","Festgeld" },
    { "Coins in the vault","Monedas en la boveda","Pieces dans le coffre","Muenzen im Tresor" },
    { "M0 is all the coins, in pockets and in the bank's vault. M1 is coins in pockets and checking. M2 adds savings and M3 adds certificates. A loan puts new money in checking without new coins, so M3 is bigger than M0.","M0 son todas las monedas, en los bolsillos y en la boveda del banco. M1 son las monedas en los bolsillos y la cuenta corriente. M2 suma los ahorros y M3 los certificados. Un prestamo pone dinero nuevo en la cuenta corriente sin monedas nuevas, asi que M3 es mayor que M0.","M0, ce sont toutes les pieces, dans les poches et dans le coffre de la banque. M1, ce sont les pieces dans les poches et les comptes courants. M2 ajoute l'epargne et M3 les certificats. Un pret met de l'argent neuf sur un compte courant sans nouvelles pieces, donc M3 est plus grand que M0.","M0 sind alle Muenzen, in den Taschen und im Tresor der Bank. M1 sind die Muenzen in den Taschen und die Girokonten. M2 kommen die Ersparnisse dazu und M3 das Festgeld. Ein Kredit bringt neues Geld aufs Girokonto ohne neue Muenzen, also ist M3 groesser als M0." },
    { "M is the money there was when the year started, and V is how many times every dollar of it got spent. P is how much prices are next to 1800, and Q is what everything people bought would have cost in 1800. M x V and P x Q are both what everybody spent, so they always come out the same.","M es el dinero que habia al empezar la temporada, y V es cuantas veces se gasto cada dolar. P es como estan los precios comparados con 1800, y Q es lo que habria costado en 1800 todo lo que la gente compro. M x V y P x Q son lo que todos gastaron, asi que siempre dan lo mismo.","M est l'argent qu'il y avait au debut de l'annee, et V le nombre de fois que chaque dollar a ete depense. P, c'est le niveau des prix par rapport a 1800, et Q ce que tout ce que les gens ont achete aurait coute en 1800. M x V et P x Q sont tous les deux ce que tout le monde a depense, donc ils donnent toujours la meme chose.","M ist das Geld, das es am Anfang des Jahres gab, und V wie oft jeder Dollar davon ausgegeben wurde. P ist, wie hoch die Preise im Vergleich zu 1800 sind, und Q, was alles, was die Leute gekauft haben, 1800 gekostet haette. M x V und P x Q sind beide das, was alle ausgegeben haben, also kommt immer dasselbe heraus." },
    { "The money supply, a row for every year","La oferta de dinero, una fila por temporada","La masse monetaire, une ligne par annee","Die Geldmenge, eine Zeile fuer jedes Jahr" },
    { "MV = PQ: both boxes are what the town spent","MV = PQ: las dos cajas son lo que gasto el pueblo","MV = PQ : les deux boites sont ce que la ville a depense","MV = PQ: beide Kaesten sind das, was die Stadt ausgegeben hat" },
    { "The bank's first year isn't over yet.","La primera temporada del banco aun no termina.","La premiere annee de la banque n'est pas encore finie.","Das erste Jahr der Bank ist noch nicht vorbei." },
    { "M Money","M Dinero","M Argent","M Geld" },
    { "V Velocity","V Velocidad","V Vitesse","V Umlauf" },
    { "P Prices","P Precios","P Prix","P Preise" },
    { "Q Output","Q Produccion","Q Production","Q Produktion" },
    { "The money supply, and how fast it got spent","La oferta de dinero, y que tan rapido se gasto","La masse monetaire, et a quelle vitesse elle a ete depensee","Die Geldmenge und wie schnell sie ausgegeben wurde" },
    { "Velocity, on the right","Velocidad, a la derecha","Vitesse, a droite","Umlauf, rechts" },
    { "The bank foreclosed on","El banco embargo la","La banque a saisi la","Die Bank hat gepfaendet:" },
    { "and sold it for","y la vendio por","et l'a vendue pour","und sie verkauft fuer" },
    { "The bank wrote off","El banco perdono","La banque a efface","Die Bank hat abgeschrieben:" },
    { "of what you owed. Your last farm isn't worth more.","de lo que debias. Tu ultima granja no vale mas.","de ce que tu devais. Ta derniere ferme ne vaut pas plus.","von deinen Schulden. Deine letzte Farm ist nicht mehr wert." },
    { "Steel","Acero","Acier","Stahl" },
    { "Steelworkers","Obreros del acero","Ouvriers de l'acier","Stahlarbeiter" },
    { "The first Bessemer converter in the country fired up. Steel takes a lot less iron and coal to make now.","El primer convertidor Bessemer del pais se encendio. Ahora el acero necesita mucho menos hierro y carbon.","Le premier convertisseur Bessemer du pays s'est allume. L'acier demande beaucoup moins de fer et de charbon maintenant.","Der erste Bessemer-Konverter im Land wurde angefeuert. Stahl braucht jetzt viel weniger Eisen und Kohle." },
    { "cheap","barato","bon marche","billig" },
    { "regular","normal","ordinaire","normal" },
    { "the best","el mejor","le meilleur","das beste" },
    { "Bog iron","Hierro de pantano","Fer des marais","Raseneisen" },
    { "Pig iron","Arrabio","Fonte brute","Roheisen" },
    { "Swedish iron","Hierro sueco","Fer suedois","Schwedisches Eisen" },
    { "Blister steel","Acero de cementacion","Acier poule","Zementstahl" },
    { "Cast steel","Acero fundido","Acier coule","Gussstahl" },
    { "Crucible steel","Acero de crisol","Acier au creuset","Tiegelstahl" },
    { "Green pine","Pino verde","Pin vert","Gruenes Kiefernholz" },
    { "Seasoned ash","Fresno curado","Frene sec","Abgelagerte Esche" },
    { "Seasoned oak","Roble curado","Chene sec","Abgelagerte Eiche" },
    { "Slack coal","Carbon menudo","Poussier","Feinkohle" },
    { "Lump coal","Carbon en trozos","Charbon en morceaux","Stueckkohle" },
    { "Anthracite","Antracita","Anthracite","Anthrazit" },
    { "A maker's reputation goes toward how often its machines break. Machines made of cheap stuff break about 15% of years, regular stuff about 6% and the best stuff about 2%. A good reputation lets a maker charge more, and the rival farms buy more from makers with a good reputation and a low price.","La reputacion de un fabricante sigue a que tan seguido se rompen sus maquinas. Las de material barato se rompen cerca del 15% de las temporadas, las normales cerca del 6% y las mejores cerca del 2%. Una buena reputacion deja cobrar mas, y las granjas rivales compran mas a fabricantes con buena reputacion y precio bajo.","La reputation d'un fabricant suit la frequence a laquelle ses machines cassent. Celles en materiel bon marche cassent environ 15% des annees, les ordinaires environ 6% et les meilleures environ 2%. Une bonne reputation permet de demander plus, et les fermes rivales achetent plus aux fabricants qui ont une bonne reputation et un prix bas.","Der Ruf eines Herstellers richtet sich danach, wie oft seine Maschinen kaputtgehen. Die aus billigem Material gehen in etwa 15% der Jahre kaputt, normale in etwa 6% und die besten in etwa 2%. Ein guter Ruf erlaubt hoehere Preise, und die anderen Farmen kaufen mehr bei Herstellern mit gutem Ruf und niedrigem Preis." },
    { "work","trabajo","travail","Arbeit" },
    { "profit","ganancia","benefice","Gewinn" },
    { "Reputation","Reputacion","Reputation","Ruf" },
    { "materials","materiales","materiaux","Material" },
    { "breaks","se rompe","casse","geht kaputt in" },
    { "of years","de las temporadas","des annees","der Jahre" },
    { "went back to its usual materials.","volvio a sus materiales de siempre.","est revenu a ses materiaux habituels.","ist zu seinem ueblichen Material zurueck." },
    { "swore off cheap iron after its reputation hit rock bottom.","juro no usar hierro barato despues de tocar fondo en reputacion.","a jure de ne plus prendre de fer bon marche apres avoir touche le fond.","schwor dem billigen Eisen ab, nachdem sein Ruf ganz unten war." },
    { "started using cheap iron to keep its prices down.","empezo a usar hierro barato para no subir sus precios.","s'est mis au fer bon marche pour garder ses prix bas.","nimmt jetzt billiges Eisen, um die Preise niedrig zu halten." },
    { "started using regular materials so it could sell more.","empezo a usar materiales normales para vender mas.","s'est mis aux materiaux ordinaires pour vendre plus.","nimmt jetzt normales Material, um mehr zu verkaufen." },
    { "went back to its old ways. Cheap iron is cheaper.","volvio a sus viejas manas. El hierro barato es mas barato.","a repris ses vieilles habitudes. Le fer bon marche coute moins cher.","ist wieder beim Alten. Billiges Eisen ist billiger." },
    { "A whole batch of machines from","Todo un lote de maquinas de","Tout un lot de machines de","Eine ganze Ladung Maschinen von" },
    { "broke in the first frost.","se rompio con la primera helada.","a casse aux premieres gelees.","ging beim ersten Frost kaputt." },
    { "won a blue ribbon at the county fair.","gano el primer premio en la feria del condado.","a gagne le premier prix a la foire du comte.","hat auf dem Jahrmarkt den ersten Preis gewonnen." },
    { "Steel is a lot cheaper now, so the machines made of it are too.","El acero es mucho mas barato ahora, y las maquinas hechas con el tambien.","L'acier coute bien moins cher maintenant, et les machines en acier aussi.","Stahl ist jetzt viel billiger, und die Maschinen daraus auch." },
    { "Who should make the","Quien deberia hacer el","Qui devrait fabriquer le","Wer soll das hier bauen:" },
    { "broke","se rompieron","casse","kaputt" },
    { "Who makes the machines","Quien hace las maquinas","Qui fabrique les machines","Wer die Maschinen baut" },
    { "Who Makes the Machines","Quien Hace las Maquinas","Qui Fabrique les Machines","Wer Baut die Maschinen" },
    { "Every maker's reputation","La reputacion de cada fabricante","La reputation de chaque fabricant","Der Ruf jedes Herstellers" },
    { "Every maker's reputation and what they build with","La reputacion de cada fabricante y con que construye","La reputation de chaque fabricant et avec quoi il construit","Der Ruf jedes Herstellers und womit er baut" },
    { "Your","Tu","Ton","Dein" },
    { "from","de","de","von" },
    { "broke for good.","se rompio para siempre.","a casse pour de bon.","ist endgueltig kaputt." },
    { "How do you want to play?","Como quieres jugar?","Comment voulez-vous jouer?","Wie willst du spielen?" },
    { "Play","Jugar","Jouer","Spielen" },
    { "Just Watch","Solo Mirar","Juste Regarder","Nur Zuschauen" },
    { "You make every choice","Tu tomas cada decision","Vous faites chaque choix","Du triffst jede Entscheidung" },
    { "The farm runs itself. Hit Enter for the next year, or type end to skip to the end","La granja se maneja sola. Pulsa Enter para la siguiente temporada, o escribe end para saltar al final","La ferme tourne toute seule. Appuyez sur Entree pour l'annee suivante, ou tapez end pour aller a la fin","Die Farm laeuft von allein. Enter fuer das naechste Jahr, oder tippe end, um zum Ende zu springen" },
    { "In Just Watch the farm plants its best crops, buys a farm when it has plenty of money and says no to everything else. Every year goes into farmgame_data.csv either way.","En Solo Mirar la granja siembra sus mejores cultivos, compra una granja cuando tiene bastante dinero y dice que no a todo lo demas. Cada temporada se guarda en farmgame_data.csv de todos modos.","En Juste Regarder la ferme plante ses meilleures cultures, achete une ferme quand elle a assez d'argent et dit non a tout le reste. Chaque annee va dans farmgame_data.csv dans tous les cas.","Bei Nur Zuschauen pflanzt die Farm ihre besten Pflanzen, kauft eine Farm, wenn sie genug Geld hat, und sagt zu allem anderen nein. Jedes Jahr landet so oder so in farmgame_data.csv." },
    { "Skip to End","Al Final","Aller a Fin","Zum Ende" },
    { "Just watching. Continue or Enter is the next year. Skip to End, or typing end, plays to the end.","Solo mirando. Continuar o Enter es la siguiente temporada. Al Final, o escribir end, juega hasta el final.","Juste regarder. Continuer ou Entree passe a l'annee suivante. Aller a Fin, ou taper end, joue jusqu'a la fin.","Nur zuschauen. Weiter oder Enter ist das naechste Jahr. Zum Ende, oder end tippen, spielt bis zum Schluss." },
    { "Enter for the next year, end to skip to the end, menu for the main menu","Enter para la siguiente temporada, end para saltar al final, menu para el menu principal","Entree pour l'annee suivante, end pour aller a la fin, menu pour le menu principal","Enter fuer das naechste Jahr, end um zum Ende zu springen, menu fuer das Hauptmenu" },
    { "Plain","Comun","Ordinaire","Gewoehnlich" },
    { "Does things the way everybody does.","Hace las cosas como todos.","Fait les choses comme tout le monde.","Macht es wie alle anderen." },
    { "Greedy","Codicioso","Avide","Gierig" },
    { "Takes a big cut on everything.","Se queda con una buena tajada de todo.","Prend une grosse part sur tout.","Nimmt bei allem einen grossen Schnitt." },
    { "Stubborn","Terco","Tetu","Stur" },
    { "Never changes how it does things.","Nunca cambia su manera de hacer las cosas.","Ne change jamais sa facon de faire.","Aendert nie, wie es die Dinge macht." },
    { "Shifty","Tramposo","Louche","Zwielichtig" },
    { "Cuts corners the minute iron gets pricey.","Hace trampas en cuanto el hierro sube de precio.","Bacle le travail des que le fer devient cher.","Pfuscht, sobald Eisen teuer wird." },
    { "Proud","Orgulloso","Fier","Stolz" },
    { "Fusses over every bolt and loves a ribbon.","Se preocupa por cada tornillo y adora los premios.","S'occupe de chaque boulon et adore les rubans.","Kuemmert sich um jede Schraube und liebt Preise." },
    { "Easygoing","Tranquilo","Decontracte","Gelassen" },
    { "Charges a little less and doesn't sweat it.","Cobra un poco menos y no se preocupa.","Demande un peu moins et ne s'en fait pas.","Verlangt etwas weniger und macht sich keinen Stress." },
    { "makes all of it and","lo hace todo y","fait tout et","macht alles davon und" },
    { "holds some back to keep the price up","guarda una parte para mantener el precio alto","en garde une partie pour garder le prix haut","haelt etwas zurueck, damit der Preis oben bleibt" },
    { "holds back a little and stays out of trouble","guarda un poco y no se mete en lios","en garde un peu et evite les ennuis","haelt ein wenig zurueck und meidet Aerger" },
    { "has the governor in its pocket","tiene al gobernador en el bolsillo","a le gouverneur dans sa poche","hat den Gouverneur in der Tasche" },
    { "holds back all it can and makes everybody mad","guarda todo lo que puede y enoja a todos","en garde autant qu'il peut et enerve tout le monde","haelt so viel zurueck wie es kann und macht alle wuetend" },
    { "bought out all the other","compro a todos los demas","a rachete tous les autres","kaufte alle anderen auf:" },
    { "Now they set the price","Ahora ellos ponen el precio","Maintenant ils fixent le prix","Jetzt bestimmen sie den Preis" },
    { "People got fed up with","La gente se harto de","Les gens en ont eu assez de","Die Leute hatten genug von" },
    { "'s prices. The governor busted it up","y sus precios. El gobernador lo disolvio","et de ses prix. Le gouverneur l'a demantele","und seinen Preisen. Der Gouverneur hat es zerschlagen" },
    { "The governor busted up","El gobernador disolvio","Le gouverneur a demantele","Der Gouverneur zerschlug" },
    { "Prices should come back down","Los precios deberian bajar","Les prix devraient redescendre","Die Preise sollten wieder sinken" },
    { "Steady","Firme","Stable","Bestaendig" },
    { "Lends out most of what's in it, like banks do.","Presta casi todo lo que tiene, como hacen los bancos.","Prete la plupart de ce qu'elle a, comme les banques.","Verleiht das meiste, was sie hat, wie Banken das tun." },
    { "Careful","Prudente","Prudente","Vorsichtig" },
    { "Keeps a lot in the vault and lends out less.","Guarda mucho en la boveda y presta menos.","Garde beaucoup au coffre et prete moins.","Behaelt viel im Tresor und verleiht weniger." },
    { "Bold","Audaz","Audacieuse","Wagemutig" },
    { "Lends out almost everything it has.","Presta casi todo lo que tiene.","Prete presque tout ce qu'elle a.","Verleiht fast alles, was sie hat." },
    { "failed! People got back 65 cents for every dollar they had in it","quebro! La gente recupero 65 centavos por cada dolar que tenia","a fait faillite! Les gens ont recupere 65 cents par dollar","ist pleite! Die Leute bekamen 65 Cent fuer jeden Dollar zurueck" },
    { "opened up and took over its loans","abrio y se quedo con sus prestamos","a ouvert et a repris ses prets","hat eroeffnet und die Kredite uebernommen" },
    { NULL,NULL,NULL,NULL }
};

/* Pirate is mostly swapping words. Everything here is lower case */
struct pirate_word {
    const char* english;
    const char* pirate;
};

const struct pirate_word pirate_words[]={
    /* Begin comma spacing override so lots of words fit on a line */
    { "you","ye" }, { "your","yer" }, { "yours","yers" }, { "my","me" }, { "is","be" }, { "are","be" }, { "am","be" },
    { "the","th'" }, { "hello","ahoy" }, { "hi","ahoy" }, { "yes","aye" }, { "friend","matey" }, { "friends","mateys" },
    { "money","doubloons" }, { "dollars","doubloons" }, { "stop","avast" }, { "old","ol'" }, { "of","o'" }, { "for","fer" },
    { "and","an'" }, { "there","thar" }, { "town","port" }, { "buy","plunder" }, { "purchase","plunder" }, { "sell","hawk" },
    { "farmer","landlubber" }, { "farmers","landlubbers" }, { "game","voyage" }, { "save","stow" }, { "load","haul up" },
    { "quit","abandon ship" }, { "store","tradin' post" }, { "bandits","scallywags" }, { "thieves","scallywags" },
    { "rich","flush" }, { "great","grand" }, { "boy","lad" }, { "girl","lass" }, { "everybody","all hands" }, { "beer","grog" },
    { "sheriff","cap'n" }, { "mayor","cap'n" }, { "news","scuttlebutt" }, { "wow","shiver me timbers" },
    /* End comma spacing override */
    { NULL,NULL }
};

/* ─── little helpers ───────────────────────────────────────────── */

int is_letter(char c) { return (c>='a'&&c<='z')||(c>='A'&&c<='Z'); }
int is_upper(char c) { return c>='A'&&c<='Z'; }
char lower_char(char c) { return is_upper(c)?(char)(c+32):c; }
char upper_char(char c) { return (c>='a'&&c<='z')?(char)(c-32):c; }

int is_vowel(char c) {
    c=lower_char(c);
    return c=='a'||c=='e'||c=='i'||c=='o'||c=='u';
}

/* the spaces, newlines and punctuation around a phrase that the table leaves out */
int is_edge(char c) {
    return c==' '||c=='\n'||c=='\r'||c==':'||c=='$'||c=='-'||c=='+'||c=='.'||c==','||c=='!'||c=='?'||c=='~'||c=='*'||c=='='||c=='('||c==')';
}

/* adds a char to a translation if there's room. The last spot is saved for the '\0' */
void put_char(char* out,int* len,char c) {
    if (*len<TRLEN-1) { out[(*len)++]=c; }
}

void put_text(char* out,int* len,const char* text,int count) {
    int n;
    for (n=0;n<count;n++) { put_char(out,len,text[n]); }
}

int all_caps(const char* word,int word_len) {
    int n;
    for (n=0;n<word_len;n++) {
        if (!is_upper(word[n])) { return 0; }
    }
    return 1;
}

/* the phrase is exactly the first count chars of text */
int same_phrase(const char* phrase,const char* text,int count) {
    int n;
    for (n=0;n<count;n++) {
        if (phrase[n]!=text[n]) { return 0; } /* this also catches the phrase being too short, since text has no '\0' in it here */
    }
    return phrase[count]=='\0';
}

/* the same word, not caring about capital letters. lower_word is already all lower case */
int same_word(const char* lower_word,const char* word,int word_len) {
    int n;
    for (n=0;n<word_len;n++) {
        if (lower_word[n]!=lower_char(word[n])) { return 0; }
    }
    return lower_word[word_len]=='\0';
}

/* ─── Pig Latin and Pirate ─────────────────────────────────────── */

/* Farm -> Armfay, Quit -> Itquay, apple -> appleway.
One letter words, ALL CAPS signs, and words already ending in ay stay the same, so doing it twice doesn't change anything */
void pig_latin_word(const char* word,int word_len,char* out,int* len) {
    int split=0;
    if (word_len<2||all_caps(word,word_len)||(lower_char(word[word_len-2])=='a'&&lower_char(word[word_len-1])=='y')) {
        put_text(out,len,word,word_len);
        return;
    }
    while (split<word_len&&!is_vowel(word[split])&&!(split>0&&lower_char(word[split])=='y')) {
        if (lower_char(word[split])=='q'&&split+1<word_len&&lower_char(word[split+1])=='u') { split++; } /* qu sticks together */
        split++;
    }
    if (split==0) { put_text(out,len,word,word_len);put_text(out,len,"way",3);return; }
    if (split>=word_len) { put_text(out,len,word,word_len);put_text(out,len,"ay",2);return; }
    put_char(out,len,is_upper(word[0])?upper_char(word[split]):word[split]);
    put_text(out,len,word+split+1,word_len-split-1);
    put_char(out,len,is_upper(word[0])?lower_char(word[0]):word[0]);
    put_text(out,len,word+1,split-1);
    put_text(out,len,"ay",2);
}

/* swaps words from the pirate_words list and drops the g off of words ending in ing */
void pirate_word(const char* word,int word_len,char* out,int* len) {
    const char *swap;
    int n;
    if (word_len<2||all_caps(word,word_len)) { put_text(out,len,word,word_len);return; }
    for (n=0;pirate_words[n].english!=NULL;n++) {
        if (same_word(pirate_words[n].english,word,word_len)) {
            swap=pirate_words[n].pirate;
            put_char(out,len,is_upper(word[0])?upper_char(swap[0]):swap[0]);
            put_text(out,len,swap+1,(int)my_strlen(swap)-1);
            return;
        }
    }
    if (word_len>4&&word[word_len-3]=='i'&&word[word_len-2]=='n'&&word[word_len-1]=='g') {
        put_text(out,len,word,word_len-1);put_char(out,len,'\'');
        return;
    }
    put_text(out,len,word,word_len);
}

/* runs every word through change_word. Numbers, spaces and everything else that isn't a letter stays where it was */
void change_words(const char* text,char* out,void(*change_word)(const char*,int,char*,int*)) {
    int len=0,word_len;
    while (*text) {
        if (is_letter(*text)) {
            for (word_len=0;is_letter(text[word_len]);word_len++) { }
            change_word(text,word_len,out,&len);
            text+=word_len;
        } else {
            put_char(out,&len,*text++);
        }
    }
    out[len]='\0';
}

/* ─── translating ──────────────────────────────────────────────── */

/* Gives back text in the current language. Use it right away: it might be one of the TRBUFFERS buffers that get reused */
const char* tr(const char* text) {
    static char buffers[TRBUFFERS][TRLEN];
    static int next_buffer=0;
    char *out;
    int start=0,end,len,n,out_len=0;
    const char *translated;

    if (language==LANGENGLISH||text==NULL) { return text; }
    len=(int)my_strlen(text);
    if (len>=TRLEN/2) { return text; } /* too long to be sure the translation fits */
    out=buffers[next_buffer];
    next_buffer=(next_buffer+1)%TRBUFFERS;
    if (language==LANGPIGLATIN) { change_words(text,out,pig_latin_word);return out; }
    if (language==LANGPIRATE) { change_words(text,out,pirate_word);return out; }

    while (start<len&&is_edge(text[start])) { start++; }
    end=len;
    while (end>start&&is_edge(text[end-1])) { end--; }
    if (end==start) { return text; } /* nothing but spaces and dots */
    for (n=0;phrases[n].english!=NULL;n++) {
        if (same_phrase(phrases[n].english,text+start,end-start)) {
            translated=(language==LANGSPANISH)?phrases[n].spanish:(language==LANGFRENCH)?phrases[n].french:phrases[n].german;
            put_text(out,&out_len,text,start);
            put_text(out,&out_len,translated,(int)my_strlen(translated));
            put_text(out,&out_len,text+end,len-end);
            out[out_len]='\0';
            return out;
        }
    }
    return text;
}

/* print_text, but in the current language */
int say(const char* text) {
    return print_text(tr(text));
}

#endif
