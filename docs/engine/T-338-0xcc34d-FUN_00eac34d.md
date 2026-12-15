# FUN_00eac34d (0xcc34d)

- Ticket: T-338
- RVA: `0xcc34d` / VA: `0xeac34d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 28 instructions
- Body SHA256: `838dee32e0f796adc28a77ca86f86ffa37038d59a975c57fd77eea6cb05a7532`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcc34d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc34d.txt`

<!-- procedure-contracts: 0xcc34d -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x239777 (FUN_01019777)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:8, mov:6, pop:4, call:3, je:2, cmp:1, test:1, jmp:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeac36f, 0xeac36f, 0xeac372, 0x110dd5e, 0x1019777

## Supported behavioral claims
This body a 28-instruction body over 69 retained bytes with 0 observed direct callers. Mnemonic profile: push:8, mov:6, pop:4, call:3, je:2, cmp:1, test:1, jmp:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x239777 (FUN_01019777). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcc34d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eac34d push ebp
00eac34e mov ebp esp
00eac350 cmp byte ptr [ebp + 0xc] 0
00eac354 push esi
00eac355 mov esi ecx
00eac357 je 0xeac36f
00eac359 mov ecx dword ptr [esi + 0xa5c]
00eac35f test ecx ecx
00eac361 je 0xeac36f
00eac363 mov eax dword ptr [ecx]
00eac365 push 0
00eac367 push dword ptr [ebp + 8]
00eac36a call dword ptr [eax + 0x24]
00eac36d jmp 0xeac372
00eac36f mov eax dword ptr [ebp + 8]
00eac372 push eax
00eac373 push 0x1c
00eac375 lea ecx [esi + 0xa40]
00eac37b pop edx
00eac37c call 0x110dd5e
00eac381 pop ecx
00eac382 push dword ptr [ebp + 0xc]
00eac385 mov ecx esi
00eac387 push eax
00eac388 call 0x1019777
00eac38d pop esi
00eac38e pop ebp
00eac38f ret 8
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
