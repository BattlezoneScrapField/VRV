#pragma once
// Lossless capture output. Rendering and audio acquisition supply one common timeline.
#include "VideoFrameTypes.h"
#include "VideoFrameSource.h"
#include "VideoFrameExr.h"
#include <windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "VideoFrameAe.h"
#pragma comment(lib,"windowscodecs.lib")
#pragma comment(lib,"ole32.lib")

namespace vrv { namespace video { namespace frames {
class PngWriter {
    ComPtr<IWICImagingFactory> factory_;
    bool uninitialize_=false;
public:
    PngWriter() {
        const HRESULT com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(FAILED(com)&&com!=RPC_E_CHANGED_MODE)Require(com,"Initialize capture image encoder");
        uninitialize_=SUCCEEDED(com);
        const HRESULT created=CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory_));
        if(FAILED(created)){if(uninitialize_)CoUninitialize();uninitialize_=false;Require(created,"Create capture PNG encoder");}
    }
    ~PngWriter(){factory_.Reset();if(uninitialize_)CoUninitialize();}
    PngWriter(const PngWriter&)=delete;
    PngWriter& operator=(const PngWriter&)=delete;
    void Write(const fs::path& path,const Image& image) {
        if(image.bgra.size()!=ImageBytes(image.width,image.height))throw std::runtime_error("Capture image byte count does not match its dimensions.");
        ComPtr<IWICStream> stream;ComPtr<IWICBitmapEncoder> encoder;ComPtr<IWICBitmapFrameEncode> frame;ComPtr<IPropertyBag2> options;
        Require(factory_->CreateStream(&stream),"Create PNG stream");
        Require(stream->InitializeFromFilename(path.c_str(),GENERIC_WRITE),"Open PNG output");
        Require(factory_->CreateEncoder(GUID_ContainerFormatPng,nullptr,&encoder),"Create PNG encoder");
        Require(encoder->Initialize(stream.Get(),WICBitmapEncoderNoCache),"Initialize PNG encoder");
        Require(encoder->CreateNewFrame(&frame,&options),"Create PNG frame");
        Require(frame->Initialize(options.Get()),"Initialize PNG frame");
        Require(frame->SetSize(image.width,image.height),"Set PNG dimensions");
        WICPixelFormatGUID format=GUID_WICPixelFormat32bppBGRA;
        Require(frame->SetPixelFormat(&format),"Set lossless PNG pixel format");
        if(!IsEqualGUID(format,GUID_WICPixelFormat32bppBGRA))throw std::runtime_error("PNG codec cannot retain all four capture channels.");
        Require(frame->WritePixels(image.height,image.width*4,static_cast<UINT>(image.bgra.size()),const_cast<BYTE*>(image.bgra.data())),"Write PNG pixels");
        Require(frame->Commit(),"Commit PNG frame");Require(encoder->Commit(),"Commit PNG file");
    }
};
struct AudioFormat {
    unsigned rate=48000,channels=2,bits=16,validBits=16;
    bool floating=false;
    std::uint32_t channelMask=0;
    unsigned Block()const{return channels*(bits/8);}
    bool Valid()const{return rate>=8000&&rate<=384000&&channels>0&&channels<=8&&
        (bits==8||bits==16||bits==24||bits==32)&&validBits>0&&validBits<=bits&&(!floating||(bits==32&&validBits==32));}
};
// Ordinary RIFF for AE; the reserved JUNK chunk becomes ds64 only beyond 4 GiB.
class WaveWriter {
    std::fstream out_;
    fs::path path_;
    std::uint64_t bytes_=0;
    AudioFormat format_;
    std::uint64_t dataOffset_=80,factOffset_=0;
    std::uint64_t padded_=0,trimmed_=0;
    bool fitted_=false;
public:
    std::uint64_t Frames()const{return bytes_/format_.Block();}
    std::uint64_t Padded()const{return padded_;}
    std::uint64_t Trimmed()const{return trimmed_;}
    unsigned SampleRate()const{return format_.rate;}
    void Open(const fs::path& path,unsigned rate,unsigned channels) {
        AudioFormat format;format.rate=rate;format.channels=channels;Open(path,format);
    }
    void Open(const fs::path& path,const AudioFormat& format) {
        if(out_.is_open()||!format.Valid())throw std::runtime_error("Invalid capture audio format or already open audio output.");
        out_.clear();
        out_.open(path,std::ios::binary|std::ios::in|std::ios::out|std::ios::trunc);
        if(!out_)throw std::runtime_error("Could not create capture audio file.");
        path_=path;format_=format;bytes_=0;factOffset_=0;padded_=trimmed_=0;fitted_=false;
        const bool extended=format.channels>2||format.channelMask||format.floating||format.validBits!=format.bits;
        const unsigned formatSize=extended?40:16;
        dataOffset_=48+8+formatSize+(format.floating?12:0)+8;
        out_.write("RIFF",4);Little(out_,dataOffset_-8,4);out_.write("WAVEJUNK",8);Little(out_,28,4);
        Little(out_,dataOffset_-8,8);Little(out_,0,8);Little(out_,0,8);Little(out_,0,4);
        out_.write("fmt ",4);Little(out_,formatSize,4);Little(out_,extended?0xfffe:1,2);Little(out_,format.channels,2);
        Little(out_,format.rate,4);Little(out_,format.rate*format.Block(),4);Little(out_,format.Block(),2);Little(out_,format.bits,2);
        if(extended) {
            Little(out_,22,2);Little(out_,format.validBits,2);Little(out_,format.channelMask,4);
            // KSDATAFORMAT_SUBTYPE_PCM / IEEE_FLOAT, serialized without struct padding.
            Little(out_,format.floating?3:1,4);Little(out_,0,2);Little(out_,0x10,2);
            const unsigned char tail[]={0x80,0,0,0xaa,0,0x38,0x9b,0x71};out_.write(reinterpret_cast<const char*>(tail),8);
        }
        if(format.floating){out_.write("fact",4);Little(out_,4,4);factOffset_=static_cast<std::uint64_t>(out_.tellp());Little(out_,0,4);}
        out_.write("data",4);Little(out_,0,4);
        if(!out_)throw std::runtime_error("Could not write capture audio header.");
    }
    bool Opened()const{return out_.is_open();}
    void Append(const std::int16_t* samples,size_t frames) {
        if(format_.floating||format_.bits!=16)throw std::runtime_error("PCM16 samples do not match the capture audio format.");
        AppendRaw(samples,frames);
    }
    void AppendRaw(const void* samples,size_t frames) {
        if(!out_.is_open()||fitted_||(frames&&!samples)||frames>(std::numeric_limits<size_t>::max)()/format_.Block())throw std::runtime_error("Invalid capture audio packet.");
        const size_t bytes=frames*format_.Block();
        if(bytes>static_cast<size_t>((std::numeric_limits<std::streamsize>::max)())||bytes>(std::numeric_limits<std::uint64_t>::max)()-bytes_)throw std::runtime_error("Capture audio packet is too large.");
        if(bytes)out_.write(reinterpret_cast<const char*>(samples),static_cast<std::streamsize>(bytes));
        if(!out_)throw std::runtime_error("Could not write capture audio samples.");bytes_+=bytes;
    }
    // Fit only at the finalized video boundary. Retained samples are never resampled.
    void FitFrames(std::uint64_t frames) {
        if(!out_.is_open()||fitted_||frames>static_cast<std::uint64_t>((std::numeric_limits<std::streamoff>::max)()-128)/format_.Block())throw std::runtime_error("Invalid final capture audio length.");
        const auto before=Frames();
        if(frames<before){trimmed_=before-frames;bytes_=frames*format_.Block();}
        else if(frames>before){padded_=frames-before;std::array<unsigned char,65536> silence{};if(format_.bits==8)silence.fill(128);
            auto remaining=padded_;while(remaining){const auto block=static_cast<size_t>((std::min)(remaining,static_cast<std::uint64_t>(silence.size()/format_.Block())));AppendRaw(silence.data(),block);remaining-=block;}}
        fitted_=true;
    }
    void Close() {
        if(!out_.is_open())return;
        const std::uint64_t padding=bytes_&1;
        if(padding){out_.seekp(static_cast<std::streamoff>(dataOffset_+bytes_));out_.put(0);}
        const auto riffSize=dataOffset_-8+bytes_+padding;
        const bool large=riffSize>0xffffffffULL;
        out_.seekp(0);out_.write(large?"RF64":"RIFF",4);Little(out_,large?0xffffffff:riffSize,4);
        out_.seekp(12);out_.write(large?"ds64":"JUNK",4);
        out_.seekp(20);Little(out_,riffSize,8);Little(out_,bytes_,8);Little(out_,bytes_/format_.Block(),8);
        if(factOffset_){out_.seekp(static_cast<std::streamoff>(factOffset_));Little(out_,(std::min)(bytes_/format_.Block(),0xffffffffULL),4);}
        out_.seekp(static_cast<std::streamoff>(dataOffset_-4));Little(out_,large?0xffffffff:bytes_,4);
        out_.flush();const bool good=!!out_;out_.close();if(!good)throw std::runtime_error("Could not finalize capture audio lengths.");
        if(trimmed_)fs::resize_file(path_,dataOffset_+bytes_+padding);
    }
    ~WaveWriter(){try{Close();}catch(...){}}
};
class Session {
    Settings settings_;
    unsigned width_=0,height_=0;
    std::uint64_t count_=0;
    std::uint64_t repeated_=0;
    Camera lastCamera_;
    bool open_=false,failed_=false;
    std::ofstream camera_;
    WaveWriter audio_;
    unsigned orderedSlots_=0;
    std::ofstream roles_;
    std::vector<OrderedImage> lastRoles_;
    fs::path Lock()const{return settings_.folder/L"capture.lock";}
    template<class Visitor> void ImagePaths(std::uint64_t index,Visitor visit)const {
        for(int i=0;i<LayerCount;++i)if(settings_.Selected(static_cast<Layer>(i))&&(!settings_.orderedLayers||i==Composite||i==Depth)) {
            const bool hdr=settings_.Floating(static_cast<Layer>(i));const std::string base=LayerNames[i],extension=hdr?".exr":".png";const auto path=settings_.folder/base/(base+"_"+Number(index)+extension);
            visit(static_cast<Layer>(i),ImagePart::Color,hdr,path);
            if(settings_.cutouts[i])for(int kind=0;kind<2;++kind){const std::string name=kind?"transmission":"emission",label=base+"_"+name;
                const auto helper=settings_.folder/base/name/(label+"_"+Number(index)+extension);visit(static_cast<Layer>(i),kind?ImagePart::Transmission:ImagePart::Emission,hdr,helper);}
        }
    }
    template<class Visitor> void OrderedPaths(std::uint64_t frame,unsigned slots,Visitor visit)const {
        for(unsigned slot=0;slot<slots;++slot)for(unsigned part=0;part<3;++part){const auto name="slot_"+Number(slot);const auto kind=part==0?"color":part==1?"emission":"transmission";visit(slot,static_cast<ImagePart>(part),settings_.folder/L"ordered"/name/(name+"_"+kind+"_"+Number(frame)+".exr"));}
    }
    template<class Visitor> void ImageFiles(std::uint64_t frame,Visitor visit)const{ImagePaths(frame,[&](Layer,ImagePart,bool,const fs::path& path){visit(path);});if(settings_.orderedLayers)OrderedPaths(frame,orderedSlots_,[&](unsigned,ImagePart,const fs::path& path){visit(path);});}
    void RoleRows(std::uint64_t frame,const std::vector<OrderedImage>& roles) {
        if(!settings_.orderedLayers)return;for(size_t slot=0;slot<roles.size();++slot)if(settings_.Selected(roles[slot].layer))roles_<<frame<<','<<slot<<','<<LayerNames[roles[slot].layer]<<'\n';roles_.flush();if(!roles_)throw std::runtime_error("Could not write ordered semantic roles.");
    }
    template<class Visitor> void Images(const Frame& frame,std::uint64_t index,Visitor visit)const {
        ImagePaths(index,[&](Layer layer,ImagePart part,bool hdr,const fs::path& path){
            if(hdr)visit((part==ImagePart::Color?frame.linearLayers:part==ImagePart::Emission?frame.linearEmission:frame.linearTransmission)[layer],path);
            else visit((part==ImagePart::Color?frame.layers:part==ImagePart::Emission?frame.emission:frame.transmission)[layer],path);
        });
    }
    void ValidateCamera(const Camera& camera)const {
        if(!settings_.camera)return;
        if(!std::isfinite(camera.simulationSeconds)||!std::isfinite(camera.nativeFovRadians)||camera.nativeFovRadians<=0||camera.nativeFovRadians>=3.141592653589793)throw std::runtime_error("Capture camera data is invalid.");
        for(float value:camera.transform)if(!std::isfinite(value))throw std::runtime_error("Capture camera matrix is invalid.");
        for(float value:camera.projection)if(!std::isfinite(value))throw std::runtime_error("Capture camera projection is invalid.");
    }
    template<class Writer,class Extra,class Commit> void WriteFrame(const Camera& camera,Writer write,Extra extra,Commit commit) {
        std::vector<fs::path> temporary,targets,published;
        try {
            const auto stage=[&](const fs::path& path,auto encode){const fs::path temp=path.wstring()+L".tmp";if(fs::exists(temp))throw std::runtime_error("A temporary capture frame already exists.");temporary.push_back(temp);targets.push_back(path);encode(temp);};
            ImagePaths(count_,[&](Layer layer,ImagePart part,bool hdr,const fs::path& path){stage(path,[&](const fs::path& temp){write(layer,part,hdr,temp);});});extra(stage);
            // A later readback failure publishes no part of the frame. Each
            // rename also refuses a destination created by another process.
            for(size_t i=0;i<targets.size();++i){if(!MoveFileExW(temporary[i].c_str(),targets[i].c_str(),MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Could not publish capture image frame.");published.push_back(targets[i]);}
            commit();CameraRow(camera);lastCamera_=camera;++count_;
        }catch(...){failed_=true;std::error_code ignored;for(const auto& path:temporary)fs::remove(path,ignored);for(const auto& path:published)fs::remove(path,ignored);throw;}
    }
    template<class Writer> void WriteFrame(const Camera& camera,Writer write){WriteFrame(camera,write,[](auto){},[]{});}
    void CameraRow(const Camera& camera) {
        if(!settings_.camera)return;
        camera_<<std::setprecision(17)<<count_<<','<<settings_.fps.Seconds(count_)<<','<<camera.simulationSeconds<<','<<camera.nativeFovRadians;
        for(float value:camera.transform)camera_<<','<<value;
        for(float value:camera.projection)camera_<<','<<value;camera_<<'\n';camera_.flush();
        if(!camera_)throw std::runtime_error("Could not write capture camera frame.");
    }
    void Manifest(bool complete) {
        const auto temp=settings_.folder/L"capture.json.tmp",path=settings_.folder/L"capture.json";
        {std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.imbue(std::locale::classic());
            out<<"{\n  \"schema_version\": "<<(settings_.orderedLayers?4:settings_.depth.enabled?3:settings_.hdrLayers?2:1)<<",\n  \"complete\": "<<(complete?"true":"false")
                <<",\n  \"frame_count\": "<<count_<<",\n  \"fps_numerator\": "<<settings_.fps.numerator
                <<",\n  \"fps_denominator\": "<<settings_.fps.denominator<<",\n  \"width\": "<<width_<<",\n  \"height\": "<<height_
                <<",\n  \"image_format\": \""<<(settings_.depth.enabled?"PNG/EXR color layers and EXR RGBA32F Z-depth data":settings_.hdrLayers?"PNG composite and EXR RGBA32F linear layers":"PNG BGRA8 straight alpha")<<"\",\n  \"first_frame\": 0,\n  \"layers\": [";
            bool first=true;for(int i=0;i<LayerCount;++i)if(settings_.Selected(static_cast<Layer>(i))){out<<(first?"":", ")<<'"'<<LayerNames[i]<<'"';first=false;}
            out<<']';if(settings_.NeedsFloat()){out<<",\n  \"layer_formats\": {";first=true;for(int i=0;i<LayerCount;++i)if(settings_.Selected(static_cast<Layer>(i))){out<<(first?"":", ")<<'"'<<LayerNames[i]<<"\": \""<<(i==Depth?"exr_rgba32f_data":settings_.Floating(static_cast<Layer>(i))?"exr_rgba32f_linear":"png_bgra8")<<'"';first=false;}out<<"},\n  \"requires_linear_32bpc\": true,\n  \"linear_working_space\": \"sRGB IEC61966-2.1\"";}
            if(settings_.depth.enabled)out<<std::setprecision(17)<<",\n  \"hdr_layers\": "<<(settings_.hdrLayers?"true":"false")<<",\n  \"depth\": {\"encoding\": \""<<(settings_.depth.encoding==DepthEncoding::Device?"device":settings_.depth.encoding==DepthEncoding::Camera?"camera":"range")<<"\", \"near\": "<<settings_.depth.nearDistance<<", \"far\": "<<settings_.depth.farDistance<<", \"invert\": "<<(settings_.depth.invert?"true":"false")<<", \"units\": \""<<(settings_.depth.encoding==DepthEncoding::Camera?"engine_distance":"normalized")<<"\", \"axis\": \"camera_z\", \"sample_selection\": \""<<(settings_.depth.samples==DepthSamples::First?"first":settings_.depth.samples==DepthSamples::Minimum?"minimum":"maximum")<<"\"}";
            if(settings_.orderedLayers){if(!settings_.depth.enabled)out<<",\n  \"hdr_layers\": true";out<<",\n  \"ordered\": {\"slots\": "<<orderedSlots_<<", \"roles\": \"ordered.csv\", \"format\": \"exr_rgba32f_linear\"}";}
            out<<",\n  \"cutout_layers\": [";first=true;
            for(int i=0;i<LayerCount;++i)if(!settings_.orderedLayers&&settings_.layers[i]&&settings_.cutouts[i]){out<<(first?"":", ")<<'"'<<LayerNames[i]<<'"';first=false;}
            out<<"],\n  \"repeated_frames\": "<<repeated_<<",\n  \"camera\": "<<(settings_.camera?"\"camera.csv\"":"null")
                <<",\n  \"audio\": "<<(settings_.audio?"\"audio.wav\"":"null")
                <<",\n  \"audio_sample_frames\": "<<(settings_.audio?audio_.Frames():0)
                <<",\n  \"audio_padding_frames\": "<<(settings_.audio?audio_.Padded():0)
                <<",\n  \"audio_trimmed_frames\": "<<(settings_.audio?audio_.Trimmed():0)<<"\n}\n";
            out.flush();if(!out)throw std::runtime_error("Could not write capture manifest.");}
        if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Could not publish capture manifest.");
    }
public:
    Session()=default;
    Session(const Session&)=delete;
    Session& operator=(const Session&)=delete;
    ~Session(){if(open_){try{audio_.Close();camera_.close();Manifest(false);fs::remove(Lock());}catch(...){}}}
    const Settings& Options()const{return settings_;}
    std::uint64_t Count()const{return count_;}
    bool Opened()const{return open_;}
    void Start(Settings settings,unsigned width,unsigned height,const AudioFormat& audioFormat={}) {
        if(open_)throw std::runtime_error("A capture is already open.");
        ImageBytes(width,height);
        if(!settings.fps.Valid())throw std::runtime_error("Capture FPS must be between 1 and 240.");
        settings.depth.Validate();
        if(!settings.depth.enabled&&std::none_of(settings.layers.begin(),settings.layers.begin()+Depth,[](bool enabled){return enabled;}))throw std::runtime_error("Enable at least one capture image layer.");
        if(settings.audio&&!audioFormat.Valid())throw std::runtime_error("Capture audio format is invalid.");
        if(settings.cutouts[Composite]||settings.cutouts[World]||settings.cutouts[Depth])throw std::runtime_error("Cutout helper passes are available for objects, effects and other layers.");
        if(settings.folder.empty())throw std::runtime_error("Enter an output folder before recording.");
        if(settings.orderedLayers&&!settings.hdrLayers)throw std::runtime_error("Ordered semantic output requires linear floating layers.");
        settings.hdrLayers=settings.hdrLayers&&std::any_of(settings.layers.begin()+1,settings.layers.begin()+Depth,[](bool enabled){return enabled;});
        settings.orderedLayers=settings.orderedLayers&&settings.hdrLayers;
        settings.folder=fs::absolute(settings.folder).lexically_normal();
        fs::create_directories(settings.folder);
        if(!fs::is_empty(settings.folder))throw std::runtime_error("Capture folder contains files; choose a new or empty folder.");
        settings_=std::move(settings);width_=width;height_=height;count_=repeated_=0;orderedSlots_=0;lastRoles_.clear();failed_=false;
        HANDLE lock=CreateFileW(Lock().c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(lock==INVALID_HANDLE_VALUE)throw std::runtime_error("Capture folder is already in use or cannot be written.");CloseHandle(lock);open_=true;
        try {
            if(settings_.orderedLayers){fs::create_directory(settings_.folder/L"ordered");roles_.clear();roles_.open(settings_.folder/L"ordered.csv",std::ios::binary|std::ios::trunc);roles_<<"frame,slot,layer\n";roles_.flush();if(!roles_)throw std::runtime_error("Could not create ordered semantic metadata.");}
            for(int i=0;i<LayerCount;++i)if(settings_.Selected(static_cast<Layer>(i))&&(!settings_.orderedLayers||i==Composite||i==Depth)){const auto base=settings_.folder/LayerNames[i];fs::create_directory(base);
                if(settings_.cutouts[i]){fs::create_directory(base/L"emission");fs::create_directory(base/L"transmission");}}
            if(settings_.camera) {
                camera_.clear();camera_.open(settings_.folder/L"camera.csv",std::ios::binary|std::ios::trunc);camera_.imbue(std::locale::classic());
                camera_<<"frame,time_seconds,simulation_seconds,native_fov_radians";
                for(int i=0;i<16;++i)camera_<<",m"<<i;
                for(int i=0;i<16;++i)camera_<<",p"<<i;
                camera_<<'\n';camera_.flush();if(!camera_)throw std::runtime_error("Could not create capture camera data.");
            }
            if(settings_.audio)audio_.Open(settings_.folder/L"audio.wav",audioFormat);
            {std::ofstream script(settings_.folder/L"import_after_effects.jsx",std::ios::binary|std::ios::trunc);script<<AeImportScript();script.flush();if(!script)throw std::runtime_error("Could not write the After Effects import script.");}
            if(settings_.NeedsFloat()){std::ofstream script(settings_.folder/L"open_new_after_effects_project.jsx",std::ios::binary|std::ios::trunc);script<<AeNewProjectScript();script.flush();if(!script)throw std::runtime_error("Could not write the linear After Effects project entry.");}
            {std::ofstream help(settings_.folder/L"READ_ME.txt",std::ios::binary|std::ios::trunc);
                help<<"VRV frame capture\r\n\r\nIn After Effects, choose File > Scripts > Run Script File.\r\n";
                if(settings_.NeedsFloat())help<<"Select open_new_after_effects_project.jsx to open a new 32-bit linear sRGB project.\r\nAfter Effects asks about saving your current work before closing a populated project.\r\nThe raw Composite is a lossless screen PNG sequence. Color formats are listed per layer in capture.json; Z-depth is float EXR data.\r\nTo add this take to an existing 32-bit linear sRGB project, select import_after_effects.jsx.\r\nThe importer checks the current color settings and leaves them unchanged.\r\n";
                else help<<"Select import_after_effects.jsx to add this take to your current project.\r\nLayer PNG sequences use straight alpha.\r\n";
                if(settings_.depth.enabled)help<<"Depth contains scalar camera Z data in lossless float EXR. Keep it separate from beauty layers; use a 32-bit linear project.\r\n";
                help<<"Composite and Layers compositions use the recorded FPS; separate audio starts at frame zero.\r\nOptional glow and tint cutouts use Add and Multiply blending.\r\nThe VRV Camera uses 100 AE units per world metre. Original matrices remain in camera.csv.\r\n\r\nA recording with complete=false in capture.json is unfinished. Existing capture folders are never overwritten.\r\n";
                help.flush();if(!help)throw std::runtime_error("Could not write capture import instructions.");}
            Manifest(false);
        }catch(...){try{audio_.Close();camera_.close();Manifest(false);fs::remove(Lock());}catch(...){}open_=false;throw;}
    }
    void Append(PngWriter& png,const Frame& frame,ExrWriter* hdr=nullptr) {
        if(settings_.orderedLayers)throw std::runtime_error("Ordered capture requires a streaming source with explicit per-frame run order.");
        if(!open_||failed_)throw std::runtime_error("No writable capture is open.");
        if(settings_.NeedsFloat()&&!hdr)throw std::runtime_error("Floating capture layers require their lossless HDR encoder.");
        Images(frame,count_,[&](const auto& image,const fs::path&){
            if(image.width!=width_||image.height!=height_)throw std::runtime_error("Every enabled capture layer must contain the same complete frame.");
            if constexpr(std::is_same_v<std::decay_t<decltype(image)>,FloatImage>){if(image.rgba.size()!=FloatValues(width_,height_))throw std::runtime_error("Floating capture layer is incomplete.");}
            else if(image.bgra.size()!=ImageBytes(width_,height_))throw std::runtime_error("Capture byte layer is incomplete.");
        });
        if(settings_.depth.enabled)ValidateDepthPixels(frame.linearLayers[Depth],settings_.depth);
        ValidateCamera(frame.camera);
        WriteFrame(frame.camera,[&](Layer layer,ImagePart part,bool floating,const fs::path& temp){
            if(floating)hdr->Write(temp,(part==ImagePart::Color?frame.linearLayers:part==ImagePart::Emission?frame.linearEmission:frame.linearTransmission)[layer]);
            else png.Write(temp,(part==ImagePart::Color?frame.layers:part==ImagePart::Emission?frame.emission:frame.transmission)[layer]);
        });
    }
    void AppendSource(PngWriter& png,FrameSource& source,ExrWriter* hdr=nullptr,std::uint64_t imageLimit=(std::numeric_limits<std::uint64_t>::max)()) {
        if(!open_||failed_)throw std::runtime_error("No writable capture is open.");
        if(settings_.NeedsFloat()&&!hdr)throw std::runtime_error("Floating capture layers require their lossless HDR encoder.");
        const Camera camera=source.CameraData();ValidateCamera(camera);
        std::array<ImageInfo,LayerCount*3> expected{};
        ImagePaths(count_,[&](Layer layer,ImagePart part,bool floating,const fs::path&){
            const auto info=source.Describe(layer,part);
            if(info.width!=width_||info.height!=height_||info.format!=(floating?ImageFormat::Rgba32Float:ImageFormat::Bgra8))throw std::runtime_error("Capture source dimensions or pixel format do not match the selected layer.");
            if(info.Bytes()>imageLimit)throw std::runtime_error("One capture image exceeds the readback memory budget.");
            expected[layer*3+static_cast<unsigned>(part)]=info;
        });
        const auto ordered=settings_.orderedLayers?source.OrderedImages():std::vector<OrderedImage>();
        if(ordered.size()>256||(!orderedSlots_&&settings_.orderedLayers&&ordered.empty()))throw std::runtime_error("Ordered capture requires one to 256 semantic slots.");
        const auto nextSlots=(std::max)(orderedSlots_,static_cast<unsigned>(ordered.size()));if(nextSlots&&(count_+1)>2000000/nextSlots)throw std::runtime_error("Ordered capture exceeds its timeline metadata budget.");
        std::vector<std::array<ImageInfo,3>> orderedInfo(ordered.size());
        for(unsigned slot=0;slot<ordered.size();++slot){const auto layer=ordered[slot].layer;if(layer<World||layer>Other)throw std::runtime_error("Ordered image has an invalid semantic category.");if(!settings_.Selected(layer))continue;for(unsigned part=0;part<3;++part){auto info=source.DescribeOrdered(slot,static_cast<ImagePart>(part));if(info.width!=width_||info.height!=height_||info.format!=ImageFormat::Rgba32Float||info.Bytes()>imageLimit)throw std::runtime_error("Ordered readback metadata exceeds its dimensions, format or budget.");orderedInfo[slot][part]=info;}}
        WriteFrame(camera,[&](Layer layer,ImagePart part,bool,const fs::path& temp){
            // This payload is destroyed before requesting the next image.
            auto payload=source.Read(layer,part);const auto info=expected[layer*3+static_cast<unsigned>(part)];
            std::visit([&](const auto& image){const auto actual=DescribeImage(image);
                if(actual.width!=info.width||actual.height!=info.height||actual.format!=info.format)throw std::runtime_error("Capture readback changed its declared dimensions or pixel format.");
                if constexpr(std::is_same_v<std::decay_t<decltype(image)>,FloatImage>){if(layer==Depth)ValidateDepthPixels(image,settings_.depth);hdr->Write(temp,image);}else png.Write(temp,image);
            },payload);
        },[&](auto stage){
            if(!settings_.orderedLayers)return;
            for(unsigned slot=0;slot<nextSlots;++slot){const auto name="slot_"+Number(slot);const auto folder=settings_.folder/L"ordered"/name;fs::create_directory(folder);
                for(std::uint64_t frame=slot>=orderedSlots_?0:count_;frame<=count_;++frame)for(unsigned part=0;part<3;++part){const auto kind=part==0?"color":part==1?"emission":"transmission";const auto path=folder/(name+"_"+kind+"_"+Number(frame)+".exr");
                    stage(path,[&](const fs::path& temp){
                        if(frame==count_&&slot<ordered.size()&&settings_.Selected(ordered[slot].layer)){auto payload=source.ReadOrdered(slot,static_cast<ImagePart>(part));const auto* image=std::get_if<FloatImage>(&payload);const auto info=orderedInfo[slot][part];if(!image||image->width!=info.width||image->height!=info.height)throw std::runtime_error("Ordered source changed its declared payload.");hdr->Write(temp,*image);}
                        else{FloatImage empty{width_,height_,{}};empty.rgba.resize(FloatValues(width_,height_));if(part==2)for(size_t i=0;i<empty.rgba.size();i+=4)empty.rgba[i]=empty.rgba[i+1]=empty.rgba[i+2]=1;hdr->Write(temp,empty);}
                    });
                }
            }
        },[&]{RoleRows(count_,ordered);});orderedSlots_=nextSlots;lastRoles_=ordered;
    }
    void Repeat() {
        if(!open_||failed_||!count_)throw std::runtime_error("A complete captured frame is required before repeating it.");
        if(settings_.orderedLayers&&orderedSlots_&&(count_+1)>2000000/orderedSlots_)throw std::runtime_error("Ordered capture exceeds its timeline metadata budget.");
        std::vector<fs::path> previous,temporary,published;
        ImageFiles(count_-1,[&](const fs::path& path){previous.push_back(path);});size_t next=0;
        try {
            ImageFiles(count_,[&](const fs::path& path){const fs::path temp=path.wstring()+L".tmp";
                if(fs::exists(temp))throw std::runtime_error("A temporary capture frame already exists.");
                temporary.push_back(temp);std::error_code linkError;fs::create_hard_link(previous[next],temp,linkError);
                if(linkError)fs::copy_file(previous[next],temp,fs::copy_options::none);++next;
                if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_WRITE_THROUGH))throw std::runtime_error("Could not publish repeated capture frame.");published.push_back(path);
            });RoleRows(count_,lastRoles_);CameraRow(lastCamera_);++count_;++repeated_;
        }catch(...){failed_=true;std::error_code ignored;for(const auto& path:temporary)fs::remove(path,ignored);for(const auto& path:published)fs::remove(path,ignored);throw;}
    }
    void Audio(const std::int16_t* samples,size_t frames) {
        if(!open_||failed_||!settings_.audio)throw std::runtime_error("Capture audio is disabled or not open.");
        try{audio_.Append(samples,frames);}catch(...){failed_=true;throw;}
    }
    void AudioRaw(const void* samples,size_t frames) {
        if(!open_||failed_||!settings_.audio)throw std::runtime_error("Capture audio is disabled or not open.");
        try{audio_.AppendRaw(samples,frames);}catch(...){failed_=true;throw;}
    }
    void Finish(bool alignAudio=false) {
        if(!open_)return;if(failed_)throw std::runtime_error("Capture output failed; the manifest remains incomplete.");
        if(alignAudio&&settings_.audio){const std::uint64_t scale=static_cast<std::uint64_t>(settings_.fps.denominator)*audio_.SampleRate();
            if(count_>((std::numeric_limits<std::uint64_t>::max)()-settings_.fps.numerator/2)/scale)throw std::runtime_error("Capture audio timeline is too long.");
            audio_.FitFrames((count_*scale+settings_.fps.numerator/2)/settings_.fps.numerator);}
        audio_.Close();if(camera_.is_open()){camera_.flush();if(!camera_)throw std::runtime_error("Could not finalize camera data.");camera_.close();}
        if(roles_.is_open()){roles_.flush();if(!roles_)throw std::runtime_error("Could not finalize semantic run metadata.");roles_.close();}
        Manifest(true);fs::remove(Lock());open_=false;
    }
};
} } }
