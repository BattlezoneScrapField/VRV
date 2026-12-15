# FUN_00f5deb1 (0x17deb1)

- Ticket: T-337
- RVA: `0x17deb1` / VA: `0xf5deb1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 39 instructions
- Body SHA256: `c0264fd20a1a9fc7d21b54b6f8d478c2b23765854fcc7e4522d9af1df420814d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x17deb1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17deb1.txt`

<!-- procedure-contracts: 0x17deb1 -->

## Observed static contract
- Direct callees observed: 0x22f302 (FUN_0100f302), 0x160a80 (FUN_00f40a80)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:14, mov:11, call:5, pop:4, lea:3, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11bf814, 0x100f302, 0x11a4d84, 0x119b1f8, 0xf40a80

## Supported behavioral claims
This body a 39-instruction body over 99 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:11, call:5, pop:4, lea:3, and:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "returns": 1}. Resolved callees (sample): 0x22f302 (FUN_0100f302), 0x160a80 (FUN_00f40a80). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17deb1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00f5deb1 push ebp
00f5deb2 mov ebp esp
00f5deb4 push ebx
00f5deb5 push esi
00f5deb6 push edi
00f5deb7 mov edi dword ptr [ebp + 8]
00f5deba mov ebx ecx
00f5debc push 0x11bf814
00f5dec1 push 4
00f5dec3 mov ecx edi
00f5dec5 mov eax dword ptr [edi]
00f5dec7 lea esi [ebx + 0x924]
00f5decd push esi
00f5dece call dword ptr [eax + 0x34]
00f5ded1 mov ecx esi
00f5ded3 call 0x100f302
00f5ded8 mov edx dword ptr [edi]
00f5deda lea eax [ebx + 0x930]
00f5dee0 push 0x11a4d84
00f5dee5 push 0x40
00f5dee7 push eax
00f5dee8 mov ecx edi
00f5deea call dword ptr [edx + 0x1c]
00f5deed mov eax dword ptr [edi]
00f5deef lea esi [ebx + 0x970]
00f5def5 push 0x119b1f8
00f5defa push 4
00f5defc push esi
00f5defd mov ecx edi
00f5deff call dword ptr [eax + 0x34]
00f5df02 and dword ptr [esi] 0
00f5df05 mov ecx ebx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
