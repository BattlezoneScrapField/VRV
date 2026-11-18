# Ticker console bridge at `0x32c8aa`

`FUN_0110c8aa`, RVA `0x32c8aa`, VA `0x0110c8aa`: 760 bytes, 196 instructions. One stack argument (a `char*`-shaped string); `ret 8`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `aecec3f54ebd495859ed73a9b200ae92e2733167026d14201f64d6af1c4ca46c`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32c8aa.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32c8aa.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32c8aa -->

## Observed contract

The routine opens by installing a stack guard (`mov eax,[0x123c034]; xor eax,ebp; mov [ebp-4],eax`) and checking five module-flags at `0xb6ce2da`, `0xb6ce2d7`, `0xb6ce2db`, `0xb6d31a1`, `0xb6d31a0`. When the gate byte `0x1494a41` is zero, the routine only mirrors the string through `OutputDebugStringA` (slot `0x1133154`) with the source literal `0x1191c28`, then leaves through the cookie check at `0x110c8aa..0x110cb7c`.

When gated in, the body takes a logging mutex at `0x110c965..0x110c970`: `push 0x2710` (10000 ms), push the global at `0xb642f80`, `call [0x1133184]` (`WaitForSingleObject`). It then scans the argument (`0x110c9a3..0x110c9ad` computes its length in the classic `mov al,[ecx]; inc ecx; test al,al` loop), builds a normalized record through `0x110f2d0` into the 0x800-byte staging buffer at `0xb64206c`, and appends into a ring of 8 slots of 0x800 bytes at `0xb6ce380` selected by `[0xb6ce37c] shl 0xb` (cursor incremented and wrapped at 8 by `cmp eax,8; cmovge eax,0`). `0x110c9fa..0x110ca0d` writes `0xd` and `0xa` bytes through `0x110ed88`, and the optional flush path writes the 0x20-byte block at `0xb6e03e0` and the `0x104`-byte block at `0xb6e0408` plus a 0x19-byte tail at `0xb6e0510` through `strncpy_s` (slot `0x1133958`), stamps them with `timeGetTime` minus the base at `0xb6d319c` and reports them with size `0x950` through slot `0x113369c`. The long CVar mirror path at `0x110caed..0x110cb21` clamps the string to `0x7ff` bytes, copies it with `memcpy` to a cursor at `0x1494a50`, appends the two-byte RTL marker at `0x11fbc94` when the flag byte `0xb642069` is set, and updates the cursor. The `strncpy` of the caller's `char*` argument into the local `0x818`-byte buffer uses slot `0x1133978`. Finally the mutex is released at `0x110cb50` with `ReleaseMutex` (slot `0x11330dc`).

The failure path at `0x110cb7f` pushes `7`, the build timestamp `0x11be4b4`, the line id `0x4ca` and the source literal `0x11fbba4` (`e:\bigboat\bz2\source\core\system\log.cpp`) through `0x110f78a`, then the message `0x11fbc60` (`Waited 10 seconds for logging mutex to be released`) through `0x110f7af`.

The supported reading is "a guarded bridge that appends a ticker string to a rotating in-process log, mirrors it to the debugger, and optionally copies it into the persistent CVar dump".

## Call evidence

Eight direct call sites: `0x110d0de` (26-byte frame helper), `0x110f2d0` (one site), `0x110ed88` (two sites), `memcpy` (`0xe54575`), `__security_check_cookie` (`0xe52e4c`), and the report pair `0x32f78a`/`0x32f7af`. Nineteen conditional branches, one terminal `ret 8`. One decoded inbound site.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The five flag bytes, the `0x1494a41`/`0x1494a50` globals, the exact schema of the 0x950 report block and the relationship between the ring at `0xb6ce380` and the file sink are not established. No runtime observation or GPU candidate supports these claims.
