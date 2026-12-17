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
    { "The first Bessemer converter fired up. Steel takes a lot less iron and coal to make now.","Se encendio el primer convertidor Bessemer. El acero necesita mucho menos hierro y carbon.","Le premier convertisseur Bessemer s'allume. L'acier demande bien moins de fer et de charbon.","Der erste Bessemer-Konverter laeuft. Stahl braucht jetzt viel weniger Eisen und Kohle." },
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
    { "People got fed up with","La gente se harto de","Les gens en ont eu assez de","Alle hatten genug von" },
    { "'s prices. The governor busted it up"," y sus precios. El gobernador lo disolvio"," et de ses prix. Le gouverneur l'a demantele"," und seinen Preisen. Der Gouverneur zerschlug es" },
    { "The governor busted up","El gobernador disolvio","Le gouverneur a demantele","Der Gouverneur zerschlug" },
    { "Prices should come back down","Los precios deberian bajar","Les prix devraient redescendre","Die Preise sollten wieder sinken" },
    { "Steady","Firme","Stable","Bestaendig" },
    { "Lends out most of what's in it, like banks do.","Presta casi todo lo que tiene, como hacen los bancos.","Prete la plupart de ce qu'elle a, comme les banques.","Verleiht das meiste, was sie hat, wie Banken das tun." },
    { "Careful","Prudente","Prudente","Vorsichtig" },
    { "Keeps a lot in the vault and lends out less.","Guarda mucho en la boveda y presta menos.","Garde beaucoup au coffre et prete moins.","Behaelt viel im Tresor und verleiht weniger." },
    { "Bold","Audaz","Audacieuse","Wagemutig" },
    { "Lends out almost everything it has.","Presta casi todo lo que tiene.","Prete presque tout ce qu'elle a.","Verleiht fast alles, was sie hat." },
    { "failed! People got back 65 cents for every dollar they had in it","quebro! La gente recupero 65 centavos por cada dolar que tenia","a fait faillite! Les gens ont recupere 65 cents par dollar","ist pleite! Die Leute bekamen 65 Cent fuer jeden Dollar zurueck" },
    { "opened up and took over its loans. It's","abrio y se quedo con sus prestamos. Es","a ouvert et a repris ses prets. Elle est","hat eroeffnet und die Kredite uebernommen. Sie ist" },
    { "New Hampshire","Nuevo Hampshire","New Hampshire","New Hampshire" },
    { "North Dakota","Dakota del Norte","Dakota du Nord","North Dakota" },
    { "South Dakota","Dakota del Sur","Dakota du Sud","South Dakota" },
    { "New York","Nueva York","New York","New York" },
    { "Pennsylvania","Pensilvania","Pennsylvanie","Pennsylvania" },
    { "New Jersey","Nueva Jersey","New Jersey","New Jersey" },
    { "California","California","Californie","Kalifornien" },
    { "Missouri","Misuri","Missouri","Missouri" },
    { "West Virginia","Virginia Occidental","Virginie-Occidentale","West Virginia" },
    { "Virginia","Virginia","Virginie","Virginia" },
    { "New Mexico","Nuevo Mexico","Nouveau-Mexique","New Mexico" },
    { "North Carolina","Carolina del Norte","Caroline du Nord","North Carolina" },
    { "South Carolina","Carolina del Sur","Caroline du Sud","South Carolina" },
    { "Louisiana","Luisiana","Louisiane","Louisiana" },
    { "Mississippi","Misisipi","Mississippi","Mississippi" },
    { "Georgia","Georgia","Georgie","Georgia" },
    { "Florida","Florida","Floride","Florida" },
    { "United States","Estados Unidos","Etats-Unis","Vereinigte Staaten" },
    { "France","Francia","France","Frankreich" },
    { "Spain","Espana","Espagne","Spanien" },
    { "Mexico","Mexico","Mexique","Mexiko" },
    { "Oregon Country","Pais de Oregon","Pays de l'Oregon","Oregon-Gebiet" },
    { "Britain","Gran Bretana","Grande-Bretagne","Grossbritannien" },
    { "Texas Republic","Republica de Texas","Republique du Texas","Republik Texas" },
    { "Confederate States","Estados Confederados","Etats confederes","Konfoederierte Staaten" },
    { "New England","Nueva Inglaterra","Nouvelle-Angleterre","Neuengland" },
    { "Pacific Republic","Republica del Pacifico","Republique du Pacifique","Pazifische Republik" },
    { "California Republic","Republica de California","Republique de Californie","Republik Kalifornien" },
    { "Barbary War","Guerra de Berberia","Guerre de Barbarie","Barbareskenkrieg" },
    { "Pirates from the Barbary Coast keep grabbing American ships, so the Navy sailed off to fight them.","Los piratas de Berberia siguen capturando barcos americanos, asi que la Marina zarpo a pelear con ellos.","Les pirates barbaresques capturent sans cesse des navires americains, alors la Marine est partie les combattre.","Piraten von der Barbareskenkueste kapern dauernd amerikanische Schiffe, also segelte die Marine los." },
    { "The Barbary War is over. The pirates leave American ships alone now.","Se acabo la Guerra de Berberia. Los piratas ya dejan en paz a los barcos americanos.","La Guerre de Barbarie est finie. Les pirates laissent les navires americains tranquilles.","Der Barbareskenkrieg ist vorbei. Die Piraten lassen amerikanische Schiffe jetzt in Ruhe." },
    { "The Barbary War is over. The US pays the pirates to leave its ships alone.","Se acabo la Guerra de Berberia. EE. UU. les paga a los piratas para que dejen sus barcos.","La Guerre de Barbarie est finie. Les Etats-Unis paient les pirates pour qu'ils laissent leurs navires.","Der Barbareskenkrieg ist vorbei. Die USA zahlen den Piraten, damit sie ihre Schiffe in Ruhe lassen." },
    { "War of 1812","Guerra de 1812","Guerre de 1812","Krieg von 1812" },
    { "The US declared war on Britain over sailors and trade. Prices back east are going up, the army needs food, and taxes went up.","EE. UU. le declaro la guerra a Gran Bretana por los marineros y el comercio. Los precios del este suben, el ejercito necesita comida y subieron los impuestos.","Les Etats-Unis ont declare la guerre a la Grande-Bretagne pour les marins et le commerce. Les prix de l'Est montent, l'armee a besoin de vivres et les impots ont augmente.","Die USA erklaerten Grossbritannien den Krieg wegen Seeleuten und Handel. Die Preise im Osten steigen, die Armee braucht Essen und die Steuern stiegen." },
    { "Wabash War","Guerra del Wabash","Guerre du Wabash","Wabash-Krieg" },
    { "A league of Shawnee and other nations is fighting to stop settlers from taking more land along the Wabash. The Army marched on them.","Una liga de shawnee y otras naciones lucha para que los colonos no tomen mas tierra junto al Wabash. El Ejercito marcho contra ellos.","Une ligue de Shawnees et d'autres nations se bat pour empecher les colons de prendre plus de terres le long du Wabash. L'Armee a marche contre eux.","Ein Bund der Shawnee und anderer Nationen kaempft dagegen, dass Siedler mehr Land am Wabash nehmen. Die Armee marschierte gegen sie." },
    { "The league broke up after the Army burned its town. Settlers are moving into Indiana and Illinois.","La liga se deshizo cuando el Ejercito quemo su pueblo. Los colonos se mudan a Indiana e Illinois.","La ligue s'est dispersee apres que l'Armee a brule sa ville. Les colons s'installent en Indiana et en Illinois.","Der Bund zerfiel, nachdem die Armee seine Stadt niederbrannte. Siedler ziehen nach Indiana und Illinois." },
    { "The league held the Army off. Settlers are staying out of Indiana and Illinois for now.","La liga detuvo al Ejercito. Por ahora los colonos no entran en Indiana ni en Illinois.","La ligue a tenu l'Armee a distance. Les colons restent hors de l'Indiana et de l'Illinois pour l'instant.","Der Bund hielt die Armee auf. Siedler bleiben vorerst aus Indiana und Illinois heraus." },
    { "Creek War","Guerra Creek","Guerre creek","Creek-Krieg" },
    { "War broke out between the Army and the Creek, who are fighting to keep their land in Alabama.","Estallo la guerra entre el Ejercito y los creek, que luchan por quedarse con su tierra en Alabama.","La guerre a eclate entre l'Armee et les Creeks, qui se battent pour garder leurs terres en Alabama.","Zwischen der Armee und den Creek brach Krieg aus. Die Creek kaempfen um ihr Land in Alabama." },
    { "The Creek lost and had to give up most of their land in Alabama.","Los creek perdieron y tuvieron que entregar casi toda su tierra en Alabama.","Les Creeks ont perdu et ont du ceder presque toutes leurs terres en Alabama.","Die Creek verloren und mussten fast ihr ganzes Land in Alabama abgeben." },
    { "The Creek made the Army sign a treaty. Alabama stays their land for now.","Los creek obligaron al Ejercito a firmar un tratado. Alabama sigue siendo su tierra por ahora.","Les Creeks ont force l'Armee a signer un traite. L'Alabama reste leur terre pour l'instant.","Die Creek zwangen die Armee zu einem Vertrag. Alabama bleibt vorerst ihr Land." },
    { "First Seminole War","Primera Guerra Seminola","Premiere Guerre seminole","Erster Seminolenkrieg" },
    { "The Army crossed into Florida to fight the Seminole and the people who escaped slavery to live with them.","El Ejercito entro en Florida para pelear contra los seminolas y la gente que escapo de la esclavitud para vivir con ellos.","L'Armee est entree en Floride pour combattre les Seminoles et les gens qui ont fui l'esclavage pour vivre avec eux.","Die Armee zog nach Florida, um gegen die Seminolen zu kaempfen und gegen die Menschen, die vor der Sklaverei zu ihnen geflohen waren." },
    { "The Seminole were pushed deep into Florida. Spain can't hold on to Florida much longer.","Los seminolas fueron empujados al fondo de Florida. Espana no podra quedarse con Florida mucho mas.","Les Seminoles ont ete repousses au fond de la Floride. L'Espagne ne pourra plus garder la Floride longtemps.","Die Seminolen wurden tief nach Florida gedraengt. Spanien kann Florida nicht mehr lange halten." },
    { "The Army pulled back out of Florida.","El Ejercito se retiro de Florida.","L'Armee s'est retiree de Floride.","Die Armee zog sich aus Florida zurueck." },
    { "Florida War","Guerra de Florida","Guerre de Floride","Florida-Krieg" },
    { "Spain won't sell Florida, so the US went to war with Spain over it.","Espana no quiere vender Florida, asi que EE. UU. le declaro la guerra por ella.","L'Espagne refuse de vendre la Floride, alors les Etats-Unis lui ont fait la guerre.","Spanien will Florida nicht verkaufen, also zogen die USA deswegen gegen Spanien in den Krieg." },
    { "Spain lost and gave up Florida.","Espana perdio y entrego Florida.","L'Espagne a perdu et a cede la Floride.","Spanien verlor und gab Florida ab." },
    { "Spain kept Florida.","Espana se quedo con Florida.","L'Espagne a garde la Floride.","Spanien behielt Florida." },
    { "Sauk and Meskwaki War","Guerra Sauk y Meskwaki","Guerre sauk et meskwaki","Sauk-und-Meskwaki-Krieg" },
    { "The Sauk and Meskwaki came back across the Mississippi to farm their old land in Illinois. The Army went after them.","Los sauk y los meskwaki volvieron a cruzar el Misisipi para cultivar su vieja tierra en Illinois. El Ejercito fue tras ellos.","Les Sauks et les Meskwakis ont retraverse le Mississippi pour cultiver leurs anciennes terres en Illinois. L'Armee les a poursuivis.","Die Sauk und Meskwaki kamen ueber den Mississippi zurueck, um ihr altes Land in Illinois zu bestellen. Die Armee jagte sie." },
    { "The Sauk and Meskwaki were beaten and had to give up their land in Iowa too.","Los sauk y los meskwaki fueron vencidos y tambien tuvieron que entregar su tierra en Iowa.","Les Sauks et les Meskwakis ont ete battus et ont du ceder aussi leurs terres en Iowa.","Die Sauk und Meskwaki wurden geschlagen und mussten auch ihr Land in Iowa abgeben." },
    { "The Sauk and Meskwaki got a treaty that lets them stay.","Los sauk y los meskwaki consiguieron un tratado que les deja quedarse.","Les Sauks et les Meskwakis ont obtenu un traite qui leur permet de rester.","Die Sauk und Meskwaki bekamen einen Vertrag, der sie bleiben laesst." },
    { "Second Seminole War","Segunda Guerra Seminola","Deuxieme Guerre seminole","Zweiter Seminolenkrieg" },
    { "The Army is trying to force the Seminole out of Florida. They're fighting back from the swamps.","El Ejercito intenta echar a los seminolas de Florida. Ellos se defienden desde los pantanos.","L'Armee essaie de chasser les Seminoles de Floride. Ils se defendent depuis les marais.","Die Armee will die Seminolen aus Florida vertreiben. Sie wehren sich aus den Suempfen." },
    { "Most of the Seminole were forced west. A few hid deep in the swamps and never left.","La mayoria de los seminolas fueron obligados a ir al oeste. Unos pocos se escondieron en los pantanos y nunca se fueron.","La plupart des Seminoles ont ete chasses vers l'ouest. Quelques-uns se sont caches au fond des marais et ne sont jamais partis.","Die meisten Seminolen wurden nach Westen vertrieben. Ein paar versteckten sich tief in den Suempfen und gingen nie." },
    { "The Army gave up. The Seminole keep southern Florida.","El Ejercito se rindio. Los seminolas se quedan con el sur de Florida.","L'Armee a abandonne. Les Seminoles gardent le sud de la Floride.","Die Armee gab auf. Die Seminolen behalten Suedflorida." },
    { "French Debt War","Guerra de la Deuda Francesa","Guerre de dette francaise","Franzosen-Schuldenkrieg" },
    { "France won't pay what it owes for American ships it grabbed years ago. The two navies are squaring off.","Francia no quiere pagar lo que debe por barcos americanos que capturo hace anos. Las dos marinas se enfrentan.","La France refuse de payer ce qu'elle doit pour des navires americains saisis il y a des annees. Les deux marines s'affrontent.","Frankreich zahlt nicht fuer amerikanische Schiffe, die es vor Jahren gekapert hat. Die beiden Flotten stehen sich gegenueber." },
    { "France paid up.","Francia pago.","La France a paye.","Frankreich hat gezahlt." },
    { "The US let France off the hook.","EE. UU. le perdono la deuda a Francia.","Les Etats-Unis ont laisse filer la France.","Die USA liessen Frankreich davonkommen." },
    { "War over Maine","Guerra por Maine","Guerre du Maine","Krieg um Maine" },
    { "Lumberjacks from Maine and New Brunswick started a fight over the border, and now the US and Britain are at war.","Los lenadores de Maine y Nuevo Brunswick empezaron una pelea por la frontera, y ahora EE. UU. y Gran Bretana estan en guerra.","Des bucherons du Maine et du Nouveau-Brunswick se sont battus pour la frontiere, et maintenant les Etats-Unis et la Grande-Bretagne sont en guerre.","Holzfaeller aus Maine und New Brunswick stritten um die Grenze, und jetzt sind die USA und Grossbritannien im Krieg." },
    { "Britain gave up the woods in northern Maine.","Gran Bretana cedio los bosques del norte de Maine.","La Grande-Bretagne a cede les forets du nord du Maine.","Grossbritannien gab die Waelder im Norden von Maine auf." },
    { "Britain kept the woods in northern Maine.","Gran Bretana se quedo con los bosques del norte de Maine.","La Grande-Bretagne a garde les forets du nord du Maine.","Grossbritannien behielt die Waelder im Norden von Maine." },
    { "Oregon War","Guerra de Oregon","Guerre de l'Oregon","Oregon-Krieg" },
    { "The US and Britain both want Oregon and neither will budge. It's war.","EE. UU. y Gran Bretana quieren Oregon y ninguno cede. Es la guerra.","Les Etats-Unis et la Grande-Bretagne veulent l'Oregon et aucun ne cede. C'est la guerre.","Die USA und Grossbritannien wollen beide Oregon, und keiner gibt nach. Es ist Krieg." },
    { "Britain gave up Oregon.","Gran Bretana cedio Oregon.","La Grande-Bretagne a cede l'Oregon.","Grossbritannien gab Oregon auf." },
    { "Britain kept Washington and Idaho. Oregon stays American.","Gran Bretana se quedo con Washington e Idaho. Oregon sigue siendo americano.","La Grande-Bretagne a garde Washington et l'Idaho. L'Oregon reste americain.","Grossbritannien behielt Washington und Idaho. Oregon bleibt amerikanisch." },
    { "Mexican War","Guerra con Mexico","Guerre du Mexique","Mexikanischer Krieg" },
    { "The US and Mexico are at war over Texas and the land west of it. The army needs food and taxes went up.","EE. UU. y Mexico estan en guerra por Texas y la tierra al oeste. El ejercito necesita comida y subieron los impuestos.","Les Etats-Unis et le Mexique sont en guerre pour le Texas et les terres a l'ouest. L'armee a besoin de vivres et les impots ont augmente.","Die USA und Mexiko fuehren Krieg um Texas und das Land westlich davon. Die Armee braucht Essen und die Steuern stiegen." },
    { "Mexico lost. California, Nevada, Utah, Arizona and New Mexico belong to the US now.","Mexico perdio. California, Nevada, Utah, Arizona y Nuevo Mexico son de EE. UU. ahora.","Le Mexique a perdu. La Californie, le Nevada, l'Utah, l'Arizona et le Nouveau-Mexique sont americains maintenant.","Mexiko verlor. Kalifornien, Nevada, Utah, Arizona und New Mexico gehoeren jetzt den USA." },
    { "The war ended in a draw. Mexico kept everything west of Texas.","La guerra termino en empate. Mexico se quedo con todo al oeste de Texas.","La guerre s'est terminee sans vainqueur. Le Mexique a garde tout ce qui est a l'ouest du Texas.","Der Krieg endete unentschieden. Mexiko behielt alles westlich von Texas." },
    { "Utah War","Guerra de Utah","Guerre de l'Utah","Utah-Krieg" },
    { "The Army marched on Utah to put in a new governor. The settlers there got ready to fight.","El Ejercito marcho sobre Utah para poner un nuevo gobernador. Los colonos de alli se prepararon para pelear.","L'Armee a marche sur l'Utah pour installer un nouveau gouverneur. Les colons se sont prepares a se battre.","Die Armee marschierte nach Utah, um einen neuen Gouverneur einzusetzen. Die Siedler dort machten sich kampfbereit." },
    { "The Utah War is over. Nobody fought a big battle.","Se acabo la Guerra de Utah. Nadie libro una gran batalla.","La Guerre de l'Utah est finie. Il n'y a pas eu de grande bataille.","Der Utah-Krieg ist vorbei. Es gab keine grosse Schlacht." },
    { "Civil War","Guerra Civil","Guerre de Secession","Buergerkrieg" },
    { "Dakota War","Guerra Dakota","Guerre des Dakotas","Dakota-Krieg" },
    { "The Dakota in Minnesota are starving because the government didn't pay what their treaty promised. War broke out.","Los dakota de Minnesota pasan hambre porque el gobierno no pago lo que prometia su tratado. Estallo la guerra.","Les Dakotas du Minnesota meurent de faim car le gouvernement n'a pas paye ce que leur traite promettait. La guerre a eclate.","Die Dakota in Minnesota hungern, weil die Regierung nicht zahlte, was ihr Vertrag versprach. Es brach Krieg aus." },
    { "The Dakota were beaten and forced out of Minnesota.","Los dakota fueron vencidos y expulsados de Minnesota.","Les Dakotas ont ete battus et chasses du Minnesota.","Die Dakota wurden geschlagen und aus Minnesota vertrieben." },
    { "The Dakota got a new treaty and the food they were promised.","Los dakota consiguieron un nuevo tratado y la comida que les prometieron.","Les Dakotas ont obtenu un nouveau traite et les vivres promis.","Die Dakota bekamen einen neuen Vertrag und das versprochene Essen." },
    { "Colorado War","Guerra de Colorado","Guerre du Colorado","Colorado-Krieg" },
    { "Settlers and the Army are fighting the Cheyenne and Arapaho in Colorado.","Los colonos y el Ejercito pelean contra los cheyenne y los arapaho en Colorado.","Les colons et l'Armee combattent les Cheyennes et les Arapahos au Colorado.","Siedler und Armee kaempfen in Colorado gegen die Cheyenne und Arapaho." },
    { "The Cheyenne and Arapaho were forced out of Colorado.","Los cheyenne y los arapaho fueron expulsados de Colorado.","Les Cheyennes et les Arapahos ont ete chasses du Colorado.","Die Cheyenne und Arapaho wurden aus Colorado vertrieben." },
    { "The Cheyenne and Arapaho got a treaty that keeps part of Colorado theirs.","Los cheyenne y los arapaho consiguieron un tratado que les deja parte de Colorado.","Les Cheyennes et les Arapahos ont obtenu un traite qui leur laisse une partie du Colorado.","Die Cheyenne und Arapaho bekamen einen Vertrag, der ihnen einen Teil Colorados laesst." },
    { "Powder River War","Guerra del Powder River","Guerre de la Powder River","Powder-River-Krieg" },
    { "The Lakota, Cheyenne and Arapaho are fighting to stop a road and forts going through their hunting grounds.","Los lakota, cheyenne y arapaho luchan para frenar un camino y unos fuertes en sus tierras de caza.","Les Lakotas, Cheyennes et Arapahos se battent contre une route et des forts sur leurs terres de chasse.","Die Lakota, Cheyenne und Arapaho kaempfen gegen eine Strasse und Forts durch ihre Jagdgebiete." },
    { "The Army beat the Lakota and kept its forts.","El Ejercito vencio a los lakota y conservo sus fuertes.","L'Armee a battu les Lakotas et a garde ses forts.","Die Armee besiegte die Lakota und behielt ihre Forts." },
    { "The Lakota won. The Army gave up its forts and signed a treaty.","Los lakota ganaron. El Ejercito dejo sus fuertes y firmo un tratado.","Les Lakotas ont gagne. L'Armee a abandonne ses forts et signe un traite.","Die Lakota gewannen. Die Armee gab ihre Forts auf und unterschrieb einen Vertrag." },
    { "Great Sioux War","Gran Guerra Sioux","Grande Guerre sioux","Grosser Sioux-Krieg" },
    { "Gold was found in the Black Hills, and miners poured onto Lakota land. The Lakota and Cheyenne are fighting the Army.","Encontraron oro en las Colinas Negras y los mineros invadieron la tierra lakota. Los lakota y los cheyenne pelean contra el Ejercito.","On a trouve de l'or dans les Black Hills et les mineurs ont envahi les terres lakotas. Les Lakotas et les Cheyennes combattent l'Armee.","In den Black Hills wurde Gold gefunden, und Bergleute stroemten auf Lakota-Land. Die Lakota und Cheyenne kaempfen gegen die Armee." },
    { "The Lakota were forced onto reservations and lost the Black Hills.","Los lakota fueron obligados a ir a reservas y perdieron las Colinas Negras.","Les Lakotas ont ete forces dans des reserves et ont perdu les Black Hills.","Die Lakota wurden in Reservate gezwungen und verloren die Black Hills." },
    { "The Lakota kept the Black Hills for now.","Los lakota conservan las Colinas Negras por ahora.","Les Lakotas gardent les Black Hills pour l'instant.","Die Lakota behalten die Black Hills vorerst." },
    { "Nez Perce War","Guerra Nez Perce","Guerre des Nez-Perces","Nez-Perce-Krieg" },
    { "The Army tried to force the Nez Perce onto a small reservation. They fought and fled toward Canada.","El Ejercito quiso meter a los nez perce en una reserva pequena. Pelearon y huyeron hacia Canada.","L'Armee a voulu forcer les Nez-Perces dans une petite reserve. Ils se sont battus et ont fui vers le Canada.","Die Armee wollte die Nez Perce in ein kleines Reservat zwingen. Sie kaempften und flohen Richtung Kanada." },
    { "The Nez Perce were caught just short of Canada and sent far from their land.","Los nez perce fueron atrapados cerca de Canada y enviados lejos de su tierra.","Les Nez-Perces ont ete rattrapes tout pres du Canada et envoyes loin de leurs terres.","Die Nez Perce wurden kurz vor Kanada gefasst und weit weg von ihrem Land geschickt." },
    { "The Nez Perce made it to Canada.","Los nez perce llegaron a Canada.","Les Nez-Perces ont atteint le Canada.","Die Nez Perce schafften es nach Kanada." },
    { "Apache Wars","Guerras Apaches","Guerres apaches","Apachenkriege" },
    { "The Apache are fighting the Army and settlers across Arizona and New Mexico.","Los apaches pelean contra el Ejercito y los colonos en Arizona y Nuevo Mexico.","Les Apaches combattent l'Armee et les colons en Arizona et au Nouveau-Mexique.","Die Apachen kaempfen in Arizona und New Mexico gegen Armee und Siedler." },
    { "The last Apache bands surrendered.","Las ultimas bandas apaches se rindieron.","Les dernieres bandes apaches se sont rendues.","Die letzten Apachengruppen ergaben sich." },
    { "The Apache are still free in the mountains.","Los apaches siguen libres en las montanas.","Les Apaches sont toujours libres dans les montagnes.","Die Apachen sind in den Bergen noch frei." },
    { "Red River War","Guerra del Rio Rojo","Guerre de la Red River","Red-River-Krieg" },
    { "Hunters killed off the buffalo the Comanche, Kiowa and Cheyenne live on. They're fighting the Army along the Red River.","Los cazadores acabaron con los bisontes de los que viven los comanches, kiowa y cheyenne. Pelean contra el Ejercito junto al Rio Rojo.","Les chasseurs ont extermine les bisons dont vivent les Comanches, Kiowas et Cheyennes. Ils combattent l'Armee le long de la Red River.","Jaeger rotteten die Bisons aus, von denen Comanche, Kiowa und Cheyenne leben. Sie kaempfen am Red River gegen die Armee." },
    { "The Comanche, Kiowa and Cheyenne were forced onto reservations.","Los comanches, kiowa y cheyenne fueron obligados a ir a reservas.","Les Comanches, Kiowas et Cheyennes ont ete forces dans des reserves.","Die Comanche, Kiowa und Cheyenne wurden in Reservate gezwungen." },
    { "The Comanche, Kiowa and Cheyenne got a treaty.","Los comanches, kiowa y cheyenne consiguieron un tratado.","Les Comanches, Kiowas et Cheyennes ont obtenu un traite.","Die Comanche, Kiowa und Cheyenne bekamen einen Vertrag." },
    { "The Army opened fire on a Lakota camp at Wounded Knee Creek. Hundreds of men, women and children were killed.","El Ejercito abrio fuego sobre un campamento lakota en Wounded Knee Creek. Mataron a cientos de hombres, mujeres y ninos.","L'Armee a ouvert le feu sur un camp lakota a Wounded Knee Creek. Des centaines d'hommes, de femmes et d'enfants ont ete tues.","Die Armee eroeffnete das Feuer auf ein Lakota-Lager am Wounded Knee Creek. Hunderte Maenner, Frauen und Kinder wurden getoetet." },
    { "After Wounded Knee, the fighting on the Plains is over.","Despues de Wounded Knee, se acabaron los combates en las Llanuras.","Apres Wounded Knee, les combats dans les Plaines sont finis.","Nach Wounded Knee sind die Kaempfe in den Plains vorbei." },
    { "Spanish-American War","Guerra hispano-americana","Guerre hispano-americaine","Krieg gegen Spanien" },
    { "The US went to war with Spain over Cuba. It should be quick.","EE. UU. entro en guerra con Espana por Cuba. Deberia ser rapida.","Les Etats-Unis sont entres en guerre contre l'Espagne pour Cuba. Ca devrait etre rapide.","Die USA zogen wegen Kuba gegen Spanien in den Krieg. Es sollte schnell gehen." },
    { "Spain lost. Cuba is free of Spain, and the US got Puerto Rico and the Philippines.","Espana perdio. Cuba es libre de Espana y EE. UU. se quedo con Puerto Rico y Filipinas.","L'Espagne a perdu. Cuba est libre et les Etats-Unis ont pris Porto Rico et les Philippines.","Spanien verlor. Kuba ist frei von Spanien, und die USA bekamen Puerto Rico und die Philippinen." },
    { "The war with Spain ended in a draw.","La guerra con Espana termino en empate.","La guerre contre l'Espagne s'est terminee sans vainqueur.","Der Krieg mit Spanien endete unentschieden." },
    { "Second Mexican War","Segunda Guerra con Mexico","Deuxieme Guerre du Mexique","Zweiter Mexikanischer Krieg" },
    { "The US and Mexico went to war again over the Southwest.","EE. UU. y Mexico volvieron a la guerra por el Suroeste.","Les Etats-Unis et le Mexique sont de nouveau en guerre pour le Sud-Ouest.","Die USA und Mexiko fuehren wieder Krieg um den Suedwesten." },
    { "Mexico gave up the Southwest.","Mexico entrego el Suroeste.","Le Mexique a cede le Sud-Ouest.","Mexiko gab den Suedwesten ab." },
    { "Mexico kept the Southwest.","Mexico se quedo con el Suroeste.","Le Mexique a garde le Sud-Ouest.","Mexiko behielt den Suedwesten." },
    { "Trent War","Guerra del Trent","Guerre du Trent","Trent-Krieg" },
    { "Britain is angry the Navy grabbed two Southern diplomats off a British ship. Now Britain is fighting the Union too.","Gran Bretana esta furiosa porque la Marina saco a dos diplomaticos del Sur de un barco britanico. Ahora tambien pelea contra la Union.","La Grande-Bretagne est furieuse que la Marine ait enleve deux diplomates sudistes d'un navire britannique. Elle combat l'Union aussi.","Grossbritannien ist wuetend, weil die Marine zwei Diplomaten des Suedens von einem britischen Schiff holte. Jetzt kaempft es auch gegen die Union." },
    { "Britain made peace with the Union.","Gran Bretana hizo las paces con la Union.","La Grande-Bretagne a fait la paix avec l'Union.","Grossbritannien schloss Frieden mit der Union." },
    { "Britain made peace, but it helped the South a lot.","Gran Bretana hizo las paces, pero ayudo mucho al Sur.","La Grande-Bretagne a fait la paix, mais elle a beaucoup aide le Sud.","Grossbritannien schloss Frieden, aber es half dem Sueden sehr." },
    { "Yakima War","Guerra Yakima","Guerre yakima","Yakima-Krieg" },
    { "The Yakima and their neighbors are fighting settlers who moved onto their land in Washington.","Los yakima y sus vecinos pelean contra los colonos que se metieron en su tierra en Washington.","Les Yakimas et leurs voisins combattent les colons installes sur leurs terres a Washington.","Die Yakima und ihre Nachbarn kaempfen gegen Siedler auf ihrem Land in Washington." },
    { "The Yakima were forced onto a reservation.","Los yakima fueron obligados a ir a una reserva.","Les Yakimas ont ete forces dans une reserve.","Die Yakima wurden in ein Reservat gezwungen." },
    { "The Yakima got a treaty that keeps more of their land.","Los yakima consiguieron un tratado que les deja mas tierra.","Les Yakimas ont obtenu un traite qui leur laisse plus de terres.","Die Yakima bekamen einen Vertrag, der ihnen mehr Land laesst." },
    { "Modoc War","Guerra Modoc","Guerre modoc","Modoc-Krieg" },
    { "The Modoc wouldn't stay on a reservation with their old enemies and dug in among the lava beds.","Los modoc no quisieron quedarse en una reserva con sus viejos enemigos y se atrincheraron entre la lava.","Les Modocs ont refuse de rester dans une reserve avec leurs vieux ennemis et se sont retranches dans les champs de lave.","Die Modoc wollten nicht mit alten Feinden in einem Reservat bleiben und verschanzten sich in den Lavafeldern." },
    { "The Modoc were beaten and sent to Indian Territory.","Los modoc fueron vencidos y enviados al Territorio Indio.","Les Modocs ont ete battus et envoyes en Territoire indien.","Die Modoc wurden geschlagen und ins Indianerterritorium geschickt." },
    { "The Modoc got their own reservation.","Los modoc consiguieron su propia reserva.","Les Modocs ont obtenu leur propre reserve.","Die Modoc bekamen ihr eigenes Reservat." },
    { "Third Seminole War","Tercera Guerra Seminola","Troisieme Guerre seminole","Dritter Seminolenkrieg" },
    { "The Army is trying to force the last Seminole out of Florida.","El Ejercito intenta echar a los ultimos seminolas de Florida.","L'Armee essaie de chasser les derniers Seminoles de Floride.","Die Armee will die letzten Seminolen aus Florida vertreiben." },
    { "Almost all of the Seminole who were left have been forced west.","Casi todos los seminolas que quedaban fueron obligados a ir al oeste.","Presque tous les Seminoles qui restaient ont ete chasses vers l'ouest.","Fast alle verbliebenen Seminolen wurden nach Westen vertrieben." },
    { "The last Seminole kept their swamps.","Los ultimos seminolas conservaron sus pantanos.","Les derniers Seminoles ont garde leurs marais.","Die letzten Seminolen behielten ihre Suempfe." },
    { "Second Barbary War","Segunda Guerra de Berberia","Deuxieme Guerre de Barbarie","Zweiter Barbareskenkrieg" },
    { "Pirates from Algiers started grabbing American ships again. The Navy sailed back.","Los piratas de Argel volvieron a capturar barcos americanos. La Marina volvio a zarpar.","Les pirates d'Alger se sont remis a saisir des navires americains. La Marine est repartie.","Piraten aus Algier kapern wieder amerikanische Schiffe. Die Marine segelte zurueck." },
    { "Algiers backed down.","Argel se echo atras.","Alger a recule.","Algier gab nach." },
    { "The US paid Algiers off.","EE. UU. le pago a Argel.","Les Etats-Unis ont paye Alger.","Die USA bezahlten Algier." },
    { "Nullification War","Guerra de la Anulacion","Guerre de la nullification","Nullifikationskrieg" },
    { "South Carolina says it won't follow the tariff law and left the Union. The Army marched in.","Carolina del Sur dice que no cumplira la ley del arancel y dejo la Union. El Ejercito entro.","La Caroline du Sud refuse la loi sur les tarifs et a quitte l'Union. L'Armee est entree.","South Carolina will das Zollgesetz nicht befolgen und verliess die Union. Die Armee marschierte ein." },
    { "South Carolina gave up and came back.","Carolina del Sur se rindio y volvio.","La Caroline du Sud a cede et est revenue.","South Carolina gab auf und kam zurueck." },
    { "South Carolina is staying gone.","Carolina del Sur sigue fuera.","La Caroline du Sud reste partie.","South Carolina bleibt weg." },
    { "War for the Union","Guerra por la Union","Guerre pour l'Union","Krieg um die Union" },
    { "The states that left the Union up north are fighting to stay gone.","Los estados del norte que dejaron la Union pelean para seguir fuera.","Les Etats du nord qui ont quitte l'Union se battent pour rester partis.","Die Staaten im Norden, die die Union verliessen, kaempfen darum, wegzubleiben." },
    { "The states up north that left came back.","Los estados del norte que se fueron volvieron.","Les Etats du nord qui etaient partis sont revenus.","Die Staaten im Norden, die gegangen waren, kamen zurueck." },
    { "The states up north are their own country now.","Los estados del norte son su propio pais ahora.","Les Etats du nord forment leur propre pays maintenant.","Die Staaten im Norden sind jetzt ein eigenes Land." },
    { "The War of 1812 is over. Britain kept Michigan.","Se acabo la Guerra de 1812. Gran Bretana se quedo con Michigan.","La Guerre de 1812 est finie. La Grande-Bretagne a garde le Michigan.","Der Krieg von 1812 ist vorbei. Grossbritannien behielt Michigan." },
    { "The War of 1812 is over. Britain gave up its claim on Oregon.","Se acabo la Guerra de 1812. Gran Bretana renuncio a Oregon.","La Guerre de 1812 est finie. La Grande-Bretagne a renonce a l'Oregon.","Der Krieg von 1812 ist vorbei. Grossbritannien gab seinen Anspruch auf Oregon auf." },
    { "The War of 1812 is over. Nobody won any land, but everybody's glad it's done.","Se acabo la Guerra de 1812. Nadie gano tierra, pero todos se alegran de que termino.","La Guerre de 1812 est finie. Personne n'a gagne de terres, mais tout le monde est content.","Der Krieg von 1812 ist vorbei. Niemand gewann Land, aber alle sind froh, dass er aus ist." },
    { "New England came back to the Union now that the war's over.","Nueva Inglaterra volvio a la Union ahora que acabo la guerra.","La Nouvelle-Angleterre est revenue dans l'Union maintenant que la guerre est finie.","Neuengland kam in die Union zurueck, jetzt wo der Krieg vorbei ist." },
    { "The Civil War is over. The Union won, and slavery is over everywhere in the country.","Se acabo la Guerra Civil. Gano la Union y la esclavitud se acabo en todo el pais.","La Guerre de Secession est finie. L'Union a gagne et l'esclavage est aboli dans tout le pays.","Der Buergerkrieg ist vorbei. Die Union hat gewonnen, und die Sklaverei ist im ganzen Land vorbei." },
    { "The western counties of Virginia stayed loyal and became West Virginia.","Los condados del oeste de Virginia se quedaron leales y formaron Virginia Occidental.","Les comtes de l'ouest de la Virginie sont restes loyaux et sont devenus la Virginie-Occidentale.","Die westlichen Bezirke Virginias blieben treu und wurden zu West Virginia." },
    { "The Civil War is over. Both sides were worn out, so the Union let the South go. Slavery goes on there.","Se acabo la Guerra Civil. Los dos bandos estaban agotados y la Union dejo ir al Sur. Alli sigue la esclavitud.","La Guerre de Secession est finie. Les deux camps etaient epuises, alors l'Union a laisse partir le Sud. L'esclavage y continue.","Der Buergerkrieg ist vorbei. Beide Seiten waren erschoepft, also liess die Union den Sueden gehen. Dort geht die Sklaverei weiter." },
    { "The Civil War is over. The South won, and the Confederate States are their own country now. Slavery goes on there.","Se acabo la Guerra Civil. Gano el Sur y los Estados Confederados son su propio pais. Alli sigue la esclavitud.","La Guerre de Secession est finie. Le Sud a gagne et les Etats confederes forment leur propre pays. L'esclavage y continue.","Der Buergerkrieg ist vorbei. Der Sueden hat gewonnen, und die Konfoederierten Staaten sind ein eigenes Land. Dort geht die Sklaverei weiter." },
    { "Secession","Secesion","Secession","Abspaltung" },
    { "New England left the Union over slavery and started its own country.","Nueva Inglaterra dejo la Union por la esclavitud y fundo su propio pais.","La Nouvelle-Angleterre a quitte l'Union a cause de l'esclavage et a fonde son propre pays.","Neuengland verliess wegen der Sklaverei die Union und gruendete ein eigenes Land." },
    { "Southern states left the Union and started the Confederate States.","estados del Sur dejaron la Union y fundaron los Estados Confederados.","Etats du Sud ont quitte l'Union et ont fonde les Etats confederes.","Suedstaaten verliessen die Union und gruendeten die Konfoederierten Staaten." },
    { "The Civil War has started.","Empezo la Guerra Civil.","La Guerre de Secession a commence.","Der Buergerkrieg hat begonnen." },
    { "states are fighting the Union. The armies need food, lots of farm hands left to fight, and taxes went way up.","estados pelean contra la Union. Los ejercitos necesitan comida, muchos peones se fueron a pelear y los impuestos subieron mucho.","Etats combattent l'Union. Les armees ont besoin de vivres, beaucoup d'ouvriers sont partis se battre et les impots ont beaucoup augmente.","Staaten kaempfen gegen die Union. Die Armeen brauchen Essen, viele Landarbeiter zogen in den Krieg, und die Steuern stiegen stark." },
    { "The Union let them go without a fight. There are two countries now.","La Union los dejo ir sin pelear. Ahora hay dos paises.","L'Union les a laisses partir sans combattre. Il y a deux pays maintenant.","Die Union liess sie ohne Kampf gehen. Jetzt gibt es zwei Laender." },
    { "Congress made a last-minute deal, and the Southern states came back. Slavery is safe for now.","El Congreso hizo un trato de ultima hora y los estados del Sur volvieron. La esclavitud sigue por ahora.","Le Congres a conclu un accord de derniere minute et les Etats du Sud sont revenus. L'esclavage continue pour l'instant.","Der Kongress schloss in letzter Minute einen Handel, und die Suedstaaten kamen zurueck. Die Sklaverei bleibt vorerst." },
    { "Louisiana Purchase","Compra de Luisiana","Achat de la Louisiane","Louisiana-Kauf" },
    { "France sold Louisiana to the US. The country just got twice as big.","Francia le vendio Luisiana a EE. UU. El pais ahora es el doble de grande.","La France a vendu la Louisiane aux Etats-Unis. Le pays est deux fois plus grand.","Frankreich verkaufte Louisiana an die USA. Das Land ist jetzt doppelt so gross." },
    { "Mexico won its independence from Spain. Texas and the Southwest are Mexican now.","Mexico se independizo de Espana. Texas y el Suroeste son mexicanos ahora.","Le Mexique est independant de l'Espagne. Le Texas et le Sud-Ouest sont mexicains.","Mexiko wurde von Spanien unabhaengig. Texas und der Suedwesten sind jetzt mexikanisch." },
    { "Spain sold Florida to the US.","Espana le vendio Florida a EE. UU.","L'Espagne a vendu la Floride aux Etats-Unis.","Spanien verkaufte Florida an die USA." },
    { "Texas broke away from Mexico and is its own country now.","Texas se separo de Mexico y ahora es su propio pais.","Le Texas s'est separe du Mexique et forme son propre pays.","Texas hat sich von Mexiko geloest und ist jetzt ein eigenes Land." },
    { "Texas joined the US as a slave state. Mexico is furious.","Texas entro en EE. UU. como estado esclavista. Mexico esta furioso.","Le Texas a rejoint les Etats-Unis comme Etat esclavagiste. Le Mexique est furieux.","Texas trat den USA als Sklavenstaat bei. Mexiko ist wuetend." },
    { "The US and Britain split Oregon Country. Oregon, Washington and Idaho are American now.","EE. UU. y Gran Bretana se repartieron el Pais de Oregon. Oregon, Washington e Idaho son americanos.","Les Etats-Unis et la Grande-Bretagne ont partage l'Oregon. L'Oregon, Washington et l'Idaho sont americains.","Die USA und Grossbritannien teilten das Oregon-Gebiet. Oregon, Washington und Idaho sind jetzt amerikanisch." },
    { "Britain gave Michigan back in a new treaty.","Gran Bretana devolvio Michigan en un nuevo tratado.","La Grande-Bretagne a rendu le Michigan dans un nouveau traite.","Grossbritannien gab Michigan in einem neuen Vertrag zurueck." },
    { "California broke away from Mexico and is its own country now.","California se separo de Mexico y ahora es su propio pais.","La Californie s'est separee du Mexique et forme son propre pays.","Kalifornien hat sich von Mexiko geloest und ist jetzt ein eigenes Land." },
    { "California joined the US.","California entro en EE. UU.","La Californie a rejoint les Etats-Unis.","Kalifornien trat den USA bei." },
    { "Mexico sold the Southwest to the US.","Mexico le vendio el Suroeste a EE. UU.","Le Mexique a vendu le Sud-Ouest aux Etats-Unis.","Mexiko verkaufte den Suedwesten an die USA." },
    { "New England came back to the Union.","Nueva Inglaterra volvio a la Union.","La Nouvelle-Angleterre est revenue dans l'Union.","Neuengland kam in die Union zurueck." },
    { "California and Oregon came back to the Union.","California y Oregon volvieron a la Union.","La Californie et l'Oregon sont revenus dans l'Union.","Kalifornien und Oregon kamen in die Union zurueck." },
    { "Kansas voted to come in with slavery.","Kansas voto entrar con esclavitud.","Le Kansas a vote pour entrer avec l'esclavage.","Kansas stimmte fuer den Beitritt mit Sklaverei." },
    { "Kansas voted to come in free.","Kansas voto entrar libre.","Le Kansas a vote pour entrer libre.","Kansas stimmte fuer den Beitritt ohne Sklaverei." },
    { "Ohio is a state now! Your farm gets to vote for Congress.","Ohio ya es un estado! Tu granja puede votar para el Congreso.","L'Ohio est un Etat maintenant ! Ta ferme peut voter pour le Congres.","Ohio ist jetzt ein Staat! Dein Hof darf den Kongress mitwaehlen." },
    { "joined the Union as a slave state.","entro en la Union como estado esclavista.","a rejoint l'Union comme Etat esclavagiste.","trat der Union als Sklavenstaat bei." },
    { "joined the Union as a free state.","entro en la Union como estado libre.","a rejoint l'Union comme Etat libre.","trat der Union als freier Staat bei." },
    { "Missouri Compromise","Compromiso de Misuri","Compromis du Missouri","Missouri-Kompromiss" },
    { "Missouri came in as a slave state, and Maine split off from Massachusetts as a free state to keep things even. Slavery stays out of the Plains.","Misuri entro como estado esclavista y Maine se separo de Massachusetts como estado libre para equilibrar. La esclavitud queda fuera de las Llanuras.","Le Missouri est entre comme Etat esclavagiste et le Maine s'est separe du Massachusetts comme Etat libre pour equilibrer. L'esclavage reste hors des Plaines.","Missouri kam als Sklavenstaat dazu, und Maine trennte sich als freier Staat von Massachusetts, damit es ausgeglichen bleibt. Die Sklaverei bleibt aus den Plains heraus." },
    { "Missouri came in as a slave state with nothing to even it out. The North is furious.","Misuri entro como estado esclavista sin nada que lo equilibre. El Norte esta furioso.","Le Missouri est entre comme Etat esclavagiste sans contrepartie. Le Nord est furieux.","Missouri kam als Sklavenstaat dazu, ohne Ausgleich. Der Norden ist wuetend." },
    { "is a territory now.","ya es un territorio.","est un territoire maintenant.","ist jetzt ein Territorium." },
    { "Maine split off from Massachusetts and became a state.","Maine se separo de Massachusetts y se hizo estado.","Le Maine s'est separe du Massachusetts et est devenu un Etat.","Maine trennte sich von Massachusetts und wurde ein Staat." },
    { "Tariff","Arancel","Tarif douanier","Zoll" },
    { "Congress raised the tariff to","El Congreso subio el arancel al","Le Congres a monte le tarif a","Der Kongress hob den Zoll auf" },
    { "%. The workshops in town can charge more.","%. Los talleres del pueblo pueden cobrar mas.","%. Les ateliers du village peuvent demander plus.","%. Die Werkstaetten im Ort koennen mehr verlangen." },
    { "Congress lowered the tariff to","El Congreso bajo el arancel al","Le Congres a baisse le tarif a","Der Kongress senkte den Zoll auf" },
    { "%. Things from back east are cheaper.","%. Las cosas del este son mas baratas.","%. Les choses de l'Est sont moins cheres.","%. Waren aus dem Osten sind billiger." },
    { "Election","Elecciones","Election","Wahl" },
    { "The new President wants to keep slavery out of the West. The South is furious.","El nuevo Presidente quiere la esclavitud fuera del Oeste. El Sur esta furioso.","Le nouveau President veut garder l'esclavage hors de l'Ouest. Le Sud est furieux.","Der neue Praesident will die Sklaverei aus dem Westen heraushalten. Der Sueden tobt." },
    { "The new President promised the South its slavery is safe. The North is grumbling.","El nuevo Presidente le prometio al Sur que su esclavitud sigue. El Norte protesta.","Le nouveau President a promis au Sud que l'esclavage restera. Le Nord grogne.","Der neue Praesident versprach dem Sueden, die Sklaverei bleibt. Der Norden murrt." },
    { "The new President wants higher tariffs and roads and canals for the North.","El nuevo Presidente quiere aranceles mas altos y caminos y canales para el Norte.","Le nouveau President veut des tarifs plus hauts et des routes et canaux pour le Nord.","Der neue Praesident will hoehere Zoelle und Strassen und Kanaele fuer den Norden." },
    { "The new President wants everybody to calm down and get back to work.","El nuevo Presidente quiere que todos se calmen y vuelvan al trabajo.","Le nouveau President veut que tout le monde se calme et retourne au travail.","Der neue Praesident will, dass sich alle beruhigen und weiterarbeiten." },
    { "Bleeding Kansas","Kansas Sangrante","Kansas sanglant","Blutendes Kansas" },
    { "Settlers from the North and the South are shooting each other in Kansas over slavery.","Colonos del Norte y del Sur se disparan en Kansas por la esclavitud.","Des colons du Nord et du Sud se tirent dessus au Kansas a cause de l'esclavage.","Siedler aus Nord und Sued schiessen in Kansas wegen der Sklaverei aufeinander." },
    { "Compromise of 1850","Compromiso de 1850","Compromis de 1850","Kompromiss von 1850" },
    { "California came in free, and a new law makes the North send back people who escaped slavery. Nobody's happy.","California entro libre, y una nueva ley obliga al Norte a devolver a quienes escaparon de la esclavitud. Nadie esta contento.","La Californie est entree libre, et une nouvelle loi oblige le Nord a renvoyer les gens qui ont fui l'esclavage. Personne n'est content.","Kalifornien kam frei dazu, und ein neues Gesetz zwingt den Norden, Menschen zurueckzuschicken, die vor der Sklaverei geflohen sind. Niemand ist zufrieden." },
    { "Kansas-Nebraska Act","Ley Kansas-Nebraska","Loi Kansas-Nebraska","Kansas-Nebraska-Gesetz" },
    { "Congress let Kansas and Nebraska vote on slavery. Settlers from both sides are pouring in to fight over it.","El Congreso dejo que Kansas y Nebraska voten sobre la esclavitud. Llegan colonos de los dos bandos a pelear por ello.","Le Congres a laisse le Kansas et le Nebraska voter sur l'esclavage. Des colons des deux camps affluent pour se battre.","Der Kongress liess Kansas und Nebraska ueber die Sklaverei abstimmen. Siedler beider Seiten stroemen hin, um darum zu kaempfen." },
    { "Raid","Asalto","Raid","Ueberfall" },
    { "An abolitionist raided an armory in Virginia to start an uprising against slavery. He was hanged, and the South is scared and angry.","Un abolicionista asalto un arsenal en Virginia para empezar un levantamiento contra la esclavitud. Lo ahorcaron, y el Sur tiene miedo y rabia.","Un abolitionniste a attaque un arsenal en Virginie pour lancer une revolte contre l'esclavage. Il a ete pendu, et le Sud a peur et enrage.","Ein Abolitionist ueberfiel ein Waffenlager in Virginia, um einen Aufstand gegen die Sklaverei zu starten. Er wurde gehaengt, und der Sueden ist veraengstigt und wuetend." },
    { "Compromise","Compromiso","Compromis","Kompromiss" },
    { "Congress worked out another compromise over slavery in the West. Everybody calmed down a little.","El Congreso logro otro compromiso sobre la esclavitud en el Oeste. Todos se calmaron un poco.","Le Congres a trouve un autre compromis sur l'esclavage dans l'Ouest. Tout le monde s'est un peu calme.","Der Kongress fand einen weiteren Kompromiss zur Sklaverei im Westen. Alle beruhigten sich etwas." },
    { "Nullification","Anulacion","Nullification","Nullifikation" },
    { "South Carolina said it doesn't have to follow the tariff law. Congress lowered the tariff, and South Carolina backed down.","Carolina del Sur dijo que no tiene que cumplir la ley del arancel. El Congreso bajo el arancel y Carolina del Sur se echo atras.","La Caroline du Sud a dit qu'elle n'avait pas a suivre la loi sur les tarifs. Le Congres a baisse le tarif et elle a recule.","South Carolina sagte, es muesse das Zollgesetz nicht befolgen. Der Kongress senkte den Zoll, und South Carolina gab nach." },
    { "South Carolina said it doesn't have to follow the tariff law. The President threatened to march in, and it backed down.","Carolina del Sur dijo que no tiene que cumplir la ley del arancel. El Presidente amenazo con entrar y se echo atras.","La Caroline du Sud a dit qu'elle n'avait pas a suivre la loi sur les tarifs. Le President a menace d'intervenir et elle a recule.","South Carolina sagte, es muesse das Zollgesetz nicht befolgen. Der Praesident drohte einzumarschieren, und es gab nach." },
    { "Tension","Tension","Tension","Spannung" },
    { "People are talking about the South leaving the Union.","La gente habla de que el Sur deje la Union.","On parle du Sud qui quitterait l'Union.","Man redet davon, dass der Sueden die Union verlaesst." },
    { "The North and the South are getting angrier at each other over slavery.","El Norte y el Sur estan cada vez mas enojados por la esclavitud.","Le Nord et le Sud sont de plus en plus en colere a cause de l'esclavage.","Norden und Sueden werden wegen der Sklaverei immer wuetender aufeinander." },
    { "Slave Trade","Trata de esclavos","Traite des esclaves","Sklavenhandel" },
    { "Congress banned bringing enslaved people into the country from abroad. Slavery itself goes on.","El Congreso prohibio traer personas esclavizadas del extranjero. La esclavitud en si sigue.","Le Congres a interdit d'amener des personnes reduites en esclavage de l'etranger. L'esclavage lui-meme continue.","Der Kongress verbot, versklavte Menschen aus dem Ausland ins Land zu bringen. Die Sklaverei selbst geht weiter." },
    { "Congress finally banned bringing enslaved people into the country from abroad.","El Congreso por fin prohibio traer personas esclavizadas del extranjero.","Le Congres a enfin interdit d'amener des personnes reduites en esclavage de l'etranger.","Der Kongress verbot endlich, versklavte Menschen aus dem Ausland ins Land zu bringen." },
    { "Emancipation","Emancipacion","Emancipation","Emanzipation" },
    { "Congress passed a law ending slavery everywhere in the country, and paid slaveholders for it.","El Congreso aprobo una ley que acaba con la esclavitud en todo el pais, y les pago a los esclavistas por ello.","Le Congres a vote une loi qui abolit l'esclavage dans tout le pays, et a paye les proprietaires d'esclaves.","Der Kongress beschloss ein Gesetz, das die Sklaverei im ganzen Land beendet, und zahlte die Sklavenhalter dafuer aus." },
    { "The Union ended slavery in the states it has left.","La Union acabo con la esclavitud en los estados que le quedan.","L'Union a aboli l'esclavage dans les Etats qui lui restent.","Die Union beendete die Sklaverei in den Staaten, die ihr geblieben sind." },
    { "The Confederate States finally ended slavery.","Los Estados Confederados por fin acabaron con la esclavitud.","Les Etats confederes ont enfin aboli l'esclavage.","Die Konfoederierten Staaten haben die Sklaverei endlich beendet." },
    { "Indian Removal Act","Ley de Traslado Forzoso de los Indios","Loi sur le deplacement des Indiens","Indianerumsiedlungsgesetz" },
    { "Congress passed the Indian Removal Act. The Cherokee, Creek, Choctaw, Chickasaw and Seminole are being forced out of the South to Indian Territory.","El Congreso aprobo la Ley de Traslado Forzoso. Los cherokee, creek, choctaw, chickasaw y seminolas son expulsados del Sur al Territorio Indio.","Le Congres a vote la loi sur le deplacement des Indiens. Les Cherokees, Creeks, Choctaws, Chickasaws et Seminoles sont chasses du Sud vers le Territoire indien.","Der Kongress beschloss das Indianerumsiedlungsgesetz. Die Cherokee, Creek, Choctaw, Chickasaw und Seminolen werden aus dem Sueden ins Indianerterritorium vertrieben." },
    { "Trail of Tears","Sendero de Lagrimas","Piste des Larmes","Pfad der Traenen" },
    { "The Army marched the Cherokee out of Georgia at gunpoint. Thousands of them died on the way west.","El Ejercito saco a los cherokee de Georgia a punta de fusil. Miles murieron camino al oeste.","L'Armee a chasse les Cherokees de Georgie sous la menace des fusils. Des milliers sont morts en route vers l'ouest.","Die Armee trieb die Cherokee mit Waffengewalt aus Georgia. Tausende starben auf dem Weg nach Westen." },
    { "Toledo War","Guerra de Toledo","Guerre de Toledo","Toledo-Krieg" },
    { "Ohio and Michigan sent their militias to fight over Toledo. The only one hurt was a sheriff poked with a penknife. Ohio got Toledo, so land around here is worth more.","Ohio y Michigan mandaron sus milicias a pelear por Toledo. El unico herido fue un sheriff pinchado con una navaja. Ohio se quedo con Toledo, asi que la tierra de aqui vale mas.","L'Ohio et le Michigan ont envoye leurs milices se battre pour Toledo. Le seul blesse est un sherif pique avec un canif. L'Ohio a eu Toledo, donc la terre ici vaut plus.","Ohio und Michigan schickten ihre Milizen in den Streit um Toledo. Verletzt wurde nur ein Sheriff, mit einem Taschenmesser gepikst. Ohio bekam Toledo, also ist das Land hier mehr wert." },
    { "Ohio and Michigan sent their militias to fight over Toledo. Michigan got it, so land around here is worth a little less.","Ohio y Michigan mandaron sus milicias a pelear por Toledo. Michigan se lo quedo, asi que la tierra de aqui vale un poco menos.","L'Ohio et le Michigan ont envoye leurs milices se battre pour Toledo. Le Michigan l'a eu, donc la terre ici vaut un peu moins.","Ohio und Michigan schickten ihre Milizen in den Streit um Toledo. Michigan bekam es, also ist das Land hier etwas weniger wert." },
    { "Honey War","Guerra de la Miel","Guerre du miel","Honigkrieg" },
    { "Missouri and Iowa almost went to war over a strip of land with beehives on it.","Misuri e Iowa casi van a la guerra por una franja de tierra con colmenas.","Le Missouri et l'Iowa ont failli se battre pour une bande de terre avec des ruches.","Missouri und Iowa zogen fast in den Krieg um einen Streifen Land mit Bienenstoecken." },
    { "Aroostook War","Guerra de Aroostook","Guerre d'Aroostook","Aroostook-Krieg" },
    { "Lumberjacks from Maine and New Brunswick are brawling over the border. Nobody died.","Lenadores de Maine y Nuevo Brunswick se pelean por la frontera. Nadie murio.","Des bucherons du Maine et du Nouveau-Brunswick se battent pour la frontiere. Aucun mort.","Holzfaeller aus Maine und New Brunswick pruegeln sich um die Grenze. Niemand starb." },
    { "Pig War","Guerra del Cerdo","Guerre du cochon","Schweinekrieg" },
    { "An American shot a British pig near Washington. Both sides sent soldiers. Only the pig died.","Un americano mato un cerdo britanico cerca de Washington. Hubo soldados. Solo murio el cerdo.","Un Americain a tue un cochon anglais pres de Washington. Soldats partout. Seul le cochon est mort.","Ein Amerikaner erschoss ein britisches Schwein. Beide schickten Soldaten. Nur das Schwein starb." },
    { "Border Fight","Pelea de frontera","Querelle de frontiere","Grenzstreit" },
    { "Posses from","Cuadrillas de","Des milices de","Trupps aus" },
    { "argued over a creek. A surveyor settled it.","pelearon por un arroyo. Nadie salio herido.","se disputent un ruisseau. Rien de grave.","stritten um einen Bach. Ein Vermesser klaerte es." },
    { "Britain's navy keeps grabbing American sailors. People are talking about war.","La marina britanica sigue llevandose marineros americanos. Se habla de guerra.","La marine britannique enleve sans cesse des marins americains. On parle de guerre.","Die britische Marine holt dauernd amerikanische Seeleute. Man redet von Krieg." },
    { "Embargo","Embargo","Embargo","Embargo" },
    { "Congress stopped all trade with Europe to stay out of its wars. Crops sell for less back east.","El Congreso corto todo el comercio con Europa para no entrar en sus guerras. Las cosechas valen menos en el este.","Le Congres a coupe tout commerce avec l'Europe pour rester hors de ses guerres. Les recoltes se vendent moins cher a l'Est.","Der Kongress stoppte allen Handel mit Europa, um sich aus dessen Kriegen herauszuhalten. Ernten bringen im Osten weniger." },
    { "New England is fed up with the war and left the Union.","Nueva Inglaterra se harto de la guerra y dejo la Union.","La Nouvelle-Angleterre en a assez de la guerre et a quitte l'Union.","Neuengland hat genug vom Krieg und verliess die Union." },
    { "California and Oregon broke away while the East is busy fighting.","California y Oregon se separaron mientras el Este esta ocupado peleando.","La Californie et l'Oregon se sont separes pendant que l'Est se bat.","Kalifornien und Oregon spalteten sich ab, waehrend der Osten mit Kaempfen beschaeftigt ist." },
    { "Ohio is still part of the Northwest Territory. It could be a state any year now.","Ohio sigue siendo parte del Territorio del Noroeste. Podria ser estado cualquier ano.","L'Ohio fait encore partie du Territoire du Nord-Ouest. Il pourrait devenir un Etat bientot.","Ohio gehoert noch zum Nordwestterritorium. Es koennte jedes Jahr ein Staat werden." },
    { "Buy the bonds","Comprar los bonos","Acheter les obligations","Anleihen kaufen" },
    { "Pay for a substitute","Pagar un sustituto","Payer un remplacant","Ersatzmann bezahlen" },
    { "Let him go","Dejarlo ir","Le laisser partir","Ihn gehen lassen" },
    { "Sign up","Apuntarse","S'inscrire","Mitmachen" },
    { "Stay out of it","No meterse","Ne pas s'en meler","Raushalten" },
    { "Sell to the smugglers","Vender a los contrabandistas","Vendre aux contrebandiers","An Schmuggler verkaufen" },
    { "Obey the embargo","Respetar el embargo","Respecter l'embargo","Embargo befolgen" },
    { "War Bonds","Bonos de guerra","Obligations de guerre","Kriegsanleihen" },
    { "The government is selling bonds to pay for the","El gobierno vende bonos para pagar esta guerra:","Le gouvernement vend des obligations pour payer cette guerre :","Die Regierung verkauft Anleihen fuer diesen Krieg:" },
    { "Put in $","Pon $","Mets $","Leg $" },
    { "now and get back a third more once the war is over.","ahora y recupera un tercio mas cuando acabe la guerra.","maintenant et recupere un tiers de plus apres la guerre.","jetzt an und bekomm nach dem Krieg ein Drittel mehr zurueck." },
    { "The Draft","El reclutamiento","La conscription","Die Einberufung" },
    { "The army is drafting men for the","El ejercito recluta hombres para esta guerra:","L'armee appelle des hommes pour cette guerre :","Die Armee zieht Maenner ein fuer diesen Krieg:" },
    { "One of your farm hands got picked.","Le toco a uno de tus peones.","Un de tes ouvriers a ete appele.","Einer deiner Landarbeiter wurde gezogen." },
    { "You can't afford a substitute, so your farms cost $2 more to run for 2 years.","No te alcanza para un sustituto, asi que tus granjas cuestan $2 mas durante 2 anos.","Tu n'as pas de quoi payer un remplacant, donc tes fermes coutent $2 de plus pendant 2 ans.","Fuer einen Ersatzmann reicht das Geld nicht, also kosten deine Hoefe 2 Jahre lang $2 mehr." },
    { "Drafted","Reclutado","Appele","Eingezogen" },
    { "You can pay $","Puedes pagar $","Tu peux payer $","Du kannst $" },
    { "to hire somebody to go in his place, or let him go and your farms cost $2 more to run for 2 years.","para que otro vaya en su lugar, o dejarlo ir y tus granjas cuestan $2 mas durante 2 anos.","pour qu'un autre parte a sa place, ou le laisser partir et tes fermes coutent $2 de plus pendant 2 ans.","zahlen, damit ein anderer an seiner Stelle geht, oder ihn gehen lassen, dann kosten deine Hoefe 2 Jahre lang $2 mehr." },
    { "Substitute","Sustituto","Remplacant","Ersatzmann" },
    { "Army Supply","Suministro del ejercito","Ravitaillement de l'armee","Armeeversorgung" },
    { "An army quartermaster wants farms around here to sell","Un intendente del ejercito quiere que las granjas de aqui vendan","Un intendant de l'armee veut que les fermes du coin vendent","Ein Quartiermeister der Armee will, dass die Hoefe hier" },
    { "to the troops in the","a las tropas en esta guerra:","aux troupes dans cette guerre :","an die Truppen verkaufen, fuer diesen Krieg:" },
    { "Sign up and the army buys a lot more of it for 2 years, but your hands have to haul it to the fort, so farms cost $2 more to run.","Si te apuntas, el ejercito compra mucho mas durante 2 anos, pero tus peones lo llevan al fuerte, asi que las granjas cuestan $2 mas.","Si tu t'inscris, l'armee en achete beaucoup plus pendant 2 ans, mais tes ouvriers le portent au fort, donc les fermes coutent $2 de plus.","Machst du mit, kauft die Armee 2 Jahre lang viel mehr davon, aber deine Leute muessen es zum Fort schaffen, also kosten die Hoefe $2 mehr." },
    { "Hauling for the Army","Acarreo para el ejercito","Transport pour l'armee","Fuhren fuer die Armee" },
    { "Smugglers","Contrabandistas","Contrebandiers","Schmuggler" },
    { "With the embargo on, nothing can ship out. Some smugglers want to sneak your crops up to Canada for $","Con el embargo no sale nada. Unos contrabandistas quieren pasar tus cosechas a Canada por $","Avec l'embargo, rien ne peut partir. Des contrebandiers veulent passer tes recoltes au Canada pour $","Mit dem Embargo geht nichts raus. Schmuggler wollen deine Ernte nach Kanada bringen, fuer $" },
    { "If the customs men catch them, you pay a fine of $","Si los atrapan los aduaneros, pagas una multa de $","Si les douaniers les attrapent, tu paies une amende de $","Erwischt sie der Zoll, zahlst du eine Strafe von $" },
    { "The smugglers made it across the border.","Los contrabandistas cruzaron la frontera.","Les contrebandiers ont passe la frontiere.","Die Schmuggler kamen ueber die Grenze." },
    { "Embargo Fine","Multa del embargo","Amende d'embargo","Embargostrafe" },
    { "The customs men caught the smugglers, and the smugglers gave you up. You paid the fine.","Los aduaneros atraparon a los contrabandistas y ellos te delataron. Pagaste la multa.","Les douaniers ont attrape les contrebandiers, qui t'ont denonce. Tu as paye l'amende.","Der Zoll erwischte die Schmuggler, und sie verrieten dich. Du hast die Strafe bezahlt." },
    { "The war is over, and the government paid back your war bonds.","Acabo la guerra y el gobierno te pago los bonos de guerra.","La guerre est finie et le gouvernement a rembourse tes obligations de guerre.","Der Krieg ist vorbei, und die Regierung hat deine Kriegsanleihen zurueckgezahlt." },
    { "Taxes","Impuestos","Impots","Steuern" },
    { "Map","Mapa","Carte","Karte" },
    { "Wars","Guerras","Guerres","Kriege" },
    { "Nation","Nacion","Nation","Nation" },
    { "Every state and territory, and who has it","Cada estado y territorio, y de quien es","Chaque Etat et territoire, et a qui il est","Jeder Staat und jedes Territorium, und wem es gehoert" },
    { "The North, the South and slavery","El Norte, el Sur y la esclavitud","Le Nord, le Sud et l'esclavage","Der Norden, der Sueden und die Sklaverei" },
    { "Every war so far","Todas las guerras hasta ahora","Toutes les guerres jusqu'ici","Alle Kriege bisher" },
    { "The tariff, war prices and federal taxes","El arancel, los precios de guerra y los impuestos federales","Le tarif, les prix de guerre et les impots federaux","Zoll, Kriegspreise und Bundessteuern" },
    { "The map, the wars, slavery and taxes","El mapa, las guerras, la esclavitud y los impuestos","La carte, les guerres, l'esclavage et les impots","Karte, Kriege, Sklaverei und Steuern" },
    { "At 1800 prices that's $","A precios de 1800 son $","Aux prix de 1800, cela fait $","Zu Preisen von 1800 sind das $" },
    { "while the war goes on","mientras dure la guerra","tant que dure la guerre","solange der Krieg dauert" },
    { "The US got Oregon","EE. UU. gano Oregon","Oregon aux Etats-Unis","USA bekamen Oregon" },
    { "Still going","Sigue","En cours","Laeuft noch" },
    { "Nobody won","Nadie gano","Personne n'a gagne","Keiner gewann" },
    { "Britain kept Michigan","Michigan quedo britanico","Michigan reste anglais","Briten behielten Michigan" },
    { "The South left","El Sur se fue","Le Sud est parti","Der Sueden ging" },
    { "A massacre","Una masacre","Un massacre","Ein Massaker" },
    { "The Union won","Gano la Union","L'Union a gagne","Die Union gewann" },
    { "The South won","Gano el Sur","Le Sud a gagne","Der Sueden gewann" },
    { "New England came back","Volvio N. Inglaterra","La N.-Angleterre revient","Neuengland kam zurueck" },
    { "New England left","N. Inglaterra se fue","La N.-Angleterre part","Neuengland ging" },
    { "Forced off their land","Echados de su tierra","Chasses de leurs terres","Von ihrem Land vertrieben" },
    { "Kept their land","Conservaron su tierra","Ont garde leurs terres","Behielten ihr Land" },
    { "The US won","Gano EE. UU.","Les Etats-Unis gagnent","Die USA gewannen" },
    { "The US lost","Perdio EE. UU.","Les Etats-Unis perdent","Die USA verloren" },
    { "states","estados","Etats","Staaten" },
    { "free and","libres y","libres et","freie und" },
    { "slave","esclavistas","esclavagistes","Sklavenstaaten" },
    { "territories and Native lands","territorios y tierras nativas","territoires et terres autochtones","Territorien und Gebiete der Ureinwohner" },
    { "war going","guerra en curso","guerre en cours","Krieg laeuft" },
    { "wars going","guerras en curso","guerres en cours","Kriege laufen" },
    { "Tension is","La tension es","La tension est de","Die Spannung ist" },
    { "out of 100.","de 100.","sur 100.","von 100." },
    { "The South left the Union.","El Sur dejo la Union.","Le Sud a quitte l'Union.","Der Sueden hat die Union verlassen." },
    { "New England left the Union.","Nueva Inglaterra dejo la Union.","La Nouvelle-Angleterre a quitte l'Union.","Neuengland hat die Union verlassen." },
    { "Slavery is over in the US.","La esclavitud se acabo en EE. UU.","L'esclavage est aboli aux Etats-Unis.","Die Sklaverei in den USA ist vorbei." },
    { "The South could leave the Union any year now.","El Sur podria dejar la Union cualquier ano.","Le Sud pourrait quitter l'Union d'une annee a l'autre.","Der Sueden koennte jedes Jahr die Union verlassen." },
    { "Congress can hardly agree on anything.","El Congreso casi no se pone de acuerdo en nada.","Le Congres n'arrive presque plus a s'entendre.","Der Kongress kann sich kaum noch einigen." },
    { "Things are calm for now.","Por ahora todo esta tranquilo.","C'est calme pour l'instant.","Im Moment ist es ruhig." },
    { "Every farm pays $","Cada granja paga $","Chaque ferme paie $","Jeder Hof zahlt $" },
    { "in federal taxes this year.","de impuestos federales este ano.","d'impots federaux cette annee.","Bundessteuern dieses Jahr." },
    { "The tariff is","El arancel es del","Le tarif est de","Der Zoll liegt bei" },
    { "Wars have prices back east up","Por las guerras, los precios del este subieron un","Les guerres ont fait monter les prix de l'Est de","Kriege haben die Preise im Osten erhoeht um" },
    { "Tension goes up when slave states and free states come in unevenly, when there's new land in the West to fight over, and around elections. Compromises bring it down.","La tension sube cuando entran estados esclavistas y libres de forma desigual, cuando hay tierra nueva en el Oeste por la que pelear, y en las elecciones. Los compromisos la bajan.","La tension monte quand les Etats esclavagistes et libres entrent de facon inegale, quand il y a de nouvelles terres a l'Ouest et autour des elections. Les compromis la font baisser.","Die Spannung steigt, wenn Sklaven- und freie Staaten ungleich dazukommen, wenn es neues Land im Westen gibt und um Wahlen herum. Kompromisse senken sie." },
    { "The country splits what it spends over all its states, so more states means less for each farm. Wars and the debt they leave make it more. The higher the tariff, the pricier things have to get before merchants ship them in from back east.","El pais reparte lo que gasta entre todos sus estados, asi que mas estados es menos para cada granja. Las guerras y sus deudas lo suben. Cuanto mas alto el arancel, mas caras tienen que estar las cosas antes de que los comerciantes las traigan del este.","Le pays repartit ses depenses sur tous ses Etats, donc plus d'Etats veut dire moins pour chaque ferme. Les guerres et leurs dettes augmentent tout. Plus le tarif est haut, plus les choses doivent etre cheres avant que les marchands les fassent venir de l'Est.","Das Land verteilt seine Ausgaben auf alle Staaten, mehr Staaten heisst also weniger fuer jeden Hof. Kriege und ihre Schulden erhoehen es. Je hoeher der Zoll, desto teurer muss etwas werden, bevor Haendler es aus dem Osten holen." },
    { "Wars push prices back east up, and they take years to come back down. Farm hands leave to fight, and the armies buy food.","Las guerras suben los precios del este y tardan anos en bajar. Los peones se van a pelear y los ejercitos compran comida.","Les guerres font monter les prix de l'Est, qui mettent des annees a redescendre. Les ouvriers partent se battre et les armees achetent des vivres.","Kriege treiben die Preise im Osten hoch, und es dauert Jahre, bis sie wieder fallen. Landarbeiter ziehen in den Krieg, und die Armeen kaufen Essen." },
    { "# state, + territory, . Native land, s slavery legal, ! fighting, * your farm. Lowercase isn't in the US.","# estado, + territorio, . tierra nativa, s esclavitud legal, ! combates, * tu granja. En minusculas no es de EE. UU.","# Etat, + territoire, . terre autochtone, s esclavage legal, ! combats, * ta ferme. En minuscules: hors des Etats-Unis.","# Staat, + Territorium, . Land der Ureinwohner, s Sklaverei erlaubt, ! Kaempfe, * dein Hof. Kleinbuchstaben: nicht USA." },
    { "tension","tension","tension","Spannung" },
    { "free","libres","libres","frei" },
    { "No wars yet.","Todavia no hay guerras.","Pas encore de guerre.","Noch keine Kriege." },
    { "tariff","arancel","tarif","Zoll" },
    { "war prices","precios de guerra","prix de guerre","Kriegspreise" },
    { "tax","impuesto","impot","Steuer" },
    { "The country, and who has what","El pais, y de quien es cada parte","Le pays, et qui a quoi","Das Land, und wem was gehoert" },
    { "British North America","America del Norte Britanica","Amerique du Nord britannique","Britisch-Nordamerika" },
    { "New Spain","Nueva Espana","Nouvelle-Espagne","Neuspanien" },
    { "State","Estado","Etat","Staat" },
    { "Territory","Territorio","Territoire","Territorium" },
    { "Native land","Tierra nativa","Terre autochtone","Land der Ureinwohner" },
    { "Slavery is legal","Esclavitud legal","Esclavage legal","Sklaverei erlaubt" },
    { "Fighting","Combates","Combats","Kaempfe" },
    { "* Your farm","* Tu granja","* Ta ferme","* Dein Hof" },
    { "Tension between the North and the South","Tension entre el Norte y el Sur","Tension entre le Nord et le Sud","Spannung zwischen Norden und Sueden" },
    { "Free states","Estados libres","Etats libres","Freie Staaten" },
    { "Slave states","Estados esclavistas","Etats esclavagistes","Sklavenstaaten" },
    { "States go by the numbers on the right.","Los estados van con los numeros de la derecha.","Les Etats suivent les chiffres de droite.","Staaten gehen nach den Zahlen rechts." },
    { "War prices back east","Precios de guerra","Prix de guerre","Kriegspreise im Osten" },
    { "Tax a farm","Impuesto por granja","Impot par ferme","Steuer je Hof" },
    { "The tariff and war prices go by the percent on the left. Taxes go by the dollars on the right, at 1800 prices.","El arancel y los precios de guerra van con el porcentaje de la izquierda. Los impuestos, con los dolares de la derecha, a precios de 1800.","Le tarif et les prix de guerre suivent les pourcentages a gauche. Les impots suivent les dollars a droite, aux prix de 1800.","Zoll und Kriegspreise gehen nach den Prozent links. Steuern nach den Dollar rechts, zu Preisen von 1800." },
    { "Every war so far, newest first","Todas las guerras, la mas nueva primero","Toutes les guerres, la plus recente d'abord","Alle Kriege, der neueste zuerst" },
    { "Congress, the wars and the states all change what your crops sell for and what your farms cost to run.","El Congreso, las guerras y los estados cambian lo que valen tus cosechas y lo que cuestan tus granjas.","Le Congres, les guerres et les Etats changent le prix de tes recoltes et le cout de tes fermes.","Kongress, Kriege und Staaten aendern, was deine Ernte bringt und was deine Hoefe kosten." },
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
