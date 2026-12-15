// Isolated failure handling for EngineApi's recycler can-select vtable slot
// (T-1109/VRV-803): the extracted production functions run against a synthetic
// heap vtable with injected VirtualProtect refusals. A refused unlock writes
// nothing; a refused protection return keeps the slot and the original
// protection so the next restore settles it; an unreachable saved slot keeps
// its record instead of claiming a restore; repeated setup/teardown is clean.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "EngineMessages.h"

static int checks=0;
static void Check(bool ok,const char* what) {
    ++checks;
    if(!ok) {std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}
}
static void VrvLog(const char*,...) {}

namespace fault {
struct Rule {int unlock=0,restore=0;};
static Rule rule;
}
static BOOL WINAPI FaultVirtualProtect(LPVOID at,SIZE_T size,DWORD protection,PDWORD previous) {
    if(protection==PAGE_EXECUTE_READWRITE&&fault::rule.unlock) {
        if(fault::rule.unlock>0) --fault::rule.unlock;
        SetLastError(ERROR_ACCESS_DENIED);
        return FALSE;
    }
    if(protection!=PAGE_EXECUTE_READWRITE&&fault::rule.restore) {
        if(fault::rule.restore>0) --fault::rule.restore;
        SetLastError(ERROR_ACCESS_DENIED);
        return FALSE;
    }
    return VirtualProtect(at,size,protection,previous);
}
// The extracted functions reference these fixture globals.
struct VtablePatch {void** slot=nullptr;void* original=nullptr;DWORD protect=0;};
static VtablePatch recyclerCanSelectPatch[4]={};
bool __fastcall BuildingCanSelect(const unsigned char*);
#define VirtualProtect FaultVirtualProtect
#include "vtable_impl.inc"
#undef VirtualProtect

// The functions only compare this address; it is never dereferenced.
static unsigned char* const kImage=reinterpret_cast<unsigned char*>(0x10000000);
bool __fastcall BuildingCanSelect(const unsigned char*) {return false;}

struct FakeObject {
    unsigned char* memory=nullptr;
    void** vtable=nullptr;
    unsigned char* classPtr=nullptr;
    FakeObject() {
        memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,0x480,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        vtable=static_cast<void**>(VirtualAlloc(nullptr,0x1d8,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        classPtr=static_cast<unsigned char*>(VirtualAlloc(nullptr,0x16e8,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        Check(memory&&vtable&&classPtr,"allocate the synthetic recycler object");
        vtable[0x1d4/4]=kImage+0x156480;
        *reinterpret_cast<void***>(memory)=vtable;
        *reinterpret_cast<unsigned char**>(memory+0x478)=classPtr;
        DWORD old=0;
        Check(VirtualProtect(vtable,0x1d8,PAGE_READONLY,&old)!=FALSE,"protect the fake vtable like .rdata");
    }
    void** Slot() const {return &vtable[0x1d4/4];}
    ~FakeObject() {
        if(classPtr) VirtualFree(classPtr,0,MEM_RELEASE);
        if(vtable) VirtualFree(vtable,0,MEM_RELEASE);
        if(memory) VirtualFree(memory,0,MEM_RELEASE);
    }
};

static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static void Poke(void** slot,void* value) {
    DWORD old=0;
    Check(VirtualProtect(slot,sizeof(void*),PAGE_READWRITE,&old)!=FALSE,"fixture unlocks a vtable slot");
    *slot=value;
    DWORD ignored=0;
    Check(VirtualProtect(slot,sizeof(void*),old,&ignored)!=FALSE,"fixture locks a vtable slot");
}
static void Reset() {
    fault::rule={};
    for(auto& patch:recyclerCanSelectPatch) patch={};
}

int main() {
    // A refused unlock writes no slot and records nothing.
    Reset();
    {
        FakeObject object;
        fault::rule.unlock=-1;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==kImage+0x156480,"a refused unlock leaves the original vtable slot");
        Check(recyclerCanSelectPatch[0].slot==nullptr,"a refused unlock records no patch");
        fault::rule={};
    }
    // A refused protection return keeps the slot and its original protection;
    // a healed restore writes the original and locks the page back.
    Reset();
    {
        FakeObject object;
        fault::rule.restore=-1;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(&BuildingCanSelect),"the patch is applied even when the page return is refused");
        Check(recyclerCanSelectPatch[0].slot==object.Slot()&&recyclerCanSelectPatch[0].original==kImage+0x156480,
            "the refused return keeps the slot and its original");
        const DWORD savedProtection=recyclerCanSelectPatch[0].protect;
        Check(savedProtection==PAGE_READONLY,"the original .rdata protection is recorded");
        fault::rule={};
        RestoreRecyclerCanSelect();
        Check(*object.Slot()==kImage+0x156480,"the healed restore writes the original slot");
        Check(recyclerCanSelectPatch[0].slot==nullptr,"the settled restore drops its record");
        MEMORY_BASIC_INFORMATION region={};
        Check(VirtualQuery(object.Slot(),&region,sizeof(region))&&region.Protect==savedProtection,
            "the healed restore puts the original protection back");
    }
    // Two transient refusals are retried within LockVtableSlot's three attempts.
    Reset();
    {
        FakeObject object;
        fault::rule.restore=2;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(&BuildingCanSelect),"a two-call refused return is retried");
        Check(recyclerCanSelectPatch[0].protect==PAGE_READONLY,"the retry still restores the .rdata protection");
        Check(Protection(object.Slot())==PAGE_READONLY,"the page is read-only after the retry");
        fault::rule={};
        Check(RestoreRecyclerCanSelect()&&recyclerCanSelectPatch[0].slot==nullptr,"the retried patch restores cleanly");
    }
    // Three refusals are a debt the next restore settles.
    Reset();
    {
        FakeObject object;
        fault::rule.restore=3;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(&BuildingCanSelect)&&recyclerCanSelectPatch[0].slot!=nullptr,
            "a persistent refused return keeps the slot and record");
        fault::rule={};
        Check(RestoreRecyclerCanSelect()&&recyclerCanSelectPatch[0].slot==nullptr,"the debt settles on the next restore");
        Check(Protection(object.Slot())==PAGE_READONLY,"the debt settles to the original protection");
    }

    // An unreachable saved slot is not silently discarded.
    Reset();
    {
        auto* object=new FakeObject;
        PatchRecyclerCanSelect(object->memory,kImage);
        Check(recyclerCanSelectPatch[0].slot!=nullptr&&*object->Slot()==reinterpret_cast<void*>(&BuildingCanSelect),
            "the patch is active before the slot disappears");
        VirtualFree(object->vtable,0,MEM_RELEASE);
        object->vtable=nullptr;
        RestoreRecyclerCanSelect();
        Check(recyclerCanSelectPatch[0].slot!=nullptr,"an unreadable saved slot keeps its record");
        delete object;
        Reset();
    }
    // Repeated setup and teardown stays clean and idempotent.
    Reset();
    for(int cycle=0;cycle<4;++cycle) {
        FakeObject object;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(&BuildingCanSelect),"each cycle patches the slot");
        RestoreRecyclerCanSelect();
        Check(*object.Slot()==kImage+0x156480&&recyclerCanSelectPatch[0].slot==nullptr,"each cycle restores and clears");
        RestoreRecyclerCanSelect();
        Check(recyclerCanSelectPatch[0].slot==nullptr,"repeated restore after teardown is harmless");
    }
    // A slot another writer owns is left alone.
    Reset();
    {
        FakeObject object;
        Poke(object.Slot(),reinterpret_cast<void*>(0x1234));
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(0x1234)&&recyclerCanSelectPatch[0].slot==nullptr,
            "a slot that is not the stock entry is never replaced");
    }
    // VRV-810: the original value lands, the protection return is refused. The
    // next restore must recognise its own half-finished teardown, write the
    // slot no second time, and settle with the exact original protection.
    Reset();
    {
        FakeObject object;
        PatchRecyclerCanSelect(object.memory,kImage);
        Check(*object.Slot()==reinterpret_cast<void*>(&BuildingCanSelect),"the patch is active before the teardown");
        fault::rule.restore=-1;
        Check(!RestoreRecyclerCanSelect(),"a teardown whose protection return is refused is not done");
        Check(*object.Slot()==kImage+0x156480,"the original slot value is already back");
        Check(recyclerCanSelectPatch[0].slot==object.Slot()&&recyclerCanSelectPatch[0].original==kImage+0x156480,
            "the record stays for the owed protection return");
        Check(Protection(object.Slot())==PAGE_EXECUTE_READWRITE,"the refused return leaves the page writable");
        const void* const afterFirstAttempt=*object.Slot();
        Check(!RestoreRecyclerCanSelect()&&*object.Slot()==afterFirstAttempt&&afterFirstAttempt==kImage+0x156480,
            "a repeated attempt under the same refusal still owes only the return");
        Check(recyclerCanSelectPatch[0].slot==object.Slot(),
            "and never rewrites the slot or drops the record");
        fault::rule={};
        Check(RestoreRecyclerCanSelect()&&recyclerCanSelectPatch[0].slot==nullptr,
            "the healed retry settles its own partial teardown");
        Check(*object.Slot()==kImage+0x156480&&Protection(object.Slot())==PAGE_READONLY,
            "the settled teardown leaves the original value and protection");
        Check(RestoreRecyclerCanSelect(),"a settled teardown is idempotent");
    }
    // VRV-810: a value this guard never wrote is preserved, and the record
    // settles instead of reporting the same conflict on every later mission.
    Reset();
    {
        FakeObject object;
        PatchRecyclerCanSelect(object.memory,kImage);
        Poke(object.Slot(),reinterpret_cast<void*>(0x1234));
        Check(RestoreRecyclerCanSelect()&&recyclerCanSelectPatch[0].slot==nullptr,
            "a foreign slot value is kept and the record settles");
        Check(*object.Slot()==reinterpret_cast<void*>(0x1234),"the foreign value is untouched");
        Check(RestoreRecyclerCanSelect(),"the settled conflict is idempotent");
    }
    // VRV-810: a foreign value with the protection return still owed: the
    // value stays, the debt stays, and the healed retry settles both.
    Reset();
    {
        FakeObject object;
        PatchRecyclerCanSelect(object.memory,kImage);
        Poke(object.Slot(),reinterpret_cast<void*>(0x5678));
        fault::rule.restore=-1;
        Check(!RestoreRecyclerCanSelect()&&*object.Slot()==reinterpret_cast<void*>(0x5678)&&recyclerCanSelectPatch[0].slot!=nullptr,
            "a foreign value with a refused return is preserved and the record kept");
        fault::rule={};
        Check(RestoreRecyclerCanSelect()&&recyclerCanSelectPatch[0].slot==nullptr,
            "the retried return settles the record without a slot write");
        Check(*object.Slot()==reinterpret_cast<void*>(0x5678)&&Protection(object.Slot())==PAGE_READONLY,
            "the foreign value and the original protection both stand");
    }
    std::printf("PASS: %d recycler vtable failure-handling checks.\n",checks);
    return 0;
}
