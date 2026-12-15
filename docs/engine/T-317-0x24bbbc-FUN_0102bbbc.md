# FUN_0102bbbc (0x24bbbc)

- Ticket: T-317
- RVA: `0x24bbbc` / VA: `0x102bbbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 23 instructions
- Body SHA256: `cce0ec46e7f826bfdae083adaf89f554d96ea250fdd2e9a9ec62b575f2ca69a7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x24bbbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24bbbc.txt`

<!-- procedure-contracts: 0x24bbbc -->

## Observed static contract
- Direct callees observed: 0x24b4bd (FUN_0102b4bd)
- Direct callers observed (1 total): 0x250a57 (FUN_01030a24)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:6, push:2, movss:2, ucomiss:2, lahf:2, test:2, cmp:1, je:1, call:1, jp:1, jnp:1, pop:1
- SSE/FPU mnemonics: movss, ucomiss
- Stack memory operands: 0
- Image immediates referenced: 0x102bbfb, 0x102b4bd, 0x102bbf6, 0x102bbfa

## Supported behavioral claims
This body a 23-instruction body over 64 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:2, movss:2, ucomiss:2, lahf:2, test:2, cmp:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x24b4bd (FUN_0102b4bd). Direct callers (sample): 0x250a57 (FUN_01030a24). SSE/FPU mnemonics: movss, ucomiss. These are static observations from the retained linear decode of 0x24bbbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
0102bbbc mov eax dword ptr [ecx + 0x1c]
0102bbbf mov byte ptr [eax + 8] 0
0102bbc3 cmp dword ptr [ecx + 4] 0
0102bbc7 je 0x102bbfb
0102bbc9 push esi
0102bbca mov esi dword ptr [ecx + 0x1c]
0102bbcd mov ecx esi
0102bbcf push dword ptr [esi + 0x24]
0102bbd2 call 0x102b4bd
0102bbd7 mov ecx eax
0102bbd9 movss xmm0 dword ptr [ecx]
0102bbdd ucomiss xmm0 dword ptr [esi + 0x14]
0102bbe1 lahf
0102bbe2 test ah 0x44
0102bbe5 jp 0x102bbf6
0102bbe7 movss xmm0 dword ptr [ecx + 4]
0102bbec ucomiss xmm0 dword ptr [esi + 0x18]
0102bbf0 lahf
0102bbf1 test ah 0x44
0102bbf4 jnp 0x102bbfa
0102bbf6 mov byte ptr [esi + 8] 1
0102bbfa pop esi
0102bbfb ret
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
