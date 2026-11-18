#pragma once
#include "VideoFrameMatte.h"
namespace vrv { namespace video { namespace frames {
// Single-part scanline OpenEXR, exact FLOAT channels. ZIP16 uses the game's
// already imported zlib; no codec payload or external executable is shipped.
// No gamma, premultiplication or range conversion is applied to the pixels.
class ExrWriter {
public:
    enum class Compression {None,Zip16};
private:
    class File {
        HANDLE handle_=INVALID_HANDLE_VALUE;
        std::uint64_t position_=0;
    public:
        bool complete=false;
        explicit File(const fs::path& path){handle_=CreateFileW(path.c_str(),GENERIC_WRITE|DELETE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);if(handle_==INVALID_HANDLE_VALUE)throw std::runtime_error("Cannot create a new HDR frame file.");}
        ~File(){if(handle_!=INVALID_HANDLE_VALUE){if(!complete){FILE_DISPOSITION_INFO disposition{TRUE};SetFileInformationByHandle(handle_,FileDispositionInfo,&disposition,sizeof(disposition));}CloseHandle(handle_);}}
        void Write(const void* bytes,size_t size){auto* data=static_cast<const unsigned char*>(bytes);while(size){DWORD written=0;const auto count=static_cast<DWORD>((std::min)(size,static_cast<size_t>(MAXDWORD)));if(!WriteFile(handle_,data,count,&written,nullptr)||!written)throw std::runtime_error("Cannot write an HDR frame file.");data+=written;size-=written;position_+=written;}}
        void Write(const std::string& bytes){Write(bytes.data(),bytes.size());}
        void Seek(std::uint64_t position){LARGE_INTEGER offset{};offset.QuadPart=static_cast<LONGLONG>(position);if(!SetFilePointerEx(handle_,offset,nullptr,FILE_BEGIN))throw std::runtime_error("Cannot finalize HDR frame offsets.");position_=position;}
        std::uint64_t Position()const{return position_;}
    };
    // Public185's imported zlib.dll uses ZLIB_WINAPI: compress2 ret14h and
    // compressBound ret4. A cdecl declaration corrupts the caller's x86 stack.
    using Compress=int(WINAPI*)(unsigned char*,unsigned long*,const unsigned char*,unsigned long,int);
    using Bound=unsigned long(WINAPI*)(unsigned long);
    HMODULE zlib_=nullptr;
    Compress compress_=nullptr;
    Bound bound_=nullptr;
    Compression compression_;
    const DWORD owner_=GetCurrentThreadId();
    std::vector<unsigned char> raw_,shuffled_,compressed_;
    static void Attribute(std::ostream& out,const char* name,const char* type,const std::string& bytes){out<<name<<'\0'<<type<<'\0';Little(out,bytes.size(),4);out.write(bytes.data(),static_cast<std::streamsize>(bytes.size()));}
    static void Float(std::ostream& out,float value){std::uint32_t bits=0;memcpy(&bits,&value,sizeof(bits));Little(out,bits,4);}
    std::string Header(unsigned width,unsigned height)const {
        std::ostringstream header,channels,box,unit,center;Little(header,20000630,4);Little(header,2,4);
        for(const char* channel:{"A","B","G","R"}){channels<<channel<<'\0';Little(channels,2,4);Little(channels,0,4);Little(channels,1,4);Little(channels,1,4);}channels.put(0);Attribute(header,"channels","chlist",channels.str());
        Attribute(header,"compression","compression",std::string(1,compression_==Compression::Zip16?3:0));Little(box,0,4);Little(box,0,4);Little(box,width-1,4);Little(box,height-1,4);Attribute(header,"dataWindow","box2i",box.str());Attribute(header,"displayWindow","box2i",box.str());
        Attribute(header,"lineOrder","lineOrder",std::string(1,0));Float(unit,1);Attribute(header,"pixelAspectRatio","float",unit.str());Float(center,0);Float(center,0);Attribute(header,"screenWindowCenter","v2f",center.str());Attribute(header,"screenWindowWidth","float",unit.str());Attribute(header,"software","string","VRV frame export");header.put(0);return header.str();
    }
public:
    explicit ExrWriter(Compression compression=Compression::Zip16,HMODULE module=nullptr):compression_(compression) {
        if(compression_==Compression::None)return;if(!module)module=GetModuleHandleW(L"zlib.dll");
        if(module){compress_=reinterpret_cast<Compress>(GetProcAddress(module,"compress2"));bound_=reinterpret_cast<Bound>(GetProcAddress(module,"compressBound"));}
        if(!compress_||!bound_)throw std::runtime_error("Lossless HDR ZIP requires the engine's loaded zlib codec.");
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,reinterpret_cast<LPCWSTR>(compress_),&zlib_))throw std::runtime_error("Cannot retain the HDR ZIP codec module.");
    }
    ~ExrWriter(){if(zlib_)FreeLibrary(zlib_);}
    ExrWriter(const ExrWriter&)=delete;ExrWriter& operator=(const ExrWriter&)=delete;
    void Write(const fs::path& path,const FloatImage& image) {
        if(GetCurrentThreadId()!=owner_)throw std::runtime_error("HDR encoding belongs to its output worker.");
        if(image.rgba.size()!=FloatValues(image.width,image.height))throw std::runtime_error("HDR pixels do not match their dimensions.");
        File file(path);const auto header=Header(image.width,image.height);file.Write(header);const auto tablePosition=file.Position();const unsigned lines=compression_==Compression::Zip16?16:1,blocks=(image.height+lines-1)/lines;std::vector<std::uint64_t> offsets(blocks);file.Write(offsets.data(),offsets.size()*sizeof(offsets[0]));
        for(unsigned block=0;block<blocks;++block){const unsigned first=block*lines,count=(std::min)(lines,image.height-first);raw_.resize(static_cast<size_t>(image.width)*count*16);size_t position=0;
            for(unsigned y=first;y<first+count;++y)for(unsigned channel:{3U,2U,1U,0U})for(unsigned x=0;x<image.width;++x){const auto& value=image.rgba[(static_cast<size_t>(y)*image.width+x)*4+channel];memcpy(raw_.data()+position,&value,sizeof(value));position+=sizeof(value);}
            const unsigned char* payload=raw_.data();size_t size=raw_.size();
            if(compression_==Compression::Zip16){shuffled_.resize(size);const size_t odd=(size+1)/2;for(size_t i=0;i<size;++i)shuffled_[(i&1)?odd+i/2:i/2]=raw_[i];unsigned previous=shuffled_[0];for(size_t i=1;i<size;++i){const unsigned current=shuffled_[i];shuffled_[i]=static_cast<unsigned char>(current+128-previous);previous=current;}
                const auto bound=bound_(static_cast<unsigned long>(size));if(bound<size)throw std::runtime_error("HDR codec returned an invalid compression bound.");compressed_.resize(bound);unsigned long packed=bound;if(compress_(compressed_.data(),&packed,shuffled_.data(),static_cast<unsigned long>(size),1)!=0||packed>bound)throw std::runtime_error("Lossless HDR compression failed.");if(packed<size){payload=compressed_.data();size=packed;}}
            offsets[block]=file.Position();std::ostringstream chunk;Little(chunk,first,4);Little(chunk,size,4);file.Write(chunk.str());file.Write(payload,size);
        }
        file.Seek(tablePosition);std::ostringstream table;for(auto offset:offsets)Little(table,offset,8);file.Write(table.str());file.complete=true;
    }
};
} } }
