# FUN_00f2a1bf (0x14a1bf)

- Ticket: T-308
- RVA: `0x14a1bf` / VA: `0xf2a1bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 113 bytes, decoded 113 bytes, 45 instructions
- Body SHA256: `2e3b674c786533d6140ebeaeabafdfd6382b0625591bca784d7b7713d235ac62`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0x14a1bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14a1bf.txt`

<!-- procedure-contracts: 0x14a1bf -->

## Observed static contract
- Direct callees observed: 0x10a9e (FUN_00df0a9e), 0x155399 (FUN_00f35399), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x149ddc (FUN_00f29dd0)
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:13, push:12, call:5, lea:3, pop:3, xor:2, cmp:2, sub:1, je:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x1185e00, 0xf2a1fe, 0xdf0a9e, 0xf2a21f, 0xf35399, 0xe52e4c

## Supported behavioral claims
This body a 45-instruction body over 113 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:12, call:5, lea:3, pop:3, xor:2, cmp:2, sub:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x10a9e (FUN_00df0a9e), 0x155399 (FUN_00f35399), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x149ddc (FUN_00f29dd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14a1bf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00f2a1bf push ebp
00f2a1c0 mov ebp esp
00f2a1c2 sub esp 0x28
00f2a1c5 mov eax dword ptr [0x123c034]
00f2a1ca xor eax ebp
00f2a1cc mov dword ptr [ebp - 4] eax
00f2a1cf push ebx
00f2a1d0 push esi
00f2a1d1 mov esi dword ptr [ebp + 8]
00f2a1d4 mov ebx 0x1185e00
00f2a1d9 push edi
00f2a1da push ebx
00f2a1db mov edi ecx
00f2a1dd lea ecx [ebp - 0x24]
00f2a1e0 mov eax dword ptr [esi]
00f2a1e2 push 0x20
00f2a1e4 push ecx
00f2a1e5 mov ecx esi
00f2a1e7 call dword ptr [eax + 0x80]
00f2a1ed cmp byte ptr [ebp - 0x24] 0
00f2a1f1 je 0xf2a1fe
00f2a1f3 lea eax [ebp - 0x24]
00f2a1f6 mov ecx edi
00f2a1f8 push eax
00f2a1f9 call 0xdf0a9e
00f2a1fe cmp dword ptr [esi + 8] 3
00f2a202 jne 0xf2a21f
00f2a204 mov eax dword ptr [esi]
00f2a206 lea ecx [ebp - 0x28]
00f2a209 push ebx
00f2a20a push 4
00f2a20c push ecx
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
