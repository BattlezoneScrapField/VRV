#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace input {
// Native control.command namespace callback, public BZCC 2.0.185 x86.
// Keyboard mode_select dispatch reaches this handler without GUI PressCommand
// notifications. Keep native dispatch for stock commands and ordinary VRV
// overlays. A tactical row covering a native morph command takes that press
// exclusively, and world zero handles closing the menu.

// The engine dispatch is not a place for UI work. The T319-options report
// killed every number key that day, and the one thing that callback did inside
// the dispatch was the panel reconciliation (IFace_...) plus mission lookups.
// So the trampoline publishes a key into this queue and nothing else, while
// the mission's own UpdateCommandPanel writes the rows that currently exist.
// World zero drains the queue in Execute, where IFace calls already run.
enum { KEY0 = 1, KEY6 = 2, KEY7 = 4, KEY8 = 8, KEY9 = 16, KEY4 = 32, KEY5 = 64 };
inline int &RowMask(void) { static int mask = 0; return mask; }
inline int &RowAuthority(void) { static int authority = 0; return authority; }
inline int &CoveredMorphRows(void) { static int rows = 0; return rows; }
inline int &QueuedKeys(void) { static int queued = 0; return queued; }
inline int &NativeSeenKeys(void) {static int keys=0;return keys;}
// The Satellite panel's Logout is a native command: the dispatcher only marks
// it, and the mission's world-0 turn arms the view fallback (SatelliteRtsHost).
inline int &SatelliteLogoutRequests(void) {static int pending=0;return pending;}
// Shift+Space in FPS/3rd-person view ignores hovered units and sends units to
// the aimed ground point instead of locking onto a unit under the crosshair.
inline int &ShiftGroundArmed(void) { static int armed = 0; return armed; }
inline int &ShiftGroundOrderRequested(void) { static int pending = 0; return pending; }
inline bool TakeShiftGroundOrder(void) { const int p = ShiftGroundOrderRequested(); ShiftGroundOrderRequested() = 0; return p != 0; }
inline std::uint64_t &PanelEpoch(void) {static std::uint64_t epoch=1;return epoch;}
// Tilde/cancel/navigation reach native dispatch before the UI timer redraws.
// Retire the old rows synchronously; keep already accepted orders queued.
inline void NativeContextChanged() {++PanelEpoch();RowMask()=0;RowAuthority()=0;CoveredMorphRows()=0;}
// With several units selected the engine turns rows 1..N into the selected
// units themselves (1..9, 0 for the tenth); the remaining rows keep their
// commands. Those keys must reach that native list, not a VRV order that
// happens to sit on the same number. The list is the engine's own page, so
// the mission publishes the count it is showing; while VRV draws a row of its
// own there, that row covers the engine's line instead (T-333).
inline int &SelectionRows(void) { static int rows = 0; return rows; }
// T-1081: while the build list of a constructor the player drives is up and the
// engine's own panel is closed, the digits are that list's rows: the mission arms
// this, the dispatch swallows itemN.trigger and records bit N (0..9) for the
// world-0 turn. Integers only, like the rest of the callback.
inline int &RigMenuArmed(void) { static int armed = 0; return armed; }
inline int &RigMenuKeys(void) { static int keys = 0; return keys; }
inline int TakeRigMenuKeys(void) { const int keys = RigMenuKeys(); RigMenuKeys() = 0; return keys; }
inline int KeyBit(int key) { return key == 4 ? KEY4 : key == 5 ? KEY5 : key == 0 ? KEY0 : (key >= 6 && key <= 9) ? (1 << (key - 5)) : 0; }
inline void PublishRows(int mask, bool authority, int morphRows = 0) {
    RowMask() = mask;
    RowAuthority() = authority ? 1 : 0;
    CoveredMorphRows() = authority ? mask & morphRows & (KEY7|KEY8) : 0;
}
inline void PublishSelection(int rows) { SelectionRows() = rows < 0 ? 0 : rows > 10 ? 10 : rows; }
inline bool RowListed(int key) { const int bit = KeyBit(key); return bit != 0 && RowAuthority() != 0 && (RowMask() & bit) != 0; }
// The engine's list owns a digit only where the player can see that line. In a
// command panel VRV's Defend and Secure Pools rows are drawn on top of the
// engine's member rows at 7 and 8, so a combat group of seven or more must
// reach the drawn row: the covered member was never on screen to press (T-333).
inline bool NativeUnitRow(int key) {
    const int index = key == 0 ? 10 : key;
    return index >= 1 && index <= SelectionRows() && !RowListed(key);
}
inline bool QueueKey(int key)
{
	// Even an unlisted digit may select a native squad member. Its held
	// physical key must not become a tactical press after the page changes.
	NativeSeenKeys() |= KeyBit(key);
    // A drawn row is the line the player pressed. A number VRV draws nothing on
    // stays the engine's, its own list of selected units included.
    if(!RowListed(key)) return false;
    QueuedKeys() |= KeyBit(key);
    return true;
}
inline int TakeQueuedKeys(void) { const int keys = QueuedKeys(); QueuedKeys() = 0; return keys; }

// T-1107 (docs/NATIVE_PATCH_AUDIT.md): the 6 entry bytes are one
// nativepatch::PageTransaction. A refused flush or protection call stays owed
// and the next Remove or Install settles it with the protection the first
// unlock found (the T-1106 header took RWX for it after a refused restore and
// forgot the site). A removal without write access keeps the verified hook
// with its callback off; the next Install arms it again without writing. A
// site another writer changed is a Conflict: never written again. D4: each
// hook builds its trampoline once and never frees it (the DLL is pinned);
// dispatches taken off the installing thread are counted for evidence.
class CommandHook {
public:
    using Callback=bool (*)(unsigned long);
    using Site=vrv::nativepatch::PageTransaction<1,8>;
    static constexpr DWORD Rva=0x19df30;
    static constexpr unsigned char Entry[6]={0x55,0x8b,0xec,0x8b,0x4d,0x08};
private:
    static constexpr DWORD PageRva=Rva&~DWORD(0xfff);
    inline static CommandHook* instance_=nullptr;
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the trampoline returns to
    unsigned char* code_=nullptr;    // the trampoline: built once, never freed
    Callback callback_=nullptr;
    DWORD mainThread_=0;
    volatile LONG calls_=0,offThread_=0;
    static bool __cdecl Dispatch(unsigned long crc) {
        CommandHook* self=instance_;
        if(!self) return false;
        InterlockedIncrement(&self->calls_);
        if(GetCurrentThreadId()!=self->mainThread_) InterlockedIncrement(&self->offThread_);
        const Callback callback=self->callback_;
        return callback && callback(crc);
    }
    // Builds the trampoline for this engine image once. Freeing it here is
    // safe only because no site jumps to it yet.
    bool Trampoline(unsigned char* image) {
        if(code_) return image_==image;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Dispatch),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,96,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        // Preserve all entry registers, flags and x87/SSE state. The original
        // cdecl argument is at [saved-ESP+40], outside the aligned FXSAVE area.
        // x86 bool is returned in AL only. Optimized Dispatch can tail-call
        // the observer with nonzero upper EAX bytes even when AL is false;
        // testing EAX swallowed native keys in release builds (/O2).
        const unsigned char dispatch[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0xff,0x75,0x28,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,0x84,0xc0,0x75,13};
        std::memcpy(code,dispatch,sizeof(dispatch));
        const auto address=reinterpret_cast<std::uintptr_t>(&Dispatch);std::memcpy(code+21,&address,4);
        const unsigned char restore[]={0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        std::memcpy(code+34,restore,sizeof(restore));
        vrv::messages::Jump(code+42,code+64);
        std::memcpy(code+47,restore,sizeof(restore));code[55]=0xc3;
        std::memcpy(code+64,Entry,6);vrv::messages::Jump(code+70,image+Rva+6);
        DWORD old=0;
        if(!VirtualProtect(code,96,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,96)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;image_=image;
        return true;
    }
public:
    CommandHook()=default;
    CommandHook(const CommandHook&)=delete;
    CommandHook& operator=(const CommandHook&)=delete;
    // Installed by default so the keyboard reaches VRV's tactical rows.
    // VRV_NATIVE_COMMAND_PROBE=0 keeps the engine dispatcher untouched for
    // a controlled diagnostic.
    static bool ProbeEnabled() {
        char value[3]={};
        if(GetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE",value,sizeof(value))!=1) return true;
        return value[0]!='0';
    }
    bool Install(HMODULE module,Callback callback) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"Command input requires x86");
        auto* image=reinterpret_cast<unsigned char*>(module);
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A verified hook left in place (a removal without write access)
            // is armed again without writing.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) {
                if(!callback || image!=image_ || (callback_ && callback_!=callback) || (instance_ && instance_!=this)) return false;
                instance_=this;mainThread_=GetCurrentThreadId();callback_=callback;
                return true;
            }
        }
        if(!ProbeEnabled()) return false;
        if(!module || !callback || (instance_ && instance_!=this)) return false;
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        if(!Readable(image,4096)) return false;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<64 || dos->e_lfanew>0x1000) return false;
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
        if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE || nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 ||
           nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp || nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
           nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return false;
        auto* entry=image+Rva;
        if(!Readable(entry,6) || std::memcmp(entry,Entry,6)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(entry,&region,sizeof(region)) || !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image)) return false;
        unsigned char patch[6]={0xe9,0,0,0,0,0x90};
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&relative,4);
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,Rva-PageRva,Entry,patch,6)) return false;
        instance_=this;mainThread_=GetCurrentThreadId();callback_=callback;
        if(site_.Apply(io)) return true;
        callback_=nullptr;
        if(site_.Idle() && instance_==this) instance_=nullptr;
        return false;
    }
    // True once the entry holds its stock bytes and nothing is owed; then
    // another hook may own the site. A failure keeps the site (and its debts)
    // for the next Remove or Install; the callback is off either way.
    bool Remove() {
        callback_=nullptr;
        if(!site_.Idle()) {
            vrv::nativepatch::LivePage io;
            if(!site_.Revert(io) || !site_.Idle()) return false;
        }
        if(instance_==this) instance_=nullptr;
        return true;
    }
    // The entry holds the hook, or something is still owed or in conflict.
    bool Active() const {return !site_.Idle();}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return calls_;}
    long OffThreadCalls() const {return offThread_;}
    // A hook left in place jumps to a trampoline that outlives this object;
    // with no owner its dispatch is the engine's.
    ~CommandHook() {Remove();if(instance_==this) instance_=nullptr;}
};
inline CommandHook nativeCommands;
} }
