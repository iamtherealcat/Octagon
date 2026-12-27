#pragma once
#include "../headers/canvas.hpp"
#include "../headers/shape.hpp"
namespace octagon {
using namespace rez;
enum Face{Body,Small,Label,Heading,Tiny,Count};
constexpr auto lilac=hex(0xca9deb),muted=hex(0x9b979f),dim=hex(0x514b57),paper=hex(0x110e13),stroke=hex(0x2d2930);
namespace icon {
constexpr auto logo=Outline(2.15f,"M1 1V23H16 M4.5 19.5V1H23V23H19V19.5H5 M19 16H8 M19 5H8L19 15 M8 10H19");
constexpr auto login=Outline(2.7f,"M2 12H14 M10 7L15 12L10 17 M11 3H18Q21 3 21 6V18Q21 21 18 21H11");
constexpr auto plus=Outline(2.4f,"M11 5A8 8 0 1 0 19 13 M18 2V10M14 6H22 M6 18Q10 10 16 18 M11 8A2 2 0 1 0 11.01 8Z");
constexpr auto back=Outline(2,"M21 12H3M10 5L3 12L10 19");
constexpr auto user=Solid("M12 2A4 4 0 1 0 12.01 2Z M4 17C4 11 20 11 20 17C20 23 4 23 4 17");
constexpr auto users=Solid("M8 2A5 5 0 1 0 8.01 2Z M14 3C22 3 22 12 14 11Q18 7 14 3 M0 18C0 11 17 11 17 18C17 24 0 24 0 18 M17 14C25 14 25 21 18 21Q21 18 17 14");
constexpr auto mail=Shape{24,24,{{"M2 8Q2 4 6 4H18Q22 4 22 8V16Q22 20 18 20H6Q2 20 2 16Z"},{"M6 9Q12 15 18 9",2.5f,1,false,true}}};
constexpr auto lock=Shape{24,24,{{"M2 13Q2 10 6 10H18Q22 10 22 13V18Q22 21 18 21H6Q2 21 2 18Z"},{"M6 12V8C6 0 18 0 18 8V11",2.1f},{"M6 15H8M11 15H13M16 15H18",1.3f,1,false,true}}};
constexpr auto play=Solid("M3 6Q3 0 9 2L20 8Q25 12 20 16L9 22Q3 24 3 18Z");
constexpr auto controller=Shape{24,24,{{"M1 16Q2 2 9 5Q12 7 15 5Q22 2 23 16Q23 23 17 19Q12 15 7 19Q1 23 1 16"},{"M5 11H9M7 9V13M16 11H16.1M19 9H19.1",1.8f,1,false,true}}};
constexpr auto date=Shape{24,24,{{"M2 8Q2 4 6 4H18Q22 4 22 8V18Q22 22 18 22H6Q2 22 2 18Z"},{"M7 2V5 M17 2V5",2.4f},{"M2 10H22M10 18L15 13",2,1,false,true}}};
constexpr auto tick=Outline(2.2f,"M4 13L10 18L20 7");
constexpr auto shield=Shape{24,24,{{"M3 6L12 2L21 6V17L12 23L3 17Z"},{"M8 13L11 16L17 9",2,1,false,true}}};
constexpr auto gear=Shape{24,24,{{"M10 1H14L15 4L18 5L21 4L23 8L21 10V14L23 16L21 20L18 19L15 20L14 23H10L9 20L6 19L3 20L1 16L3 14V10L1 8L3 4L6 5L9 4Z"},{"M12 8A4 4 0 1 0 12.01 8Z",0,1,false,true}}};
constexpr auto refresh=Outline(2,"M19 8A8 8 0 1 0 19 16M19 3V9H13");
constexpr auto cart=Outline(2,"M1 4H4L7 16H19L22 7H6 M8 20H9M17 20H18");
constexpr auto expand=Outline(2.4f,"M3 9V3H9 M15 3H21V9 M21 15V21H15 M9 21H3V15");
constexpr auto sound=Shape{24,24,{{"M2 9H6L12 4V20L6 15H2Z"},{"M15 8Q19 12 15 16M18 5Q25 12 18 19",1.9f}}};
}
void Panel(Canvas,Box,float hot=0);
void Tile(Canvas,Box,const Shape&,const char*,const char*);
bool Button(Canvas,Box,const Shape&,std::string_view,bool on,float size=14);
struct Art{
    ImTextureID image=0;
    int w=1,h=1;
    void Cover(Canvas,Box,float r=4,float scale=1)const;
};
}
