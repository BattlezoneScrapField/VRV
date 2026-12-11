#include <Windows.h>

static unsigned materialMemoryQueries = 0;
static SIZE_T WINAPI CountMemoryQuery(LPCVOID address, PMEMORY_BASIC_INFORMATION result, SIZE_T size) {
    ++materialMemoryQueries;
    return VirtualQuery(address, result, size);
}

#define VirtualQuery CountMemoryQuery
#include "EngineCrosshairSharp.h"
#undef VirtualQuery
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

using namespace vrv::crosshairsharp;

static int checks = 0;
static void Check(bool ok, const char* text) {
    ++checks;
    if(!ok) {
        printf("FAIL: %s\n", text);
        exit(1);
    }
}

struct MockSampler : ID3D11SamplerState {
    ULONG refs = 1;
    D3D11_SAMPLER_DESC desc = {};
    int id = 0;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** ppv) override {
        if(!ppv) return E_POINTER;
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return refs ? --refs : 0; }
    void STDMETHODCALLTYPE GetDevice(ID3D11Device** pp) override { if(pp) *pp = nullptr; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT*, void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown*) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE GetDesc(D3D11_SAMPLER_DESC* out) override { if(out) *out = desc; }
};

struct MockDevice : ID3D11Device {
    MockSampler created[8] = {};
    int createdCount = 0;
    bool failCreate = false;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** ppv) override { if(ppv) *ppv = nullptr; return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    HRESULT STDMETHODCALLTYPE CreateBuffer(const D3D11_BUFFER_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Buffer**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateTexture1D(const D3D11_TEXTURE1D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture1D**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateTexture2D(const D3D11_TEXTURE2D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture2D**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateTexture3D(const D3D11_TEXTURE3D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture3D**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateShaderResourceView(ID3D11Resource*, const D3D11_SHADER_RESOURCE_VIEW_DESC*, ID3D11ShaderResourceView**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateUnorderedAccessView(ID3D11Resource*, const D3D11_UNORDERED_ACCESS_VIEW_DESC*, ID3D11UnorderedAccessView**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateRenderTargetView(ID3D11Resource*, const D3D11_RENDER_TARGET_VIEW_DESC*, ID3D11RenderTargetView**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateDepthStencilView(ID3D11Resource*, const D3D11_DEPTH_STENCIL_VIEW_DESC*, ID3D11DepthStencilView**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC*, UINT, const void*, SIZE_T, ID3D11InputLayout**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateVertexShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11VertexShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateGeometryShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11GeometryShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateGeometryShaderWithStreamOutput(const void*, SIZE_T, const D3D11_SO_DECLARATION_ENTRY*, UINT, const UINT*, UINT, UINT, ID3D11ClassLinkage*, ID3D11GeometryShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreatePixelShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11PixelShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateHullShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11HullShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateDomainShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11DomainShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateComputeShader(const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11ComputeShader**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateClassLinkage(ID3D11ClassLinkage**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateBlendState(const D3D11_BLEND_DESC*, ID3D11BlendState**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC*, ID3D11DepthStencilState**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateRasterizerState(const D3D11_RASTERIZER_DESC*, ID3D11RasterizerState**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateSamplerState(const D3D11_SAMPLER_DESC* pDesc, ID3D11SamplerState** ppSampler) override {
        if(failCreate || !pDesc || !ppSampler || createdCount >= 8) return E_FAIL;
        MockSampler& slot = created[createdCount];
        slot.refs = 1;
        slot.desc = *pDesc;
        slot.id = 100 + createdCount;
        ++createdCount;
        *ppSampler = &slot;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE CreateQuery(const D3D11_QUERY_DESC*, ID3D11Query**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreatePredicate(const D3D11_QUERY_DESC*, ID3D11Predicate**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateCounter(const D3D11_COUNTER_DESC*, ID3D11Counter**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CreateDeferredContext(UINT, ID3D11DeviceContext**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE OpenSharedResource(HANDLE, REFIID, void**) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CheckFormatSupport(DXGI_FORMAT, UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CheckMultisampleQualityLevels(DXGI_FORMAT, UINT, UINT*) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE CheckCounterInfo(D3D11_COUNTER_INFO*) override {}
    HRESULT STDMETHODCALLTYPE CheckCounter(const D3D11_COUNTER_DESC*, D3D11_COUNTER_TYPE*, UINT*, LPSTR, UINT*, LPSTR, UINT*, LPSTR, UINT*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE CheckFeatureSupport(D3D11_FEATURE, void*, UINT) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT*, void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown*) override { return E_NOTIMPL; }
    D3D_FEATURE_LEVEL STDMETHODCALLTYPE GetFeatureLevel() override { return D3D_FEATURE_LEVEL_11_0; }
    UINT STDMETHODCALLTYPE GetCreationFlags() override { return 0; }
    HRESULT STDMETHODCALLTYPE GetDeviceRemovedReason() override { return S_OK; }
    void STDMETHODCALLTYPE GetImmediateContext(ID3D11DeviceContext**) override {}
    HRESULT STDMETHODCALLTYPE SetExceptionMode(UINT) override { return S_OK; }
    UINT STDMETHODCALLTYPE GetExceptionMode() override { return 0; }
};

struct MockContext : ID3D11DeviceContext {
    ID3D11SamplerState* boundSlot0 = nullptr;
    int psSetSamplersCalls = 0;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** ppv) override { if(ppv) *ppv = nullptr; return E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    void STDMETHODCALLTYPE GetDevice(ID3D11Device** pp) override { if(pp) *pp = nullptr; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT*, void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void*) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown*) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE VSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE PSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE PSSetShader(ID3D11PixelShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE PSSetSamplers(UINT startSlot, UINT numSamplers, ID3D11SamplerState* const* ppSamplers) override {
        ++psSetSamplersCalls;
        if(startSlot == 0 && numSamplers >= 1 && ppSamplers) boundSlot0 = ppSamplers[0];
    }
    void STDMETHODCALLTYPE VSSetShader(ID3D11VertexShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE DrawIndexed(UINT, UINT, INT) override {}
    void STDMETHODCALLTYPE Draw(UINT, UINT) override {}
    HRESULT STDMETHODCALLTYPE Map(ID3D11Resource*, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE*) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE Unmap(ID3D11Resource*, UINT) override {}
    void STDMETHODCALLTYPE PSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE IASetInputLayout(ID3D11InputLayout*) override {}
    void STDMETHODCALLTYPE IASetVertexBuffers(UINT, UINT, ID3D11Buffer* const*, const UINT*, const UINT*) override {}
    void STDMETHODCALLTYPE IASetIndexBuffer(ID3D11Buffer*, DXGI_FORMAT, UINT) override {}
    void STDMETHODCALLTYPE DrawIndexedInstanced(UINT, UINT, UINT, INT, UINT) override {}
    void STDMETHODCALLTYPE DrawInstanced(UINT, UINT, UINT, UINT) override {}
    void STDMETHODCALLTYPE GSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE GSSetShader(ID3D11GeometryShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY) override {}
    void STDMETHODCALLTYPE VSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE VSSetSamplers(UINT, UINT, ID3D11SamplerState* const*) override {}
    void STDMETHODCALLTYPE Begin(ID3D11Asynchronous*) override {}
    void STDMETHODCALLTYPE End(ID3D11Asynchronous*) override {}
    HRESULT STDMETHODCALLTYPE GetData(ID3D11Asynchronous*, void*, UINT, UINT) override { return E_NOTIMPL; }
    void STDMETHODCALLTYPE SetPredication(ID3D11Predicate*, BOOL) override {}
    void STDMETHODCALLTYPE GSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE GSSetSamplers(UINT, UINT, ID3D11SamplerState* const*) override {}
    void STDMETHODCALLTYPE OMSetRenderTargets(UINT, ID3D11RenderTargetView* const*, ID3D11DepthStencilView*) override {}
    void STDMETHODCALLTYPE OMSetRenderTargetsAndUnorderedAccessViews(UINT, ID3D11RenderTargetView* const*, ID3D11DepthStencilView*, UINT, UINT, ID3D11UnorderedAccessView* const*, const UINT*) override {}
    void STDMETHODCALLTYPE OMSetBlendState(ID3D11BlendState*, const FLOAT[4], UINT) override {}
    void STDMETHODCALLTYPE OMSetDepthStencilState(ID3D11DepthStencilState*, UINT) override {}
    void STDMETHODCALLTYPE SOSetTargets(UINT, ID3D11Buffer* const*, const UINT*) override {}
    void STDMETHODCALLTYPE DrawAuto() override {}
    void STDMETHODCALLTYPE DrawIndexedInstancedIndirect(ID3D11Buffer*, UINT) override {}
    void STDMETHODCALLTYPE DrawInstancedIndirect(ID3D11Buffer*, UINT) override {}
    void STDMETHODCALLTYPE Dispatch(UINT, UINT, UINT) override {}
    void STDMETHODCALLTYPE DispatchIndirect(ID3D11Buffer*, UINT) override {}
    void STDMETHODCALLTYPE RSSetState(ID3D11RasterizerState*) override {}
    void STDMETHODCALLTYPE RSSetViewports(UINT, const D3D11_VIEWPORT*) override {}
    void STDMETHODCALLTYPE RSSetScissorRects(UINT, const D3D11_RECT*) override {}
    void STDMETHODCALLTYPE CopySubresourceRegion(ID3D11Resource*, UINT, UINT, UINT, UINT, ID3D11Resource*, UINT, const D3D11_BOX*) override {}
    void STDMETHODCALLTYPE CopyResource(ID3D11Resource*, ID3D11Resource*) override {}
    void STDMETHODCALLTYPE UpdateSubresource(ID3D11Resource*, UINT, const D3D11_BOX*, const void*, UINT, UINT) override {}
    void STDMETHODCALLTYPE CopyStructureCount(ID3D11Buffer*, UINT, ID3D11UnorderedAccessView*) override {}
    void STDMETHODCALLTYPE ClearRenderTargetView(ID3D11RenderTargetView*, const FLOAT[4]) override {}
    void STDMETHODCALLTYPE ClearUnorderedAccessViewUint(ID3D11UnorderedAccessView*, const UINT[4]) override {}
    void STDMETHODCALLTYPE ClearUnorderedAccessViewFloat(ID3D11UnorderedAccessView*, const FLOAT[4]) override {}
    void STDMETHODCALLTYPE ClearDepthStencilView(ID3D11DepthStencilView*, UINT, FLOAT, UINT8) override {}
    void STDMETHODCALLTYPE GenerateMips(ID3D11ShaderResourceView*) override {}
    void STDMETHODCALLTYPE SetResourceMinLOD(ID3D11Resource*, FLOAT) override {}
    FLOAT STDMETHODCALLTYPE GetResourceMinLOD(ID3D11Resource*) override { return 0.0f; }
    void STDMETHODCALLTYPE ResolveSubresource(ID3D11Resource*, UINT, ID3D11Resource*, UINT, DXGI_FORMAT) override {}
    void STDMETHODCALLTYPE ExecuteCommandList(ID3D11CommandList*, BOOL) override {}
    void STDMETHODCALLTYPE HSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE HSSetShader(ID3D11HullShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE HSSetSamplers(UINT, UINT, ID3D11SamplerState* const*) override {}
    void STDMETHODCALLTYPE HSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE DSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE DSSetShader(ID3D11DomainShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE DSSetSamplers(UINT, UINT, ID3D11SamplerState* const*) override {}
    void STDMETHODCALLTYPE DSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE CSSetShaderResources(UINT, UINT, ID3D11ShaderResourceView* const*) override {}
    void STDMETHODCALLTYPE CSSetUnorderedAccessViews(UINT, UINT, ID3D11UnorderedAccessView* const*, const UINT*) override {}
    void STDMETHODCALLTYPE CSSetShader(ID3D11ComputeShader*, ID3D11ClassInstance* const*, UINT) override {}
    void STDMETHODCALLTYPE CSSetSamplers(UINT, UINT, ID3D11SamplerState* const*) override {}
    void STDMETHODCALLTYPE CSSetConstantBuffers(UINT, UINT, ID3D11Buffer* const*) override {}
    void STDMETHODCALLTYPE VSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE PSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE PSGetShader(ID3D11PixelShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE PSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE VSGetShader(ID3D11VertexShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE PSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE IAGetInputLayout(ID3D11InputLayout**) override {}
    void STDMETHODCALLTYPE IAGetVertexBuffers(UINT, UINT, ID3D11Buffer**, UINT*, UINT*) override {}
    void STDMETHODCALLTYPE IAGetIndexBuffer(ID3D11Buffer**, DXGI_FORMAT*, UINT*) override {}
    void STDMETHODCALLTYPE GSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE GSGetShader(ID3D11GeometryShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE IAGetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY*) override {}
    void STDMETHODCALLTYPE VSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE VSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE GetPredication(ID3D11Predicate**, BOOL*) override {}
    void STDMETHODCALLTYPE GSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE GSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE OMGetRenderTargets(UINT, ID3D11RenderTargetView**, ID3D11DepthStencilView**) override {}
    void STDMETHODCALLTYPE OMGetRenderTargetsAndUnorderedAccessViews(UINT, ID3D11RenderTargetView**, ID3D11DepthStencilView**, UINT, UINT, ID3D11UnorderedAccessView**) override {}
    void STDMETHODCALLTYPE OMGetBlendState(ID3D11BlendState**, FLOAT[4], UINT*) override {}
    void STDMETHODCALLTYPE OMGetDepthStencilState(ID3D11DepthStencilState**, UINT*) override {}
    void STDMETHODCALLTYPE SOGetTargets(UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE RSGetState(ID3D11RasterizerState**) override {}
    void STDMETHODCALLTYPE RSGetViewports(UINT*, D3D11_VIEWPORT*) override {}
    void STDMETHODCALLTYPE RSGetScissorRects(UINT*, D3D11_RECT*) override {}
    void STDMETHODCALLTYPE HSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE HSGetShader(ID3D11HullShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE HSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE HSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE DSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE DSGetShader(ID3D11DomainShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE DSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE DSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE CSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView**) override {}
    void STDMETHODCALLTYPE CSGetUnorderedAccessViews(UINT, UINT, ID3D11UnorderedAccessView**) override {}
    void STDMETHODCALLTYPE CSGetShader(ID3D11ComputeShader**, ID3D11ClassInstance**, UINT*) override {}
    void STDMETHODCALLTYPE CSGetSamplers(UINT, UINT, ID3D11SamplerState**) override {}
    void STDMETHODCALLTYPE CSGetConstantBuffers(UINT, UINT, ID3D11Buffer**) override {}
    void STDMETHODCALLTYPE ClearState() override {}
    void STDMETHODCALLTYPE Flush() override {}
    D3D11_DEVICE_CONTEXT_TYPE STDMETHODCALLTYPE GetType() override { return D3D11_DEVICE_CONTEXT_IMMEDIATE; }
    UINT STDMETHODCALLTYPE GetContextFlags() override { return 0; }
    HRESULT STDMETHODCALLTYPE FinishCommandList(BOOL, ID3D11CommandList**) override { return E_NOTIMPL; }
};

__declspec(naked) static void InvokeSetMaterial(void*, void*) {
    __asm {
        mov ecx, [esp + 4]
        call dword ptr [esp + 8]
        ret
    }
}

__declspec(naked) static unsigned InvokeFlushExit(void*) {
    __asm {
        sub esp, 0x1c0
        mov dword ptr [esp + 0x1a8], 0x51a2b3c4
        call dword ptr [esp + 0x1c4]
        mov eax, ecx
        add esp, 0x1c0
        ret
    }
}

__declspec(naked) static unsigned InvokeSpriteSnap(void*, void*, float*, unsigned) {
    __asm {
        push ebp
        push ebx
        push esi
        mov esi, [esp + 16]
        mov edx, [esp + 20]
        mov eax, [esp + 24]
        mov ebx, [esp + 28]
        sub esp, 0x30
        lea ebp, [esp + 0x30]
        mov ecx, [eax + 0]
        mov [ebp - 0x24], ecx
        mov ecx, [eax + 4]
        mov [ebp - 0x20], ecx
        mov ecx, [eax + 8]
        mov [ebp - 0x1c], ecx
        mov ecx, [eax + 12]
        mov [ebp - 0x18], ecx
        call edx
        mov edx, [esp + 0x30 + 24]
        mov [edx + 0], ecx
        movss dword ptr [edx + 4], xmm1
        mov ecx, [ebp - 0x24]
        mov [edx + 8], ecx
        mov ecx, [ebp - 0x20]
        mov [edx + 12], ecx
        mov ecx, [ebp - 0x1c]
        mov [edx + 16], ecx
        mov ecx, [ebp - 0x18]
        mov [edx + 20], ecx
        add esp, 0x30
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

int main(int argc, char** argv) {
    const bool redSampler = argc > 2 && !strcmp(argv[2], "red-sampler");
    const bool redSnap = argc > 2 && !strcmp(argv[2], "red-snap");

    if(argc > 1 && strcmp(argv[1], "embedded")) {
        std::ifstream file(argv[1], std::ios::binary);
        std::vector<char> bytes((std::istreambuf_iterator<char>(file)), {});
        Check(bytes.size() > 4096, "live public185 image readable");
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data() + dos->e_lfanew);
        Check(dos->e_magic == IMAGE_DOS_SIGNATURE &&
              nt->FileHeader.TimeDateStamp == vrv::messages::EngineTimestamp &&
              nt->OptionalHeader.SizeOfImage == vrv::messages::EngineImageSize,
              "exact supported public185 image identity");
        const auto* sections = IMAGE_FIRST_SECTION(nt);
        const auto matches = [&](DWORD rva, const void* expected, size_t size) {
            for(int i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
                const auto& s = sections[i];
                if(rva >= s.VirtualAddress && rva - s.VirtualAddress + size <= s.SizeOfRawData) {
                    const size_t at = s.PointerToRawData + rva - s.VirtualAddress;
                    return at + size <= bytes.size() && !memcmp(bytes.data() + at, expected, size);
                }
            }
            return false;
        };
        Check(matches(SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes)),
              "SetMaterialState hook site matches public185 capture");
        Check(matches(FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes)),
              "FlushStates exit hook site matches public185 capture");
        Check(matches(SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes)),
              "Sprite::Draw2D quad snap hook site matches public185 capture");
        // Confirm native FlushStates hardcodes MIN_MAG_MIP_LINEAR(0x15)/ANISOTROPIC(0x55) + MaxLOD=FLT_MAX.
        const unsigned char nativeSampler[] = {
            0x3b, 0xf9, 0xc7, 0x44, 0x24, 0x40, 0xff, 0xff, 0x7f, 0x7f,
            0x1b, 0xc0, 0x83, 0xe0, 0x40, 0x83, 0xc0, 0x15
        };
        Check(matches(0x2c2c09, nativeSampler, sizeof(nativeSampler)),
              "native FlushStates root-cause bytes confirmed in public185 capture");
        // Confirm MapRadar_Draw (0x1a7f4d) pushes [0x128a0d4] and MapRadar_Init (0x1aa7fa) stores [0x128a0d4].
        const unsigned char mapRadarDrawPush[] = { 0xff, 0x35, 0xd4, 0xa0, 0x28, 0x01, 0x8b, 0xce };
        const unsigned char mapRadarInitStore[] = { 0xa3, 0xd4, 0xa0, 0x28, 0x01, 0x85, 0xc0 };
        Check(matches(0x1a7f4d, mapRadarDrawPush, sizeof(mapRadarDrawPush)) &&
              matches(0x1aa7fa, mapRadarInitStore, sizeof(mapRadarInitStore)),
              "MapRadar global Bitmap* slot (0x4aa0d4) confirmed in public185 capture");
    }

    // Pure name classifier checks.
    Check(IsReticleName("ir_cann.TGA"), "matches uppercase TGA reticle sheet");
    Check(IsReticleName("SR_RCKSP.dds"), "matches mixed-case dds reticle sheet");
    Check(IsReticleName("ir_mort"), "matches bare reticle sheet name");
    Check(!IsReticleName("ir_cannon.TGA"), "rejects longer prefix collision");
    Check(!IsReticleName("square.1"), "rejects non-reticle sprite");
    Check(!IsReticleName(""), "rejects empty sprite name");
    Check(IsSharpSpriteName("colorize.tga"), "matches radar colorize sheet");
    Check(IsSharpSpriteName("COLORIZE_X2_0.DDS"), "matches scaled colorize sheet");
    Check(IsSharpSpriteName("bzone.tga"), "matches bzone bitmap text sprite sheet");
    Check(IsSharpSpriteName("blnkspot.tga"), "matches blnkspot HUD sprite sheet");
    Check(IsSharpSpriteName("sight.tga"), "matches sight HUD sprite sheet");
    Check(!IsSharpSpriteName("colorized.tga"), "rejects colorize prefix collision");
    Check(!IsSharpSpriteName("smoke.tga"), "rejects 3D world particle smoke sprite");
    Check(!IsSharpSpriteName("flame.tga"), "rejects 3D world particle flame sprite");
    Check(!IsSharpSpriteName("square.1"), "rejects non-sharp sprite");

    auto* image = static_cast<unsigned char*>(
        VirtualAlloc(nullptr, vrv::messages::EngineImageSize, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE));
    Check(image != nullptr, "relocated public185 fixture allocated");
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(image);
    dos->e_magic = IMAGE_DOS_SIGNATURE;
    dos->e_lfanew = 0x100;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS32*>(image + 0x100);
    nt->Signature = IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine = IMAGE_FILE_MACHINE_I386;
    nt->FileHeader.TimeDateStamp = vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR32_MAGIC;
    nt->OptionalHeader.SizeOfImage = vrv::messages::EngineImageSize;

    // Populate the 3 exact native hook boundaries with clean returns right after.
    memcpy(image + SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes));
    // Cleanly unwind the prologue (leave; ret) right after SetMaterialStateBytes.
    image[SetMaterialStateRva + sizeof(SetMaterialStateBytes)] = 0xc9;
    image[SetMaterialStateRva + sizeof(SetMaterialStateBytes) + 1] = 0xc3;

    memcpy(image + FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes));
    image[FlushStatesExitRva + sizeof(FlushStatesExitBytes)] = 0xc3;

    memcpy(image + SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes));
    image[SpriteDrawSnapRva + sizeof(SpriteDrawSnapBytes)] = 0xc3;

    MockDevice device1, device2;
    MockContext context;
    MockSampler linearSampler;
    linearSampler.desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    linearSampler.desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    linearSampler.desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    linearSampler.desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    linearSampler.desc.MaxLOD = FLT_MAX;
    linearSampler.id = 1;
    context.boundSlot0 = &linearSampler;

    *reinterpret_cast<ID3D11Device**>(image + DeviceRva) = &device1;
    *reinterpret_cast<ID3D11DeviceContext**>(image + ContextRva) = &context;
    *reinterpret_cast<ID3D11SamplerState**>(image + SamplerCacheRva) = &linearSampler;

    // Populate sprite_tab (0xa8b5ed0) and sprite_names (0xa8c9ed0) with all 10 reticles,
    // 2 non-sharp sprites, plus radar colorize.tga and bzone.tga.
    unsigned char fakeReticleBmps[vrv::crosshair::kRETICLE_COUNT][16] = {};
    unsigned char fakeOtherBmp[16] = {};
    unsigned char fakeCursorBmp[16] = {};
    unsigned char fakeCursorObj[0x40] = {};
    unsigned char fakeColorizeBmp[16] = {};
    unsigned char fakeColorizeX2Bmp[16] = {};
    unsigned char fakeColorizeX3Bmp[16] = {};
    unsigned char fakeBzoneBmp[16] = {};
    unsigned char fakeBlnkspotBmp[16] = {};
    unsigned char fakeSightBmp[16] = {};
    unsigned char fakeFont0Bmp[16] = {};
    unsigned char fakeFont0ReloadedBmp[16] = {};
    unsigned char fakeFont1Bmp[16] = {};
    unsigned char fakeFont1SwappedBmp[16] = {};
    unsigned char fakeLoadbarFontBmp[16] = {};
    unsigned char fakeMapRadarBmp[16] = {};
    unsigned char fakeMapRadarReloadedBmp[16] = {};
    *reinterpret_cast<void**>(fakeCursorObj + kCursorBitmapOffset) = fakeCursorBmp;
    *reinterpret_cast<void**>(image + CurCursorRva) = fakeCursorObj;
    *reinterpret_cast<void**>(image + MapRadarBmpRva) = fakeMapRadarBmp;

    const int colorizeSpriteIdx = vrv::crosshair::kRETICLE_COUNT + 2;
    const int bzoneSpriteIdx = vrv::crosshair::kRETICLE_COUNT + 3;
    const int blnkspotSpriteIdx = vrv::crosshair::kRETICLE_COUNT + 4;
    const int sightSpriteIdx = vrv::crosshair::kRETICLE_COUNT + 5;
    const int spriteCount = vrv::crosshair::kRETICLE_COUNT + 6;
    *reinterpret_cast<int*>(image + SpriteCountRva) = spriteCount;
    for(int r = 0; r < vrv::crosshair::kRETICLE_COUNT; ++r) {
        *reinterpret_cast<void**>(image + SpriteTabRva + r * kSpriteStride) = fakeReticleBmps[r];
        char nm[64] = {};
        snprintf(nm, sizeof(nm), "%s.TGA", vrv::crosshair::kRETICLES[r]);
        memcpy(image + SpriteNamesRva + r * kSpriteNameStride, nm, sizeof(nm));
    }
    *reinterpret_cast<void**>(image + SpriteTabRva + vrv::crosshair::kRETICLE_COUNT * kSpriteStride) = fakeOtherBmp;
    memcpy(image + SpriteNamesRva + vrv::crosshair::kRETICLE_COUNT * kSpriteNameStride, "square.1", 9);
    *reinterpret_cast<void**>(image + SpriteTabRva + (vrv::crosshair::kRETICLE_COUNT + 1) * kSpriteStride) = fakeOtherBmp;
    memcpy(image + SpriteNamesRva + (vrv::crosshair::kRETICLE_COUNT + 1) * kSpriteNameStride, "hud_icon.TGA", 13);
    *reinterpret_cast<void**>(image + SpriteTabRva + colorizeSpriteIdx * kSpriteStride) = fakeColorizeBmp;
    memcpy(image + SpriteNamesRva + colorizeSpriteIdx * kSpriteNameStride, "colorize.tga", 13);
    *reinterpret_cast<void**>(image + SpriteTabRva + bzoneSpriteIdx * kSpriteStride) = fakeBzoneBmp;
    memcpy(image + SpriteNamesRva + bzoneSpriteIdx * kSpriteNameStride, "bzone.tga", 10);
    *reinterpret_cast<void**>(image + SpriteTabRva + blnkspotSpriteIdx * kSpriteStride) = fakeBlnkspotBmp;
    memcpy(image + SpriteNamesRva + blnkspotSpriteIdx * kSpriteNameStride, "blnkspot.tga", 13);
    *reinterpret_cast<void**>(image + SpriteTabRva + sightSpriteIdx * kSpriteStride) = fakeSightBmp;
    memcpy(image + SpriteNamesRva + sightSpriteIdx * kSpriteNameStride, "sight.tga", 10);

    // Populate synthetic engine font trees (0xa861870, 0xa861868), loadbar font (0x4aa0b8),
    // and global Bitmap BST (0x4786b8 / 0x4786bc) with IFace colorize_x2_0.
    struct FakeNode { unsigned hash; void* value; FakeNode* left; FakeNode* right; unsigned pad; };
    std::vector<unsigned char> fakeFontWrap0(kFontObjectOffset + kFontBitmapOffset + 4, 0);
    std::vector<unsigned char> fakeFontWrap1(kFontObjectOffset + kFontBitmapOffset + 4, 0);
    std::vector<unsigned char> fakeLoadbarFont(kFontBitmapOffset + 4, 0);
    *reinterpret_cast<void**>(&fakeFontWrap0[kFontObjectOffset + kFontBitmapOffset]) = fakeFont0Bmp;
    *reinterpret_cast<void**>(&fakeFontWrap1[kFontObjectOffset + kFontBitmapOffset]) = fakeFont1Bmp;
    *reinterpret_cast<void**>(&fakeLoadbarFont[kFontBitmapOffset]) = fakeLoadbarFontBmp;
    FakeNode fontNode0 = { 0x06c5a76fu, fakeFontWrap0.data(), nullptr, nullptr, 0 };
    FakeNode fontNode1 = { 0xfccb00d0u, fakeFontWrap1.data(), nullptr, nullptr, 0 };
    *reinterpret_cast<void**>(image + FontTree0Rva) = &fontNode0;
    *reinterpret_cast<void**>(image + FontTree1Rva) = &fontNode1;
    *reinterpret_cast<void**>(image + LoadbarFontRva) = fakeLoadbarFont.data();

    // Global Bitmap BST: root = colorize_x2_0 (0x21E23ED5), later insert colorize_x3_0 (0x203A9252 < root -> left).
    FakeNode bmpNodeX3 = { 0x203A9252u, fakeColorizeX3Bmp, nullptr, nullptr, 0 };
    FakeNode bmpNodeX2 = { 0x21E23ED5u, fakeColorizeX2Bmp, nullptr, nullptr, 0 };
    *reinterpret_cast<void**>(image + BitmapTreeRootRva) = &bmpNodeX2;
    *reinterpret_cast<int*>(image + BitmapTreeCountRva) = 1;

    auto makeItem = [](void* bmp, unsigned char texCount = 1, int srvSlot = -1) {
        std::vector<unsigned char> item(0x140, 0);
        item[kMatTexCountOffset] = texCount;
        *reinterpret_cast<void**>(&item[kMatBitmap0Offset]) = bmp;
        *reinterpret_cast<int*>(&item[kMatSrvSlotOffset]) = srvSlot;
        return item;
    };

    auto reticleItem = makeItem(fakeReticleBmps[0]);
    auto cursorItem = makeItem(fakeCursorBmp);
    auto worldItem = makeItem(fakeOtherBmp);

    auto runDraw = [&](std::vector<unsigned char>& item) {
        InvokeSetMaterial(item.data(), image + SetMaterialStateRva);
        const unsigned cookie = InvokeFlushExit(image + FlushStatesExitRva);
        Check(cookie == 0x51a2b3c4, "FlushStates exit preserves stack cookie load");
    };

    auto runSnap = [&](int spriteIdx, float x0, float y0, float x1, float y1,
                       float& ox0, float& oy0, float& ox1, float& oy1) {
        float buf[6] = { y1, x1, y0, x0, 0.0f, 0.0f };
        InvokeSpriteSnap(image + SpriteTabRva + spriteIdx * kSpriteStride,
                         image + SpriteDrawSnapRva, buf, 0x12345678u);
        unsigned ecxOut = 0;
        memcpy(&ecxOut, &buf[0], 4);
        Check(ecxOut == 0x12345678u, "Sprite::Draw2D snap preserves mov ecx,ebx");
        oy1 = buf[2];
        ox1 = buf[3];
        oy0 = buf[4];
        ox0 = buf[5];
        Check(buf[1] == oy0, "Sprite::Draw2D snap loads snapped y0 into xmm1");
    };

    auto checkBoundPoint = [&](const char* label) {
        Check(context.boundSlot0 != nullptr && context.boundSlot0 != &linearSampler, label);
        D3D11_SAMPLER_DESC d = {};
        context.boundSlot0->GetDesc(&d);
        Check(d.Filter == D3D11_FILTER_MIN_MAG_MIP_POINT &&
              d.AddressU == D3D11_TEXTURE_ADDRESS_CLAMP &&
              d.AddressV == D3D11_TEXTURE_ADDRESS_CLAMP &&
              d.AddressW == D3D11_TEXTURE_ADDRESS_CLAMP &&
              d.MinLOD == 0.0f && d.MaxLOD == 0.0f && d.MaxAnisotropy == 1,
              label);
    };

    if(redSampler) {
        runDraw(reticleItem);
        checkBoundPoint("reticle draw binds POINT/CLAMP/MaxLOD=0 sampler");
        return 0;
    }
    if(redSnap) {
        float x0, y0, x1, y1;
        runSnap(0, 512.37f, 384.63f, 544.37f, 416.63f, x0, y0, x1, y1);
        Check(x0 == 512.0f && y0 == 385.0f && x1 == 544.0f && y1 == 417.0f,
              "reticle quad snaps fractional projected coordinates to exact integer pixels");
        return 0;
    }

    auto module = reinterpret_cast<HMODULE>(image);
    // Atomic mismatch refusal: corrupting any single site leaves all sites untouched.
    for(DWORD rva : { SetMaterialStateRva, FlushStatesExitRva, SpriteDrawSnapRva }) {
        image[rva] ^= 1;
        Check(!adapter.Install(module), "mismatched site refuses partial install");
        image[rva] ^= 1;
    }
    Check(!memcmp(image + SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes)) &&
          !memcmp(image + FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes)) &&
          !memcmp(image + SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes)),
          "refused installs leave all engine instructions untouched");

    Check(adapter.Install(module), "install crosshair sharp adapter on relocated capture");
    Check(adapter.Install(module), "repeated install is idempotent");

    // 1. All 10 reticle sheets bind POINT/CLAMP/MaxLOD=0 sampler.
    for(int r = 0; r < vrv::crosshair::kRETICLE_COUNT; ++r) {
        auto item = makeItem(fakeReticleBmps[r]);
        runDraw(item);
        checkBoundPoint("reticle draw binds POINT/CLAMP/MaxLOD=0 sampler");
    }
    Check(device1.createdCount == 1, "single cached POINT sampler created for all reticle draws");

    // 2. Non-reticle draw immediately restores cached slot-0 linear sampler.
    const int callsBeforeRestore = context.psSetSamplersCalls;
    runDraw(worldItem);
    Check(context.boundSlot0 == &linearSampler, "non-reticle draw restores cached slot-0 linear sampler");
    Check(context.psSetSamplersCalls == callsBeforeRestore + 1, "exactly one PSSetSamplers call restores slot 0");

    // 3. Steady-state non-reticle draws perform zero extra D3D11 calls.
    const int callsSteady = context.psSetSamplersCalls;
    runDraw(worldItem);
    runDraw(worldItem);
    Check(context.psSetSamplersCalls == callsSteady, "steady non-reticle draws have zero PSSetSamplers overhead");
    constexpr unsigned worldDraws = 100000;
    const unsigned queriesBefore = materialMemoryQueries;
    LARGE_INTEGER frequency{}, began{}, ended{};
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&began);
    unsigned lastCookie = 0;
    for(unsigned i = 0; i < worldDraws; ++i) {
        InvokeSetMaterial(worldItem.data(), image + SetMaterialStateRva);
        lastCookie = InvokeFlushExit(image + FlushStatesExitRva);
    }
    QueryPerformanceCounter(&ended);
    const unsigned drawQueries = materialMemoryQueries - queriesBefore;
    printf("World materials: %u draws, %u memory queries, %.2f ms\n", worldDraws, drawQueries,
        (ended.QuadPart - began.QuadPart) * 1000.0 / frequency.QuadPart);
    Check(drawQueries == 0, "ordinary world materials issue no VirtualQuery calls after warmup");
    Check(lastCookie == 0x51a2b3c4 && context.psSetSamplersCalls == callsSteady && context.boundSlot0 == &linearSampler,
          "ordinary world material batch preserves the native sampler and stack cookie");

    // 4. Active cursor bitmap binds POINT/CLAMP/MaxLOD=0 sampler.
    runDraw(cursorItem);
    checkBoundPoint("cursor draw binds POINT/CLAMP/MaxLOD=0 sampler");

    // 5. Direct FlushStates without SetMaterialState restores linear sampler (no sticky leak).
    InvokeFlushExit(image + FlushStatesExitRva);
    Check(context.boundSlot0 == &linearSampler, "direct FlushStates without SetMaterialState restores linear sampler");

    // 6. Material with texCount==0 or srvSlot==0 never activates POINT sampler.
    runDraw(reticleItem);
    checkBoundPoint("reticle re-binds POINT before zero-tex check");
    auto noTexItem = makeItem(fakeReticleBmps[0], 0, -1);
    runDraw(noTexItem);
    Check(context.boundSlot0 == &linearSampler, "texCount==0 material restores linear sampler");
    runDraw(reticleItem);
    auto rawSrvItem = makeItem(fakeReticleBmps[0], 1, 0);
    runDraw(rawSrvItem);
    Check(context.boundSlot0 == &linearSampler, "slot-0 raw SRV override restores linear sampler");

    // 7. Device reset releases old sampler (refcount -> 0) and creates a fresh sampler on device2.
    *reinterpret_cast<ID3D11Device**>(image + DeviceRva) = &device2;
    runDraw(reticleItem);
    Check(device1.created[0].refs == 0, "device reset releases previous POINT sampler");
    Check(device2.createdCount == 1 && device2.created[0].refs == 1, "device reset creates new POINT sampler");
    checkBoundPoint("new device POINT sampler bound cleanly");

    // 8. Sprite::Draw2D quad snapping across sizes, HUD scales, subpixel jitter, and negative edges.
    for(int sizeStep = 1; sizeStep <= 12; ++sizeStep) {
        const float w = 32.0f * (0.25f * sizeStep);
        for(float sub = 0.05f; sub < 0.96f; sub += 0.15f) {
            float x0, y0, x1, y1;
            runSnap(0, 512.0f + sub, 384.0f + sub, 512.0f + sub + w, 384.0f + sub + w, x0, y0, x1, y1);
            Check(x0 == std::floor(x0) && y0 == std::floor(y0) && x1 == std::floor(x1) && y1 == std::floor(y1),
                  "reticle quad edges are exact integers across all sizes and subpixel offsets");
            Check((x1 - x0) == std::floor(w + 0.5f) && (y1 - y0) == std::floor(w + 0.5f),
                  "reticle quad preserves constant integer width/height without 1px shimmer");
        }
    }
    // Non-reticle sprites stay completely untouched.
    {
        float x0, y0, x1, y1;
        runSnap(vrv::crosshair::kRETICLE_COUNT, 100.37f, 200.63f, 132.37f, 232.63f, x0, y0, x1, y1);
        Check(x0 == 100.37f && y0 == 200.63f && x1 == 132.37f && y1 == 232.63f,
              "non-reticle sprite coordinates are untouched");
    }
    // Clipped tiny visible reticle does not collapse to 0px.
    {
        float x0, y0, x1, y1;
        runSnap(1, -4.3f, 10.2f, -3.9f, 10.6f, x0, y0, x1, y1);
        Check(x0 == -4.0f && x1 == -3.0f && y0 == 10.0f && y1 == 11.0f,
              "clipped subpixel reticle span stays >= 1px");
    }

    // 9. Radar/HUD sprites (colorize, bzone), IFace colorize_x*, and engine UI fonts bind POINT + snap quads.
    {
        auto colorizeItem = makeItem(fakeColorizeBmp);
        auto bzoneItem = makeItem(fakeBzoneBmp);
        auto blnkspotItem = makeItem(fakeBlnkspotBmp);
        auto sightItem = makeItem(fakeSightBmp);
        auto colorizeX2Item = makeItem(fakeColorizeX2Bmp);
        auto font0Item = makeItem(fakeFont0Bmp);
        auto font1Item = makeItem(fakeFont1Bmp);
        auto loadbarFontItem = makeItem(fakeLoadbarFontBmp);

        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world material stays linear before radar/font checks");
        runDraw(colorizeItem);
        checkBoundPoint("radar colorize sprite binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world material restores linear after colorize");
        runDraw(bzoneItem);
        checkBoundPoint("bzone bitmap text sprite binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(blnkspotItem);
        checkBoundPoint("blnkspot radar sprite binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(sightItem);
        checkBoundPoint("sight radar sprite binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(colorizeX2Item);
        checkBoundPoint("IFace scaled colorize_x2_0 sheet binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(font0Item);
        checkBoundPoint("engine Font tree 0 atlas binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(font1Item);
        checkBoundPoint("engine Font tree 1 atlas binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(loadbarFontItem);
        checkBoundPoint("loadbar Font atlas binds POINT/CLAMP/MaxLOD=0 sampler");

        // Radar circlenum.4 (7x7 at 2x = 14x14) and bzone char quads snap to exact integer pixels.
        float x0, y0, x1, y1;
        runSnap(colorizeSpriteIdx, 142.37f, 219.63f, 156.37f, 233.63f, x0, y0, x1, y1);
        Check(x0 == 142.0f && y0 == 220.0f && x1 == 156.0f && y1 == 234.0f,
              "radar colorize blip quad snaps to exact integer pixels");
        runSnap(bzoneSpriteIdx, 80.42f, 44.58f, 88.42f, 52.58f, x0, y0, x1, y1);
        Check(x0 == 80.0f && y0 == 45.0f && x1 == 88.0f && y1 == 53.0f,
              "bzone sprite text quad snaps to exact integer pixels");

        // Late IFace load of colorize_x3_0 updates BitmapTreeCount -> refreshed automatically.
        bmpNodeX2.left = &bmpNodeX3;
        *reinterpret_cast<int*>(image + BitmapTreeCountRva) = 2;
        auto colorizeX3Item = makeItem(fakeColorizeX3Bmp);
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "linear restored after BitmapTreeCount update");
        runDraw(colorizeX3Item);
        checkBoundPoint("late-loaded IFace colorize_x3_0 recognized automatically");

        // In-place Alt+Enter / resize font reload swaps Font tree 0 Bitmap* -> refreshed automatically.
        *reinterpret_cast<void**>(&fakeFontWrap0[kFontObjectOffset + kFontBitmapOffset]) = fakeFont0ReloadedBmp;
        auto font0ReloadedItem = makeItem(fakeFont0ReloadedBmp);
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "linear restored before font reload check");
        runDraw(font0ReloadedItem);
        checkBoundPoint("reloaded Font tree 0 atlas recognized automatically");

        // Single-role live FontTool swap on Tree 1 + InvalidateCache() -> refreshed on next draw.
        *reinterpret_cast<void**>(&fakeFontWrap1[kFontObjectOffset + kFontBitmapOffset]) = fakeFont1SwappedBmp;
        adapter.InvalidateCache();
        auto font1SwappedItem = makeItem(fakeFont1SwappedBmp);
        runDraw(font1SwappedItem);
        checkBoundPoint("FontTool live-swapped Font tree 1 atlas recognized after InvalidateCache");

        // MapRadar terrain bitmap (*(image + 0x4aa0d4)) binds POINT/CLAMP/MaxLOD=0 on fast path,
        // restores linear for world materials, tracks mid-mission MapRadar_Init recreation immediately
        // with zero VirtualQuery calls, and stays safe when cleared to null.
        auto mapRadarItem = makeItem(fakeMapRadarBmp);
        auto mapRadarReloadedItem = makeItem(fakeMapRadarReloadedBmp);
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world material stays linear before MapRadar check");
        const unsigned mapRadarQueriesBefore = materialMemoryQueries;
        runDraw(mapRadarItem);
        checkBoundPoint("MapRadar terrain bitmap binds POINT/CLAMP/MaxLOD=0 sampler");
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world material restores linear after MapRadar");
        *reinterpret_cast<void**>(image + MapRadarBmpRva) = fakeMapRadarReloadedBmp;
        runDraw(mapRadarItem);
        Check(context.boundSlot0 == &linearSampler, "replaced MapRadar bitmap no longer matches after recreation");
        runDraw(mapRadarReloadedItem);
        checkBoundPoint("recreated MapRadar terrain bitmap binds POINT/CLAMP/MaxLOD=0 immediately");
        Check(materialMemoryQueries == mapRadarQueriesBefore,
              "MapRadar fast-path matching issues zero VirtualQuery calls");
        *reinterpret_cast<void**>(image + MapRadarBmpRva) = nullptr;
        runDraw(mapRadarReloadedItem);
        Check(context.boundSlot0 == &linearSampler, "cleared MapRadar global restores linear safely");
        *reinterpret_cast<void**>(image + MapRadarBmpRva) = fakeMapRadarBmp;

        // Runtime toggle: SetHudSharp(false) reverts MapRadar, HUD/radar sprites, IFace colorize*.dds,
        // UI font atlases and HUD quad snapping back to native bilinear while keeping reticles & cursor sharp.
        adapter.SetHudSharp(false);
        Check(!adapter.HudSharp(), "SetHudSharp(false) disables HUD/MapRadar pixel-sharp mode");
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world stays linear after SetHudSharp(false)");
        const unsigned offQueriesBefore = materialMemoryQueries;
        runDraw(mapRadarItem);
        Check(context.boundSlot0 == &linearSampler, "MapRadar reverts to native bilinear when hudSharp is OFF");
        runDraw(colorizeItem);
        Check(context.boundSlot0 == &linearSampler, "colorize sprite reverts to native bilinear when hudSharp is OFF");
        runDraw(bzoneItem);
        Check(context.boundSlot0 == &linearSampler, "bzone sprite reverts to native bilinear when hudSharp is OFF");
        runDraw(blnkspotItem);
        Check(context.boundSlot0 == &linearSampler, "blnkspot sprite reverts to native bilinear when hudSharp is OFF");
        runDraw(sightItem);
        Check(context.boundSlot0 == &linearSampler, "sight sprite reverts to native bilinear when hudSharp is OFF");
        runDraw(colorizeX2Item);
        Check(context.boundSlot0 == &linearSampler, "IFace colorize_x2_0 reverts to native bilinear when hudSharp is OFF");
        runDraw(font0ReloadedItem);
        Check(context.boundSlot0 == &linearSampler, "Font tree 0 reverts to native bilinear when hudSharp is OFF");
        runDraw(font1SwappedItem);
        Check(context.boundSlot0 == &linearSampler, "Font tree 1 reverts to native bilinear when hudSharp is OFF");
        runDraw(loadbarFontItem);
        Check(context.boundSlot0 == &linearSampler, "Loadbar font reverts to native bilinear when hudSharp is OFF");
        Check(materialMemoryQueries == offQueriesBefore,
              "bilinear-mode fast path issues zero VirtualQuery calls");
        // Reticles and cursor remain pixel-sharp even when HUD/MapRadar pixel-sharp is OFF.
        runDraw(reticleItem);
        checkBoundPoint("cockpit reticle stays pixel-sharp when HUD/MapRadar pixel-sharp is OFF");
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world restores linear after reticle in OFF mode");
        runDraw(cursorItem);
        checkBoundPoint("mouse cursor stays pixel-sharp when HUD/MapRadar pixel-sharp is OFF");
        runDraw(worldItem);
        Check(context.boundSlot0 == &linearSampler, "world restores linear after cursor in OFF mode");
        // HUD/radar quads stay fractional (no snap) when OFF, while reticle quads still snap.
        runSnap(colorizeSpriteIdx, 142.37f, 219.63f, 156.37f, 233.63f, x0, y0, x1, y1);
        Check(x0 == 142.37f && y0 == 219.63f && x1 == 156.37f && y1 == 233.63f,
              "radar colorize quad stays fractional when HUD/MapRadar pixel-sharp is OFF");
        runSnap(0, 512.37f, 384.63f, 544.37f, 416.63f, x0, y0, x1, y1);
        Check(x0 == 512.0f && y0 == 385.0f && x1 == 544.0f && y1 == 417.0f,
              "cockpit reticle quad still snaps when HUD/MapRadar pixel-sharp is OFF");

        // Re-enabling SetHudSharp(true) immediately restores pixel-sharp MapRadar/HUD/fonts & quad snap.
        adapter.SetHudSharp(true);
        Check(adapter.HudSharp(), "SetHudSharp(true) re-enables HUD/MapRadar pixel-sharp mode");
        runDraw(mapRadarItem);
        checkBoundPoint("MapRadar immediately returns to POINT after SetHudSharp(true)");
        runDraw(colorizeItem);
        checkBoundPoint("colorize sprite immediately returns to POINT after SetHudSharp(true)");
        runDraw(font0ReloadedItem);
        checkBoundPoint("Font tree 0 immediately returns to POINT after SetHudSharp(true)");
        runSnap(colorizeSpriteIdx, 142.37f, 219.63f, 156.37f, 233.63f, x0, y0, x1, y1);
        Check(x0 == 142.0f && y0 == 220.0f && x1 == 156.0f && y1 == 234.0f,
              "radar colorize quad snaps again immediately after SetHudSharp(true)");
    }

    // 10. Sprite table reload swaps Bitmap* -> cache refreshes automatically.
    unsigned char reloadedBmp[16] = {};
    *reinterpret_cast<void**>(image + SpriteTabRva + 0 * kSpriteStride) = reloadedBmp;
    auto reloadedItem = makeItem(reloadedBmp);
    runDraw(worldItem);
    Check(context.boundSlot0 == &linearSampler, "linear bound before sprite reload check");
    runDraw(reloadedItem);
    checkBoundPoint("reloaded reticle bitmap recognized automatically");

    // 11. Clean Remove restores slot 0 sampler, releases COM sampler, and restores original bytes.
    Check(adapter.Remove(), "remove crosshair sharp adapter");
    Check(context.boundSlot0 == &linearSampler, "Remove restores slot-0 linear sampler");
    Check(device2.created[0].refs == 0, "Remove releases cached POINT sampler");
    Check(adapter.Remove(), "repeated Remove is idempotent");
    Check(!memcmp(image + SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes)) &&
          !memcmp(image + FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes)) &&
          !memcmp(image + SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes)),
          "Remove restores exact original instructions at all 3 sites");
    // Removed adapter leaves linear sampler and fractional coords untouched.
    runDraw(reticleItem);
    Check(context.boundSlot0 == &linearSampler, "removed adapter leaves native linear sampler");
    {
        float x0, y0, x1, y1;
        runSnap(0, 512.37f, 384.63f, 544.37f, 416.63f, x0, y0, x1, y1);
        Check(x0 == 512.37f && y0 == 384.63f, "removed adapter leaves native fractional coordinates");
    }
    // Reinstall after mission transition.
    Check(adapter.Install(module) && adapter.Remove(), "reinstall and remove across mission transition");

    VirtualFree(image, 0, MEM_RELEASE);
    printf("PASS: %d native crosshair sharp checks (static capture + executed x86).\n", checks);
    return 0;
}
