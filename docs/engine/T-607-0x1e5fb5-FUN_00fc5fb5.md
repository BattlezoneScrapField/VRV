# FUN_00fc5fb5 (0x1e5fb5)

- Ticket: T-607
- RVA: `0x1e5fb5` / VA: `0xfc5fb5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 35 instructions
- Body SHA256: `41022223b5f920fa10e44f86d27f8a616199f287165d5c878847459d083905a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e5fb5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5fb5.txt`

<!-- procedure-contracts: 0x1e5fb5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1e3657 (FUN_00fc3631), 0x1e44ad (FUN_00fc445d), 0x1e6b07 (FUN_00fc693d)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:6, stosd:4, xor:3, pop:3, lea:2, call:1, add:1, inc:1, sub:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11adaa8, 0x1133978, 0xfc5ff7

## Supported behavioral claims
A 35-instruction body over 80 retained bytes with 3 observed direct callers. Mnemonic profile: mov:11, push:6, stosd:4, xor:3, pop:3, lea:2, call:1, add:1, inc:1, sub:1, jne:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e3657 (FUN_00fc3631), 0x1e44ad (FUN_00fc445d), 0x1e6b07 (FUN_00fc693d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5fb5; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00fc5fb5 push ebx
00fc5fb6 push esi
00fc5fb7 mov esi ecx
00fc5fb9 xor eax eax
00fc5fbb push edi
00fc5fbc xor ebx ebx
00fc5fbe push 0xf
00fc5fc0 lea ecx [esi + 0xa]
00fc5fc3 mov byte ptr [esi] 7
00fc5fc6 mov edi ecx
00fc5fc8 mov dword ptr [esi + 1] ebx
00fc5fcb mov word ptr [esi + 5] bx
00fc5fcf mov byte ptr [esi + 7] bl
00fc5fd2 mov word ptr [esi + 8] ax
00fc5fd6 stosd dword ptr es:[edi] eax
00fc5fd7 push 0x11adaa8
00fc5fdc push ecx
00fc5fdd stosd dword ptr es:[edi] eax
00fc5fde stosd dword ptr es:[edi] eax
00fc5fdf stosd dword ptr es:[edi] eax
00fc5fe0 call dword ptr [0x1133978]
00fc5fe6 add esp 0xc
00fc5fe9 mov ecx 0x562
00fc5fee xor eax eax
00fc5ff0 mov word ptr [esi + 0x1a] ax
00fc5ff4 lea eax [esi + 0x1c]
00fc5ff7 mov byte ptr [eax] bl
00fc5ff9 inc eax
00fc5ffa sub ecx 1
00fc5ffd jne 0xfc5ff7
00fc5fff pop edi
00fc6000 mov eax esi
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
