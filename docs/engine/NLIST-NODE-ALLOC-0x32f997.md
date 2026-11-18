# NList node allocation at `0x32f997`

`FUN_0110f997`, RVA `0x32f997`, VA `0x0110f997`: 178 bytes, 64 instructions. ECX supplies the node; three stack arguments are cleared off by `ret 0xc`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `04c4adff560cb6332b79bc6ae5fe50abd040839400c5dc4a93620f5ec5729790`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32f997.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t124-0x32f997.json), [shared support record](../../../../_BZ_REA/evidence/deep/coverage/support-t124.json).

<!-- procedure-contracts: 0x32f997 -->

## Observed contract

The source literal `e:\bigboat\bz2\source\core\system\nlist.h` at `0x11cdd14` marks this body as a node constructor of the `NList` template. `0x110f9a0..0x110f9b9` clears the node's own state: bytes `[esi]` and `[esi+0x50]`, the dwords `[esi+0x6c..0x78]`, and a 0x41-byte zero fill through the `strncpy_s` import (slot `0x1133958`, `push 0x41, push esi`). `0x110f9bf..0x110f9cf` then selects a capacity: the argument at `[ebp+0xc]` is stored at `[esi+0x44]` and `[esi+0x48]`, replaced by the argument at `[ebp+0x10]` when that one is non-zero (`cmp dword ptr [ebp+0x10], 0` / `cmovne`).

`0x110f9d2..0x110f9e0` reads the byte at `[esi+0x50]`, or the dword at `[esi+0x5c]` when the flag is already set, and takes the report path at `0x110fa26` when that value is non-null: line id `0x191` of `nlist.h`, message `Attempt to change NList node member when list not empty`. On the fresh path `0x110f9e2..0x110fa19` zeroes `+0x54..+0x60`, sets `[esi+0x50]=1`, computes the element count as `[esi+0x48] * 4` with an explicit overflow test (`mul edx; seto cl; neg ecx; or ecx, eax`), allocates it through the `0xe52e9b` thunk, stores the pointer at `[esi+0x64]`, marks `[esi+0x4c]=1`, zeroes `[esi+0x68]` and calls the 153-byte initialiser `0x110fc9d` with `ecx=esi`.

The supported reading is "a node constructor that lazily allocates its element buffer on first use and refuses to re-initialise a node that already carries live list state".

## Call evidence

Four direct call sites: the report pair `0x32f78a`/`0x32f7af` at `0x110fa37`/`0x110fa44`, `0xe52e9b` at `0x110fa04`, and `0x110fc9d` at `0x110fa19`, plus one indirect call through the `strncpy_s` slot. Two conditional branches (`0x110f9d5`, `0x110f9e0`), one direct jump, one terminal `ret 0xc`. Two decoded inbound sites.

## Acceptance

The per-RVA result in [T-124 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t124.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t124.py` reproduces the byte, decode and call checks; those structural checks alone do not prove semantics. All twelve pages share one `research_batch.py --full` boundary gate.

## Limits and unknowns

The node layout at `+0x44..+0x78`, whether the `+0x50` flag marks "attached to a list", the meaning of the two capacity arguments and the `0x41` string bound are inferred. No runtime observation or GPU candidate supports these claims.
