#pragma once
#include <cstring>
#include <cstdio>

namespace vrv { namespace chat {
// Public185 chat packets have no sender turn. Carry it inside explicitly
// enabled diagnostic probes; ordinary chat and the native packet stay intact.
inline bool Number(const char*& text,unsigned& value) {
    value=0;int digits=0;
    while(*text>='0' && *text<='9') {
        const unsigned digit=static_cast<unsigned>(*text-'0');
        if(++digits>10 || value>(2147483647U-digit)/10U) return false;
        value=value*10U+digit;++text;
    }
    return digits!=0;
}
inline bool Decode(const char* text,long& turn,unsigned& sequence) {
    if(!text) return false;
    turn=-1;
    if(!std::strncmp(text,"!VRV-PROBE/1:",13)) text+=13;
    else if(!std::strncmp(text,"!VRV-PROBE/2:",13)) {
        text+=13;unsigned encoded=0;
        if(!Number(text,encoded) || *text++!=':') return false;
        turn=static_cast<long>(encoded);
    } else return false;
    return Number(text,sequence) && sequence!=0 && *text=='\0';
}
inline bool Encode(const char* original,long turn,char* output,size_t capacity) {
    if(!original || std::strncmp(original,"!VRV-PROBE/1:",13) || turn<0 ||
       static_cast<unsigned long>(turn)>2147483647UL || !output || !capacity) return false;
    long ignored=-1;unsigned sequence=0;
    if(!Decode(original,ignored,sequence)) return false;
    const int length=std::snprintf(output,capacity,"!VRV-PROBE/2:%ld:%u",turn,sequence);
    return length>0 && static_cast<size_t>(length)<capacity;
}
} }
