#define CINTERFACE
#define D3D11_NO_HELPERS
#include <d3d11_3.h>
#include <cstddef>
#include "VideoFrameContextSlots.h"
namespace slots=vrv::video::frames::contextslots;
#define COUNT(Interface,Name) static_assert(sizeof(Interface##Vtbl)/sizeof(void*)==slots::Name,"D3D11 context interface size changed")
COUNT(ID3D11DeviceContext,BaseCount);COUNT(ID3D11DeviceContext1,Context1Count);COUNT(ID3D11DeviceContext2,Context2Count);COUNT(ID3D11DeviceContext3,Context3Count);COUNT(ID3D11DeviceContext4,Context4Count);
#undef COUNT
#define SLOT(Interface,Method) static_assert(offsetof(Interface##Vtbl,Method)/sizeof(void*)==slots::Method,"D3D11 native method slot differs from the official SDK")
SLOT(ID3D11DeviceContext,VSSetConstantBuffers);SLOT(ID3D11DeviceContext,PSSetShaderResources);SLOT(ID3D11DeviceContext,PSSetShader);SLOT(ID3D11DeviceContext,PSSetSamplers);SLOT(ID3D11DeviceContext,VSSetShader);SLOT(ID3D11DeviceContext,PSSetConstantBuffers);SLOT(ID3D11DeviceContext,IASetInputLayout);SLOT(ID3D11DeviceContext,IASetVertexBuffers);SLOT(ID3D11DeviceContext,IASetIndexBuffer);
SLOT(ID3D11DeviceContext,GSSetConstantBuffers);SLOT(ID3D11DeviceContext,GSSetShader);SLOT(ID3D11DeviceContext,IASetPrimitiveTopology);SLOT(ID3D11DeviceContext,VSSetShaderResources);SLOT(ID3D11DeviceContext,VSSetSamplers);SLOT(ID3D11DeviceContext,SetPredication);SLOT(ID3D11DeviceContext,GSSetShaderResources);SLOT(ID3D11DeviceContext,GSSetSamplers);SLOT(ID3D11DeviceContext,OMSetRenderTargets);SLOT(ID3D11DeviceContext,OMSetRenderTargetsAndUnorderedAccessViews);SLOT(ID3D11DeviceContext,OMSetBlendState);SLOT(ID3D11DeviceContext,OMSetDepthStencilState);SLOT(ID3D11DeviceContext,SOSetTargets);SLOT(ID3D11DeviceContext,RSSetState);SLOT(ID3D11DeviceContext,RSSetViewports);SLOT(ID3D11DeviceContext,RSSetScissorRects);
#define STAGE(Prefix) SLOT(ID3D11DeviceContext,Prefix##SetShaderResources);SLOT(ID3D11DeviceContext,Prefix##SetShader);SLOT(ID3D11DeviceContext,Prefix##SetSamplers);SLOT(ID3D11DeviceContext,Prefix##SetConstantBuffers)
STAGE(HS);STAGE(DS);STAGE(CS);
#undef STAGE
SLOT(ID3D11DeviceContext,CSSetUnorderedAccessViews);SLOT(ID3D11DeviceContext,ClearState);
SLOT(ID3D11DeviceContext1,VSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,HSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,DSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,GSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,PSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,CSSetConstantBuffers1);SLOT(ID3D11DeviceContext1,SwapDeviceContextState);
SLOT(ID3D11DeviceContext,DrawIndexed);SLOT(ID3D11DeviceContext,Draw);SLOT(ID3D11DeviceContext,Map);SLOT(ID3D11DeviceContext,Unmap);SLOT(ID3D11DeviceContext,DrawIndexedInstanced);SLOT(ID3D11DeviceContext,DrawInstanced);SLOT(ID3D11DeviceContext,DrawAuto);SLOT(ID3D11DeviceContext,DrawIndexedInstancedIndirect);SLOT(ID3D11DeviceContext,DrawInstancedIndirect);
SLOT(ID3D11DeviceContext,Dispatch);SLOT(ID3D11DeviceContext,DispatchIndirect);SLOT(ID3D11DeviceContext,CopySubresourceRegion);SLOT(ID3D11DeviceContext,CopyResource);SLOT(ID3D11DeviceContext,UpdateSubresource);SLOT(ID3D11DeviceContext,CopyStructureCount);SLOT(ID3D11DeviceContext,ClearRenderTargetView);SLOT(ID3D11DeviceContext,ClearUnorderedAccessViewUint);SLOT(ID3D11DeviceContext,ClearUnorderedAccessViewFloat);SLOT(ID3D11DeviceContext,ClearDepthStencilView);SLOT(ID3D11DeviceContext,GenerateMips);SLOT(ID3D11DeviceContext,SetResourceMinLOD);SLOT(ID3D11DeviceContext,ResolveSubresource);SLOT(ID3D11DeviceContext,ExecuteCommandList);
SLOT(ID3D11DeviceContext1,CopySubresourceRegion1);SLOT(ID3D11DeviceContext1,UpdateSubresource1);SLOT(ID3D11DeviceContext1,DiscardResource);SLOT(ID3D11DeviceContext1,DiscardView);SLOT(ID3D11DeviceContext1,ClearView);SLOT(ID3D11DeviceContext1,DiscardView1);
SLOT(ID3D11DeviceContext2,UpdateTileMappings);SLOT(ID3D11DeviceContext2,CopyTileMappings);SLOT(ID3D11DeviceContext2,CopyTiles);SLOT(ID3D11DeviceContext2,UpdateTiles);SLOT(ID3D11DeviceContext2,ResizeTilePool);SLOT(ID3D11DeviceContext2,TiledResourceBarrier);SLOT(ID3D11DeviceContext3,SetHardwareProtectionState);SLOT(ID3D11DeviceContext4,Signal);SLOT(ID3D11DeviceContext4,Wait);
#undef SLOT
