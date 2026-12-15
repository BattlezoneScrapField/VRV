# FUN_00fafaaf (0x1cfaaf)

- Ticket: T-311
- RVA: `0x1cfaaf` / VA: `0xfafaaf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 102 bytes, decoded 102 bytes, 39 instructions
- Body SHA256: `59db2a48b78ec330fade3e5b756f351c6144581c0550ee5a21edc3cbf9734bd4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x1cfaaf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cfaaf.txt`

<!-- procedure-contracts: 0x1cfaaf -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1c6432 (FUN_00fa6432), 0x1c640b (FUN_00fa640b)
- Direct callers observed (2 total): 0x1be146 (FUN_00f9e11e), 0x1cc3a0 (FUN_00fac29f)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:4, test:3, pop:3, cmp:2, shl:2, xor:2, inc:2, js:1, jge:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfafaea, 0xfafaea, 0x111344a, 0x111426b, 0xfafaf2, 0xfafad9, 0x1185e00, 0xfa6432

## Supported behavioral claims
This body a 39-instruction body over 102 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:5, call:4, test:3, pop:3, cmp:2, shl:2, xor:2. Branch census: {"calls_direct": 4, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1c6432 (FUN_00fa6432), 0x1c640b (FUN_00fa640b). Direct callers (sample): 0x1be146 (FUN_00f9e11e), 0x1cc3a0 (FUN_00fac29f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cfaaf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00fafaaf push esi
00fafab0 push edi
00fafab1 mov edi ecx
00fafab3 test edi edi
00fafab5 js 0xfafaea
00fafab7 cmp edi dword ptr [0x129aa58]
00fafabd jge 0xfafaea
00fafabf mov eax edi
00fafac1 shl eax 6
00fafac4 push dword ptr [eax + 0x129bb14]
00fafaca call 0x111344a
00fafacf pop ecx
00fafad0 mov ecx eax
00fafad2 call 0x111426b
00fafad7 xor esi esi
00fafad9 xor edx edx
00fafadb mov ecx esi
00fafadd inc edx
00fafade shl edx cl
00fafae0 test eax edx
00fafae2 jne 0xfafaf2
00fafae4 inc esi
00fafae5 cmp esi 0x20
00fafae8 jl 0xfafad9
00fafaea mov eax 0x1185e00
00fafaef pop edi
00fafaf0 pop esi
00fafaf1 ret
00fafaf2 push eax
00fafaf3 call 0xfa6432
00fafaf8 test eax eax
00fafafa je 0xfafb0d
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
