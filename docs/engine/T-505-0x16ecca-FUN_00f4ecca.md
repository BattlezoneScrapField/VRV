# FUN_00f4ecca (0x16ecca)

- Ticket: T-505
- RVA: `0x16ecca` / VA: `0xf4ecca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 157 bytes, decoded 157 bytes, 62 instructions
- Body SHA256: `e3b39dd256686260df3b15a2f82aae37e9c7a037ed632c01b595a299ef13fe4b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-505-0x16ecca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16ecca.txt`

<!-- procedure-contracts: 0x16ecca -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x17183f (FUN_00f517f9), 0x171a5f (FUN_00f51a19)
- Branch census: `{"calls_indirect": 7, "returns": 1}`
- Mnemonic profile: push:26, mov:17, call:7, lea:6, pop:5, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a2954, 0x11a295c, 0x11a2968, 0x11a2974, 0x11a2980, 0x11a298c, 0x11a2998

## Supported behavioral claims
A 62-instruction body over 157 retained bytes with 2 observed direct callers. Mnemonic profile: push:26, mov:17, call:7, lea:6, pop:5, ret:1. Branch census: {"calls_indirect": 7, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x17183f (FUN_00f517f9), 0x171a5f (FUN_00f51a19). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16ecca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
00f4ecca push ebp
00f4eccb mov ebp esp
00f4eccd push ebx
00f4ecce push esi
00f4eccf push edi
00f4ecd0 mov edi dword ptr [ebp + 8]
00f4ecd3 mov esi ecx
00f4ecd5 push 0x11a2954
00f4ecda push 4
00f4ecdc pop ebx
00f4ecdd mov edx dword ptr [edi]
00f4ecdf lea eax [esi + 0xc0]
00f4ece5 push ebx
00f4ece6 push eax
00f4ece7 mov ecx edi
00f4ece9 call dword ptr [edx + 0x30]
00f4ecec mov edx dword ptr [edi]
00f4ecee lea eax [esi + 0xc8]
00f4ecf4 push 0x11a295c
00f4ecf9 push ebx
00f4ecfa push eax
00f4ecfb mov ecx edi
00f4ecfd call dword ptr [edx + 0x30]
00f4ed00 mov edx dword ptr [edi]
00f4ed02 lea eax [esi + 0xcc]
00f4ed08 push 0x11a2968
00f4ed0d push ebx
00f4ed0e push eax
00f4ed0f mov ecx edi
00f4ed11 call dword ptr [edx + 0x30]
00f4ed14 mov edx dword ptr [edi]
00f4ed16 lea eax [esi + 0xd0]
```

## Acceptance
The per-RVA result in [acceptance-t505.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t505.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-505` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
