#pragma once
// x86 code for the Satellite minimap hooks (T-645), written into a page the
// host allocates; no windows.h, so the tests execute the same bytes. Each
// piece keeps every register its native caller may still hold: the point
// wrapper restores ECX, EDX and XMM2-7 (the native WorldToMap changes only
// EAX, XMM0 and XMM1), the quad observer restores EAX, ECX, EDX and XMM0-7
// before it continues into the native call it replaced.
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace vrv { namespace satmap {

class CodeWriter {
public:
    explicit CodeWriter(unsigned char *at) : base_(at) {}
    std::size_t Size() const { return size_; }
    unsigned char *Here() const { return base_ + size_; }
    void Bytes(const unsigned char *bytes, std::size_t count) {
        std::memcpy(base_ + size_, bytes, count);
        size_ += count;
    }
    void Byte(unsigned char b) { base_[size_++] = b; }
    // E8 call / E9 jmp rel32 from this position.
    void Rel(unsigned char opcode, const void *target) {
        unsigned char *at = Here();
        const auto rel = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(target) -
                                                    reinterpret_cast<std::uintptr_t>(at + 5));
        Byte(opcode);
        std::memcpy(base_ + size_, &rel, 4);
        size_ += 4;
    }
    // movups [esp+disp], xmmN (store) or movups xmmN, [esp+disp].
    void Xmm(bool store, int reg, unsigned char disp) {
        Byte(0x0f);
        Byte(store ? 0x11 : 0x10);
        if (disp) { Byte(static_cast<unsigned char>(0x44 | (reg << 3))); Byte(0x24); Byte(disp); }
        else { Byte(static_cast<unsigned char>(0x04 | (reg << 3))); Byte(0x24); }
    }
    // push dword ptr [esp+disp]
    void PushEsp(unsigned char disp) { Byte(0xff); Byte(0x74); Byte(0x24); Byte(disp); }
    // add/sub esp, n: imm8 is sign-extended, so 0x80 and more take imm32.
    void AddEsp(std::uint32_t n) { EspImm(0xc4, n); }
    void SubEsp(std::uint32_t n) { EspImm(0xec, n); }

private:
    void EspImm(unsigned char modrm, std::uint32_t n) {
        if (n < 0x80) { Byte(0x83); Byte(modrm); Byte(static_cast<unsigned char>(n)); return; }
        Byte(0x81); Byte(modrm);
        std::memcpy(base_ + size_, &n, 4);
        size_ += 4;
    }
    unsigned char *base_;
    std::size_t    size_ = 0;
};

// The relocated native prologue followed by a jump back past it.
inline std::size_t EmitBridge(unsigned char *code, const unsigned char *prologue, std::size_t size,
                              const void *resume) {
    CodeWriter w(code);
    w.Bytes(prologue, size);
    w.Rel(0xe9, resume);
    return w.Size();
}

// Replaces the native WorldToMap (ECX = float[2] out, world x, y, z floats on
// the stack, the caller pops, EAX = out): runs `original` with the same
// arguments, then `turn(out)`.
inline std::size_t EmitPointWrapper(unsigned char *code, const void *original, const void *turn) {
    CodeWriter w(code);
    w.Byte(0x51);                 // push ecx (out)
    w.Byte(0x52);                 // push edx
    w.SubEsp(0x60);
    for (int r = 2; r <= 7; ++r) w.Xmm(true, r, static_cast<unsigned char>((r - 2) * 16));
    // [esp+0x64] out, [esp+0x68] return, [esp+0x6c] x, [esp+0x70] y, [esp+0x74] z
    w.PushEsp(0x74);              // z
    w.PushEsp(0x74);              // y
    w.PushEsp(0x74);              // x
    w.Rel(0xe8, original);        // ECX is still out
    w.AddEsp(12);
    w.PushEsp(0x64);              // out
    w.Rel(0xe8, turn);            // float *__cdecl turn(float *out)
    w.AddEsp(4);
    for (int r = 2; r <= 7; ++r) w.Xmm(false, r, static_cast<unsigned char>((r - 2) * 16));
    w.AddEsp(0x60);
    w.Byte(0x5a);                 // pop edx
    w.Byte(0x59);                 // pop ecx
    w.Byte(0x8b); w.Byte(0xc1);   // mov eax, ecx
    w.Byte(0xc3);                 // ret
    return w.Size();
}

enum VertexRegister : unsigned char { VERTS_IN_ECX = 0x51, VERTS_IN_EDX = 0x52 }; // push ecx / push edx

// Runs `observe(vertices)` with every register kept, the vertex pointer taken
// from ECX or EDX, then the native instructions it replaced: `replay` (the
// bytes before the call, may be none) and the call of `target`. With no
// `resume` the stub stands in for a `call target` and tail-jumps into it;
// with `resume` it was entered by a jump, calls `target` and jumps back.
inline std::size_t EmitVertexObserver(unsigned char *code, const void *observe, VertexRegister vertices,
                                      const unsigned char *replay, std::size_t replaySize,
                                      const void *target, const void *resume) {
    CodeWriter w(code);
    w.Byte(0x51);                 // push ecx
    w.Byte(0x52);                 // push edx
    w.Byte(0x50);                 // push eax
    w.SubEsp(0x80);
    for (int r = 0; r <= 7; ++r) w.Xmm(true, r, static_cast<unsigned char>(r * 16));
    w.Byte(vertices);             // push ecx|edx (vertices)
    w.Rel(0xe8, observe);         // void __cdecl observe(void *vertices)
    w.AddEsp(4);
    for (int r = 0; r <= 7; ++r) w.Xmm(false, r, static_cast<unsigned char>(r * 16));
    w.AddEsp(0x80);
    w.Byte(0x58);                 // pop eax
    w.Byte(0x5a);                 // pop edx
    w.Byte(0x59);                 // pop ecx
    if (replaySize) w.Bytes(replay, replaySize);
    if (!resume) {
        w.Rel(0xe9, target);      // the native callee returns past the original call
    } else {
        w.Rel(0xe8, target);
        w.Rel(0xe9, resume);
    }
    return w.Size();
}

} } // namespace vrv::satmap
