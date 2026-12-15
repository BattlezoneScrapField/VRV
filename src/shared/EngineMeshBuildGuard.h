#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>

namespace vrv { namespace meshbuild {
// T-1101. MeshRoot (vtable RVA 0x3f1098) slot 11 at RVA 2eb860 draws one mesh
// object. It runs on the main thread and on the render helper thread (per
// thread scratch buffers at 0x6780420 + 0x1900 * thread), and one MeshRoot
// is shared by every object with that model. Two lazy builds sit in it. Each
// sets its bit in [root+0x328] first, without a lock, and then builds:
//   2eb8f4: bit 0x40, 2ecb40 frees and rebuilds the per-group index arrays
//           at [root+0x404] (the arrays are read later at 2ec34f);
//   2ec570: bit 0x80 (2ec550, called at 2ec274), 2ec6f0 frees and rebuilds
//           [root+0x598].
// When many objects with a model not drawn yet appear at once (120 on 120,
// T-1094 Wave IV), the second thread can read the bit before the first one
// sets it and build too, freeing the arrays the first thread is filling (AV
// at 2ecc65), or see the bit set and draw from arrays that are not filled.
// The guard keeps the stock builders and replaces each test-set-call with a
// call to Build: the bit is tested again under one lock and set (atomically)
// only after the build, so a draw that sees it sees finished arrays.
// The guard removes this race only. It is not proved to be the cause of any
// crash, and CheckGroups below only reports group data the stock builder
// cannot hold; it does not stop that build.
//
// T-1106 (audit VI, wave I): each site is one nativepatch::PageTransaction.
// The site and its original bytes are recorded before the first write, so a
// refused flush or protection call leaves an owner that knows what it wrote
// and what it owes: the original bytes go back, the debt is retried, and the
// guard reports Pending, Partial or Conflict instead of "inactive" while any
// byte or debt of its own remains. A second site that fails rolls the first
// one back. The DLL that holds the Build functions is pinned before the first
// write, so a site that keeps its call never points into an unloaded module.
constexpr DWORD FlagsOffset=0x328;
constexpr DWORD GroupSiteRva=0x2eb8f4,GroupBuildRva=0x2ecb40;
constexpr DWORD EdgeSiteRva=0x2ec570,EdgeBuildRva=0x2ec6f0;
constexpr LONG GroupBit=0x40,EdgeBit=0x80;
// T-1106 (wave IV): the arrays each build owns. Only the builders (2ecb77/
// 2ecb9d, 2ec711/2ec74c), the constructor (2ef405/2ef417, right after it
// clears the bits) and the destructor (2ef5bc/2ef5d9) store these pointers,
// and only the two guarded sites call the builders (raw call scan of the
// capture). Other stock code writes [root+0x328] without a lock: the bit 0x20
// build at 2ede04-2ede14 and 2ee2f5-2ee2fe (load, or, store; reached from
// collision and query code, not from the draw), `or [edi+328h],10h` at
// 2e674a. (The xor-and-xor at 2e30a3 and 2e348e sets bit 2 of a MeshRoot
// just made by the constructor, before any draw.) A load/or/store can write
// back a value read before the guard published its bit: the bit is lost. The stock
// draw would then rebuild and free the arrays under a thread that reads them.
// Under the lock, a clear bit over a non-null array pointer means an earlier
// build finished: the guard sets the bit again and does not rebuild.
constexpr DWORD GroupArrays=0x404,EdgeArrays=0x598;
// test dl,40h; jne 2eb907; or edx,40h; mov [ecx+328h],edx; call 2ecb40
constexpr unsigned char GroupSite[19]={0xf6,0xc2,0x40,0x75,0x0e,0x83,0xca,0x40,0x89,0x91,0x28,0x03,0,0,0xe8,0x39,0x12,0,0};
// mov eax,[edi+328h]; test al,al; js 2ec58a; or eax,80h; mov [edi+328h],eax; call 2ec6f0
constexpr unsigned char EdgeSite[26]={0x8b,0x87,0x28,0x03,0,0,0x84,0xc0,0x78,0x10,0x0d,0x80,0,0,0,0x89,0x87,0x28,0x03,0,0,0xe8,0x66,0x01,0,0};
// Builder prologues up to the first relocated operand.
constexpr unsigned char GroupBuild[6]={0x55,0x8b,0xec,0x83,0xec,0x54};
constexpr unsigned char EdgeBuild[14]={0x55,0x8b,0xec,0x83,0xec,0x38,0x53,0x8b,0xd9,0x56,0x57,0x89,0x5d,0xe0};
// After `call Build` (5 bytes) a short jump to the stock join point; the
// rest is never reached. ECX holds the MeshRoot at both sites; EAX, EDX and
// the flags are dead at the join (the stock build clobbers them).
constexpr int GroupJoin=sizeof(GroupSite),EdgeJoin=sizeof(EdgeSite);

// The group data 2ecb40 indexes: [root+0x378] faces of 0x14 bytes at
// [root+0x388] (u16 group at +0), [root+0x390] groups of 0x10 bytes at
// [root+0x398] (u32 index count at +8). The builder keeps 32 pointers and
// 32 u16 fill counters and writes three indices per face of a group.
enum class Shape {Good,TooManyGroups,GroupOutOfRange,GroupOverfilled};
struct GroupReport {Shape shape=Shape::Good;unsigned groups=0,faces=0,face=0,group=0;};
inline GroupReport CheckGroups(const unsigned char* faces,unsigned faceCount,const unsigned char* groups,unsigned groupCount) {
    GroupReport report;report.groups=groupCount;report.faces=faceCount;
    if(groupCount>32) {report.shape=Shape::TooManyGroups;return report;}
    unsigned filled[32]={};
    for(unsigned f=0;f<faceCount;++f) {
        std::uint16_t group=0;std::memcpy(&group,faces+f*0x14,2);
        report.face=f;report.group=group;
        if(group>=groupCount) {report.shape=Shape::GroupOutOfRange;return report;}
        std::uint32_t count=0;std::memcpy(&count,groups+group*0x10+8,4);
        filled[group]+=3;
        if(filled[group]>count || filled[group]>0xffff) {report.shape=Shape::GroupOverfilled;return report;}
    }
    report.face=report.group=0;
    return report;
}

struct Stats {
    volatile LONG groupBuilds=0,edgeBuilds=0,helperBuilds=0,waited=0,badGroups=0;
    // A bit lost to a stale stock store, set again without a rebuild.
    volatile LONG lostBits=0;
    // A non-null array without a recorded completion: rebuilt instead of
    // drawn, because a partly filled build cannot be told from a finished one.
    volatile LONG reclaimed=0;
    // A growable completion table: growths, refused allocations and builds
    // whose bit could not be published from a table record.
    volatile LONG completionGrowths=0,completionExhausted=0,degradedBuilds=0;
    // Bits published from the small completion journal when the table could
    // not keep a record (VRV-812): a degraded build that is not repeated.
    volatile LONG degradedBits=0;
    // VRV-813: a completed build that neither the table nor the journal could
    // record (completionDropped), and a lost bit over such a build set again
    // without a rebuild because no fault is unaccounted for (droppedBits).
    // faultedBuilds: stock builds that did not return (a fault the engine
    // caught); faultsDropped: such a fault the fault set had no room for.
    volatile LONG completionDropped=0,droppedBits=0,faultedBuilds=0,faultsDropped=0;
    GroupReport lastBad;
    const void* lastBadRoot=nullptr;
};

// The two sites on their pages (one transaction each).
constexpr DWORD GroupPageRva=GroupSiteRva&~0xfffu,EdgePageRva=EdgeSiteRva&~0xfffu;
static_assert(GroupPageRva!=EdgePageRva,"the sites lie on two pages");
using Site=nativepatch::PageTransaction<1,32>;

// What the guard holds, from its two transactions.
//  Inactive - both sites carry the stock bytes, nothing owed.
//  Active   - both sites carry the guard, verified, nothing owed.
//  Partial  - one site carries the guard, the other the stock bytes; a
//             rollback was refused and is retried by Remove or Install.
//  Pending  - a protection or cache flush is owed (bytes verified); retried.
//  Conflict - a site carries bytes the guard did not write; never written
//             again, only its debts are settled.
enum class Status {Inactive,Active,Partial,Pending,Conflict};
inline const char* Name(Status status) {
    switch(status) {
    case Status::Inactive: return "inactive";
    case Status::Active: return "active";
    case Status::Partial: return "one site guarded (rollback pending)";
    case Status::Pending: return "protection or flush owed";
    case Status::Conflict: return "ownership conflict";
    }
    return "?";
}
// Why the last Install wrote nothing or did not finish.
enum class Refusal {None,Engine,Signature,OtherGuard,Pin,Write,Held};
inline const char* Describe(Refusal refusal) {
    switch(refusal) {
    case Refusal::None: return "active (one lock, bit after the build)";
    case Refusal::Engine: return "unavailable (not the public 2.0.185 engine)";
    case Refusal::Signature: return "unavailable (site or builder bytes differ; nothing written)";
    case Refusal::OtherGuard: return "held by another module's guard (its patch stays in effect; nothing written)";
    case Refusal::Pin: return "unavailable (could not pin this DLL; nothing written)";
    case Refusal::Write: return "refused (a page write, flush or protection call failed; own bytes rolled back where allowed)";
    case Refusal::Held: return "refused (an earlier patch or debt of this guard is not settled yet)";
    }
    return "?";
}

class Guard {
    using Builder=void(__thiscall*)(void*);
    inline static unsigned char* image_=nullptr;
    inline static SRWLOCK lock_=SRWLOCK_INIT;
    inline static Stats stats_;
    inline static DWORD mainThread_=0;
    inline static wchar_t log_[520]={};
    inline static bool pinned_=false;
    Site group_{},edge_{};
    Refusal refusal_=Refusal::None;

    // The engine's own data; a mesh it cannot read is left to the builder.
    static bool ReadGroups(const unsigned char* root,GroupReport& report) {
        __try {
            const unsigned faceCount=*reinterpret_cast<const unsigned*>(root+0x378);
            const unsigned groupCount=*reinterpret_cast<const unsigned*>(root+0x390);
            const auto* faces=*reinterpret_cast<const unsigned char* const*>(root+0x388);
            const auto* groups=*reinterpret_cast<const unsigned char* const*>(root+0x398);
            if((faceCount && !faces) || (groupCount && !groups)) return false;
            report=CheckGroups(faces,faceCount,groups,groupCount);
            return true;
        } __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {
            return false;
        }
    }
    // Written at once with plain Win32: the stock build that follows may fault.
    static void Note(const void* root,const GroupReport& report) {
        if(!log_[0]) return;
        static const char* const kShape[]={"good","more than 32 groups","face group out of range","group over its index count"};
        char line[256];
        const int length=sprintf_s(line,"Mesh build guard: MeshRoot %p has bad group data (%s; %u groups, %u faces, face %u group %u)\r\n",
            root,kShape[static_cast<int>(report.shape)],report.groups,report.faces,report.face,report.group);
        if(length<=0) return;
        const HANDLE file=CreateFileW(log_,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(file==INVALID_HANDLE_VALUE) return;
        DWORD written=0;WriteFile(file,line,static_cast<DWORD>(length),&written,nullptr);CloseHandle(file);
    }
    // A build is complete only when the stock builder returned. A non-null
    // array alone is not evidence: the builder stores its pointers
    // (2ecb77/2ecb9d, 2ec711/2ec74c) before it fills them, so a fault during
    // population leaves a partly initialized mesh behind the same pointer.
    // Every guard build is marked InProgress before the call and Completed
    // only after it returns. The table is written only under lock_.
    //
    // Lifecycle and address reuse: an InProgress mark overwrites any stale
    // Completed mark for the same (root, bit), so a MeshRoot recycled at the
    // same address cannot inherit a completion from its predecessor once it
    // starts a guard build; a fault leaves InProgress, and the next draw
    // rebuilds. The table is cleared on every mission install, including the
    // fast path where a previous mission left the sites verified.
    //
    // Capacity: the table grows (load factor 0.7) up to the process heap's
    // limit, so a fixed-size overflow cannot make an unrecorded array look
    // complete. If an allocation is refused, a build is still recorded in the
    // bounded completion journal below, so a refused growth costs one rebuild
    // per mesh, not one rebuild per draw; only a build that never returned
    // leaves the bit clear. The degraded state is counted and named at
    // mission end. No unconditional per-frame scan: lookups are open-addressing
    // probes under the same build lock.
    struct Completed {const void* root;LONG bit;unsigned char state;}; // 1 in progress, 2 completed
    // VRV-812: the journal a refused completion-table growth falls back to. It
    // is a fixed array in this module, so it needs no allocation. A build start
    // clears its entry and a completed build sets it, exactly like the table:
    // a faulted rebuild therefore can never leave a journal entry behind, and
    // a completed build can publish its bit without the table. It cannot be
    // larger than the table, so it is cleared at every mission install along
    // with the records; a root address reused inside one mission is covered by
    // the same InProgress rule the table uses.
    //
    // VRV-813: the journal holds only completions the table could not record,
    // and an entry is never displaced by a later build: the T-1111 ring wrote
    // every completion and let the 257th push a degraded one out, after which
    // a lost bit over that finished mesh rebuilt it (the builder frees the
    // arrays first) while a draw that read the bit before the loss could still
    // be reading them. When the journal is full the completion is counted as
    // dropped instead. A dropped completion is still told apart from a partly
    // filled mesh by the fault set below: every guard build either returns
    // (complete) or ends abnormally (recorded as faulted), so with no fault
    // unaccounted for, a non-null array without a record is a finished build.
    // VRV-814: the ordinary path (the table keeps a record) never touches the
    // journal or the fault set; both are scanned only while they hold entries.
    static constexpr size_t kRecentBuilds=256;
    struct RecentBuild {const void* root;LONG bit;};
    inline static RecentBuild recent_[kRecentBuilds]={};
    inline static size_t recentUsed_=0;
    // Set when a completed build had no table record and no journal room in
    // this mission; cleared with the records at every mission install.
    inline static bool completionDropped_=false;
    static bool Forget(RecentBuild* set,size_t& used,const void* root,LONG bit) {
        for(size_t i=0;i<used;++i) {
            if(set[i].root==root&&set[i].bit==bit) {set[i]=set[--used];set[used]={};return true;}
        }
        return false;
    }
    static bool Holds(const RecentBuild* set,size_t used,const void* root,LONG bit) {
        for(size_t i=0;i<used;++i) if(set[i].root==root&&set[i].bit==bit) return true;
        return false;
    }
    static void ForgetRecent(const void* root,LONG bit) {if(recentUsed_) Forget(recent_,recentUsed_,root,bit);}
    static void RememberRecent(const void* root,LONG bit) {
        if(Holds(recent_,recentUsed_,root,bit)) return;
        if(recentUsed_<kRecentBuilds) {recent_[recentUsed_++]={root,bit};return;}
        completionDropped_=true;
        InterlockedIncrement(&stats_.completionDropped);
    }
    static bool RecentCompleted(const void* root,LONG bit) {return recentUsed_&&Holds(recent_,recentUsed_,root,bit);}
    // VRV-813: stock builds that did not return. Kept across mission installs
    // (a partly filled mesh can outlive a mission boundary); an entry goes when
    // the same (root, bit) completes a build, which also covers a recycled
    // address: a new MeshRoot starts with null arrays, so its first draw
    // builds. A fault the set has no room for is remembered for good: from
    // then on no unrecorded array can be trusted.
    static constexpr size_t kFaultedBuilds=64;
    inline static RecentBuild faulted_[kFaultedBuilds]={};
    inline static size_t faultedUsed_=0;
    inline static bool faultsDropped_=false;
    static void RememberFault(const void* root,LONG bit) {
        InterlockedIncrement(&stats_.faultedBuilds);
        if(Holds(faulted_,faultedUsed_,root,bit)) return;
        if(faultedUsed_<kFaultedBuilds) {faulted_[faultedUsed_++]={root,bit};return;}
        faultsDropped_=true;
        InterlockedIncrement(&stats_.faultsDropped);
    }
    // Every build that might have left a partly filled array is accounted for.
    static bool FaultsAccounted(const void* root,LONG bit) {return !faultsDropped_&&!Holds(faulted_,faultedUsed_,root,bit);}
    struct CompletionInfo {size_t capacity,used,bytes;LONG growths,exhausted,degraded,degradedBits,dropped,droppedBits;size_t journal;};
#ifdef VRV_MESHBUILD_TEST_INITIAL_SLOTS
    static constexpr size_t kInitialSlots=VRV_MESHBUILD_TEST_INITIAL_SLOTS;
#else
    static constexpr size_t kInitialSlots=1024;
#endif
    inline static Completed* completed_=nullptr;
    inline static size_t completedCapacity_=0,completedUsed_=0;
    inline static bool completionExhausted_=false;
    static size_t CompletedSlot(size_t capacity,const void* root,LONG bit) {
        const auto key=(reinterpret_cast<std::uintptr_t>(root)>>4)^(static_cast<std::uintptr_t>(bit)*2654435761u);
        return static_cast<size_t>(key)&(capacity-1);
    }
    static const Completed* FindCompleted(const void* root,LONG bit) {
        if(!completed_||!completedCapacity_) return nullptr;
        const size_t slot=CompletedSlot(completedCapacity_,root,bit);
        for(size_t n=0;n<completedCapacity_;++n) {
            const Completed& c=completed_[(slot+n)&(completedCapacity_-1)];
            if(!c.root) return nullptr;
            if(c.root==root&&c.bit==bit) return &c;
        }
        return nullptr;
    }
    static bool GrowCompleted() {
        const size_t next=completedCapacity_?completedCapacity_*2:kInitialSlots;
#ifdef VRV_MESHBUILD_TEST_GROWTH_FAIL
        if(completedCapacity_) {
            completionExhausted_=true;
            InterlockedIncrement(&stats_.completionExhausted);
            return false;
        }
#endif
        if(next<kInitialSlots||next>size_t(1)<<28) {
            completionExhausted_=true;
            InterlockedIncrement(&stats_.completionExhausted);
            return false;
        }
        auto* table=static_cast<Completed*>(HeapAlloc(GetProcessHeap(),0,next*sizeof(Completed)));
        if(!table) {
            completionExhausted_=true;
            InterlockedIncrement(&stats_.completionExhausted);
            return false;
        }
        std::memset(table,0,next*sizeof(Completed));
        size_t used=0;
        if(completed_) {
            for(size_t i=0;i<completedCapacity_;++i) {
                const Completed& c=completed_[i];
                if(!c.root) continue;
                size_t slot=CompletedSlot(next,c.root,c.bit);
                while(table[slot].root) slot=(slot+1)&(next-1);
                table[slot]=c;
                ++used;
            }
            HeapFree(GetProcessHeap(),0,completed_);
        }
        completed_=table;completedCapacity_=next;completedUsed_=used;
        InterlockedIncrement(&stats_.completionGrowths);
        return true;
    }
    static Completed* SlotFor(const void* root,LONG bit) {
        // An existing record must be updatable even when growth is refused:
        // InProgress has to overwrite a recycled root's stale Completed mark.
        if(completedCapacity_) {
            const size_t slot=CompletedSlot(completedCapacity_,root,bit);
            for(size_t n=0;n<completedCapacity_;++n) {
                Completed& c=completed_[(slot+n)&(completedCapacity_-1)];
                if(!c.root) break;
                if(c.root==root&&c.bit==bit) return &c;
            }
        }
        if(!completedCapacity_&&!GrowCompleted()) return nullptr;
        if((completedUsed_+1)*10>=completedCapacity_*7&&!GrowCompleted()) return nullptr;
        const size_t slot=CompletedSlot(completedCapacity_,root,bit);
        for(size_t n=0;n<completedCapacity_;++n) {
            Completed& c=completed_[(slot+n)&(completedCapacity_-1)];
            if(!c.root||(c.root==root&&c.bit==bit)) {
                if(!c.root) ++completedUsed_;
                return &c;
            }
        }
        completionExhausted_=true;
        InterlockedIncrement(&stats_.completionExhausted);
        return nullptr;
    }
    static void MarkCompleted(const void* root,LONG bit) {
        // The build returned: it is no longer a partly filled mesh.
        if(faultedUsed_) Forget(faulted_,faultedUsed_,root,bit);
        if(Completed* c=SlotFor(root,bit)) {c->root=root;c->bit=bit;c->state=2;return;}
        // The journal is the record a refused growth could not keep; it is
        // written only after a build returned, and only when the table had
        // no room (VRV-814).
        RememberRecent(root,bit);
    }
    static void MarkInProgress(const void* root,LONG bit) {
        // A build for this key is starting: any older completion, table or
        // journal, must stop speaking for it before the builder runs.
        ForgetRecent(root,bit);
        if(Completed* c=SlotFor(root,bit)) {c->root=root;c->bit=bit;c->state=1;}
    }
    static void ClearCompleted() {
        // The fast path can run while a draw is in flight (a guard left by a
        // refused removal); growth frees the table under this same lock.
        AcquireSRWLockExclusive(&lock_);
        if(completed_) std::memset(completed_,0,completedCapacity_*sizeof(Completed));
        completedUsed_=0;completionExhausted_=false;
        std::memset(recent_,0,sizeof(recent_));recentUsed_=0;completionDropped_=false;
        ReleaseSRWLockExclusive(&lock_);
    }
    // The stock builder, then the completion mark. A fault unwinds through
    // here before the completion mark and before the bit, so the next draw
    // rebuilds; the unwind records the build as faulted (VRV-813).
    static void CallBuilder(unsigned char* root,LONG bit,DWORD builder) {
        __try {
            reinterpret_cast<Builder>(image_+builder)(root);
        } __finally {
            if(AbnormalTermination()) RememberFault(root,bit);
        }
    }
    static void BuildOnce(unsigned char* root,LONG bit,DWORD builder,volatile LONG& built) {
        if(bit==GroupBit) {
            GroupReport report;
            if(ReadGroups(root,report) && report.shape!=Shape::Good) {
                InterlockedIncrement(&stats_.badGroups);
                stats_.lastBad=report;stats_.lastBadRoot=root;
                Note(root,report);
            }
        }
        MarkInProgress(root,bit);
        CallBuilder(root,bit,builder);
        MarkCompleted(root,bit);
        InterlockedIncrement(&built);
        if(GetCurrentThreadId()!=mainThread_) InterlockedIncrement(&stats_.helperBuilds);
    }
    // Under the lock. A bit set by this guard is published only after a
    // completed build, and that completion is recorded either in the table or
    // (when a growth was refused) in the bounded journal. A clear bit over a
    // non-null array:
    //  - a recorded completion: a stale stock store lost the bit; set it again
    //    without touching the arrays a reader may hold;
    //  - a journaled completion with no table record (VRV-812): the same, from
    //    the record a refused growth could not keep; no rebuild per draw;
    //  - no record because this mission dropped a completion (table and
    //    journal both full, VRV-813) and no faulted build is unaccounted for:
    //    the array is a finished build whose record was dropped; set the bit
    //    again without a rebuild that would free arrays under a reader;
    //  - an in-progress or no completion at all: the build faulted or predates
    //    this guard; rebuild, because a partly filled mesh cannot be told from
    //    a finished one. The journal entry for the key is cleared before the
    //    builder runs, so a fault leaves nothing that could publish it.
    static void Locked(unsigned char* root,volatile LONG* flags,LONG bit,DWORD builder,DWORD arrays,volatile LONG& built) {
        if(*flags&bit) {
            InterlockedIncrement(&stats_.waited);
            return;
        }
        if(*reinterpret_cast<void* const volatile*>(root+arrays)) {
            if(const Completed* c=FindCompleted(root,bit)) {
                if(c->state==2) {
                    InterlockedIncrement(&stats_.lostBits);
                    _InterlockedOr(reinterpret_cast<volatile long*>(flags),bit);
                    return;
                }
                InterlockedIncrement(&stats_.reclaimed);
            } else if(RecentCompleted(root,bit)) {
                InterlockedIncrement(&stats_.degradedBits);
                _InterlockedOr(reinterpret_cast<volatile long*>(flags),bit);
                return;
            } else if(completionDropped_&&FaultsAccounted(root,bit)) {
                InterlockedIncrement(&stats_.droppedBits);
                _InterlockedOr(reinterpret_cast<volatile long*>(flags),bit);
                return;
            } else {
                InterlockedIncrement(&stats_.reclaimed);
            }
        }
        BuildOnce(root,bit,builder,built);
        // BuildOnce returned, so the stock builder returned: the arrays are
        // finished whether or not a record could be kept. Publishing here is
        // what stops a degraded mesh from being rebuilt before every draw
        // (each rebuild frees arrays another thread may be drawing from).
        const Completed* done=FindCompleted(root,bit);
        if(!done||done->state!=2) {
            InterlockedIncrement(&stats_.degradedBuilds);
            if(RecentCompleted(root,bit)) InterlockedIncrement(&stats_.degradedBits);
        }
        _InterlockedOr(reinterpret_cast<volatile long*>(flags),bit);
    }
    static void Build(unsigned char* root,LONG bit,DWORD builder,DWORD arrays,volatile LONG& built) {
        auto* flags=reinterpret_cast<volatile LONG*>(root+FlagsOffset);
        if(*flags&bit) return;
        AcquireSRWLockExclusive(&lock_);
        // The lock goes back however the build ends: an engine that catches a
        // fault in a draw and goes on must not find every later build blocked.
        __try {
            Locked(root,flags,bit,builder,arrays,built);
        } __finally {
            ReleaseSRWLockExclusive(&lock_);
        }
    }
    static void __fastcall BuildGroups(unsigned char* root) {Build(root,GroupBit,GroupBuildRva,GroupArrays,stats_.groupBuilds);}
    static void __fastcall BuildEdges(unsigned char* root) {Build(root,EdgeBit,EdgeBuildRva,EdgeArrays,stats_.edgeBuilds);}

    static void Patch(unsigned char* out,size_t size,const unsigned char* site,const void* target,int join) {
        std::memset(out,0xcc,size);
        out[0]=0xe8;
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(target)-reinterpret_cast<std::uintptr_t>(site+5));
        std::memcpy(out+1,&relative,4);
        out[5]=0xeb;out[6]=static_cast<unsigned char>(join-7);
    }
    // A site that carries a guard patch (call, short jump to the stock join,
    // int3 fill) calling somewhere other than this guard: another VRV mission
    // DLL kept its guard (that DLL pinned itself, so its patch still works).
    static bool OtherGuard(const unsigned char* site,size_t size,int join,const void* own) {
        if(!messages::Readable(site,size) || site[0]!=0xe8 || site[5]!=0xeb || site[6]!=static_cast<unsigned char>(join-7)) return false;
        for(size_t i=7;i<size;++i) if(site[i]!=0xcc) return false;
        std::int32_t relative=0;std::memcpy(&relative,site+1,4);
        return site+5+relative!=own;
    }
    static bool Executable(const unsigned char* at) {
        MEMORY_BASIC_INFORMATION region={};
        return VirtualQuery(at,&region,sizeof(region)) &&
            (region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY));
    }
    // A site back to its stock bytes with nothing owed, or the reason it is not.
    static bool Back(Site& site,nativepatch::LivePage& io) {return site.Idle() || site.Revert(io);}
    bool Refuse(Refusal why) {refusal_=why;return false;}
public:
    // Called on the main thread at a mission boundary, when no draw job runs.
    // True: both sites carry the guard, verified, nothing owed. False: nothing
    // written (Engine, Signature, OtherGuard, Pin), or a write failed and the
    // guard's own bytes went back where the page allowed it (Write), or an
    // earlier patch or debt is still not settled (Held). Refused() says which,
    // Current() what the guard still holds; the next Install or Remove retries.
    bool Install(HMODULE module,const wchar_t* logPath=nullptr) {
        using messages::Readable;
        static_assert(sizeof(void*)==4,"Mesh build guard requires public185 x86");
        nativepatch::LivePage io;
        if(Guarding()) {
            // Read both sites again: a write by someone else since is a conflict.
            group_.Recover(io);edge_.Recover(io);
            if(Guarding()) {
                // A mission boundary: no draw runs, so records from the
                // previous mission cannot bless a recycled MeshRoot.
                if(messages::VerifiedImage(module)!=image_) return Refuse(Refusal::Engine);
                ClearCompleted();
                refusal_=Refusal::None;
                return true;
            }
        }
        // What an earlier install or removal left goes back to stock first.
        if(!Remove()) return Refuse(Refusal::Held);
        auto* image=messages::VerifiedImage(module);if(!image) return Refuse(Refusal::Engine);
        auto* group=image+GroupSiteRva;auto* edge=image+EdgeSiteRva;
        if(OtherGuard(group,sizeof(GroupSite),GroupJoin,reinterpret_cast<const void*>(&BuildGroups)) ||
           OtherGuard(edge,sizeof(EdgeSite),EdgeJoin,reinterpret_cast<const void*>(&BuildEdges))) return Refuse(Refusal::OtherGuard);
        if(!Readable(group,sizeof(GroupSite)) || std::memcmp(group,GroupSite,sizeof(GroupSite)) ||
           !Readable(edge,sizeof(EdgeSite)) || std::memcmp(edge,EdgeSite,sizeof(EdgeSite)) ||
           !Readable(image+GroupBuildRva,sizeof(GroupBuild)) || std::memcmp(image+GroupBuildRva,GroupBuild,sizeof(GroupBuild)) ||
           !Readable(image+EdgeBuildRva,sizeof(EdgeBuild)) || std::memcmp(image+EdgeBuildRva,EdgeBuild,sizeof(EdgeBuild)) ||
           !Executable(group) || !Executable(edge)) return Refuse(Refusal::Signature);
        // Pinned before the first write: a site that keeps its call never
        // points into an unloaded DLL, whatever a later removal manages.
        if(!pinned_) {
            HMODULE pinned=nullptr;
            if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
                reinterpret_cast<LPCWSTR>(&BuildGroups),&pinned)) return Refuse(Refusal::Pin);
            pinned_=true;
        }
        image_=image;mainThread_=GetCurrentThreadId();
        ClearCompleted();
        if(logPath && *logPath) wcsncpy_s(log_,logPath,_TRUNCATE);
        unsigned char groupPatch[sizeof(GroupSite)],edgePatch[sizeof(EdgeSite)];
        Patch(groupPatch,sizeof(groupPatch),group,reinterpret_cast<const void*>(&BuildGroups),GroupJoin);
        Patch(edgePatch,sizeof(edgePatch),edge,reinterpret_cast<const void*>(&BuildEdges),EdgeJoin);
        // Both sites and their reviewed original bytes are recorded before
        // the first write; from here on the transactions own what they write.
        group_.Clear();edge_.Clear();
        if(!group_.AddKnown(image+GroupPageRva,GroupSiteRva-GroupPageRva,GroupSite,groupPatch,sizeof(GroupSite)) ||
           !edge_.AddKnown(image+EdgePageRva,EdgeSiteRva-EdgePageRva,EdgeSite,edgePatch,sizeof(EdgeSite))) {
            group_.Clear();edge_.Clear();
            return Refuse(Refusal::Write);
        }
        if(!group_.Apply(io)) return Refuse(Refusal::Write);
        // The second site failed: the first one goes back as well. A refused
        // rollback stays Partial and is retried.
        if(!edge_.Apply(io)) {Back(group_,io);return Refuse(Refusal::Write);}
        refusal_=Refusal::None;
        return true;
    }
    // Only this guard's own bytes are restored; a site that carries bytes it
    // did not write is never touched. Bits it set stay set, so the stock code
    // never builds a mesh the guard built. False: a site or a debt remains
    // (Current() says which); the next Remove or Install tries again.
    bool Remove() {
        nativepatch::LivePage io;
        const bool edge=Back(edge_,io);
        const bool group=Back(group_,io);
        return edge && group;
    }
    // The guard still holds a byte or a debt of its own, or saw a conflict:
    // Remove has work. Never false while a site carries the guard's call.
    bool Active() const {return !group_.Idle() || !edge_.Idle();}
    // Both sites carry the guard, verified, nothing owed.
    bool Guarding() const {return group_.Applied() && edge_.Applied() && !group_.Owes() && !edge_.Owes();}
    Status Current() const {
        using nativepatch::State;
        if(!Active()) return Status::Inactive;
        if(Guarding()) return Status::Active;
        if(group_.Current()==State::Conflict || edge_.Current()==State::Conflict) return Status::Conflict;
        if(group_.Owes() || edge_.Owes() || group_.Current()==State::Pending || edge_.Current()==State::Pending) return Status::Pending;
        return Status::Partial;
    }
    Refusal Refused() const {return refusal_;}
    const Site& GroupTransaction() const {return group_;}
    const Site& EdgeTransaction() const {return edge_;}
    static const Stats& Counters() {return stats_;}
    static CompletionInfo CompletionTable() {return {completedCapacity_,completedUsed_,completedCapacity_*sizeof(Completed),stats_.completionGrowths,stats_.completionExhausted,stats_.degradedBuilds,stats_.degradedBits,stats_.completionDropped,stats_.droppedBits,recentUsed_};}
    // Open-addressing health of the completion table: probe length per entry
    // (1 is a home slot). Read-only, for measurement and diagnostics; not
    // called on any gameplay path.
    struct ProbeInfo {size_t entries,longest;double average;};
    static ProbeInfo Probes() {
        ProbeInfo info{};
        if(!completed_||!completedCapacity_) return info;
        unsigned long long total=0;
        for(size_t i=0;i<completedCapacity_;++i) {
            const Completed& c=completed_[i];
            if(!c.root) continue;
            const size_t home=CompletedSlot(completedCapacity_,c.root,c.bit);
            const size_t probe=((i+completedCapacity_-home)&(completedCapacity_-1))+1;
            ++info.entries;total+=probe;
            if(probe>info.longest) info.longest=probe;
        }
        if(info.entries) info.average=static_cast<double>(total)/static_cast<double>(info.entries);
        return info;
    }
};
inline Guard guard;
} }
