# FUN_00dfdda7 (0x1dda7)

- Ticket: T-333
- RVA: `0x1dda7` / VA: `0xdfdda7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `87b28c97a0649216a4be08ea54b077d90f00bc23ce6ba07d11262e40558ae885`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1dda7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dda7.txt`

<!-- procedure-contracts: 0x1dda7 -->

## Observed static contract
- Direct callees observed: 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119d538, 0xf41387, 0xdfddcb, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dda7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00dfdda7 push ebp
00dfdda8 mov ebp esp
00dfddaa push esi
00dfddab mov esi ecx
00dfddad mov dword ptr [esi] 0x119d538
00dfddb3 call 0xf41387
00dfddb8 test byte ptr [ebp + 8] 1
00dfddbc je 0xdfddcb
00dfddbe push 0x4710
00dfddc3 push esi
00dfddc4 call 0xe52e8d
00dfddc9 pop ecx
00dfddca pop ecx
00dfddcb mov eax esi
00dfddcd pop esi
00dfddce pop ebp
00dfddcf ret 4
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
