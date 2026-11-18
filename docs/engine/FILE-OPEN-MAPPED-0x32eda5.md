# Mapped-file open at `0x32eda5`

`FUN_0110eda5`, RVA `0x32eda5`, VA `0x0110eda5`: 154 bytes, 54 instructions. ECX supplies an object; no `[ebp+8]` is read; `ret 0xc` clears twelve caller bytes.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `adf4c668e99ecd664b8c37c92c11e4218727bb7ead183d9c658bde2d69e0fcc2`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32eda5.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32eda5.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32eda5 -->

## Observed contract

`0x110edab..0x110edb4` is the cached fast path: when `[esi+4]` is non-null the routine returns `[esi+8]` directly. Otherwise it calls `GetFileSize` (slot `0x11330f8`) with `0` and the argument at `[esi]` pushed, keeps the result in `ebx`, allocates through `0xe52e9b` (`operator new`-shaped 9-byte thunk) with `push ebx`, and holds the pointer in `edi`; when that allocation returns null the routine falls to the report at `0x110ee1c` with source line id `0x20f` of `file.cpp` and the message `Could not allocate memory for mapped file` (`0x11fc048`).

On success `0x110edcf..0x110ede0` calls `0x110eaf1` (29-byte helper) with `push 0, push 0, ecx=esi`, then `0x110f240` with `push 1, push ebx, push edi, ecx=esi`; the returned count is compared with `ebx` at `0x110ede5`. A mismatch reports the line id `0x214` and the message `Could not read file into mapped memory` (`0x11fc0f0`); equality stores `1` at `[esi+4]` and the pointer at `[esi+8]` before returning with `ret 0xc`.

The supported reading is a lazy whole-file open: size with `GetFileSize`, allocate, read once, cache the pointer behind a validity flag at `+4` and hand it back at `+8`.

## Call evidence

Six direct call sites: `0xe52e9b`, `0x110eaf1`, `0x110f240`, twice the report pair `0x32f78a`/`0x32f7af` and an indirect call through the import slot `0x11330f8`. Three conditional branches, one terminal `ret 0xc`. Two decoded inbound sites.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

Whether the object owns or merely views the mapping, the object's field layout, and the exact contracts of `0x110eaf1` and `0x110f240` are not established. No runtime observation or GPU candidate supports these claims.
