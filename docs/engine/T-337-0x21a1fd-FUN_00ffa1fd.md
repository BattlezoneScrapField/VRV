# FUN_00ffa1fd (0x21a1fd)

- Ticket: T-337
- RVA: `0x21a1fd` / VA: `0xffa1fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 123 bytes, decoded 123 bytes, 49 instructions
- Body SHA256: `c0d7c6bd9341dd3be6f2d69b51e6bf93b34e234806a5f1e25a8ea454c75d72c5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x21a1fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21a1fd.txt`

<!-- procedure-contracts: 0x21a1fd -->

## Observed static contract
- Direct callees observed: 0x18d3c (FUN_00df8d3c), 0x18d3c (FUN_00df8d3c)
- Direct callers observed (2 total): 0x21b594 (FUN_00ffb531), 0x21b5b1 (FUN_00ffb531)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:13, mov:11, add:4, pop:4, cmp:3, xor:3, sub:2, call:2, jb:2, jmp:2, jae:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11bcd88, 0xdf8d3c, 0xffa235, 0xffa273, 0x11bcdc4, 0xdf8d3c, 0xffa268, 0xffa23c

## Supported behavioral claims
This body a 49-instruction body over 123 retained bytes with 2 observed direct callers. Mnemonic profile: push:13, mov:11, add:4, pop:4, cmp:3, xor:3, sub:2, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x18d3c (FUN_00df8d3c), 0x18d3c (FUN_00df8d3c). Direct callers (sample): 0x21b594 (FUN_00ffb531), 0x21b5b1 (FUN_00ffb531). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21a1fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00ffa1fd push ebp
00ffa1fe mov ebp esp
00ffa200 push esi
00ffa201 mov esi ecx
00ffa203 push 1
00ffa205 push dword ptr [ebp + 0x10]
00ffa208 mov eax dword ptr [esi + 0x18]
00ffa20b sub eax dword ptr [esi + 0x10]
00ffa20e push 0x11bcd88
00ffa213 push eax
00ffa214 push dword ptr [esi + 0x10]
00ffa217 call 0xdf8d3c
00ffa21c add dword ptr [esi + 0x10] eax
00ffa21f add esp 0x14
00ffa222 mov eax dword ptr [esi + 0x18]
00ffa225 cmp dword ptr [esi + 0x10] eax
00ffa228 jb 0xffa235
00ffa22a mov dword ptr [esi + 0x10] eax
00ffa22d xor al al
00ffa22f mov byte ptr [esi + 0x56] 0
00ffa233 jmp 0xffa273
00ffa235 push ebx
00ffa236 mov ebx dword ptr [ebp + 8]
00ffa239 push edi
00ffa23a xor edi edi
00ffa23c push dword ptr [ebx + edi*4]
00ffa23f sub eax dword ptr [esi + 0x10]
00ffa242 push 0x11bcdc4
00ffa247 push eax
00ffa248 push dword ptr [esi + 0x10]
00ffa24b call 0xdf8d3c
00ffa250 add dword ptr [esi + 0x10] eax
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
