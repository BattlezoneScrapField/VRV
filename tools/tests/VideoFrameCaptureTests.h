// Included after the shared export fixture's independent file/pixel helpers.
static void RenderSessionTests(const fs::path& root) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create complete native take lifecycle oracle");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=8;desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> color,depth,screen;ComPtr<ID3D11RenderTargetView> view,screenView;ComPtr<ID3D11DepthStencilView> depthView;Require(device->CreateTexture2D(&desc,nullptr,&color),"Create take main color");Require(device->CreateRenderTargetView(color.Get(),nullptr,&view),"Create take main RTV");
    desc.Format=DXGI_FORMAT_D32_FLOAT;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create take final depth");Require(device->CreateDepthStencilView(depth.Get(),nullptr,&depthView),"Create take main DSV");
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.BindFlags=D3D11_BIND_RENDER_TARGET;Require(device->CreateTexture2D(&desc,nullptr,&screen),"Create take displayed image");Require(device->CreateRenderTargetView(screen.Get(),nullptr,&screenView),"Create take screen RTV");
    Camera camera;for(unsigned i=0;i<4;++i)camera.transform[i*5]=1;camera.projection[0]=1;camera.projection[5]=2;camera.projection[10]=1.1f;camera.projection[11]=1;camera.projection[14]=-1.1f;camera.nativeFovRadians=1.2;camera.simulationSeconds=12.5;
    Settings settings;settings.layers={{true,false,false,false,false}};settings.audio=false;settings.fps={10,1};
    const float background[]={.25f,.5f,.75f,1},changed[]={.75f,.25f,.125f,1};
    const auto begin=[&](RenderSession& take){Check(take.Begin(1,color.Get(),depth.Get()),"native take begins its writer and first GPU frame");context->ClearRenderTargetView(view.Get(),background);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,.5f,0);ID3D11RenderTargetView* target=view.Get();context->OMSetRenderTargets(1,&target,depthView.Get());};
    const auto ready=[&](RenderSession& take){const auto deadline=GetTickCount64()+5000;while(take.Status().stage==RecordingStage::Starting&&GetTickCount64()<deadline){take.Pump();Sleep(1);}Check(take.Status().stage==RecordingStage::Recording,"native take's actual asynchronous output worker becomes ready");};
    settings.folder=root/L"native-take-complete";
    {
        RenderSession take(context.Get(),settings,1024*1024,1024*1024);begin(take);ready(take);Check(take.SceneEnd(camera),"take seals the actual main scene before presentation");context->ClearRenderTargetView(screenView.Get(),background);Readback read;const auto expected=read.Copy(context.Get(),screen.Get());
        Check(take.BeforePresent(screen.Get(),10000000),"take freezes source before the native Present call");context->ClearRenderTargetView(screenView.Get(),changed);take.AfterPresent(S_OK);take.Stop(11000000);take.Finish(11000000);
        const auto status=take.Status();Check(status.stage==RecordingStage::Complete&&!status.busy&&status.frames==1,"owner-pumped nonblocking stop completes exactly one actual Recorder frame");Check(Decode(settings.folder/L"composite"/L"composite_00000000.png").bgra==expected.bgra,"real Recorder lifecycle retains exact pre-Present pixels after subsequent native writes");
        Check(Read(settings.folder/L"capture.json").find("\"complete\": true")!=std::string::npos,"host orderly stop publishes the complete take manifest");take.Abort("late teardown notification");Check(take.Status().stage==RecordingStage::Complete,"late teardown cannot turn an already completed take into a failure");
    }
    settings.folder=root/L"native-take-present-failed";
    {
        RenderSession take(context.Get(),settings,1024*1024,1024*1024);begin(take);ready(take);Check(take.SceneEnd(camera)&&take.BeforePresent(screen.Get(),10000000),"failed-presentation oracle retains a completed candidate source");take.AfterPresent(E_FAIL);take.Finish(11000000);
        Check(take.Status().stage==RecordingStage::Failed&&!take.Status().busy&&take.Status().frames==0,"failed native Present aborts instead of publishing an undisplayed frame");Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos&&!fs::exists(settings.folder/L"composite"/L"composite_00000000.png"),"failed presentation leaves an honest incomplete take without a substituted raw frame");
    }
    settings.folder=root/L"native-take-skipped-present";
    {
        RenderSession take(context.Get(),settings,1024*1024,1024*1024);begin(take);ready(take);Check(take.CapturingFrame()&&take.SceneEnd(camera),"skipped-presentation oracle seals a frame that never reaches Present");
        Check(take.Begin(2,color.Get(),depth.Get()),"a frame skipped before Present is dropped and the next native frame still begins");
        context->ClearRenderTargetView(view.Get(),background);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,.5f,0);Check(take.SceneEnd(camera)&&take.BeforePresent(screen.Get(),10000000),"the take keeps recording its next real frame");
        take.AfterPresent(S_OK);take.Finish(11000000);
        Check(take.Status().stage==RecordingStage::Complete&&take.Status().frames==1,"a skipped native presentation costs one frame instead of the take");
    }
    settings.folder=root/L"native-take-acquisition-failed";
    {
        RenderSession take(context.Get(),settings,1024*1024,1024*1024);begin(take);ready(take);ComPtr<ID3D11DeviceContext1> extended;Require(context.As(&extended),"Read actual native ClearView interface");extended->ClearView(view.Get(),changed,nullptr,0);Check(take.Graphics().Failed(),"unsupported actual native acquisition is captured before reaching the writer");take.Pump();take.Finish(11000000);
        Check(take.Status().stage==RecordingStage::Failed&&!take.Status().busy&&!take.Status().error.empty(),"native acquisition failure cancels the actual writer without an owner-request deadlock");Readback read;const auto pixels=read.CopyFloat(context.Get(),color.Get());Check(pixels.rgba[0]==.75f&&pixels.rgba[1]==.25f,"capture failure preserves the successful original native ClearView pixels");
        Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"acquisition abort cannot masquerade as a completed screen-only recording");
    }
    std::printf("Native take lifecycle: actual WARP/Recorder/owner bridge, asynchronous start/stop, exact raw pixels, failed Present and acquisition cancellation PASS\n");
}
static void NativeCaptureTargets(unsigned char* image,HMODULE module) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create native target layout oracle");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=8;desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> color,depth,wrongSize;Require(device->CreateTexture2D(&desc,nullptr,&color),"Create native target layout color");desc.Format=DXGI_FORMAT_D32_FLOAT;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create native target layout depth");desc.Width=4;Require(device->CreateTexture2D(&desc,nullptr,&wrongSize),"Create native mismatched depth");
    std::array<unsigned char,0xf0> target{};auto* colorPointer=color.Get();auto* depthPointer=depth.Get();memcpy(target.data()+0x44,&colorPointer,sizeof(colorPointer));memcpy(target.data()+0x50,&depthPointer,sizeof(depthPointer));
    *reinterpret_cast<ID3D11DeviceContext**>(image+CaptureContextRva)=context.Get();*reinterpret_cast<const unsigned char**>(image+CaptureSceneTargetRva)=target.data();
    const auto captured=CaptureTargets(module);Check(captured.context==context&&captured.color==color&&captured.depth==depth,"native target layout reads actual resource fields rather than current auxiliary bindings or SRVs");
    auto* replacement=wrongSize.Get();memcpy(target.data()+0x50,&replacement,sizeof(replacement));Reject([&]{CaptureTargets(module);},"native scene acquisition refuses mismatched main depth dimensions");memcpy(target.data()+0x50,&depthPointer,sizeof(depthPointer));
    replacement=nullptr;memcpy(target.data()+0x44,&replacement,sizeof(replacement));Reject([&]{CaptureTargets(module);},"missing native color is refused without a COM call");memcpy(target.data()+0x44,&colorPointer,sizeof(colorPointer));
    ComPtr<ID3D11DeviceContext> deferred;Require(device->CreateDeferredContext(0,&deferred),"Create wrong native context oracle");*reinterpret_cast<ID3D11DeviceContext**>(image+CaptureContextRva)=deferred.Get();Reject([&]{CaptureTargets(module);},"native target globals cannot substitute a deferred context");*reinterpret_cast<ID3D11DeviceContext**>(image+CaptureContextRva)=context.Get();
    ComPtr<ID3D11Device> foreignDevice;ComPtr<ID3D11DeviceContext> foreignContext;Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&foreignDevice,&level,&foreignContext),"Create foreign native target oracle");*reinterpret_cast<ID3D11DeviceContext**>(image+CaptureContextRva)=foreignContext.Get();Reject([&]{CaptureTargets(module);},"native context and main targets cannot cross devices");
    *reinterpret_cast<ID3D11DeviceContext**>(image+CaptureContextRva)=nullptr;Reject([&]{CaptureTargets(module);},"missing native context refuses cleanly");*reinterpret_cast<const unsigned char**>(image+CaptureSceneTargetRva)=nullptr;Reject([&]{CaptureTargets(module);},"missing native main target refuses cleanly");
}
static void RenderCaptureTests(const fs::path& root) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create render coordinator WARP device");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=8;desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> color,depth,auxColor,auxDepth,screen;ComPtr<ID3D11RenderTargetView> view,auxView,screenView;ComPtr<ID3D11DepthStencilView> depthView,auxDepthView;
    Require(device->CreateTexture2D(&desc,nullptr,&color),"Create coordinator main color");Require(device->CreateTexture2D(&desc,nullptr,&auxColor),"Create equally sized auxiliary color");
    Require(device->CreateRenderTargetView(color.Get(),nullptr,&view),"Create coordinator main RTV");Require(device->CreateRenderTargetView(auxColor.Get(),nullptr,&auxView),"Create coordinator auxiliary RTV");
    desc.Format=DXGI_FORMAT_D32_FLOAT;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;
    Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create coordinator main depth");Require(device->CreateTexture2D(&desc,nullptr,&auxDepth),"Create auxiliary depth");
    Require(device->CreateDepthStencilView(depth.Get(),nullptr,&depthView),"Create coordinator main DSV");Require(device->CreateDepthStencilView(auxDepth.Get(),nullptr,&auxDepthView),"Create coordinator auxiliary DSV");
    desc.Format=DXGI_FORMAT_B8G8R8A8_UNORM;desc.BindFlags=D3D11_BIND_RENDER_TARGET;Require(device->CreateTexture2D(&desc,nullptr,&screen),"Create coordinator displayed byte target");Require(device->CreateRenderTargetView(screen.Get(),nullptr,&screenView),"Create coordinator screen RTV");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position{float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),.5,1);}";
    const char* pixel="float4 main():SV_Target{return float4(.125,.625,.25,1);}";
    ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",0,0,&vs,&error),"Compile coordinator VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&ps,&error),"Compile coordinator PS");
    ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create coordinator VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create coordinator PS");
    Camera camera;for(unsigned i=0;i<4;++i)camera.transform[i*5]=1;camera.projection[0]=1;camera.projection[5]=2;camera.projection[10]=1.1f;camera.projection[11]=1;camera.projection[14]=-1.1f;camera.nativeFovRadians=1.2;camera.simulationSeconds=12.5;
    Settings settings;settings.folder=root/L"native-render-coordinator";settings.hdrLayers=settings.orderedLayers=settings.depth.enabled=true;settings.audio=false;settings.fps={10,1};
    auto budget=std::make_shared<ResourceBudget>(1024*1024);RenderCapture capture(context.Get(),budget);
    Reject([&]{RenderCapture competing(context.Get(),budget);},"only one capture coordinator may own native context dispatch");
    capture.Begin(1,color.Get(),depth.Get());Reject([&]{capture.Present(1,screen.Get(),settings);},"raw output cannot bypass the required main SceneEnd");
    const float background[]={.25f,.5f,.75f,1},other[]={.75f,.25f,.125f,1};context->ClearRenderTargetView(view.Get(),background);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,1,0);
    ID3D11RenderTargetView* rtv=auxView.Get();context->OMSetRenderTargets(1,&rtv,auxDepthView.Get());context->ClearRenderTargetView(auxView.Get(),other);context->ClearDepthStencilView(auxDepthView.Get(),D3D11_CLEAR_DEPTH,.75f,0);
    Check(!capture.MainScene()&&!capture.SceneEnd(Camera{}),"equally sized auxiliary scene cannot seal the main tape or supply its camera");
    rtv=view.Get();context->OMSetRenderTargets(1,&rtv,depthView.Get());context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    D3D11_VIEWPORT viewport{};viewport.Width=8;viewport.Height=4;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);
    capture.Enter(Objects);std::thread enqueue([&]{capture.Enqueue(123);});enqueue.join();capture.Leave(Objects);
    capture.BeforeDraw(123);context->Draw(3,0);
    Reject([&]{capture.SceneEnd(camera);},"main SceneEnd refuses an unfinished native item/category scope");
    capture.AfterDraw(123);Check(capture.MainScene()&&capture.SnapshotScene(camera),"coordinator snapshots the main camera/depth after delayed worker-tagged draws");
    Check(!capture.MainScene()&&!capture.SnapshotScene(Camera{}),"later views cannot replace the camera/depth snapshot while overlay capture continues");
    const char* overlayPixel="float4 main():SV_Target{return float4(.75,.25,.125,.5);}";ComPtr<ID3DBlob> overlayCode;Require(D3DCompile(overlayPixel,strlen(overlayPixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&overlayCode,&error),"Compile post-scene overlay oracle");ComPtr<ID3D11PixelShader> overlay;Require(device->CreatePixelShader(overlayCode->GetBufferPointer(),overlayCode->GetBufferSize(),nullptr,&overlay),"Create post-scene overlay shader");
    D3D11_DEPTH_STENCIL_DESC overlayDepthDesc{};overlayDepthDesc.DepthEnable=FALSE;overlayDepthDesc.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;overlayDepthDesc.DepthFunc=D3D11_COMPARISON_ALWAYS;ComPtr<ID3D11DepthStencilState> overlayDepth;Require(device->CreateDepthStencilState(&overlayDepthDesc,&overlayDepth),"Create native depth-free overlay state");
    D3D11_BLEND_DESC overlayBlendDesc{};auto& blend=overlayBlendDesc.RenderTarget[0];blend.BlendEnable=TRUE;blend.SrcBlend=D3D11_BLEND_SRC_ALPHA;blend.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;blend.BlendOp=D3D11_BLEND_OP_ADD;blend.SrcBlendAlpha=D3D11_BLEND_ONE;blend.DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;blend.BlendOpAlpha=D3D11_BLEND_OP_ADD;blend.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;ComPtr<ID3D11BlendState> overlayBlend;Require(device->CreateBlendState(&overlayBlendDesc,&overlayBlend),"Create native overlay blend");
    context->PSSetShader(overlay.Get(),nullptr,0);context->OMSetDepthStencilState(overlayDepth.Get(),0);context->OMSetBlendState(overlayBlend.Get(),nullptr,~0U);context->Draw(3,0);
    capture.SealScene();Reject([&]{capture.SealScene();},"post-scene native tape seals exactly once before its presentation resolve");
    context->ClearRenderTargetView(view.Get(),other);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,1,0);
    context->ClearRenderTargetView(screenView.Get(),background);Readback raw;const auto firstRaw=raw.Copy(context.Get(),screen.Get());
    Reject([&]{capture.Present(2,screen.Get(),settings);},"presentation cannot pair a different frame epoch");
    auto legacy=settings;legacy.orderedLayers=false;Reject([&]{capture.Present(1,screen.Get(),legacy);},"native separated output cannot silently replace ordered runs with flat categories");
    auto source=capture.Present(1,screen.Get(),settings);Reject([&]{capture.Present(1,screen.Get(),settings);},"one captured frame cannot be published twice");
    Check(source->OrderedImages().size()==3&&source->OrderedImages()[1].layer==Objects&&source->OrderedImages()[2].layer==Other,"native ordered output retains delayed objects and later screen-space overlays");
    capture.Begin(2,color.Get(),depth.Get());context->ClearRenderTargetView(view.Get(),other);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,.75f,0);rtv=view.Get();context->OMSetRenderTargets(1,&rtv,depthView.Get());
    auto nextCamera=camera;nextCamera.simulationSeconds=13;Check(capture.SceneEnd(nextCamera),"subsequent frame seals independently while the previous source remains retained");
    context->ClearRenderTargetView(screenView.Get(),other);const auto secondRaw=raw.Copy(context.Get(),screen.Get());auto next=capture.Present(2,screen.Get(),settings);
    context->ClearRenderTargetView(screenView.Get(),background);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,1,0);
    OwnerReadback owner(1024*1024);auto first=owner.Wrap(std::move(source),settings),second=owner.Wrap(std::move(next),settings);
    std::atomic<bool> done{false};std::exception_ptr failure;
    std::thread output([&]{try{
        Check(std::get<Image>(first->Read(Composite,ImagePart::Color)).bgra==firstRaw.bgra,"coordinator raw bytes survive both later presentation and UI writes");
        const auto z=std::get<FloatImage>(first->Read(Depth,ImagePart::Color));for(size_t i=0;i<z.rgba.size();i+=4)Check(std::abs(z.rgba[i]-1.8333333f)<.0001f,"main camera depth remains paired with its original draw despite later depth clears");
        const auto world=std::get<FloatImage>(first->ReadOrdered(0,ImagePart::Color)),object=std::get<FloatImage>(first->ReadOrdered(1,ImagePart::Color));
        for(size_t i=0;i<world.rgba.size();i+=4){Check(world.rgba[i]==.25f&&world.rgba[i+1]==.5f&&world.rgba[i+2]==.75f,"world output retains the main clear and excludes auxiliary work");Check(object.rgba[i]==.125f&&object.rgba[i+1]==.625f&&object.rgba[i+2]==.25f,"actual delayed tagged draw reaches its own masked object slot");}
        const auto overlayPixels=std::get<FloatImage>(first->ReadOrdered(2,ImagePart::Color));for(size_t i=0;i<overlayPixels.rgba.size();i+=4)Check(overlayPixels.rgba[i]==.75f&&overlayPixels.rgba[i+1]==.25f&&overlayPixels.rgba[i+2]==.125f&&overlayPixels.rgba[i+3]==.5f,"post-3D native overlay remains a masked Other run without overwriting the camera or final 3D depth");
        Check(first->CameraData().simulationSeconds==12.5&&second->CameraData().simulationSeconds==13,"two queued native frames retain independent camera clocks");
        PngWriter png;ExrWriter hdr(ExrWriter::Compression::None);Session session;session.Start(settings,8,4);session.AppendSource(png,*first,&hdr);first.reset();session.AppendSource(png,*second,&hdr);second.reset();session.Finish();
    }catch(...){failure=std::current_exception();}done.store(true);});
    const auto deadline=GetTickCount64()+10000;while(!done.load()&&GetTickCount64()<deadline){if(!owner.PumpOne())Sleep(1);}if(!done.load())owner.Close();output.join();if(failure)std::rethrow_exception(failure);Check(done.load(),"render owner services the complete worker output without blocking on itself");owner.PumpOne();
    Check(Decode(settings.folder/L"composite"/L"composite_00000000.png").bgra==firstRaw.bgra&&Decode(settings.folder/L"composite"/L"composite_00000001.png").bgra==secondRaw.bgra,"actual coordinator pipeline encodes both original raw images exactly");
    Check(Read(settings.folder/L"capture.json").find("\"complete\": true")!=std::string::npos&&Read(settings.folder/L"camera.csv").find("12.5")!=std::string::npos,"same-frame native source completes its actual ordered/depth/camera take");
    capture.Begin(3,color.Get(),depth.Get());context->ClearRenderTargetView(view.Get(),background);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,1,0);rtv=view.Get();context->OMSetRenderTargets(1,&rtv,depthView.Get());context->Draw(3,0);context->ClearRenderTargetView(view.Get(),other);
    Check(capture.Failed(),"unsupported late main clear is retained as a capture failure outside the native callback");Reject([&]{capture.Rethrow();},"host receives the original native acquisition failure");
    const auto forwarded=raw.CopyFloat(context.Get(),color.Get());Check(forwarded.rgba[0]==.75f&&forwarded.rgba[1]==.25f&&forwarded.rgba[2]==.125f,"failed acquisition still forwards the original native clear and preserves its pixels");
    std::printf("Native render coordinator: real context events, auxiliary exclusion, delayed tags, same-frame ordered/depth/camera output and failure forwarding PASS\n");
}
