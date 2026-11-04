#pragma once
// Native TINY (ds) advances in eighths of a HUD unit, rounded upward to
// cover every public185 font scale 1..5. Source: archived ds_6..ds_38.bmf,
// ConfigureInterface CreateFontRedux("TINY", "ds"). See T-568 font evidence.
// A mission whose TINY is another face (the Font Tool's, BZ1 UI's) sets that
// face's advances (FontToolHost: SetTinyAdvances) so VRV's text still fits;
// Stock = true measures with the stock face (the Font Tool's own font).
#include <array>
#include <string>
namespace vrv { namespace uitext {
inline const unsigned char kSTOCK_ADVANCE[95]={
        22,23,34,53,45,68,58,20,26,26,45,45,21,26,23,31,45,45,45,
        45,45,45,45,45,45,45,23,23,45,45,45,36,71,50,52,50,56,44,
        40,56,58,32,23,48,40,71,60,61,47,61,48,42,42,58,48,72,45,
        44,45,26,31,26,44,34,47,44,48,39,48,44,28,42,48,22,22,40,
        22,74,48,47,48,48,32,37,28,48,40,61,42,40,36,29,45,29,45,
};
inline std::array<unsigned char,95> customAdvance{};
inline bool customTiny=false;
inline void SetTinyAdvances(const std::array<unsigned char,95>* advances) {
    customTiny=advances!=nullptr;
    if(advances)customAdvance=*advances;
}
inline int Width(const std::string &text,bool stock=false) {
    const unsigned char* advance=customTiny && !stock?customAdvance.data():kSTOCK_ADVANCE;
    int width=0;
    for(unsigned char c:text)width+=advance[c>=32 && c<=126?c-32:'?'-32];
    return (width+7)/8;
}
inline std::string Fit(const std::string &text,int units,bool stock=false) {
    if(Width(text,stock)<=units && text.size()<=127)return text;
    std::string out=text.substr(0,124);
    while(!out.empty() && Width(out+"...",stock)>units)out.pop_back();
    return units>=Width("...",stock)?out+"...":"";
}
} }
