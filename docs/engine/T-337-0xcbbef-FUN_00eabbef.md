# FUN_00eabbef (0xcbbef)

- Ticket: T-337
- RVA: `0xcbbef` / VA: `0xeabbef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 18 instructions
- Body SHA256: `d253bde400c84425273d8e2e9011f72c2bd7b5d2ddfc525f5cd1622c0e763ea5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcbbef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbbef.txt`

<!-- procedure-contracts: 0xcbbef -->

## Observed static contract
- Direct callees observed: 0xcbc1d (FUN_00eabc1d), 0xca403 (FUN_00eaa403)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:2, call:2, pop:2, cmp:1, jne:1, test:1, je:1, xor:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeabc0d, 0xeabc1d, 0xeabc11, 0xeabc18, 0xeaa403

## Supported behavioral claims
This body a 18-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:2, call:2, pop:2, cmp:1, jne:1, test:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcbc1d (FUN_00eabc1d), 0xca403 (FUN_00eaa403). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbbef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eabbef push ebp
00eabbf0 mov ebp esp
00eabbf2 cmp dword ptr [ebp + 8] 3
00eabbf6 push esi
00eabbf7 mov esi ecx
00eabbf9 jne 0xeabc0d
00eabbfb mov ecx dword ptr [esi + 0x34]
00eabbfe call 0xeabc1d
00eabc03 mov dword ptr [esi + 0x80] eax
00eabc09 test eax eax
00eabc0b je 0xeabc11
00eabc0d xor al al
00eabc0f jmp 0xeabc18
00eabc11 mov ecx esi
00eabc13 call 0xeaa403
00eabc18 pop esi
00eabc19 pop ebp
00eabc1a ret 4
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
