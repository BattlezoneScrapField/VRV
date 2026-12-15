# FUN_00ec52ff (0xe52ff)

- Ticket: T-336
- RVA: `0xe52ff` / VA: `0xec52ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 335 bytes, decoded 335 bytes, 93 instructions
- Body SHA256: `5872c8fcab92b724468fd35ac166be26302288fc4a6c1d2cb8ac8d8fa7e2ed77`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xe52ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe52ff.txt`

<!-- procedure-contracts: 0xe52ff -->

## Observed static contract
- Direct callees observed: 0x253bf6 (FUN_01033bf6)
- Direct callers observed (1 total): 0xc0b80 (FUN_00ea0915)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:24, mulss:13, movaps:8, je:5, movss:5, push:4, cmp:4, subss:4, test:3, addss:3, pop:3, sub:2
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 12
- Image immediates referenced: 0xec5448, 0xec5448, 0xec5441, 0xec5355, 0x11fd680, 0xec541b, 0x11fd330, 0x11fd1d4

## Supported behavioral claims
This body a 93-instruction body over 335 retained bytes with 1 observed direct callers. Mnemonic profile: mov:24, mulss:13, movaps:8, je:5, movss:5, push:4, cmp:4, subss:4. Branch census: {"calls_direct": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x253bf6 (FUN_01033bf6). Direct callers (sample): 0xc0b80 (FUN_00ea0915). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xe52ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 93 instructions)
```asm
00ec52ff push ebp
00ec5300 mov ebp esp
00ec5302 sub esp 0x10
00ec5305 push ebx
00ec5306 push esi
00ec5307 mov esi ecx
00ec5309 xor ebx ebx
00ec530b mov edx dword ptr [esi + 0x14]
00ec530e mov dword ptr [ebp - 0x10] edx
00ec5311 cmp dword ptr [edx + 0x730] ebx
00ec5317 je 0xec5448
00ec531d cmp byte ptr [esi + 0x14d] bl
00ec5323 jne 0xec5448
00ec5329 mov ecx dword ptr [esi + 0xa0]
00ec532f push edi
00ec5330 mov edi dword ptr [esi + 0xac]
00ec5336 mov dword ptr [ebp - 0xc] ecx
00ec5339 mov eax dword ptr [esi + 0xb0]
00ec533f add eax dword ptr [esi + 0xac]
00ec5345 cmp edi eax
00ec5347 je 0xec5441
00ec534d mov eax ebx
00ec534f test ecx ecx
00ec5351 je 0xec5355
00ec5353 mov eax dword ptr [ecx]
00ec5355 mov ecx dword ptr [eax + 8]
00ec5358 mov eax dword ptr [eax + 4]
00ec535b dec ecx
00ec535c and ecx edi
00ec535e mov eax dword ptr [eax + ecx*4]
00ec5361 movss xmm5 dword ptr [eax]
00ec5365 movss xmm3 dword ptr [eax + 8]
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
