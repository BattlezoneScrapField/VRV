#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <deque>
#include <limits>
#include <vector>

namespace vrv { namespace orders {
constexpr int OptionCount=98;
struct RuleState {int ready=0;std::array<int,OptionCount> values{};};
inline RuleState rules;
// IFace variables and keyboard input belong to the process, while the engine
// constructs/reloads several mission worlds. A fresh prediction world must
// not overwrite a menu edit waiting for its native history acknowledgement.
struct LocalInputState {
    int team=0,selectionSeen=-1;
    int pendingRevision=0;
    std::array<int,16> appliedRevision{};
    bool ctrlDown=false;
    std::array<int,OptionCount> seen,pending;
    LocalInputState() {seen.fill(-1);pending.fill(-1);}
};
inline LocalInputState localInput;
inline int nextMenuRevision=0; // Local process lifetime; not prediction/save state.
enum class OptionScope { Personal, Team, Commander, Host };
inline OptionScope ScopeOf(int index) {
	if(index==80) return OptionScope::Host; // AI Jet is a shared simulation rule.
	if(index==79 || index==82) return OptionScope::Commander; // AutoBuild cap delay & min scavengers.
	if(index>=74 && index<78) return OptionScope::Team;
    if(index==5 || (index>=25 && index<48) || (index>=53 && index<56) || index>=72)
        return OptionScope::Personal;
    if(index==2 || index==6 || (index>=18 && index<=20) || index==22)
        return OptionScope::Commander;
    if(index==23 || (index>=48 && index<53) || (index>=56 && index<72))
        return OptionScope::Host;
    return OptionScope::Team;
}
inline bool CanEdit(int index,bool host,bool commander) {
    const auto scope=ScopeOf(index);
    return scope==OptionScope::Personal || scope==OptionScope::Team ||
        (scope==OptionScope::Host?host:commander);
}
struct TeamRuleState {int ready=0;std::array<int,OptionCount> values{};};
inline std::array<TeamRuleState,16> teamRules{};
inline int mpiDifficulty=0; // Easy; HNTN retains the lobby choice across save/join.
inline int TeamValue(int team,int index,int fallback) {
    return team>0 && team<16 && index>=0 && index<OptionCount && teamRules[team].ready ? teamRules[team].values[index] : fallback;
}
inline float TeamPercent(int team,int index,float fallback) {
    const int value=TeamValue(team,index,-1);return value<0?fallback:value/100.0f;
}
inline void InitializeTeamRules() {
    for(auto& state:teamRules) if(!state.ready) {state.values=rules.values;state.ready=1;}
}
struct TeamView {int recycler=1,factory=3,priority=2;};
inline std::array<TeamView,16> teamViews{};
// Native type-2 commands with zero recipients are inert in the 185 reader.
// Opcode 63 is reserved by VRV. The engine archives/transmits these records
// with ordinary controls; only its world-zero history replay admits them.
class Stream {
public:
    static constexpr size_t MaxWords=65552, MaxQueued=64, RecordBytes=10;
    static constexpr uint32_t Begin=0x31565256, End=0x45565256;
    struct Delivery {int sender=0,team=0,turn=0;std::vector<int> words;int host=0;};
    struct Partial {int team=0,expected=0;std::vector<int> words;};
private:
    std::deque<std::vector<unsigned char>> outgoing;
    size_t offset=0;
    std::array<Partial,16> partials{};
    std::array<int,16> lastTurns;
    std::vector<Delivery> incoming;
    static uint32_t Word(const unsigned char* p) {uint32_t n;std::memcpy(&n,p,4);return n;}
    static void Record(std::vector<unsigned char>& bytes,uint32_t a,uint32_t b) {
        bytes.push_back(0xbf);bytes.push_back(0);
        for(auto n:{a,b}) for(int i=0;i<4;++i) bytes.push_back(static_cast<unsigned char>(n>>(i*8)));
    }
    void ReceiveRecord(int sender,int team,int turn,uint32_t a,uint32_t b,bool host) {
        auto& p=partials[sender];
        if(a==Begin && b && b<=MaxWords) {p=Partial{};p.team=team;p.expected=static_cast<int>(b);return;}
        if(p.expected && p.team!=team) p=Partial{};
        if(!p.expected) {
            if(a==Begin && b && b<=MaxWords) {p.team=team;p.expected=static_cast<int>(b);p.words.clear();}
            return;
        }
        if(p.words.size()<static_cast<size_t>(p.expected)) {
            p.words.push_back(static_cast<int>(a));
            if(p.words.size()<static_cast<size_t>(p.expected)) p.words.push_back(static_cast<int>(b));
            return;
        }
        if(a==End && b==Digest(p.words) && incoming.size()<MaxQueued)
            incoming.push_back({sender,team,turn,std::move(p.words),host?1:0});
        p=Partial{};
        // A new Begin recovers a truncated transaction after a save/restart.
        if(a==Begin && b && b<=MaxWords) {p.team=team;p.expected=static_cast<int>(b);}
    }
public:
    Stream() {lastTurns.fill((std::numeric_limits<int>::min)());}
    static uint32_t Digest(const std::vector<int>& words) {
        uint32_t n=2166136261u;
        for(int v:words) for(int i=0;i<4;++i) {n^=static_cast<unsigned char>(static_cast<uint32_t>(v)>>(8*i));n*=16777619u;}
        return n;
    }
    bool Queue(const std::vector<int>& words) {
        if(words.empty() || words.size()>MaxWords || outgoing.size()>=MaxQueued) return false;
        for(size_t i=0;i<words.size();i+=2) if(static_cast<uint32_t>(words[i])==Begin) return false;
        std::vector<unsigned char> bytes;bytes.reserve(((words.size()+1)/2+2)*RecordBytes);
        Record(bytes,Begin,static_cast<uint32_t>(words.size()));
        for(size_t i=0;i<words.size();i+=2) Record(bytes,words[i],i+1<words.size()?words[i+1]:0);
        Record(bytes,End,Digest(words));outgoing.push_back(std::move(bytes));return true;
    }
    // Called after native orders are encoded, immediately before archiving.
    // Existing native bytes always have priority; leave their final zero room.
    size_t Append(unsigned char* destination,size_t capacity) {
        size_t written=0;capacity-=capacity%RecordBytes;
        while(capacity && !outgoing.empty()) {
            const auto& front=outgoing.front();const size_t n=(std::min)(capacity,front.size()-offset);
            std::memcpy(destination+written,front.data()+offset,n);written+=n;capacity-=n;offset+=n;
            if(offset==front.size()) {outgoing.pop_front();offset=0;}
        }
        return written;
    }
    bool Receive(int sender,int team,int turn,const unsigned char* bytes,size_t size,bool host=false) {
        if(sender<0 || sender>=16 || team<=0 || team>=16 || !bytes || size>1404) return false;
        // Validate the entire native frame before changing a partial message.
        std::vector<size_t> records;
        for(size_t at=0;at<size;) {
            if(!bytes[at]) {if(at+1!=size) return false;break;}
            if(size-at<2) return false;
            const unsigned type=bytes[at]>>6,count=bytes[at+1];
            const size_t n=type==0?7+4*count:type==1?18+4*count:type==2?10+4*count:2+(bytes[at]&63);
            if(n>size-at) return false;
            if(bytes[at]==0xbf && count==0) records.push_back(at);
            at+=n;
        }
        if(turn==lastTurns[sender]) return true;
        if(turn<lastTurns[sender]) return false;
        lastTurns[sender]=turn;
        for(size_t at:records) ReceiveRecord(sender,team,turn,Word(bytes+at+2),Word(bytes+at+6),host);
        return true;
    }
    std::vector<Delivery> Take() {std::vector<Delivery> result;result.swap(incoming);return result;}
    void Clear() {outgoing.clear();offset=0;partials={};incoming.clear();lastTurns.fill((std::numeric_limits<int>::min)());}
    // Receiver state is common simulation state, including partial selections
    // spanning turns and commands admitted just before a save/join snapshot.
    // The unsent UI queue stays local and is deliberately absent.
    template<class Transfer> bool TransferState(bool loading,Transfer transfer) {
        if(!transfer(lastTurns.data(),16)) return false;
        auto values=[&](std::vector<int>& v) {
            int n=static_cast<int>(v.size());
            if(!transfer(&n,1) || n<0 || n>static_cast<int>(MaxWords)) return false;
            if(loading) v.resize(n);
            return !n || transfer(v.data(),n);
        };
        for(auto& p:partials) {
            if(!transfer(&p.team,1) || !transfer(&p.expected,1) || p.team<0 || p.team>=16 ||
                p.expected<0 || p.expected>static_cast<int>(MaxWords) || !values(p.words) ||
                p.words.size()>static_cast<size_t>(p.expected)) return false;
        }
        int n=static_cast<int>(incoming.size());
        if(!transfer(&n,1) || n<0 || n>static_cast<int>(MaxQueued)) return false;
        if(loading) incoming.resize(n);
        for(auto& d:incoming) if(!transfer(&d.sender,1) || !transfer(&d.team,1) || !transfer(&d.turn,1) || !transfer(&d.host,1) ||
            d.sender<0 || d.sender>=16 || d.team<=0 || d.team>=16 || d.host<0 || d.host>1 || !values(d.words)) return false;
        return true;
    }
};
inline Stream stream;
}}
