# FUN_00f4ebb7 (0x16ebb7)

- Ticket: T-520
- RVA: `0x16ebb7` / VA: `0xf4ebb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 37 instructions
- Body SHA256: `ff95ac0bd6595c0912957fc4c8c01485dc2a58eb37b280499f0b7413db64dce5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-520-0x16ebb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16ebb7.txt`

<!-- procedure-contracts: 0x16ebb7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x17186e (FUN_00f517f9), 0x171a8e (FUN_00f51a19)
- Branch census: `{"calls_indirect": 4, "returns": 1}`
- Mnemonic profile: push:15, mov:11, call:4, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11a2954, 0x11a295c, 0x11a2968, 0x11a2998

## Supported behavioral claims
A 37-instruction body over 88 retained bytes with 2 observed direct callers. Mnemonic profile: push:15, mov:11, call:4, lea:3, pop:3, ret:1. Branch census: {"calls_indirect": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x17186e (FUN_00f517f9), 0x171a8e (FUN_00f51a19). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16ebb7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00f4ebb7 push ebp
00f4ebb8 mov ebp esp
00f4ebba push esi
00f4ebbb push edi
00f4ebbc mov edi dword ptr [ebp + 8]
00f4ebbf mov esi ecx
00f4ebc1 push 0x11a2954
00f4ebc6 push 4
00f4ebc8 push esi
00f4ebc9 mov eax dword ptr [edi]
00f4ebcb mov ecx edi
00f4ebcd call dword ptr [eax + 0x30]
00f4ebd0 mov edx dword ptr [edi]
00f4ebd2 lea eax [esi + 8]
00f4ebd5 push 0x11a295c
00f4ebda push 4
00f4ebdc push eax
00f4ebdd mov ecx edi
00f4ebdf call dword ptr [edx + 0x30]
00f4ebe2 mov edx dword ptr [edi]
00f4ebe4 lea eax [esi + 0xc]
00f4ebe7 push 0x11a2968
00f4ebec push 4
00f4ebee push eax
00f4ebef mov ecx edi
00f4ebf1 call dword ptr [edx + 0x30]
00f4ebf4 mov edx dword ptr [edi]
00f4ebf6 lea eax [esi + 0x10]
00f4ebf9 push 0x11a2998
00f4ebfe push 0x80
00f4ec03 push eax
00f4ec04 mov ecx edi
```

## Acceptance
The per-RVA result in [acceptance-t520.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t520.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-520` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
