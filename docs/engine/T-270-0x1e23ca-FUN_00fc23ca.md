# FUN_00fc23ca (0x1e23ca)

- Ticket: T-270
- RVA: `0x1e23ca` / VA: `0xfc23ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 558 bytes, decoded 558 bytes, 137 instructions
- Body SHA256: `fccf1c751bd6498cbc14dee592586b7a27693bcd2743223f8af58b83affd94d0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-270-0x1e23ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e23ca.txt`

<!-- procedure-contracts: 0x1e23ca -->

## Observed static contract
- Direct callees observed: 0x2924ac (FUN_010724ac), 0x292572 (FUN_01072572), 0x32d6a8 (FUN_0110d6a8), 0x1bf1e2 (FUN_00f9f1e2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8), 0x10844 (FUN_00df0844), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0x1ea823 (FUN_00fca6d5)
- Branch census: `{"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:43, push:36, call:14, lea:12, pop:7, cmp:3, jne:3, add:3, je:3, sub:2, xor:2, test:2
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0x123c034, 0xfc25e7, 0xfc2401, 0x1133958, 0x11335f0, 0xfc2454, 0x1133700, 0x10724ac

## Supported behavioral claims
This body a 137-instruction body over 558 retained bytes with 1 observed direct callers. Mnemonic profile: mov:43, push:36, call:14, lea:12, pop:7, cmp:3, jne:3, add:3. Branch census: {"calls_direct": 10, "calls_indirect": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2924ac (FUN_010724ac), 0x292572 (FUN_01072572), 0x32d6a8 (FUN_0110d6a8), 0x1bf1e2 (FUN_00f9f1e2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1ea823 (FUN_00fca6d5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e23ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 137 instructions)
```asm
00fc23ca push ebp
00fc23cb mov ebp esp
00fc23cd sub esp 0x4b0
00fc23d3 mov eax dword ptr [0x123c034]
00fc23d8 xor eax ebp
00fc23da mov dword ptr [ebp - 8] eax
00fc23dd mov edx dword ptr [ebp + 8]
00fc23e0 push ebx
00fc23e1 push esi
00fc23e2 mov esi ecx
00fc23e4 push edi
00fc23e5 cmp dword ptr [esi + 0x28] 2
00fc23e9 jne 0xfc25e7
00fc23ef mov byte ptr [0x129a9fe] 0
00fc23f6 lea eax [ebp - 0x48c]
00fc23fc mov ecx 0x400
00fc2401 mov byte ptr [eax] 0
00fc2404 inc eax
00fc2405 sub ecx 1
00fc2408 jne 0xfc2401
00fc240a push -1
00fc240c push edx
00fc240d lea eax [ebp - 0x8c]
00fc2413 mov byte ptr [0x12a1a7f] 1
00fc241a push 0x80
00fc241f push eax
00fc2420 mov ebx 0x456a
00fc2425 call dword ptr [0x1133958]
00fc242b lea eax [ebp - 0x8c]
00fc2431 push 0x3a
00fc2433 push eax
00fc2434 call dword ptr [0x11335f0]
```

## Acceptance
The per-RVA result in [acceptance-t270.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t270.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-270` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
