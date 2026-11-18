#pragma once
#include "VideoFrameExport.h"
#include <audioclient.h>
#include <audioclientactivationparams.h>
#include <mmdeviceapi.h>
#include <wrl.h>
#pragma comment(lib,"mmdevapi.lib")
#pragma comment(lib,"uuid.lib")
namespace vrv { namespace video { namespace frames {
inline AudioFormat CaptureAudioFormat(const WAVEFORMATEX* wave) {
    if(!wave)throw std::runtime_error("Capture audio format is unavailable.");
    AudioFormat result;result.rate=wave->nSamplesPerSec;result.channels=wave->nChannels;result.bits=result.validBits=wave->wBitsPerSample;
    unsigned tag=wave->wFormatTag;
    if(tag==WAVE_FORMAT_EXTENSIBLE) {
        if(wave->cbSize<22)throw std::runtime_error("Capture audio format extension is incomplete.");
        const auto* extended=reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(wave);
        const GUID pcm={1,0,0x10,{0x80,0,0,0xaa,0,0x38,0x9b,0x71}},floating={3,0,0x10,{0x80,0,0,0xaa,0,0x38,0x9b,0x71}};
        if(IsEqualGUID(extended->SubFormat,pcm))tag=WAVE_FORMAT_PCM;
        else if(IsEqualGUID(extended->SubFormat,floating))tag=WAVE_FORMAT_IEEE_FLOAT;
        else throw std::runtime_error("Capture audio subtype is unsupported.");
        result.channelMask=extended->dwChannelMask;result.validBits=extended->Samples.wValidBitsPerSample;
    }
    if(tag!=WAVE_FORMAT_PCM&&tag!=WAVE_FORMAT_IEEE_FLOAT)throw std::runtime_error("Capture requires uncompressed PCM or float audio.");
    result.floating=tag==WAVE_FORMAT_IEEE_FLOAT;
    if(!result.Valid()||wave->nBlockAlign!=result.Block()||wave->nAvgBytesPerSec!=result.rate*result.Block())throw std::runtime_error("Capture audio format has invalid sample lengths.");
    return result;
}
// Activation may finish after its caller times out. The callback owns its event
// and result until COM releases it; it never refers to the caller's stack.
class AudioActivation final : public Microsoft::WRL::RuntimeClass<
    Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
    IActivateAudioInterfaceCompletionHandler,Microsoft::WRL::FtmBase> {
public:
    HANDLE done=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    HRESULT result=E_PENDING;
    ComPtr<IAudioClient> client;
    ~AudioActivation(){if(done)CloseHandle(done);}
    IFACEMETHODIMP ActivateCompleted(IActivateAudioInterfaceAsyncOperation* operation) override {
        ComPtr<IUnknown> audioInterface;HRESULT activation=E_UNEXPECTED;
        result=operation?operation->GetActivateResult(&activation,&audioInterface):E_POINTER;
        if(SUCCEEDED(result)){result=activation;if(SUCCEEDED(result))result=audioInterface?audioInterface.As(&client):E_NOINTERFACE;}
        if(done)SetEvent(done);return S_OK;
    }
};
struct AudioPacket {
    std::vector<unsigned char> bytes;
    UINT32 frames=0;
    UINT64 devicePosition=0,qpc100ns=0;
    DWORD flags=0;
};
// Own-process loopback; never substitutes the system mix. Construct/open/start/
// drain/close on one MTA worker. The frame host owns timestamp alignment.
class ProcessAudio {
    ComPtr<IAudioClient> client_;
    ComPtr<IAudioCaptureClient> capture_;
    AudioFormat format_;
    HANDLE ready_=nullptr;
    DWORD thread_=0;
    bool com_=false,started_=false,seen_=false;
    void Owner()const{if(!thread_||thread_!=GetCurrentThreadId())throw std::runtime_error("Capture audio must run on its owning worker thread.");}
public:
    ProcessAudio()=default;
    ProcessAudio(const ProcessAudio&)=delete;
    ProcessAudio& operator=(const ProcessAudio&)=delete;
    ~ProcessAudio(){try{Close();}catch(...){}}
    const AudioFormat& Format()const{return format_;}
    HANDLE ReadyEvent()const{return ready_;}
    bool Opened()const{return client_!=nullptr;}
    void Open() {
        if(thread_)throw std::runtime_error("Capture audio is already open.");
        Require(CoInitializeEx(nullptr,COINIT_MULTITHREADED),"Initialize capture audio worker COM");com_=true;thread_=GetCurrentThreadId();
        try {
            auto activation=Microsoft::WRL::Make<AudioActivation>();
            if(!activation||!activation->done)throw std::runtime_error("Could not create capture audio activation event.");
            AUDIOCLIENT_ACTIVATION_PARAMS parameters{};parameters.ActivationType=AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK;
            parameters.ProcessLoopbackParams.TargetProcessId=GetCurrentProcessId();
            parameters.ProcessLoopbackParams.ProcessLoopbackMode=PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE;
            PROPVARIANT arguments{};arguments.vt=VT_BLOB;arguments.blob.cbSize=sizeof(parameters);arguments.blob.pBlobData=reinterpret_cast<BYTE*>(&parameters);
            ComPtr<IActivateAudioInterfaceAsyncOperation> operation;
            Require(ActivateAudioInterfaceAsync(VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK,__uuidof(IAudioClient),&arguments,activation.Get(),&operation),"Activate game-only audio capture (Windows build 20348 or newer)");
            const DWORD wait=WaitForSingleObject(activation->done,10000);
            if(wait!=WAIT_OBJECT_0)throw std::runtime_error("Game audio activation did not finish within ten seconds.");
            Require(activation->result,"Activate game audio interface");client_=activation->client;
            WAVEFORMATEX* mix=nullptr;
            const HRESULT mixed=client_->GetMixFormat(&mix);
            // The process-loopback virtual device returns E_NOTIMPL here on
            // the supported local Windows build. Negotiate float48k stereo
            // on that same process stream, never the desktop endpoint.
            WAVEFORMATEX negotiated{};bool native=SUCCEEDED(mixed);
            DWORD flags=AUDCLNT_STREAMFLAGS_LOOPBACK|AUDCLNT_STREAMFLAGS_EVENTCALLBACK;
            if(mixed==E_NOTIMPL) {
                if(mix)CoTaskMemFree(mix);
                negotiated.wFormatTag=WAVE_FORMAT_IEEE_FLOAT;negotiated.nChannels=2;negotiated.nSamplesPerSec=48000;
                negotiated.wBitsPerSample=32;negotiated.nBlockAlign=8;negotiated.nAvgBytesPerSec=48000*8;
                mix=&negotiated;flags|=AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM|AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY;
            }else if(FAILED(mixed)){if(mix)CoTaskMemFree(mix);Require(mixed,"Read native game capture audio format");}
            try {
                format_=CaptureAudioFormat(mix);
                Require(client_->Initialize(AUDCLNT_SHAREMODE_SHARED,flags,0,0,mix,nullptr),"Initialize game audio capture");
            }catch(...){if(native)CoTaskMemFree(mix);throw;}if(native)CoTaskMemFree(mix);
            Require(client_->GetService(IID_PPV_ARGS(&capture_)),"Get game audio capture stream");
            ready_=CreateEventW(nullptr,FALSE,FALSE,nullptr);if(!ready_)throw std::runtime_error("Could not create capture audio buffer event.");
            Require(client_->SetEventHandle(ready_),"Set game audio buffer event");seen_=false;
        }catch(...){try{Close();}catch(...){}throw;}
    }
    void Start(){Owner();if(started_)return;Require(client_->Start(),"Start game audio capture");started_=true;}
    template<class Consumer> void Drain(Consumer consume) {
        Owner();if(!started_)throw std::runtime_error("Game audio capture has not started.");
        UINT32 available=0;Require(capture_->GetNextPacketSize(&available),"Read game audio packet size");
        while(available) {
            BYTE* data=nullptr;AudioPacket packet;
            Require(capture_->GetBuffer(&data,&packet.frames,&packet.flags,&packet.devicePosition,&packet.qpc100ns),"Read game audio buffer");
            try {
                if(!packet.frames||packet.frames>format_.rate*2)throw std::runtime_error("Game audio packet has an invalid frame count.");
                if(packet.flags&AUDCLNT_BUFFERFLAGS_TIMESTAMP_ERROR)throw std::runtime_error("Game audio timestamp is unavailable; synchronization cannot be proven.");
                if(seen_&&(packet.flags&AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY))throw std::runtime_error("Game audio buffer overran; recording stopped before silently losing sound.");
                packet.bytes.resize(static_cast<size_t>(packet.frames)*format_.Block());
                if(packet.flags&AUDCLNT_BUFFERFLAGS_SILENT)std::fill(packet.bytes.begin(),packet.bytes.end(),static_cast<unsigned char>(format_.bits==8?128:0));
                else {if(!data)throw std::runtime_error("Game audio packet has no sample data.");memcpy(packet.bytes.data(),data,packet.bytes.size());}
            }catch(...){capture_->ReleaseBuffer(packet.frames);throw;}
            Require(capture_->ReleaseBuffer(packet.frames),"Release game audio buffer");seen_=true;
            consume(std::move(packet));Require(capture_->GetNextPacketSize(&available),"Read next game audio packet size");
        }
    }
    void Close() {
        if(!thread_)return;Owner();HRESULT stopped=S_OK;
        if(started_){stopped=client_->Stop();started_=false;}
        capture_.Reset();client_.Reset();if(ready_){CloseHandle(ready_);ready_=nullptr;}
        thread_=0;seen_=false;if(com_){CoUninitialize();com_=false;}Require(stopped,"Stop game audio capture");
    }
};
} } }
