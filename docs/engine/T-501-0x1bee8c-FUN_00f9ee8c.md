# FUN_00f9ee8c (0x1bee8c)

- Ticket: T-501
- RVA: `0x1bee8c` / VA: `0xf9ee8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 170 bytes, decoded 170 bytes, 70 instructions
- Body SHA256: `26884300d67830cd3ab3660978344b51675bc0b0313337fc509d15173dec46a4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-501-0x1bee8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bee8c.txt`

<!-- procedure-contracts: 0x1bee8c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0x1bd4e9 (FUN_00f9d4c6), 0x1bd548 (FUN_00f9d525), 0x1bd5a9 (FUN_00f9d586), 0x1bd608 (FUN_00f9d5e5), 0x1bd7c2 (FUN_00f9d7b1), 0x1bd80f (FUN_00f9d7fe), 0x1bd8f6 (FUN_00f9d8e5), 0x1bd943 (FUN_00f9d932)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, push:11, add:6, pop:5, cmp:4, test:4, inc:3, call:3, je:3, jle:2, jl:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xf9eee8, 0xf9eeaf, 0x1133904, 0xf9ef2e, 0xf9eea7, 0x1133970, 0xf9ef26, 0x1133700

## Supported behavioral claims
A 70-instruction body over 170 retained bytes with 8 observed direct callers. Mnemonic profile: mov:16, push:11, add:6, pop:5, cmp:4, test:4, inc:3, call:3, je:3, jle:2, jl:2, jmp:2. Branch census: {"calls_indirect": 3, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1bd4e9 (FUN_00f9d4c6), 0x1bd548 (FUN_00f9d525), 0x1bd5a9 (FUN_00f9d586), 0x1bd608 (FUN_00f9d5e5), 0x1bd7c2 (FUN_00f9d7b1), 0x1bd80f (FUN_00f9d7fe). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bee8c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00f9ee8c push ebp
00f9ee8d mov ebp esp
00f9ee8f push ecx
00f9ee90 push ecx
00f9ee91 push ebx
00f9ee92 push esi
00f9ee93 xor esi esi
00f9ee95 mov ebx ecx
00f9ee97 push edi
00f9ee98 mov edi esi
00f9ee9a cmp dword ptr [0x129aa58] esi
00f9eea0 jle 0xf9eee8
00f9eea2 mov edx esi
00f9eea4 mov dword ptr [ebp - 4] esi
00f9eea7 mov ecx ebx
00f9eea9 lea eax [ecx + 1]
00f9eeac mov dword ptr [ebp - 8] eax
00f9eeaf mov al byte ptr [ecx]
00f9eeb1 inc ecx
00f9eeb2 test al al
00f9eeb4 jne 0xf9eeaf
00f9eeb6 sub ecx dword ptr [ebp - 8]
00f9eeb9 mov eax dword ptr [0x129aa54]
00f9eebe push ecx
00f9eebf add eax 0x14
00f9eec2 add eax edx
00f9eec4 push ebx
00f9eec5 push eax
00f9eec6 call dword ptr [0x1133904]
00f9eecc add esp 0xc
00f9eecf test eax eax
00f9eed1 je 0xf9ef2e
```

## Acceptance
The per-RVA result in [acceptance-t501.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t501.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-501` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
