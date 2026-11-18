#pragma once
// COM ABI from Windows SDK ID3D11DeviceContext[1..4]Vtbl; independently asserted
// against the C interface in VideoFrameContextSlotsTests.cpp on every fixture run.
namespace vrv { namespace video { namespace frames { namespace contextslots {
enum : unsigned { BaseCount=115,Context1Count=134,Context2Count=144,Context3Count=147,Context4Count=149,
    VSSetConstantBuffers=7,PSSetShaderResources=8,PSSetShader=9,PSSetSamplers=10,VSSetShader=11,
    PSSetConstantBuffers=16,IASetInputLayout=17,IASetVertexBuffers=18,IASetIndexBuffer=19,
    GSSetConstantBuffers=22,GSSetShader=23,IASetPrimitiveTopology=24,VSSetShaderResources=25,VSSetSamplers=26,
    SetPredication=30,GSSetShaderResources=31,GSSetSamplers=32,OMSetRenderTargets=33,OMSetRenderTargetsAndUnorderedAccessViews=34,
    OMSetBlendState=35,OMSetDepthStencilState=36,SOSetTargets=37,RSSetState=43,RSSetViewports=44,RSSetScissorRects=45,
    HSSetShaderResources=59,HSSetShader=60,HSSetSamplers=61,HSSetConstantBuffers=62,
    DSSetShaderResources=63,DSSetShader=64,DSSetSamplers=65,DSSetConstantBuffers=66,
    CSSetShaderResources=67,CSSetUnorderedAccessViews=68,CSSetShader=69,CSSetSamplers=70,CSSetConstantBuffers=71,ClearState=110,
    DrawIndexed=12,Draw=13,Map=14,Unmap=15,DrawIndexedInstanced=20,DrawInstanced=21,DrawAuto=38,
    DrawIndexedInstancedIndirect=39,DrawInstancedIndirect=40,Dispatch=41,DispatchIndirect=42,
    CopySubresourceRegion=46,CopyResource=47,UpdateSubresource=48,CopyStructureCount=49,
    ClearRenderTargetView=50,ClearUnorderedAccessViewUint=51,ClearUnorderedAccessViewFloat=52,ClearDepthStencilView=53,
    GenerateMips=54,SetResourceMinLOD=55,ResolveSubresource=57,ExecuteCommandList=58,
    CopySubresourceRegion1=115,UpdateSubresource1=116,DiscardResource=117,DiscardView=118,
    VSSetConstantBuffers1=119,HSSetConstantBuffers1=120,DSSetConstantBuffers1=121,GSSetConstantBuffers1=122,PSSetConstantBuffers1=123,CSSetConstantBuffers1=124,
    SwapDeviceContextState=131,ClearView=132,DiscardView1=133,
    UpdateTileMappings=134,CopyTileMappings=135,CopyTiles=136,UpdateTiles=137,ResizeTilePool=138,TiledResourceBarrier=139,
    SetHardwareProtectionState=145,Signal=147,Wait=148 };
constexpr bool PipelineState(unsigned slot) {
    return (slot>=VSSetConstantBuffers&&slot<=VSSetShader)||(slot>=PSSetConstantBuffers&&slot<=IASetIndexBuffer)||
        (slot>=GSSetConstantBuffers&&slot<=VSSetSamplers)||(slot>=SetPredication&&slot<=SOSetTargets)||
        (slot>=RSSetState&&slot<=RSSetScissorRects)||(slot>=HSSetShaderResources&&slot<=CSSetConstantBuffers)||
        slot==ClearState||(slot>=VSSetConstantBuffers1&&slot<=CSSetConstantBuffers1);
}
constexpr bool InputRange(unsigned slot) {
    return slot==VSSetConstantBuffers||slot==PSSetConstantBuffers||slot==GSSetConstantBuffers||slot==HSSetConstantBuffers||slot==DSSetConstantBuffers||
        slot==VSSetShaderResources||slot==PSSetShaderResources||slot==GSSetShaderResources||slot==HSSetShaderResources||slot==DSSetShaderResources||slot==IASetVertexBuffers||
        (slot>=VSSetConstantBuffers1&&slot<=PSSetConstantBuffers1);
}
} } } }
