"""Read engine globals of a running battlezone2.exe 2.0.185 (read-only).

Usage: python -I peek.py <pid>

Prints the threading mode of the render helper (+0x10: -1 main & background,
0 main only, 1 background only), its timing flag (+0x21), the simulation world
count (worldCount, 1 single world, 3 multiworld) and MWF. Addresses are image
offsets from the decrypted 2.0.185 capture (base 0xde0000), see
.saipen/evidence/T-1100/wave9/NOTES.md.
"""
import ctypes, ctypes.wintypes as wt, sys

PROCESS_VM_READ = 0x10
PROCESS_QUERY_INFORMATION = 0x400
k32 = ctypes.WinDLL('kernel32', use_last_error=True)
psapi = ctypes.WinDLL('psapi', use_last_error=True)

HELPER_PTR = 0x5fc3c0   # image+ -> RenderHelper object
WORLD_COUNT = 0x45d734  # image+ -> int worldCount
MWF = 0x45d6ec          # image+ -> int MWF


def main():
    pid = int(sys.argv[1])
    h = k32.OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, False, pid)
    if not h:
        sys.exit('OpenProcess failed %d' % ctypes.get_last_error())
    mods = (wt.HMODULE * 1024)()
    need = wt.DWORD()
    if not psapi.EnumProcessModules(h, mods, ctypes.sizeof(mods), ctypes.byref(need)):
        sys.exit('EnumProcessModules failed %d' % ctypes.get_last_error())
    base = mods[0]

    def read(addr, size=4):
        buf = ctypes.create_string_buffer(size)
        got = ctypes.c_size_t()
        if not k32.ReadProcessMemory(h, ctypes.c_void_p(addr), buf, size, ctypes.byref(got)) or got.value != size:
            return None
        return buf.raw

    def i32(addr):
        raw = read(addr)
        return None if raw is None else int.from_bytes(raw, 'little', signed=True)

    helper = i32(base + HELPER_PTR)
    out = {'pid': pid, 'base': hex(base), 'helper': hex(helper & 0xffffffff) if helper else helper}
    if helper:
        helper &= 0xffffffff
        out['thread_mode'] = i32(helper + 0x10)
        flags = read(helper + 0x20, 2)
        out['helper_exit'] = flags[0] if flags else None
        out['thread_timing'] = flags[1] if flags else None
    out['world_count'] = i32(base + WORLD_COUNT)
    out['mwf'] = i32(base + MWF)
    print(' '.join('%s=%s' % kv for kv in out.items()))
    k32.CloseHandle(h)


if __name__ == '__main__':
    main()
