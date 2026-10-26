#pragma once
#include "EngineMessages.h"

namespace vrv { namespace maps {
// The empty preparation mission uses the single-player loader. A network
// initialization failure can return to the shell before its first Update.
// Clear only this temporary campaign route as soon as preparation is ready.
inline unsigned char* PreparationShellImage(HMODULE module)
{
    auto* image=messages::VerifiedImage(module);
    const unsigned char entry[]={0x51,0x51,0x68};
    const unsigned char tail[]={0xe8,0x63,0xcf,0x0c,0};
    if(!image || !messages::Readable(image+0x11c425,sizeof(entry)) ||
       !messages::Readable(image+0x11c479,sizeof(tail)) || !messages::Readable(image+0x48ca2c,4) ||
       std::memcmp(image+0x11c425,entry,sizeof(entry)) || std::memcmp(image+0x11c479,tail,sizeof(tail))) return nullptr;
    return image;
}
inline bool ResetPreparationCampaignRoute(HMODULE module)
{
    auto* image=PreparationShellImage(module);
    if(!image) return false;
    auto* page=reinterpret_cast<int*>(image+0x48ca2c);
    if(*page==1) *page=0;
    return true;
}
}}
