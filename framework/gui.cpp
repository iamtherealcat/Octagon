#include "headers/menu.hpp"
#include "headers/host.hpp"
#include "data/ids.h"
#include "settings/catalog.hpp"
namespace octagon {
namespace {
constexpr float height[]={542,542,455,528};
constexpr float width[]={1022,812,812,812};
}
void Fonts(FontSet& f){
    f.gamma=.79f;
    f.cyrillic=true;
    f.Add(Body,FONT_500,14.4f,-.27f);
    f.Add(Small,FONT_400,11.8f,-.08f);
    f.Add(Label,FONT_600,11.7f,-.18f);
    f.Add(Heading,FONT_600,16.3f,-.25f);
    f.Add(Tiny,FONT_500,10.5f,-.18f);
    f.Add(Count,FONT_500,12.5f,-.14f);
}
bool Menu::Start(Gpu& g){
    gpu=&g;
    if(!g.AddShader("tunnel",ResourceText(300)))return false;
    shader=g.Shader("tunnel");
    for(int i=0;i<8;i++){
        art[i].image=g.Load(Resource(200+i),&art[i].w,&art[i].h);
        if(!art[i].image)return false;
    }
    return movie.Start();
}
void Menu::Command(const std::vector<std::string>& args){
    if(args.size()>2 && args[0]=="window"){x=float(atof(args[1].c_str()));y=float(atof(args[2].c_str()));}
}
void Menu::Go(Page target) {
    if(target==page)return;
    if(target==Settings)back=page;
    if(target==Product && page!=Settings){position=0;paused=false;controls=1.6f;}
    last=page;page=target;age=0;
    busy=-1;fullscreen=false;
    fields[2].clear();
}
void Menu::Note(std::string text){message=std::move(text);notice=1.7f;}
void Menu::Auth(Canvas c){
    c.Symbol(215,71,icon::logo,lilac,40);
    c.Fill({180,109,70,14},hex(0x000000),2);
    c.Text(215,135,"Play with confidence.",muted,Small,.5f);
    float open=c.Go(c.Id("signup"),float(signup),{.32f,ease::standard});
    const char* hints[]={"Email","Username","Password"};
    constexpr Shape symbols[]={icon::mail,icon::user,icon::lock};
    for(int i=0;i<3;i++){
        if(!i && open<.01f)continue;
        auto input=c.In(i).Fade(i?1:open).Dead(!i&&!signup);
        Box b{47,151+48*i+24*open,336,40};
        float hover=input.Ease(input.Id("over"),float(input.Hot(b)),14);
        Panel(input,b,hover);
        if(input.Press({b.x,b.y,13,b.h})||input.Press({345,b.y,38,b.h}))ImGui::SetKeyboardFocusHere();
        input.Field(input.Id("value"),{61,b.y,279,40},fields[i],hints[i],white,dim,Body,i==2?ImGuiInputTextFlags_Password:0,60);
        float focus=input.Ease(input.Id("ink"),float(ImGui::IsItemActive()||!fields[i].empty()),15);
        input.Symbol(362,b.y+20,symbols[i],mix(dim,lilac,focus),14);
        input.Frame(b,alpha(lilac,focus*.07f),8);
    }
    float y0=303+open*24,button=223-open*137;
    bool login=Button(c.In("signin"),{47,y0,button,40},icon::login,"Login",!signup);
    bool reg=Button(c.In("register"),{55+button,y0,328-button,40},icon::plus,"Register",signup);
    if((signup&&reg)||(!signup&&login)||(c.live&&ImGui::IsKeyPressed(ImGuiKey_Enter,false)))Go(Catalog);
    else if(login||reg)signup=reg;
    c.Symbol(54,430,icon::date,dim,12);
    c.Text(65,430,"VERSION 1.2",muted,Label);
    c.Text(383,430,"22.07.25",dim,Small,1);
    constexpr int idx[]={0,1,3,4};
    for(int j=0;j<4;j++){
        float row=447+16.f*j;
        art[idx[j]].Cover(c,{47,row-6,12,12},4);
        c.Text(61,row,headlines[j],hex(0xbab5bf),Small);
    }
    auto q=c.Make({423,15,584,436},8,shader);
    c.Effect(q);
    c.Frame({423,15,584,436},alpha(white,.082f),8);
    Tile(c,{423,467,189,60},icon::play,"Launches","45.387");
    Tile(c,{620,467,190,60},icon::users,"Total Users","16.274");
    Tile(c,{818,467,189,60},icon::controller,"Products","6");
}
void Menu::Header(Canvas c){
    Panel(c,{16,16,728,44});
    c.Symbol(38,38,icon::logo,lilac,17);
    c.Disc(61,38,1.3f,dim);
    c.Symbol(79,38,icon::user,lilac,12);
    c.Fill({90,31,96,14},hex(0x000000),2);
    c.Symbol(646,38,icon::date,dim,12);
    c.Text(730,38,"22.08.2025",muted,Body,1);
    if(Button(c.In("settings"),{752,16,44,44},icon::gear,"",page==Settings))Go(page==Settings?back:Settings);
}
void Menu::Library(Canvas c){
    for(int k=0;k<2;k++){
        float top=83+234.f*k;
        c.Symbol(23,top,k?icon::controller:icon::gear,dim,12);
        c.Text(32,top,k?"BATTLE ROYALE":"FPS",muted,Label);
        c.Symbol(753,top,icon::play,dim,10);
        c.Text(795,top,k?"20.186":"25.201",dim,Small,1);
        for(int i=0;i<3;i++){
            int id=k*3+i;
            float begin=ease::outQuint((age-.035f*id)/.51f);
            auto v=c.In(id).At(16+262.5f*i,top+15+(1-begin)*55).Fade(begin);
            Box b{0,0,255,196},picture{12,12,231,126};
            float hover=v.Ease(v.Id("hover"),float(v.Hot(b)),15);
            bool active=id==0||id==2||id==3;
            Panel(v,b,hover);
            art[id].Cover(v,picture,5,1+.065f*hover);
            if(!active){
                v.ctx->gpu->Snapshot(v.dl,18*v.z);
                v.Glass(picture,hex(0x19161c,.81f),4);
                Clip mask(v,picture);
                for(int s=0;s<19;s++)mask.Line(14+16.f*s,12,-10+16.f*s,138,alpha(white,.027f),8);
                mask.Symbol(79,75,icon::shield,dim,14);
                mask.Fill({91,68,93,14},hex(0x000000),2);
            }
            v.Frame(picture,alpha(white,.062f),5);
            v.Text(12,159,names[id],active?white:muted,Body);
            v.Symbol(17,177,icon::play,dim,10);
            v.Text(28,177,count[id],muted,Count);
            bool clicked=Button(v.In("select"),{209,150,34,34},active?icon::play:icon::cart,"",active);
            if(clicked||v.Click(v.Id("card"),b)){
                if(active){chosen=id;Go(Product);}
                else Note("Subscription required");
            }
        }
    }
}
void Menu::Spinner(Canvas c){
    float a=smooth(busy*4)*smooth((10.4f-busy)*3);
    c.Fill({0,0,w,h},alpha(paper,.67f*a),16);
    float offset=smooth(.5f+.5f*cosf(busy*5.2f))*18;
    float angle=busy*2.6f;
    for(int i=0;i<4;i++){
        float r=angle+i*pi*.5f;
        c.Disc(w*.5f+offset*cosf(r),h*.5f+offset*sinf(r),10,alpha(lilac,a*(.55f+.45f*cosf(r*.8f))));
    }
    if(busy>10.4f){busy=-1;Note("Preview completed successfully");}
}
void Menu::Draw(Canvas stage){
    const float dt=stage.ctx->dt;
    age+=dt;elapsed+=dt;notice-=dt;scramble=unit(scramble+dt*1.72f);
    if(busy>=0)busy+=dt;
    if(ImGui::IsKeyPressed(ImGuiKey_Escape,false) || ImGui::IsMouseClicked(3)){
        if(fullscreen)fullscreen=false;
        else if(busy>=0)busy=-1;
        else if(page==Settings)Go(back);
        else if(page==Product)Go(Catalog);
        else if(page==Catalog)Go(Login);
        else if(signup)signup=false;
        else close=true;
    }
    monitor={0,0,stage.ctx->size.x/stage.z,stage.ctx->size.y/stage.z};
    w=stage.Go(stage.Id("width"),width[page],{.41f,ease::standard});
    h=stage.Go(stage.Id("height"),height[page],{.4f,ease::standard});
    auto c=stage.At(x,y);
    if(!fullscreen && c.Drag(c.Id("move"),{0,0,page==Login?417.f:748.f,page==Login?155.f:68.f})){
        x+=c.Mouse().x-c.ctx->grab.x;
        y+=c.Mouse().y-c.ctx->grab.y;
    }
    x=std::clamp(x,0.f,std::max(0.f,monitor.w-w));y=std::clamp(y,0.f,std::max(0.f,monitor.h-h));
    c=stage.At(x,y);
    if(fullscreen){Video(stage,monitor);return;}
    Box outer{0,0,w,h};
    c.Fill(outer,paper,16);
    c.Gradient(outer,hex(0x211c28,.68f),none,16,1,.62f);
    c.Gradient(outer,none,hex(0x211c28,.19f),16,.4f,1);
    {
        Clip area(c,outer.Grow(-1));
        auto renderPage=[&](Page pg,float a,float dy,bool dead){
            auto v=area.In(int(pg)).Fade(a).At(0,dy).Dead(dead||busy>=0);
            if(pg==Login)Auth(v);
            else if(pg==Catalog)Library(v);
            else if(pg==Product)Detail(v);
            else Options(v);
        };
        float a=smooth(age/.32f);
        if(a<1 && page!=last)renderPage(last,1-a,-18*a,true);
        renderPage(page,a,(1-a)*22,a<.5f);
        if(page!=Login)Header(area.Dead(busy>=0).Fade(last==Login?a:1));
        if(busy>=0)Spinner(area);
        if(notice>0){
            auto note=area.Fade(smooth(notice*3));
            float tw=note.Width(message,Count)+32;
            note.Fill({w*.5f-tw*.5f,h-55,tw,35},hex(0x2d233a),10);
            note.Text(w*.5f,h-37,message,white,Count,.5f);
        }
    }
    c.Frame(outer,alpha(white,.06f),16);
}
}
