#include "../headers/menu.hpp"
#include "../settings/catalog.hpp"
namespace octagon {
void Menu::Detail(Canvas c){
    c.Symbol(23,83,icon::back,dim,12);
    c.Text(34,83,russian?"НАЗАД":"BACK",muted,Label);
    if(c.Click(c.Id("back"),{12,68,95,28})){Go(Catalog);return;}
    art[chosen].Cover(c,{16,100,16,16},4);
    c.Text(36,108,names[chosen],white,Heading);
    const auto copy=std::string("Step into the intense, tactical world of ")+names[chosen]+
      " armed with an unrivaled advantage. Our cheat is meticulously crafted for the Source 2 engine, offering a seamless and powerful experience. Gain complete tactical awareness with our crystal-clear ESP, revealing enemy positions, health, and equipment through any obstacle. Beyond core combat, enhance your gameplay with a full-featured Skin Changer to equip any cosmetic you desire.";
    float ty=128;
    for(const auto& row:c.Wrap(copy,301,Small)){c.Text(16,ty,row,muted,Small);ty+=13.1f;}
    Tile(c,{16,312,147,60},icon::play,russian?"Запуски":"Launches",count[chosen]);
    Tile(c,{171,312,147,60},icon::date,russian?"Обновлено":"Updated","22.07.25");
    Tile(c,{16,380,147,60},icon::shield,russian?"Статус":"Status",russian?"Не обнаружен":"Undetected");
    Tile(c,{171,380,147,60},icon::users,russian?"Онлайн":"Online","146");
    Video(c,{334,76,462,260});
    if(Button(c.In("launch"),{334,352,462,40},icon::play,russian?"Запуск":"Launch",true)){
        busy=0;paused=true;
    }
    if(Button(c.In("update"),{334,400,462,40},icon::refresh,russian?"Обновить":"Update",false))
        Note(russian?"Версия актуальна":"Already up to date");
}
void Menu::Video(Canvas c,Box r){
    const int reel=chosen==0?0:chosen==2?1:-1;
    const float duration=reel<0?12.f:movie.Duration(reel);
    float dt=c.ctx->dt;
    ImVec2 m=c.Mouse();
    if(c.live && c.Hot(r) && (m.x!=previous.x||m.y!=previous.y))controls=1.5f;
    previous=m; controls-=dt;
    if(c.live&&!paused)position=fmodf(position+dt,duration);
    ImTextureID image=reel>=0?movie.Frame(*gpu,reel,position):0;
    c.Fill(r,black,8);
    if(fullscreen) {
        float ww=std::min(r.w,r.h*16/9),hh=ww*9/16;
        r={(r.w-ww)*.5f,(r.h-hh)*.5f,ww,hh};
    }
    if(image)c.Image(image,r,fullscreen?0.f:8.f);
    else {
        const int images[]={3,6,7};
        int j=int(position/4)%3;
        float slide=fmodf(position,4.f)*.25f;
        art[images[j]].Cover(c,r,8,1+slide*.12f);
        if(slide>.85f)art[images[(j+1)%3]].Cover(c.Fade(smooth((slide-.85f)/.15f)),r,8);
    }
    c.Frame(r,alpha(white,.13f),8);
    float blend=smooth(c.Tween(c.Id("showControls"),controls>0||paused||c.ctx->active,.15f,.23f));
    auto v=c.At(r.x,r.y).Fade(blend).Dead(blend<.2f);
    v.Gradient({0,0,r.w,76},hex(0x000000,.63f),none,8,0,1);
    v.Gradient({0,r.h-76,r.w,76},none,hex(0x000000,.72f),8,0,1);
    v.Text(16,24,names[chosen],white,Body);
    v.Symbol(22,46,icon::play,white,12);
    v.Text(34,46,"Preview",white,Heading);
    float bottom=r.h-37;
    if(paused)v.Symbol(22,bottom,icon::play,white,15);
    else {v.Fill({17,bottom-5,4,10},white,1);v.Fill({23,bottom-5,4,10},white,1);}
    if(v.Drag(v.Id("scrub"),{10,r.h-26,r.w-20,20}))position=unit((v.Mouse().x-16)/(r.w-32))*duration;
    v.Text(34,bottom,Format("0:%02d / 0:%02d",int(position),int(ceilf(duration))),white,Body);
    v.Fill({16,r.h-20,r.w-32,4},alpha(white,.33f),2);
    v.Fill({16,r.h-20,(r.w-32)*position/duration,4},lilac,2);
    v.Symbol(r.w-43,bottom,icon::sound,white,13);
    if(mutedVideo)v.Line(r.w-49,bottom-7,r.w-37,bottom+7,white,1.3f);
    v.Symbol(r.w-20,bottom,icon::expand,white,14);
    if(v.Click(v.Id("mute"),{r.w-55,bottom-12,23,24}))mutedVideo=!mutedVideo;
    if(v.Click(v.Id("full"),{r.w-32,bottom-12,24,24})||(c.live&&ImGui::IsKeyPressed(ImGuiKey_F,false)))fullscreen=!fullscreen;
    if(c.Click(c.Id("play"),r)||(c.live&&ImGui::IsKeyPressed(ImGuiKey_Space,false)))paused=!paused;
}
}
