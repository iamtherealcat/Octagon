#pragma once
#include "review.hpp"
#include "../widgets/ui.hpp"
namespace rez{struct FontSet;}
namespace octagon{
void Fonts(FontSet&);
class Menu{
public:
    float x=0,y=0;
    bool close=false,minimised=false;
    Box Window()const {return fullscreen?monitor:Box{x,y,w,h};}
    bool Start(Gpu&);
    void Command(const std::vector<std::string>&);
    void Draw(Canvas);
private:
    enum Page {Login,Catalog,Product,Settings};
    Page page=Login,last=Login,back=Catalog;
    Box monitor{};
    float w=1022,h=542,age=10,elapsed=0,notice=0,busy=-1,position=0,controls=0;
    int shader=-1,chosen=0;
    bool signup=false,fullscreen=false,mutedVideo=false,paused=false,russian=false,priority=true;
    bool switches[8]={true,false,true,false,true,true,true,false};
    std::string fields[3],message;
    float scramble=1;
    ImVec2 previous{};
    Art art[8];
    Review movie;
    Gpu* gpu=nullptr;
    void Go(Page);
    void Note(std::string);
    void Auth(Canvas);
    void Header(Canvas);
    void Library(Canvas);
    void Detail(Canvas);
    void Video(Canvas,Box);
    void Options(Canvas);
    void Spinner(Canvas);
};
}
