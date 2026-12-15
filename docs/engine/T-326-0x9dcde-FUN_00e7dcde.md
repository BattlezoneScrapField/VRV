# FUN_00e7dcde (0x9dcde)

- Ticket: T-326
- RVA: `0x9dcde` / VA: `0xe7dcde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 600 bytes, decoded 600 bytes, 212 instructions
- Body SHA256: `dee7ef1c394696e52b088cfd6489089614e3bd5890bc053a3a23d38d308b165e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x9dcde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9dcde.txt`

<!-- procedure-contracts: 0x9dcde -->

## Observed static contract
- Direct callees observed: 0x6907a (FUN_00e4907a), 0x692e8 (FUN_00e492e8), 0x69de0 (FUN_00e49de0), 0x692e8 (FUN_00e492e8), 0x6907a (FUN_00e4907a), 0x692e8 (FUN_00e492e8), 0x69d0a (FUN_00e49d0a), 0x9dc9f (FUN_00e7dc9f)
- Direct callers observed (2 total): 0x9de5c (FUN_00e7dcde), 0x9e5f7 (unnamed)
- Branch census: `{"calls_direct": 38, "jumps_conditional": 18, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:72, push:45, call:38, jne:11, cmp:9, test:8, sub:6, je:5, pop:3, lea:2, inc:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 37
- Image immediates referenced: 0xe4907a, 0xe492e8, 0xe7dd2e, 0xe7dd20, 0xe49de0, 0xe7dd12, 0xe492e8, 0xe7dd03

## Supported behavioral claims
This body a 212-instruction body over 600 retained bytes with 2 observed direct callers. Mnemonic profile: mov:72, push:45, call:38, jne:11, cmp:9, test:8, sub:6, je:5. Branch census: {"calls_direct": 38, "jumps_conditional": 18, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x6907a (FUN_00e4907a), 0x692e8 (FUN_00e492e8), 0x69de0 (FUN_00e49de0), 0x692e8 (FUN_00e492e8), 0x6907a (FUN_00e4907a), 0x692e8 (FUN_00e492e8). Direct callers (sample): 0x9de5c (FUN_00e7dcde), 0x9e5f7 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9dcde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 212 instructions)
```asm
00e7dcde push ebp
00e7dcdf mov ebp esp
00e7dce1 sub esp 0x14
00e7dce4 push ebx
00e7dce5 mov ebx dword ptr [ebp + 0xc]
00e7dce8 push esi
00e7dce9 push edi
00e7dcea mov edi ecx
00e7dcec xor esi esi
00e7dcee mov ecx ebx
00e7dcf0 mov dword ptr [ebp - 0x10] esi
00e7dcf3 call 0xe4907a
00e7dcf8 mov ecx ebx
00e7dcfa call 0xe492e8
00e7dcff test eax eax
00e7dd01 je 0xe7dd2e
00e7dd03 cmp dword ptr [eax] 4
00e7dd06 jne 0xe7dd20
00e7dd08 mov ecx eax
00e7dd0a call 0xe49de0
00e7dd0f lea edx [eax + 1]
00e7dd12 mov cl byte ptr [eax]
00e7dd14 inc eax
00e7dd15 test cl cl
00e7dd17 jne 0xe7dd12
00e7dd19 sub eax edx
00e7dd1b cmp eax esi
00e7dd1d cmova esi eax
00e7dd20 mov ecx ebx
00e7dd22 call 0xe492e8
00e7dd27 test eax eax
00e7dd29 jne 0xe7dd03
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
