# FUN_00ed62ab (0xf62ab)

- Ticket: T-605
- RVA: `0xf62ab` / VA: `0xed62ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 202 bytes, decoded 202 bytes, 69 instructions
- Body SHA256: `894fcba850d3a56da10b84eaa73d908b7b77e28333b18089712a2bebd6339bfa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xf62ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf62ab.txt`

<!-- procedure-contracts: 0xf62ab -->

## Observed static contract
- Direct callees observed: 0xf4ece (FUN_00ed4ece), 0x32d6a8 (FUN_0110d6a8), 0xf5df1 (FUN_00ed5df1), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0xf59dd (FUN_00ed5931), 0xf5f5a (FUN_00ed5ee3), 0xf6139 (FUN_00ed60de), 0xf6249 (FUN_00ed6148)
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:26, mov:18, call:6, xor:4, pop:3, test:2, jns:2, jmp:2, lea:2, sub:1, add:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xed4ece, 0xed631b, 0x1192010, 0x1191fe0, 0x1190d44, 0x110d6a8, 0xed6362

## Supported behavioral claims
A 69-instruction body over 202 retained bytes with 4 observed direct callers. Mnemonic profile: push:26, mov:18, call:6, xor:4, pop:3, test:2, jns:2, jmp:2, lea:2, sub:1, add:1, leave:1. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xf4ece (FUN_00ed4ece), 0x32d6a8 (FUN_0110d6a8), 0xf5df1 (FUN_00ed5df1), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xf59dd (FUN_00ed5931), 0xf5f5a (FUN_00ed5ee3), 0xf6139 (FUN_00ed60de), 0xf6249 (FUN_00ed6148). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf62ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 69 instructions)
```asm
00ed62ab push ebp
00ed62ac mov ebp esp
00ed62ae sub esp 0x10
00ed62b1 mov eax dword ptr [0x123c034]
00ed62b6 xor eax ebp
00ed62b8 mov dword ptr [ebp - 4] eax
00ed62bb push ebx
00ed62bc push esi
00ed62bd mov esi dword ptr [ebp + 8]
00ed62c0 xor ebx ebx
00ed62c2 push edi
00ed62c3 mov edi ecx
00ed62c5 mov dword ptr [ebp - 0xc] ebx
00ed62c8 push ebx
00ed62c9 mov ecx esi
00ed62cb mov dword ptr [ebp - 8] ebx
00ed62ce call 0xed4ece
00ed62d3 test eax eax
00ed62d5 jns 0xed631b
00ed62d7 push eax
00ed62d8 mov dword ptr [0xb64205c] 0x165
00ed62e2 push 0x1192010
00ed62e7 push 0xb642054
00ed62ec mov byte ptr [0xb642069] 1
00ed62f3 mov dword ptr [0xb642064] 1
00ed62fd mov dword ptr [0xb642058] 0x1191fe0
00ed6307 mov dword ptr [0xb642060] 0x1190d44
00ed6311 call 0x110d6a8
00ed6316 add esp 0xc
00ed6319 jmp 0xed6362
00ed631b mov eax dword ptr [esi]
00ed631d lea ecx [ebp - 8]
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
