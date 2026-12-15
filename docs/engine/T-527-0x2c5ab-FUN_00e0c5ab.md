# FUN_00e0c5ab (0x2c5ab)

- Ticket: T-527
- RVA: `0x2c5ab` / VA: `0xe0c5ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `94f73e1b6f882fb0eacdd5fa0dec9a73b059c9865eaffa2091eaf0411111b569`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-527-0x2c5ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2c5ab.txt`

<!-- procedure-contracts: 0x2c5ab -->

## Observed static contract
- Direct callees observed: 0xf086 (FUN_00def086), 0x2931a2 (FUN_010731a2)
- Direct callers observed (1 total): 0x1e2ec5 (FUN_00fc2e85)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:5, call:2, lea:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdef086, 0x10731a2

## Supported behavioral claims
A 22-instruction body over 56 retained bytes with 1 observed direct caller. Mnemonic profile: mov:10, push:5, call:2, lea:2, pop:2, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xf086 (FUN_00def086), 0x2931a2 (FUN_010731a2). Direct callers (sample): 0x1e2ec5 (FUN_00fc2e85). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2c5ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e0c5ab push ebp
00e0c5ac mov ebp esp
00e0c5ae push esi
00e0c5af push dword ptr [ebp + 0xc]
00e0c5b2 push dword ptr [ebp + 8]
00e0c5b5 call 0xdef086
00e0c5ba mov edx dword ptr [ebp + 0x10]
00e0c5bd mov esi eax
00e0c5bf mov ecx dword ptr [edx]
00e0c5c1 mov dword ptr [esi + 8] ecx
00e0c5c4 mov cl byte ptr [edx + 4]
00e0c5c7 mov byte ptr [esi + 0xc] cl
00e0c5ca mov ecx dword ptr [edx + 8]
00e0c5cd mov dword ptr [esi + 0x10] ecx
00e0c5d0 lea ecx [edx + 0xc]
00e0c5d3 push ecx
00e0c5d4 lea ecx [esi + 0x14]
00e0c5d7 call 0x10731a2
00e0c5dc mov eax esi
00e0c5de pop esi
00e0c5df pop ebp
00e0c5e0 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t527.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t527.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-527` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
