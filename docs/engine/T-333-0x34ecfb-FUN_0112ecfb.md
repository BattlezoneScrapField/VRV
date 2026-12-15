# FUN_0112ecfb (0x34ecfb)

- Ticket: T-333
- RVA: `0x34ecfb` / VA: `0x112ecfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 35 instructions
- Body SHA256: `ab89d5e958a10e7f610d09b2985efbc141424d1fd6646f5ef643b888f0b2bba6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x34ecfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34ecfb.txt`

<!-- procedure-contracts: 0x34ecfb -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:8, push:6, pop:6, je:2, cmp:2, call:2, test:1, add:1, jne:1, sub:1, cdq:1, idiv:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x112ed51, 0x112ed28, 0xdf20ed, 0x112ed15, 0xdeb26e

## Supported behavioral claims
This body a 35-instruction body over 88 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:6, pop:6, je:2, cmp:2, call:2, test:1, add:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34ecfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
0112ecfb push esi
0112ecfc mov esi dword ptr [0x14b42ec]
0112ed02 test esi esi
0112ed04 je 0x112ed51
0112ed06 push ebx
0112ed07 push edi
0112ed08 mov edi dword ptr [0x14b42f0]
0112ed0e push 0x1c
0112ed10 pop ebx
0112ed11 cmp esi edi
0112ed13 je 0x112ed28
0112ed15 mov ecx esi
0112ed17 call 0xdf20ed
0112ed1c add esi ebx
0112ed1e cmp esi edi
0112ed20 jne 0x112ed15
0112ed22 mov esi dword ptr [0x14b42ec]
0112ed28 mov eax dword ptr [0x14b42f4]
0112ed2d sub eax esi
0112ed2f cdq
0112ed30 idiv ebx
0112ed32 imul eax eax 0x1c
0112ed35 push eax
0112ed36 push esi
0112ed37 call 0xdeb26e
0112ed3c pop ecx
0112ed3d pop ecx
0112ed3e xor eax eax
0112ed40 pop edi
0112ed41 mov dword ptr [0x14b42ec] eax
0112ed46 mov dword ptr [0x14b42f0] eax
0112ed4b mov dword ptr [0x14b42f4] eax
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
