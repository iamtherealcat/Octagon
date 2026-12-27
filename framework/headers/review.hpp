#pragma once
#include "gpu.hpp"
#include <wincodec.h>
namespace octagon {
// Silent MJPEG, no disk access. Reuse a single video texture across games and seek directly to a frame.
class Review {
    using Packet=std::span<const std::byte>;
    std::vector<Packet> clips[2];
    std::vector<BYTE> pixels;
    int previous=-1;
    ImTextureID image=0;
public:
    bool Start();
    float Duration(int reel)const {return reel<0?15.f:float(clips[reel].size())/30;}
    ImTextureID Frame(rez::Gpu&,int reel,float seconds);
};
}
