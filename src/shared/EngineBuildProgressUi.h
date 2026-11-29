#pragma once
#include "EngineMessages.h"
#include "EngineCommandCaption.h"
#include <array>
#include <cmath>
#include <cstdio>

namespace vrv { namespace buildprogress {

// Public185 STATIC rendering and child traversal, from the recorded live
// image documented in docs/engine/BINARY-CARRIERS.md. DrawBackground is also
// exercised without a graphics device by KillfeedImageNativeTests.cpp.
struct UiSite { DWORD rva; unsigned char bytes[20]; size_t size; };
inline constexpr UiSite UiSites[]={
    {0x326e78,{0x55,0x8b,0xec,0x81,0xec,0x0c,1,0,0},9},
    {0x32099c,{0x55,0x8b,0xec,0x56,0x8b,0xf1,0xf7,0x86,0x1c,1,0,0,0,4,0,0},16},
    {0x31de03,{0x55,0x8b,0xec,0x83,0xe4,0xf8,0x81,0xec,0xb4,0,0,0},12},
    // IControl::Paint invokes Render before DrawChildren.
    {0x31e613,{0x8b,0x06,0xff,0x75,8,0xff,0x50,4,0x8b,6,0x8b,0xce,0xff,0x75,8,0xff,0x50,8},18},
    // Child paint rectangles are translated to current screen coordinates.
    {0x31d98b,{0x01,0x8c,0x24,0xdc,0,0,0,0x01,0x8c,0x24,0xe4,0,0,0},14}
};
inline unsigned char* VerifiedUiImage(HMODULE module) {
    if(!module) return nullptr;
    static HMODULE verifiedLive=nullptr;
    if(module==verifiedLive && module==GetModuleHandleW(nullptr))
        return reinterpret_cast<unsigned char*>(module);
    auto* image=messages::VerifiedImage(module);
    if(!image) return nullptr;
    for(const auto& site:UiSites) {
        if(!messages::Readable(image+site.rva,site.size) ||
           std::memcmp(image+site.rva,site.bytes,site.size)) return nullptr;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+site.rva,&region,sizeof(region)) || !(region.Protect&
            (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return nullptr;
    }
    if(module==GetModuleHandleW(nullptr)) verifiedLive=module;
    return image;
}

class Ui {
    using Draw=void (__thiscall*)(void*,void*);
    using Background=void (__fastcall*)(void*,void*,void*,void*,void*);
    using Lookup=void* (__stdcall*)(const char*,void*);
    struct Control {
        void* address=nullptr;
        void** original=nullptr;
        void* table[17]={}; // RTTI locator followed by the 16 native slots.
    };
    struct Row {
        Control item,text;
        float fraction=0;
        bool painted=false;
        std::array<std::uint32_t,0xec/4> paint{};
    };
    unsigned char* image_=nullptr;
    std::array<Row,10> rows_{};
    inline static Ui* owner_=nullptr;
    // Keep an unowned/detached STATIC's original rendering available even
    // after the current menu has been recreated or this owner was removed.
    inline static Draw nativeDraw_=nullptr;
    static constexpr std::uint32_t kFillColour=0x704a7a20;

    void* Find(int key,bool text) const {
        if(!image_) return nullptr;
        char path[80];
        snprintf(path,sizeof(path),"|CommandPanel.Command%d.Item%s",key,text?".Text":"");
        return reinterpret_cast<Lookup>(image_+0x326e78)(path,nullptr);
    }
    static bool PaintRect(const void* paint,bool trustedLive=false) {
        if(trustedLive ? (reinterpret_cast<std::uintptr_t>(paint)<0x10000u) : !messages::Readable(paint,0xec)) return false;
        const auto* rect=reinterpret_cast<const int*>(static_cast<const unsigned char*>(paint)+0xc4);
        // A malformed rectangle must never overflow the fractional-width
        // arithmetic. Normal window-relative coordinates are much smaller.
        for(int n=0;n<4;++n) if(rect[n]<-1000000 || rect[n]>1000000) return false;
        return rect[2]>rect[0] && rect[3]>rect[1];
    }
    void Fill(const Row& row) const {
        if(!image_ || !row.painted || !(row.fraction>0)) return;
        auto paint=row.paint;
        auto* rect=reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(paint.data())+0xc4);
        const int width=rect[2]-rect[0];
        const int filled=static_cast<int>(width*static_cast<double>(row.fraction)+0.5);
        if(filled<=0) return;
        rect[2]=rect[0]+filled;
        // Both endpoints are present: native DrawBackground drops an image
        // whose Background or Gradient alpha is zero (T-587).
        for(int state=0;state<16;++state) {
            paint[0x40/4+state]=kFillColour;
            paint[0x80/4+state]=kFillColour;
        }
        std::array<std::uint32_t,0x2b8/4> control{};
        reinterpret_cast<Background>(image_+0x31de03)(control.data(),nullptr,paint.data(),nullptr,nullptr);
    }
    static void __fastcall Render(void* self,void*,void* paint) {
        auto* owner=owner_;
        const bool liveExe=owner && owner->image_ && owner->image_==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
        if(owner) for(auto& row:owner->rows_) {
            if(self==row.item.address) {
                row.painted=PaintRect(paint,liveExe);
                if(row.painted) std::memcpy(row.paint.data(),paint,sizeof(row.paint));
                reinterpret_cast<Draw>(row.item.original[1])(self,paint);
                return;
            }
            if(self==row.text.address) {
                // The native row's background children have already drawn;
                // its text and cost draw after this fill. Retain the Item's
                // full screen rectangle, rather than the shorter Text box.
                owner->Fill(row);
                reinterpret_cast<Draw>(row.text.original[1])(self,paint);
                row.painted=false;
                return;
            }
        }
        if(nativeDraw_) nativeDraw_(self,paint);
    }
    bool Hook(Control& target,void* current) {
        if(!current) return false;
        const bool liveExe=image_ && image_==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
        if(liveExe && current==target.address && *caption::RenderSlot(current)==target.table+1) return true;
        if(!messages::Readable(current,0x2bc)) return false;
        auto*** slot=caption::RenderSlot(current);
        auto** table=*slot;
        if(current==target.address && table==target.table+1) return true;
        if(!table || !messages::Readable(table-1,sizeof(target.table)) ||
           table[1]!=image_+0x32099c || table[8]!=image_+0x59fae) return false;
        target.address=current;
        target.original=table;
        std::memcpy(target.table,table-1,sizeof(target.table));
        target.table[2]=reinterpret_cast<void*>(&Render);
        *slot=target.table+1;
        return true;
    }
    void Restore(Control& target,void* current) {
        // Resolve afresh; an old menu's controls may have been freed.
        if(current && current==target.address && messages::Readable(current,sizeof(void*)) &&
           *caption::RenderSlot(current)==target.table+1)
            *caption::RenderSlot(current)=target.original;
        target.address=nullptr;target.original=nullptr;
    }
public:
    Ui()=default;
    Ui(const Ui&)=delete;
    Ui& operator=(const Ui&)=delete;
    void Set(int key,float fraction) {
        if(key<0 || key>=static_cast<int>(rows_.size())) return;
        rows_[key].fraction=std::isfinite(fraction) && fraction>0 ? (fraction<1?fraction:1) : 0;
    }
    bool Refresh(HMODULE module=GetModuleHandleW(nullptr)) {
        auto* image=VerifiedUiImage(module);
        if(!image || (owner_ && owner_!=this)) {
            for(auto& row:rows_) {row.fraction=0;row.painted=false;}
            return false;
        }
        if(image_ && image_!=image) Remove();
        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Render),&pinned)) return false;
        image_=image;owner_=this;
        caption::AllowDelegate(reinterpret_cast<void*>(&Render));
        nativeDraw_=reinterpret_cast<Draw>(image+0x32099c);
        bool complete=true;
        for(int key=0;key<static_cast<int>(rows_.size());++key) {
            auto& row=rows_[key];row.painted=false;
            const bool item=Hook(row.item,Find(key,false));
            const bool text=Hook(row.text,Find(key,true));
            if(!item || !text) {row.fraction=0;complete=false;}
        }
        return complete;
    }
    void Remove() {
        for(int key=0;key<static_cast<int>(rows_.size());++key) {
            auto& row=rows_[key];
            Restore(row.item,Find(key,false));Restore(row.text,Find(key,true));
            row.fraction=0;row.painted=false;
        }
        image_=nullptr;
        if(owner_==this) owner_=nullptr;
    }
};
inline Ui ui;
} }
