#include "../headers/review.hpp"
#include "../headers/host.hpp"
using namespace rez;
namespace octagon {
bool Review::Start(){
    for(int k=0;k<2;++k){
        auto stream=Resource(350+k);
        size_t start=0;
        for(size_t j=1;j<stream.size();j++) {
            if(stream[j-1]==std::byte{255} && stream[j]==std::byte{217}){
                clips[k].push_back(stream.subspan(start,j+1-start));
                start=j+1;
            }
        }
        if(clips[k].empty()||start!=stream.size())return false;
    }
    return true;
}
ImTextureID Review::Frame(Gpu& g,int reel,float seconds){
    const int idx=std::clamp(int(30*seconds),0,int(clips[reel].size())-1);
    const int key=reel*10000+idx;
    if(previous==key)return image;
    const auto packet=clips[reel][idx];
    Ptr<IWICImagingFactory> factory;
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory))))return 0;
    Ptr<IWICStream> stream;
    Ptr<IWICBitmapDecoder> decoder;
    Ptr<IWICBitmapFrameDecode> source;
    Ptr<IWICFormatConverter> convert;
    constexpr UINT W=960,H=540;
    UINT width=0,height=0;
    pixels.resize(W*H*4);
    if(FAILED(factory->CreateStream(&stream)) ||
        FAILED(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<std::byte*>(packet.data())),DWORD(packet.size()))) ||
        FAILED(factory->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder)) ||
        FAILED(decoder->GetFrame(0,&source)) || FAILED(source->GetSize(&width,&height)) || width!=W || height!=H ||
        FAILED(factory->CreateFormatConverter(&convert)) ||
        FAILED(convert->Initialize(source.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)) ||
        FAILED(convert->CopyPixels(nullptr,W*4,UINT(pixels.size()),pixels.data())))return 0;
    if(!image)image=g.Create(W,H,pixels.data());
    else g.Update(image,0,0,W,H,pixels.data());
    previous=key;
    return image;
}
}
