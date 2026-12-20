#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

namespace vrv { namespace maps {
// Independent map-only reader. It edits reviewed extension records, never
// reconstructs geometry or consumes a saved game's mission-state stream.
struct Change {size_t offset,size;std::string field;};
struct Conversion {
    std::string bytes,embedded;
    std::vector<Change> changes;
    int version=0;
    size_t objects=0;
};
struct Record {size_t offset,begin,end;unsigned kind,count;};
struct Object {size_t body;std::string name;std::uint32_t sequence;};
inline unsigned U16(const std::string& data,size_t at) {
    return static_cast<unsigned char>(data[at]) | (static_cast<unsigned char>(data[at+1])<<8);
}
inline std::uint32_t U32(const std::string& data,size_t at) {
    return U16(data,at) | (static_cast<std::uint32_t>(U16(data,at+2))<<16);
}
inline std::vector<Record> Records(const std::string& data,size_t start) {
    std::vector<Record> result;
    for(size_t at=start;at<data.size();) {
        if(data.size()-at<3) throw std::runtime_error("truncated BZN record header");
        const unsigned kind=static_cast<unsigned char>(data[at]),count=U16(data,at+1);
        if(kind>14) throw std::runtime_error("unknown BZN record kind");
        const size_t begin=at+3;
        size_t end=begin+count;
        if(kind==13) {
            const auto zero=data.find('\0',begin);
            if(zero==std::string::npos || zero>=end) throw std::runtime_error("unterminated BZN string");
            end=zero+1;
        } else if(count>data.size()-begin) throw std::runtime_error("truncated BZN record payload");
        if(result.size()>=1000000) throw std::runtime_error("too many BZN records");
        result.push_back({at,begin,end,kind,count});at=end;
    }
    return result;
}
inline bool Is(const std::vector<Record>& records,size_t at,unsigned kind,size_t bytes) {
    return at<records.size() && records[at].kind==kind && records[at].end-records[at].begin==bytes;
}
inline bool String(const std::string& data,const std::vector<Record>& records,size_t at,std::string& text,size_t& next) {
    if(!Is(records,at,2,1)) return false;
    const unsigned length=static_cast<unsigned char>(data[records[at].begin]);
    if(!length) {text.clear();next=at+1+(Is(records,at+1,2,0)?1:0);return true;}
    if(!Is(records,at+1,2,length)) return false;
    text=data.substr(records[at+1].begin,length);next=at+2;return true;
}
inline std::vector<Object> Objects(const std::string& data,const std::vector<Record>& records) {
    std::vector<Object> result;
    for(size_t at=0;at<records.size();++at) {
        std::string name;size_t next=0;
        if(!String(data,records,at,name,next) || name.empty() || name.size()>127 || name.find('\0')!=std::string::npos || !Is(records,next,4,4)) continue;
        const auto sequence=U32(data,records[next++].begin);
        if(!Is(records,next,2,1) && !Is(records,next,4,4)) continue;
        ++next;
        if(!(sequence&0x800000)) {std::string label;size_t after=0;if(!String(data,records,next,label,after)) continue;next=after;}
        if(!Is(records,next,1,1) || !Is(records,next+1,8,4) || !Is(records,next+2,12,64)) continue;
        result.push_back({next+3,std::move(name),sequence});
    }
    return result;
}
inline void BinaryChanges(const std::string& data,size_t start,Conversion& conversion) {
    const auto records=Records(data,start);
    const auto objects=Objects(data,records);conversion.objects=objects.size();
    std::string embedded;size_t next=0;
    if(!String(data,records,0,embedded,next)) throw std::runtime_error("missing BZN mission filename");
    conversion.embedded=embedded;
    if(!Is(records,next+3,4,4) || U32(data,records[next+3].begin)!=objects.size())
        throw std::runtime_error("unrecognized BZN object count or object boundaries");
    for(size_t ordinal=0;ordinal<objects.size();++ordinal) {
        const auto& object=objects[ordinal];
        const size_t end=ordinal+1<objects.size()?objects[ordinal+1].body:records.size();
        // The craft prefix (abandoned, ammo, pilot) may follow the class's
        // own fields (turrets, scavengers, the constructor, pilots, Scion
        // spires; T-493): found where its physics follow it, refused only
        // when the body starts with it.
        for(size_t prefix=object.body;prefix<end;++prefix) {
            if(!Is(records,prefix,4,4) || !Is(records,prefix+1,5,4) || !Is(records,prefix+2,5,4) || !Is(records,prefix+3,5,4)) continue;
            std::string pilot;size_t cursor=0;
            if(!String(data,records,prefix+4,pilot,cursor)) continue;
            const size_t first=cursor;
            while(Is(records,cursor,5,4)) ++cursor;
            if((cursor-first!=7 && cursor-first!=8) || !Is(records,cursor,9,12) || !Is(records,cursor+1,9,12) || !Is(records,cursor+2,9,12)) {
                if(prefix==object.body) throw std::runtime_error("unrecognized BZN craft physics sequence");
                continue;
            }
            if(cursor-first==8) conversion.changes.push_back({records[first].offset,records[first].end-records[first].offset,"ejectRatio"});
            break;
        }
        unsigned masks=0;
        for(size_t at=object.body;at<end;++at) {
            if(!Is(records,at,9,12) || !Is(records,at+1,9,12) || !Is(records,at+2,9,12)) continue;
            std::string label;size_t after=0;
            if(!String(data,records,at+3,label,after) || after+5>end || !Is(records,after,2,1) ||
               !Is(records,after+1,3,2) || !Is(records,after+2,3,2) || !Is(records,after+3,4,4) || !Is(records,after+4,3,2)) continue;
            const auto& field=records[after+2];
            conversion.changes.push_back({field.offset,field.end-field.offset,"isDamped"});++masks;
        }
        if(masks>1) throw std::runtime_error("ambiguous BZN damping record");
    }
}
inline void TextChanges(const std::string& data,size_t start,Conversion& conversion) {
    static const std::regex object("(^|\\n)\\[GameObject\\]\\r?\\n");
    static const std::regex pilot("(^|\\n)curPilot =[^\\r\\n]*\\r?\\n");
    static const std::regex ratio("(^|\\n)ejectRatio \\[1\\] =\\r?\\n[^\\r\\n]+\\r?\\n");
    static const std::regex damping("(^|\\n)isDamped \\[1\\] =\\r?\\n[^\\r\\n]+\\r?\\n");
    static const std::regex visible("(^|\\n)isVisible \\[1\\] =\\r?\\n[^\\r\\n]+\\r?\\n$");
    static const std::regex identity("(^|\\n)objClass = [^\\r\\n]+\\r?\\n");
    static const std::regex sequence("(^|\\n)seqno \\[1\\] =\\r?\\n[0-9a-fA-F]+\\r?\\n");
    std::vector<std::pair<size_t,size_t>> sections;
    const auto tail=data.substr(start);
    for(std::sregex_iterator it(tail.begin(),tail.end(),object),end;it!=end;++it)
        sections.push_back({start+static_cast<size_t>(it->position()),start+static_cast<size_t>(it->position()+it->length())});
    conversion.objects=sections.size();
    for(size_t i=0;i<sections.size();++i) {
        const size_t begin=sections[i].second,end=i+1<sections.size()?sections[i+1].first:data.size();
        const auto block=data.substr(begin,end-begin);
        std::smatch p,r,d;
        const bool hasPilot=std::regex_search(block,p,pilot),hasRatio=std::regex_search(block,r,ratio);
        if(hasPilot && (!std::regex_search(block,identity) || !std::regex_search(block,sequence)))
            throw std::runtime_error("incomplete text Craft identity");
        if(hasRatio) {
            const size_t skip=r.str(1).size(),field=static_cast<size_t>(r.position())+skip;
            if(!hasPilot || field!=static_cast<size_t>(p.position()+p.length())) throw std::runtime_error("unrecognized text Craft ejectRatio prefix");
            conversion.changes.push_back({begin+field,static_cast<size_t>(r.length())-skip,"ejectRatio"});
        }
        if(hasPilot) {
            const size_t continuation=hasRatio?static_cast<size_t>(r.position()+r.length()):static_cast<size_t>(p.position()+p.length());
            if(block.compare(continuation,18,"illumination [1] =")!=0) throw std::runtime_error("unrecognized text Craft continuation");
        }
        if(std::regex_search(block,d,damping)) {
            if(!std::regex_search(block,identity) || !std::regex_search(block,sequence)) throw std::runtime_error("incomplete text object identity");
            const size_t skip=d.str(1).size(),field=static_cast<size_t>(d.position())+skip;
            const auto before=block.substr(0,field);
            if(!std::regex_search(before,visible) || block.compare(static_cast<size_t>(d.position()+d.length()),17,"EffectsMask [1] =")!=0)
                throw std::runtime_error("unrecognized text damping prefix");
            conversion.changes.push_back({begin+field,static_cast<size_t>(d.length())-skip,"isDamped"});
        }
    }
}
inline Conversion Convert(const std::string& data) {
    if(data.size()>64U*1024U*1024U) throw std::runtime_error("BZN exceeds conversion limit");
    Conversion result;result.bytes=data;
    const auto prefix=data.substr(0,512);std::smatch version,binary,filename,saveType;
    static const std::regex versionPattern("^version \\[1\\] =\\r?\\n([0-9]+)\\r?\\n");
    static const std::regex binaryPattern("binarySave \\[1\\] =\\r?\\n(true|false)\\r?\\n");
    static const std::regex filenamePattern("msn_filename = ([^\\r\\n]+)");
    static const std::regex savePattern("saveType \\[1\\] =\\r?\\n([0-9]+)\\r?\\n");
    if(!std::regex_search(prefix,version,versionPattern)) return result; // Own catalogue marker, not geometry.
    result.version=std::stoi(version[1].str());
    if(!std::regex_search(prefix,binary,binaryPattern)) throw std::runtime_error("missing BZN binary mode");
    const size_t start=static_cast<size_t>(binary.position()+binary.length());
    const bool isBinary=binary[1].str()=="true";
    if(!isBinary && std::regex_search(prefix,filename,filenamePattern)) result.embedded=filename[1].str();
    if(result.version<1196) {
        if(isBinary) {
            // Only the first string is needed for legacy filename aliases.
            size_t cursor=start;std::vector<Record> first;
            for(int i=0;i<2 && cursor<data.size();++i) {
                if(data.size()-cursor<3) throw std::runtime_error("truncated legacy BZN filename");
                const unsigned kind=static_cast<unsigned char>(data[cursor]),count=U16(data,cursor+1);
                if(count>data.size()-cursor-3) throw std::runtime_error("truncated legacy BZN filename");
                first.push_back({cursor,cursor+3,cursor+3+count,kind,count});cursor+=3+count;
            }
            size_t next=0;String(data,first,0,result.embedded,next);
        }
        return result;
    }
    if(result.version!=1196 && result.version!=1197 && result.version!=1200 && result.version!=1203) throw std::runtime_error("unreviewed newer BZN version");
    if(!std::regex_search(prefix,saveType,savePattern) || saveType[1].str()!="0") throw std::runtime_error("saved-game BZN conversion is forbidden");
    if(isBinary) BinaryChanges(data,start,result);else TextChanges(data,start,result);
    std::sort(result.changes.begin(),result.changes.end(),[](const Change& a,const Change& b){return a.offset<b.offset;});
    result.bytes.clear();size_t previous=0;
    for(const auto& change:result.changes) {
        if(change.offset<previous || change.offset>data.size() || change.size>data.size()-change.offset) throw std::runtime_error("overlapping BZN changes");
        result.bytes.append(data,previous,change.offset-previous);previous=change.offset+change.size;
    }
    result.bytes.append(data,previous,std::string::npos);
    return result;
}
} }
