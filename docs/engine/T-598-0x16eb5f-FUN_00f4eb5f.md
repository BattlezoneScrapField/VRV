# FUN_00f4eb5f (0x16eb5f)

- Ticket: T-598
- RVA: `0x16eb5f` / VA: `0xf4eb5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 40 instructions
- Body SHA256: `fe3e5799b0b1e4d8c7f8bbf78af124f13e8be5d4f6005d82fc9c92be36c6f001`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-598-0x16eb5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x16eb5f.txt`

<!-- procedure-contracts: 0x16eb5f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1717a5 (unnamed), 0x1719c5 (unnamed)
- Branch census: `{"calls_indirect": 4, "returns": 1}`
- Mnemonic profile: push:16, mov:12, call:4, pop:4, lea:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00

## Supported behavioral claims
A 40-instruction body over 88 retained bytes with 2 observed direct callers. Mnemonic profile: push:16, mov:12, call:4, pop:4, lea:3, ret:1. Branch census: {"calls_indirect": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1717a5 (unnamed), 0x1719c5 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x16eb5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00f4eb5f push ebp
00f4eb60 mov ebp esp
00f4eb62 push ebx
00f4eb63 push esi
00f4eb64 push edi
00f4eb65 mov edi dword ptr [ebp + 8]
00f4eb68 mov ebx 0x1185e00
00f4eb6d push ebx
00f4eb6e mov esi ecx
00f4eb70 mov ecx edi
00f4eb72 push 4
00f4eb74 mov eax dword ptr [edi]
00f4eb76 push esi
00f4eb77 call dword ptr [eax + 0x88]
00f4eb7d mov edx dword ptr [edi]
00f4eb7f lea eax [esi + 8]
00f4eb82 push ebx
00f4eb83 push 4
00f4eb85 push eax
00f4eb86 mov ecx edi
00f4eb88 call dword ptr [edx + 0x88]
00f4eb8e mov edx dword ptr [edi]
00f4eb90 lea eax [esi + 0xc]
00f4eb93 push ebx
00f4eb94 push 4
00f4eb96 push eax
00f4eb97 mov ecx edi
00f4eb99 call dword ptr [edx + 0x88]
00f4eb9f mov edx dword ptr [edi]
00f4eba1 lea eax [esi + 0x10]
00f4eba4 push ebx
00f4eba5 push 0x80
```

## Acceptance
The per-RVA result in [acceptance-t598.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t598.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-598` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
