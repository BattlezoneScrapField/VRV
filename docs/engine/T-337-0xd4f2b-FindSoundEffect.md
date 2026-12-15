# FindSoundEffect (0xd4f2b)

- Ticket: T-337
- RVA: `0xd4f2b` / VA: `0xeb4f2b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `c243417085336b6c6cb587d2f7cd8f5097b5353a0d9e0ff35363a292956e8a93`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd4f2b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4f2b.txt`

<!-- procedure-contracts: 0xd4f2b -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x1f0eb1 (FUN_00fd0eb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:2, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd81, 0xfd0eb1, 0xed39ef

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:2, jmp:1. Branch census: {"calls_direct": 2, "jumps_direct": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x1f0eb1 (FUN_00fd0eb1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4f2b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00eb4f2b push ebp
00eb4f2c mov ebp esp
00eb4f2e push esi
00eb4f2f push 0
00eb4f31 push dword ptr [ebp + 8]
00eb4f34 call 0x110dd81
00eb4f39 pop ecx
00eb4f3a pop ecx
00eb4f3b mov ecx dword ptr [ebp + 0xc]
00eb4f3e mov esi eax
00eb4f40 call 0xfd0eb1
00eb4f45 mov ecx esi
00eb4f47 mov edx eax
00eb4f49 pop esi
00eb4f4a pop ebp
00eb4f4b jmp 0xed39ef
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
