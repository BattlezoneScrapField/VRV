# FUN_00fff2de (0x21f2de)

- Ticket: T-312
- RVA: `0x21f2de` / VA: `0xfff2de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 24 instructions
- Body SHA256: `309927b403e22a176f9311ca585adca0d38cbdd74fe1c6572ad4877533dcf008`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x21f2de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21f2de.txt`

<!-- procedure-contracts: 0x21f2de -->

## Observed static contract
- Direct callees observed: 0x21ec32 (FUN_00ffec32), 0x7458d (memset), 0x21f32a (FUN_00fff32a), 0x21f25c (FUN_00fff25c)
- Direct callers observed (1 total): 0x220652 (FUN_01000635)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:6, mov:6, lea:4, call:4, xor:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xffec32, 0xe5458d, 0xfff32a, 0xfff25c

## Supported behavioral claims
This body a 24-instruction body over 76 retained bytes with 1 observed direct callers. Mnemonic profile: push:6, mov:6, lea:4, call:4, xor:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x21ec32 (FUN_00ffec32), 0x7458d (memset), 0x21f32a (FUN_00fff32a), 0x21f25c (FUN_00fff25c). Direct callers (sample): 0x220652 (FUN_01000635). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21f2de; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00fff2de push esi
00fff2df mov esi ecx
00fff2e1 lea eax [esi + 0x90]
00fff2e7 push eax
00fff2e8 call 0xffec32
00fff2ed xor eax eax
00fff2ef mov dword ptr [esi] 1
00fff2f5 push 0x80
00fff2fa push eax
00fff2fb mov dword ptr [esi + 8] eax
00fff2fe mov dword ptr [esi + 0xc] eax
00fff301 lea eax [esi + 0x10]
00fff304 push eax
00fff305 call 0xe5458d
00fff30a add esp 0xc
00fff30d lea eax [esi + 0xcb8]
00fff313 lea ecx [esi + 0x20b8]
00fff319 push eax
00fff31a call 0xfff32a
00fff31f mov ecx esi
00fff321 call 0xfff25c
00fff326 mov eax esi
00fff328 pop esi
00fff329 ret
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
