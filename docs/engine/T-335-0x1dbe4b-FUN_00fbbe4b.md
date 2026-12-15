# FUN_00fbbe4b (0x1dbe4b)

- Ticket: T-335
- RVA: `0x1dbe4b` / VA: `0xfbbe4b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 261 bytes, decoded 261 bytes, 80 instructions
- Body SHA256: `eda6d21dfd2c6fe83e35487ccb67759403968aa211a035172168543da2524e5d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1dbe4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dbe4b.txt`

<!-- procedure-contracts: 0x1dbe4b -->

## Observed static contract
- Direct callees observed: 0x1dd416 (FUN_00fbd416), 0x1da6b8 (FUN_00fba6b8)
- Direct callers observed (1 total): 0x1d0b71 (FUN_00fb096a)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:28, cmp:10, push:9, pop:4, add:3, jl:3, inc:3, sub:2, jne:2, call:2, test:1, js:1
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x123da00, 0xfbbf49, 0xfbbf49, 0xfbbf49, 0xfbbf31, 0xfbbf2e, 0xfbd416, 0xfbbf20

## Supported behavioral claims
This body a 80-instruction body over 261 retained bytes with 1 observed direct callers. Mnemonic profile: mov:28, cmp:10, push:9, pop:4, add:3, jl:3, inc:3, sub:2. Branch census: {"calls_direct": 2, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0x1dd416 (FUN_00fbd416), 0x1da6b8 (FUN_00fba6b8). Direct callers (sample): 0x1d0b71 (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dbe4b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00fbbe4b push ebp
00fbbe4c mov ebp esp
00fbbe4e sub esp 0x10
00fbbe51 push ebx
00fbbe52 push esi
00fbbe53 push edi
00fbbe54 mov edi ecx
00fbbe56 mov ecx dword ptr [0x123da00]
00fbbe5c mov dword ptr [ebp - 4] edi
00fbbe5f test ecx ecx
00fbbe61 js 0xfbbf49
00fbbe67 mov edx dword ptr [ebp + 8]
00fbbe6a mov eax edx
00fbbe6c sub eax dword ptr [0xb6d8e90]
00fbbe72 cmp eax 0x64
00fbbe75 jb 0xfbbf49
00fbbe7b xor ebx ebx
00fbbe7d mov dword ptr [0xb6d8e90] edx
00fbbe83 cmp byte ptr [0x129aa0d] bl
00fbbe89 push 5
00fbbe8b movzx eax bl
00fbbe8e pop edx
00fbbe8f cmove eax edx
00fbbe92 mov byte ptr [ebp - 8] al
00fbbe95 cmp dword ptr [0x129aa58] ebx
00fbbe9b jle 0xfbbf49
00fbbea1 mov eax dword ptr [0x129aa58]
00fbbea6 mov esi 0xc0
00fbbeab mov dword ptr [ebp + 8] ebx
00fbbeae mov edx ebx
00fbbeb0 cmp ebx ecx
00fbbeb2 je 0xfbbf31
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
