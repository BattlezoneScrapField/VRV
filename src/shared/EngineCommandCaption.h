#pragma once
#include "EngineApiProfile.h"

namespace vrv { namespace caption {
// Native CommandPanel activation recursively reactivates its text children.
// Suppress only this instance's render call while the independent VRV row owns6.
// The native caption variable, button, dispatch and other STATICs stay intact.
class Guard {
    using Draw=void (__thiscall*)(void*,void*);
    unsigned char* image_=nullptr;
    void* control_=nullptr;
    void** original_=nullptr;
    void* table_[17]={}; // CompleteObjectLocator followed by16 IControl slots.
    bool hidden_=false;
    inline static Guard* owner_=nullptr;
    static void __fastcall Render(void* self,void*,void* paint) {
        auto* guard=owner_;
        if(!guard || !guard->original_) return;
        if(self==guard->control_ && guard->hidden_) return;
        reinterpret_cast<Draw>(guard->original_[1])(self,paint);
    }
    void* Find() const {
        if(!image_) return nullptr;
        using Lookup=void* (__stdcall*)(const char*,void*);
        return reinterpret_cast<Lookup>(image_+0x326e78)("|CommandPanel.Command6.Item.Text",nullptr);
    }
public:
    bool SetHidden(bool hidden,HMODULE module=GetModuleHandleW(nullptr)) {
        hidden_=hidden;
        auto* image=vrv::engine185::VerifiedApiImage(module);
        if(!image) return false;
        if(owner_ && owner_!=this) return false;
        if(image_ && image_!=image) Remove();
        hidden_=hidden;
        image_=image;
        auto* control=Find();
        if(!vrv::messages::Readable(control,0x2bc)) return false;
        auto** table=*reinterpret_cast<void***>(control);
        if(control==control_ && table==table_+1) return true;
        if(!table || !vrv::messages::Readable(table-1,sizeof(table_)) ||
           table[1]!=image+0x32099c || table[8]!=image+0x59fae) return false;
        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Render),&pinned)) return false;
        control_=control;original_=table;
        std::memcpy(table_,table-1,sizeof(table_));
        table_[2]=reinterpret_cast<void*>(&Render);
        owner_=this;
        *reinterpret_cast<void***>(control)=table_+1;
        return true;
    }
    bool Hidden() const {return hidden_;}
    void Remove() {
        hidden_=false;
        // Resolve the live control afresh; the old instance may have been freed
        // when the engine rebuilt the panel between missions.
        auto* current=Find();
        if(current && current==control_ && vrv::messages::Readable(current,sizeof(void*)) &&
           *reinterpret_cast<void***>(current)==table_+1) *reinterpret_cast<void***>(current)=original_;
        image_=nullptr;control_=nullptr;original_=nullptr;
        if(owner_==this) owner_=nullptr;
    }
};
inline Guard nativeSix;
} }
