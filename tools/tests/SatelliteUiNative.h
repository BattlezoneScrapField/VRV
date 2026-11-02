#pragma once
// Public185 b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7.
// Complete hover getter and weak-reference validator, observed independently
// of the adapter. Only the getter's two HIGHLOW operands are relocated.
namespace native_ui_fixture {
static const unsigned char Validate[] = {
    0x8b,0x41,0x04,0x85,0xc0,0x74,0x10,0x8b,0x00,0x3b,0x01,0x75,0x03,
    0xb0,0x01,0xc3,0x83,0x21,0x00,0x83,0x61,0x04,0x00,0x32,0xc0,0xc3,
};
static const unsigned char MouseOver[] = {
    0xb9,0x7c,0x98,0x86,0x01,0xe8,0xad,0x06,0xd0,0xff,0x84,0xc0,0x74,0x14,
    0xe8,0xa4,0x06,0xd0,0xff,0x8b,0x0d,0x84,0x98,0x86,0x01,0x33,0xd2,
    0x84,0xc0,0x0f,0x44,0xca,0xeb,0x02,0x33,0xc9,0x8b,0xc1,0xc3,
};
inline bool Install(unsigned char *image) {
    std::memcpy(image+0x16fb9,Validate,sizeof(Validate));
    std::memcpy(image+0x316902,MouseOver,sizeof(MouseOver));
    const DWORD delta=static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(image))-0xde0000;
    for(DWORD offset:{1U,21U})*reinterpret_cast<DWORD*>(image+0x316902+offset)+=delta;
    DWORD old=0;
    return VirtualProtect(image+0x16fb9,sizeof(Validate),PAGE_EXECUTE_READ,&old) &&
        VirtualProtect(image+0x316902,sizeof(MouseOver),PAGE_EXECUTE_READ,&old) &&
        FlushInstructionCache(GetCurrentProcess(),image+0x16fb9,sizeof(Validate)) &&
        FlushInstructionCache(GetCurrentProcess(),image+0x316902,sizeof(MouseOver));
}
inline void *ReadMouseOver(unsigned char *image) {
    return reinterpret_cast<void *(__cdecl*)()>(image+0x316902)();
}
} // namespace native_ui_fixture
