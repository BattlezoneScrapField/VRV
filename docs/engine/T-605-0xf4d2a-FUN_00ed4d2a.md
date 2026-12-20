# FUN_00ed4d2a (0xf4d2a)

- Ticket: T-605
- RVA: `0xf4d2a` / VA: `0xed4d2a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 420 bytes, decoded 420 bytes, 127 instructions
- Body SHA256: `06392d149e5f900d8359baa72b5ede9ee1d076a9377c70491cbef1723016bfa2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf4d2a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf4d2a.txt`

<!-- procedure-contracts: 0xf4d2a -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x72e9b (FUN_00e52e9b), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0xf3f0d (FUN_00ed3f0d), 0x32d6a8 (FUN_0110d6a8), 0xf43fe (FUN_00ed43fe), 0x72ea4 (free)
- Direct callers observed (2 total): 0xee63c (FUN_00ece554), 0xf0ce3 (FUN_00ed0b43)
- Branch census: `{"calls_direct": 12, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:45, push:26, call:14, pop:5, stosd:5, jmp:4, movsd:4, cmp:3, test:3, xor:3, lea:3, jne:2
- SSE/FPU mnemonics: movsd
- Stack memory operands: 29
- Image immediates referenced: 0x111f802, 0xe53a29, 0xed4d60, 0xed4ec6, 0xed4ec1, 0xed4ec1, 0xe52e9b, 0xed4d8a

## Supported behavioral claims
A 127-instruction body over 420 retained bytes with 2 observed direct callers. Mnemonic profile: mov:45, push:26, call:14, pop:5, stosd:5, jmp:4, movsd:4, cmp:3, test:3, xor:3, lea:3, jne:2. Branch census: {"calls_direct": 12, "calls_indirect": 2, "jumps_conditional": 6, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x72e9b (FUN_00e52e9b), 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0xf3f0d (FUN_00ed3f0d), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0xee63c (FUN_00ece554), 0xf0ce3 (FUN_00ed0b43). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xf4d2a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 127 instructions)
```asm
00ed4d2a push 0x40
00ed4d2c mov eax 0x111f802
00ed4d31 call 0xe53a29
00ed4d36 mov ecx dword ptr [0x126ac6c]
00ed4d3c mov eax dword ptr [ebp + 8]
00ed4d3f mov edi dword ptr [ebp + 0x18]
00ed4d42 mov dword ptr [ebp - 0x38] eax
00ed4d45 cmp dword ptr [ecx] 0
00ed4d48 mov eax dword ptr [ebp + 0xc]
00ed4d4b mov dword ptr [ebp - 0x48] eax
00ed4d4e mov dword ptr [ebp - 0x3c] edi
00ed4d51 mov dword ptr [ebp - 0x40] ecx
00ed4d54 jne 0xed4d60
00ed4d56 mov eax 0x800401f0
00ed4d5b jmp 0xed4ec6
00ed4d60 cmp dword ptr [ebp + 0x10] 0
00ed4d64 je 0xed4ec1
00ed4d6a test eax eax
00ed4d6c je 0xed4ec1
00ed4d72 push 4
00ed4d74 call 0xe52e9b
00ed4d79 mov ebx eax
00ed4d7b pop ecx
00ed4d7c test ebx ebx
00ed4d7e jne 0xed4d8a
00ed4d80 mov esi 0x8007000e
00ed4d85 jmp 0xed4e85
00ed4d8a push 0x90
00ed4d8f call 0xe52e5d
00ed4d94 pop ecx
00ed4d95 push 0x90
00ed4d9a mov esi eax
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
