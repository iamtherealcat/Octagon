#include "ui.hpp"
namespace octagon {
void Panel(Canvas c,Box r,float hot){
    c.Fill(r,alpha(white,.029f+hot*.035f),8);
    c.Frame(r,alpha(white,.056f+hot*.053f),8);
}
void Tile(Canvas c,Box r,const Shape& shape,const char* name,const char* value){
    Panel(c,r,.14f);
    c.Symbol(r.x+30,r.y+30,shape,lilac,30);
    c.Text(r.x+56,r.y+23,name,white,Body);
    c.Text(r.x+56,r.y+43,value,hex(0xd2cfd6),Count);
}
bool Button(Canvas c,Box r,const Shape& ico,std::string_view text,bool on,float size){
    const auto tag=c.Id("click");
    float focus=c.Ease(c.Id("on"),float(on),14),hot=c.Ease(c.Id("hover"),float(c.Hot(r)),16);
    float down=c.Ease(c.Id("down"),float(c.ctx->pressed==tag),24);
    auto b=r.Grow(-down*1.45f);
    Panel(c,b,hot);
    c.Fill(b,alpha(mix(lilac,hex(0xe4c3f9),hot*.6f),focus),7);
    c.Frame(b,alpha(white,.42f*focus),7);
    auto fg=mix(muted,white,std::max(focus,hot));
    float w=text.empty()?0:c.Width(text,Body)+6;
    auto mid=b.Center();
    c.Symbol(mid.x-w/2,mid.y+down,ico,fg,size);
    if(w>0)c.Text(mid.x+size/2+3,mid.y+down,text,fg,Body,.5f);
    return c.Click(tag,r);
}
void Art::Cover(Canvas c,Box b,float r,float scale)const{
    float ratio=b.w*h/(b.h*w);
    float u=.5f*std::min(1.f,ratio)/scale,v=.5f*std::min(1.f,1/ratio)/scale;
    c.Image(image,b,r,white,{.5f-u,.5f-v},{.5f+u,.5f+v});
}
}
