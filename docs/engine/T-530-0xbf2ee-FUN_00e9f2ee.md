# FUN_00e9f2ee (0xbf2ee)

- Ticket: T-530
- RVA: `0xbf2ee` / VA: `0xe9f2ee`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 206 bytes, decoded 206 bytes, 49 instructions
- Body SHA256: `c4ec026b89d9875d56e4e394c9ba61c19e9e431d3cadbda22ea56868c2412853`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-530-0xbf2ee.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbf2ee.txt`

<!-- procedure-contracts: 0xbf2ee -->

## Observed static contract
- Direct callees observed: 0x147d8b (FUN_00f27d8b)
- Direct callers observed (2 total): 0x19df (unnamed), 0xcd8a4 (FUN_00ead88b)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:31, push:8, pop:3, xor:2, call:1, lea:1, rep stosd:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0xf27d8b, 0x11891c0

## Supported behavioral claims
A 49-instruction body over 206 retained bytes with 2 observed direct callers. Mnemonic profile: mov:31, push:8, pop:3, xor:2, call:1, lea:1, rep stosd:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x147d8b (FUN_00f27d8b). Direct callers (sample): 0x19df (unnamed), 0xcd8a4 (FUN_00ead88b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbf2ee; no runtime behavior is claimed.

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
00e9f2ee push ebp
00e9f2ef mov ebp esp
00e9f2f1 push ecx
00e9f2f2 push esi
00e9f2f3 push edi
00e9f2f4 push dword ptr [ebp + 0x10]
00e9f2f7 mov esi ecx
00e9f2f9 push dword ptr [ebp + 0xc]
00e9f2fc mov dword ptr [ebp - 4] esi
00e9f2ff push dword ptr [ebp + 8]
00e9f302 call 0xf27d8b
00e9f307 xor eax eax
00e9f309 mov dword ptr [esi] 0x11891c0
00e9f30f push 8
00e9f311 pop ecx
00e9f312 lea edi [esi + 0x45c0]
00e9f318 mov word ptr [ebp + 0x11] 0x7f
00e9f31e rep stosd dword ptr es:[edi] eax
00e9f320 xor ecx ecx
00e9f322 mov byte ptr [ebp + 0x10] 0xff
00e9f326 mov byte ptr [ebp + 0x13] 0xff
00e9f32a mov eax dword ptr [ebp + 0x10]
00e9f32d mov dword ptr [esi + 0x45c4] eax
00e9f333 mov word ptr [ebp + 0x11] cx
00e9f337 mov byte ptr [ebp + 0x10] 0xff
00e9f33b mov byte ptr [ebp + 0x13] cl
00e9f33e mov eax dword ptr [ebp + 0x10]
00e9f341 mov dword ptr [esi + 0x45c8] eax
00e9f347 mov word ptr [ebp + 0x11] 0x3f
00e9f34d mov byte ptr [ebp + 0x10] 0xff
00e9f351 mov byte ptr [ebp + 0x13] 0x7f
00e9f355 mov eax dword ptr [ebp + 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t530.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t530.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-530` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
