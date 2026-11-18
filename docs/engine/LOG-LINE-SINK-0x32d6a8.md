# Log line sink at `0x32d6a8`

`FUN_0110d6a8`, RVA `0x32d6a8`, VA `0x0110d6a8`: 800 bytes, 220 instructions. Two stack arguments (`[ebp+8]` a record pointer and `[ebp+0xc]`); `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `42c472b819906159e94e157af7d74fd564b9683dce7b56fa464a7ff198310a52`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32d6a8.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32d6a8.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32d6a8 -->

## Observed contract

This is the busiest entry of the family: 1167 decoded inbound sites. It is the same guarded-sink pattern as `0x32c8aa`, parameterised by a record pointer instead of a string.

The routine aligns `esp` to 8, reserves `0x824` bytes, stores the cookie at `esp+0x820`, and checks the five module flags as in `0x32c8aa`. With `0x1494a41` clear, only `OutputDebugStringA` (slot `0x1133154`) is fed through `0xb6df290`. Gated in, `0x110d70f..0x110d731` copies the record fields `[edi+0x10]`, `[edi]`, `[edi+4]`, `[edi+8]`, `[edi+0xc]` into the local stack record, then takes the logging mutex (`push 0x2710; push [0xb642f80]; call [0x1133184]`, `WaitForSingleObject`). On timeout it falls to `0x110d9a5`, which reports source line id `0x438` of `e:\bigboat\bz2\source\core\system\log.cpp` with the message `Waited 10 seconds for logging mutex to be released`.

`0x110d7ab..0x110d7b4` builds the message body through `0x110f2d0`, using the byte at `[edi+0x14]` and destination `0xb6df290`; the run is also appended into the same 8-slot `0x800`-byte ring at `0xb6ce380` through `strncpy_s`-style helper `memcpy` (`0xe54575` in the CVar copy path). `0x110d7ef..0x110d807` writes `0xd`/`0xa` through `0x110ed88` when `[edi+0x15]` is non-zero, and the optional `FlushFileBuffers` (slot `0x11330f4`) runs behind the flag test at `0xb6d31cc`. The CVar mirror path at `0x110d8f1..0x110d951` clamps at `0x7ff`, copies to the cursor at `0x1494a50` and appends the marker at `0x11fbc94`. The mutex is released at `0x110d956` through `ReleaseMutex` (slot `0x11330dc`).

The supported reading is "the record-shaped twin of `0x32c8aa`: append a structured log record to the same logging pipeline, with the same mutex, ring, CVar mirror and report paths".

## Call evidence

Twelve direct call sites: `0x110d0de`, `0xdec819` (two sites), `0x110cba3` (two sites), `0x110f2d0` (one site), `0x110ed88` (two sites), `memcpy` (`0xe54575`), `__security_check_cookie` (`0xe52e4c`), and the report pair `0x32f78a`/`0x32f7af`. Eighteen conditional branches, one terminal `ret`. 1167 decoded inbound sites.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The record layout at `[edi+0..0x16]`, the meaning of the two flag bytes `[edi+0x14]`/`[edi+0x15]`, and the schema of the 0x950 report block are not established. No runtime observation or GPU candidate supports these claims.
