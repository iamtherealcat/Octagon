#include "../headers/menu.hpp"
#include "../settings/catalog.hpp"
namespace octagon {
void Menu::Options(Canvas c){
    // Scramble by Unicode code point, keeping multibyte Cyrillic intact while the letters settle.
    auto name=[&](int i){
        std::string text=rows[i][russian?1:0];
        if(scramble>=1)return text;
        std::string result;
        unsigned seed=unsigned(elapsed*24)*127u+unsigned(i)*17u;
        for(size_t k=0;k<text.size();){
            size_t end=k+1;
            while(end<text.size() && (text[end]&0xc0)==0x80)++end;
            seed=1664525u*seed+1013904223u;
            if(float(k)<scramble*text.size()||text[k]==' ')result.append(text,k,end-k);
            else result+=char(35+(seed>>16)%88);
            k=end;
        }
        return result;
    };
    auto section=[&](int title,int first,int total,float top){
        auto v=c.In(title);
        v.Symbol(22,top-16,icon::gear,dim,12);
        v.Text(32,top-16,name(title),muted,Label);
        v.Symbol(790,top-16,icon::refresh,dim,11);
        Panel(v,{16,top,780,16+24.f*total});
        if(v.Click(v.Id("reset"),{766,top-31,30,27}))
            for(int i=first;i<first+total;i++)switches[i]=false;
        for(int i=0;i<total;i++){
            int index=first+i;
            auto cell=v.In(i);
            float row=top+20+i*24.f;
            const Box region{22,row-12,767,24};
            if(cell.Click(cell.Id("flip"),region))switches[index]=!switches[index];
            float check=cell.Go(cell.Id("checked"),float(switches[index]),{.18f,ease::out});
            float h0=cell.Ease(cell.Id("glow"),float(cell.Hot(region)),14);
            cell.Text(28,row,name(title+1+i),mix(dim,white,std::max(check,h0*.62f)),Body);
            cell.Fill({770,row-7,14,14},mix(hex(0x27232a),lilac,check),4);
            cell.Frame({770,row-7,14,14},alpha(white,.08f+.23f*check),4);
            cell.Symbol(777,row,icon::tick,alpha(white,check),11*check+.01f);
        }
    };
    section(0,0,3,98);
    Panel(c,{16,194,548,40});
    c.Text(28,214,name(4),white,Body);
    for(int i=0;i<2;++i){
        auto lang=c.In("language").In(i);
        Box b{i?682.f:572.f,194,i?114.f:102.f,40};
        bool active=int(russian)==i;
        Panel(lang,b,float(lang.Hot(b)));
        lang.Fill(b,alpha(lilac,lang.Ease(lang.Id("selected"),float(active),17)),7);
        Box flag{b.x+14,207,20,14};
        if(i) {
            lang.Fill(flag,white,2);
            lang.Fill({flag.x,212,20,5},hex(0x334fa3));
            lang.Fill({flag.x,217,20,4},hex(0xb13747),2);
        } else {
            lang.Fill(flag,hex(0x22334f),2);
            for(int sign:{-1,1}){
                lang.Line(flag.x,214-sign*6.f,flag.x+20,214+sign*6.f,white,2);
                lang.Line(flag.x,214-sign*6.f,flag.x+20,214+sign*6.f,hex(0xaf515b),.8f);
            }
            lang.Fill({flag.x+8,207,4,14},white);lang.Fill({flag.x,212,20,4},white);
            lang.Fill({flag.x+9,207,2,14},hex(0xa12640));lang.Fill({flag.x,213,20,2},hex(0xa12640));
        }
        lang.Text(b.x+41,214,i?"Русский":"English",active?white:muted,Body);
        if(lang.Click(lang.Id("change"),b)&&!active){russian=i!=0;scramble=0;}
    }
    section(5,3,2,272);
    float k=c.Go(c.Id("width"),float(russian),{.28f,ease::standard});
    Panel(c,{16,344,487+48*k,40});
    c.Text(28,364,name(8),white,Body);
    if(Button(c.In("normal"),{511+48*k,344,142-23*k,40},icon::play,name(9),!priority,12))priority=false;
    if(Button(c.In("high"),{661+25*k,344,135-25*k,40},icon::shield,name(10),priority,12))priority=true;
    section(11,5,3,422);
}
}
