"""T-1100 Wave VIII: main-thread samples with stack return addresses.

Usage: python -I sample_stack.py <pid> <mission dll path> [samples] [interval]
Based on bzea/lab/sample.py (T-1088/T-820). Each sample suspends the main
thread for a moment, reads EIP/ESP and 4 KB of its stack, resumes it, and
prints "EIP | caller ; caller ; ..." where callers are stack values that point
just after a call instruction inside a loaded module. Stack scanning finds
stale return addresses too: treat callers as candidates, not a proven chain."""
import ctypes
import collections
import json
import os
import sys
import time
from ctypes import wintypes as w

pid = int(sys.argv[1])
dll_path = os.path.abspath(sys.argv[2])
samples = int(sys.argv[3]) if len(sys.argv) > 3 else 120
interval = float(sys.argv[4]) if len(sys.argv) > 4 else 0.05
k = ctypes.WinDLL("kernel32", use_last_error=True)
psapi = ctypes.WinDLL("psapi", use_last_error=True)
dbg = ctypes.WinDLL("dbghelp", use_last_error=True)
for fn in ("OpenProcess", "OpenThread", "CreateToolhelp32Snapshot"):
    getattr(k, fn).restype = w.HANDLE
k.OpenThread.argtypes = (w.DWORD, w.BOOL, w.DWORD)
k.OpenProcess.argtypes = (w.DWORD, w.BOOL, w.DWORD)
k.CreateToolhelp32Snapshot.argtypes = (w.DWORD, w.DWORD)
k.CloseHandle.argtypes = (w.HANDLE,)
k.GetThreadTimes.argtypes = (w.HANDLE,) + (ctypes.POINTER(w.FILETIME),) * 4
k.Wow64SuspendThread.argtypes = (w.HANDLE,)
k.ResumeThread.argtypes = (w.HANDLE,)
k.Wow64GetThreadContext.argtypes = (w.HANDLE, ctypes.c_void_p)
psapi.EnumProcessModulesEx.argtypes = (w.HANDLE, ctypes.c_void_p, w.DWORD, ctypes.POINTER(w.DWORD), w.DWORD)
psapi.GetModuleBaseNameW.argtypes = (w.HANDLE, w.HMODULE, w.LPWSTR, w.DWORD)


class ModInfo(ctypes.Structure):
    _fields_ = [("base", ctypes.c_void_p), ("size", w.DWORD), ("entry", ctypes.c_void_p)]


class ThreadEntry(ctypes.Structure):
    _fields_ = [("size", w.DWORD), ("usage", w.DWORD), ("tid", w.DWORD), ("owner", w.DWORD), ("base", w.LONG), ("delta", w.LONG), ("flags", w.DWORD)]


class SymbolInfo(ctypes.Structure):
    _fields_ = [("SizeOfStruct", w.ULONG), ("TypeIndex", w.ULONG), ("Reserved", ctypes.c_uint64 * 2), ("Index", w.ULONG),
                ("Size", w.ULONG), ("ModBase", ctypes.c_uint64), ("Flags", w.ULONG), ("Value", ctypes.c_uint64),
                ("Address", ctypes.c_uint64), ("Register", w.ULONG), ("Scope", w.ULONG), ("Tag", w.ULONG),
                ("NameLen", w.ULONG), ("MaxNameLen", w.ULONG), ("Name", ctypes.c_wchar * 512)]


psapi.GetModuleInformation.argtypes = (w.HANDLE, w.HMODULE, ctypes.POINTER(ModInfo), w.DWORD)
dbg.SymInitializeW.argtypes = (w.HANDLE, w.LPCWSTR, w.BOOL)
dbg.SymSetOptions.argtypes = (w.DWORD,)
dbg.SymLoadModuleExW.argtypes = (w.HANDLE, w.HANDLE, w.LPCWSTR, w.LPCWSTR, ctypes.c_uint64, w.DWORD, ctypes.c_void_p, w.DWORD)
dbg.SymLoadModuleExW.restype = ctypes.c_uint64
dbg.SymFromAddrW.argtypes = (w.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64), ctypes.POINTER(SymbolInfo))

proc = k.OpenProcess(0x0410, False, pid)
assert proc, ctypes.get_last_error()
modules = []
need = w.DWORD()
handles = (w.HMODULE * 2048)()
psapi.EnumProcessModulesEx(proc, handles, ctypes.sizeof(handles), ctypes.byref(need), 1)
for h in handles[: need.value // ctypes.sizeof(w.HMODULE)]:
    name = ctypes.create_unicode_buffer(260)
    psapi.GetModuleBaseNameW(proc, h, name, 260)
    info = ModInfo()
    psapi.GetModuleInformation(proc, h, ctypes.byref(info), ctypes.sizeof(info))
    modules.append((info.base or 0, info.size, name.value))
modules.sort()
dll_name = os.path.basename(dll_path).lower()
vrv = [(b, s, n) for b, s, n in modules if n.lower() == dll_name]
print("modules", len(modules), "mission dll", [(hex(b), n) for b, s, n in vrv])
session = w.HANDLE(0x5820)
dbg.SymSetOptions(0x2 | 0x4)  # undecorated names, deferred loads
assert dbg.SymInitializeW(session, os.path.dirname(dll_path), False), ctypes.get_last_error()
for base, size, name in vrv:
    loaded = dbg.SymLoadModuleExW(session, None, dll_path, None, base, size, None, 0)
    print("symbols for", name, "at", hex(base), "loaded", hex(loaded), "error", 0 if loaded else ctypes.get_last_error())


def where(addr):
    for base, size, name in modules:
        if base <= addr < base + size:
            if (base, size, name) in vrv:
                symbol = SymbolInfo()
                symbol.SizeOfStruct = 88  # sizeof(SYMBOL_INFOW): fixed part and one WCHAR, padded
                symbol.MaxNameLen = 511
                shift = ctypes.c_uint64()
                if dbg.SymFromAddrW(session, addr, ctypes.byref(shift), ctypes.byref(symbol)):
                    return "%s!%s" % (name, symbol.Name)
            return "%s+0x%x" % (name, addr - base)
    return None


def threads():
    snap = k.CreateToolhelp32Snapshot(4, 0)
    e = ThreadEntry()
    e.size = ctypes.sizeof(e)
    out = []
    ok = k.Thread32First(w.HANDLE(snap), ctypes.byref(e))
    while ok:
        if e.owner == pid:
            out.append(e.tid)
        ok = k.Thread32Next(w.HANDLE(snap), ctypes.byref(e))
    k.CloseHandle(snap)
    return out


def cpu(h):
    a, b, c, d = w.FILETIME(), w.FILETIME(), w.FILETIME(), w.FILETIME()
    k.GetThreadTimes(h, ctypes.byref(a), ctypes.byref(b), ctypes.byref(c), ctypes.byref(d))
    return (a.dwHighDateTime << 32) | a.dwLowDateTime, ((c.dwHighDateTime << 32) | c.dwLowDateTime) + ((d.dwHighDateTime << 32) | d.dwLowDateTime)



k.ReadProcessMemory.argtypes = (w.HANDLE, w.LPCVOID, w.LPVOID, ctypes.c_size_t, ctypes.POINTER(ctypes.c_size_t))
def rpm(addr, size):
    buf = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t()
    if not k.ReadProcessMemory(proc, ctypes.c_void_p(addr), buf, size, ctypes.byref(got)):
        return b""
    return buf.raw[:got.value]

code_cache = {}
def after_call(addr):
    """True when the bytes before addr end with a call: E8 rel32, FF 15 [abs], FF /2 reg or [reg+d8]."""
    if addr in code_cache:
        return code_cache[addr]
    b = rpm(addr - 7, 7)
    ok = len(b) == 7 and (b[2] == 0xE8 or (b[1] == 0xFF and b[2] == 0x15) or (b[5] == 0xFF and (b[6] & 0x38) == 0x10 and (b[6] >> 6) == 3)
                          or (b[4] == 0xFF and (b[5] & 0x38) == 0x10 and (b[5] >> 6) == 1) or (b[1] == 0xFF and (b[2] & 0x38) == 0x10 and (b[2] >> 6) == 2))
    code_cache[addr] = ok
    return ok

def module_of(addr):
    for base_, size, name in modules:
        if base_ <= addr < base_ + size:
            return name
    return None

hs = {t: k.OpenThread(0x0001B | 0x0040 | 0x0800, False, t) for t in threads()}
hs = {t: h for t, h in hs.items() if h}
before = {t: cpu(h) for t, h in hs.items()}
time.sleep(2.0)
after = {t: cpu(h) for t, h in hs.items()}
busy = sorted(hs, key=lambda t: after[t][1] - before[t][1], reverse=True)
print("threads", len(hs), "cpu over 2 s (ms):", [(t, (after[t][1] - before[t][1]) // 10000) for t in busy[:6]])
main = min(hs, key=lambda t: after[t][0])
print("main (first-created) thread", main, "busiest", busy[0])
if not vrv or main != busy[0]:
    raise SystemExit("Check loaded DLL and busiest thread")
h = hs[main]
k.Wow64SuspendThread.restype = w.DWORD
buf = ctypes.create_string_buffer(716 + 64)
base = ctypes.addressof(buf) + (16 - ctypes.addressof(buf) % 16) % 16
for _ in range(samples):
    time.sleep(interval)
    ctypes.memset(base, 0, 716)
    ctypes.c_uint32.from_address(base).value = 0x10003
    if k.Wow64SuspendThread(h) == 0xFFFFFFFF:
        break
    try:
        ok = k.Wow64GetThreadContext(h, base)
        ip = ctypes.c_uint32.from_address(base + 184).value
        sp = ctypes.c_uint32.from_address(base + 196).value
        stack = rpm(sp, 4096) if ok else b""
    finally:
        k.ResumeThread(h)
    if not ok:
        print("unavailable")
        continue
    callers = []
    for i in range(0, len(stack) - 3, 4):
        v = int.from_bytes(stack[i:i + 4], "little")
        if v < 0x10000 or not module_of(v) or not after_call(v):
            continue
        callers.append(where(v))
        if len(callers) >= 8:
            break
    print("%s | %s" % (where(ip), " ; ".join(c or "?" for c in callers)))
