#ifndef MINTSCREEN
#define MINTSCREEN

/* the money page and the trade page. Economy has a button for both */

/* the last 60 years there are numbers for. Returns how many */
int mint_years(int year,int* first) {
    int count=keep_between(year-1800+1,1,NATIONYEARS);
    if (count>1&&!mint.past_pound[count-1]) { count--; }
    *first=1800+bigger(count-60,0);
    return count-(*first-1800);
}

void gui_mint(int year) {
    int first,count=mint_years(year,&first),n,y,side[3],line[NATIONYEARS*2],x;
    const unsigned int law_colors[3]={ GOLD,WHITE,GREEN };
    unsigned int colors[2];
    char t[300];
    for (n=0;n<count;n++) { line[n]=100+mint.past_extra[first-1800+n]/10;line[count+n]=100+(mint.past_extra[first-1800+n]+nation.past_war[first-1800+n])/10; }
    colors[0]=GREEN;colors[1]=RED;
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,GREEN,"Prices because of the money");legend_item(x,GRAPHTOP-15,RED,"and the wars");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,line,2,count,colors,first,"",80);
    /* which money it was, every year */
    for (n=0;n<count;n++) { gfx_rect_fill(GRAPHLEFT+4+n*(GRAPHW-8)/count,GRAPHTOP+137,(GRAPHW-8)/count+1,8,law_colors[mint.past_law[first-1800+n]]); }
    y=GRAPHTOP+150;
    x=legend_item(GRAPHLEFT-20,y,GOLD,"Gold");x=legend_item(x,y,WHITE,"Gold and silver");x=legend_item(x,y,GREEN,"Paper");gfx_draw_raw(x,y,"100 is gold only",GRAY);
    for (n=0;n<count;n++) { line[n]=mint.past_silver[first-1800+n];line[count+n]=160; }
    colors[0]=WHITE;colors[1]=GOLD;
    y=GRAPHTOP+180;
    x=legend_item(GRAPHLEFT-20,y-14,WHITE,"Ounces of silver for one of gold");legend_item(x,y-14,GOLD,"What the mint pays");
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,70,line,2,count,colors,first,"",120);graph_tenths=0;
    y+=92;
    t[0]='\0';text_add(t,"A US dollar is ");text_add(t,mint.law==MONEYGOLD?"gold":mint.law==MONEYSILVER?"gold or silver":"paper");text_add(t," since ");text_add_int(t,mint.since);
    text_add(t,". There's a coin for ");text_add_int(t,mint.backing);text_add(t,"% of the paper money. A $10 gold coin costs $");text_add_int(t,coin_price());text_add(t,".");
    y=econ_note(y,t,WHITE);
    t[0]='\0';
    if (mint.law==MONEYSILVER&&mint.silver>165) { text_add(t,"The mint pays too much for silver, so everybody brings silver and hides their gold. More money, higher prices."); }
    else if (mint.law==MONEYSILVER) { text_add(t,"Silver costs about what the mint pays, so both kinds of coins get used."); }
    else if (mint.law==MONEYGOLD) { text_add(t,"There's only as much money as there is gold. Prices drift down when the country grows faster than the mines."); }
    else { text_add(t,"Nothing stops them from printing more. Debts melt, and so do savings."); }
    y=econ_note(y,t,GRAY)+2;
    gfx_draw_raw(TABLEX,y,"What people want a US dollar to be",GOLD);y+=14;
    money_sides(price_change_rate(),side);
    for (n=0;n<3;n++) {
        gfx_draw_raw(TABLEX,y,money_laws[n],law_colors[n]);gfx_rect_fill(TABLEX+130,y,side[n]*2,9,law_colors[n]);
        t[0]='\0';text_add_int(t,side[n]);text_add(t,"%");if (n==mint.law) { text_add(t,"  now"); } gfx_draw_raw(TABLEX+140+side[n]*2,y,t,WHITE);y+=13;
    }
    econ_note(y+2,"When prices go up people want gold. When they go down and loans get heavy, they want silver or paper.",GRAY);
}

void text_add_millions(char* t,int millions) { text_add(t,"$");if (millions>=1000) { text_add_tenths(t,millions/100);text_add(t," billion"); } else { text_add_int(t,millions);text_add(t," million"); } }

void gui_abroad(int year) {
    int first,count=mint_years(year,&first),n,i,y,line[NATIONYEARS*2],x,base=trade_millions(year),gap;
    unsigned int colors[2];
    char t[300];
    for (n=0;n<count;n++) { line[n]=mint.past_sold[first-1800+n]/10;line[count+n]=mint.past_bought[first-1800+n]/10; }
    colors[0]=GREEN;colors[1]=ORANGE;
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,GREEN,"Sold abroad");x=legend_item(x,GRAPHTOP-15,ORANGE,"Bought abroad");gfx_draw_raw(x,GRAPHTOP-15,"100 is a normal year",GRAY);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,96,line,2,count,colors,first,"",0);
    for (n=0;n<count;n++) { line[n]=mint.past_pound[first-1800+n]/10; }
    colors[0]=CYAN;y=GRAPHTOP+132;
    n=coin;coin=COINDOLLARS;legend_item(GRAPHLEFT-20,y-14,CYAN,"US dollars for a British pound");
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,70,line,1,count,colors,first,"$",30);graph_tenths=0;coin=n;
    y+=92;
    gap=base*(mint.sold-mint.bought)/1000;
    t[0]='\0';text_add(t,"The country sold ");text_add_millions(t,base*mint.sold/1000);text_add(t," and bought ");text_add_millions(t,base*mint.bought/1000);text_add(t,". ");
    if (paper_now()) { text_add(t,"Nobody gives gold for a US dollar, so the pound costs what people say it does."); }
    else if (gap<0) { text_add(t,"The rest goes to London as gold, and money gets tighter here."); }
    else { text_add(t,"The rest comes here as gold, and prices creep up."); }
    y=econ_note(y,t,WHITE)+2;
    gfx_draw_raw(TABLEX,y,"Who buys",GOLD);gfx_draw_raw(TABLEX+76,y,"Share",GRAY);gfx_draw_raw(TABLEX+130,y,"Tax on our crops",GRAY);gfx_draw_raw(TABLEX+276,y,"Mostly wants",GRAY);y+=14;
    for (n=0;n<PARTNERS;n++) {
        gfx_draw_raw(TABLEX,y,partner_table[n].name,partner_table[n].color);
        t[0]='\0';text_add_int(t,partner_table[n].share);text_add(t,"%");gfx_draw_raw(TABLEX+76,y,t,WHITE);
        gfx_rect_fill(TABLEX+130,y,100,9,NAVY);gfx_rect_fill(TABLEX+130,y,smaller(mint.duty[n]*2,100),9,mint.duty[n]>=30?RED:mint.duty[n]>=18?ORANGE:GREEN);
        t[0]='\0';text_add_int(t,mint.duty[n]);text_add(t,"%");gfx_draw_raw(TABLEX+236,y,t,WHITE);
        t[0]='\0';for (i=0;i<2;i++) { if (i) { text_add(t,", "); } text_add(t,good_table[partner_table[n].buys[i]].name); }
        gfx_draw_raw(TABLEX+276,y,t,GRAY);
        if (mint.mad[n]&&year-mint.mad[n]<=8) { gfx_draw_raw(TABLEX+424,y,"Mad",RED); }
        y+=13;
    }
    t[0]='\0';text_add(t,"Our tariff is ");text_add_int(t,nation.tariff);text_add(t,"%. When it goes over 20%, they tax our crops back, and crops sell for less back east.");
    if (mint.corn_law) { text_add(t," Britain quit taxing wheat in ");text_add_int(t,mint.corn_law);text_add(t,"."); }
    econ_note(y+2,t,GRAY);
}

#endif
