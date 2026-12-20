# IsFollowing (0xd3eec)

- Ticket: T-604
- RVA: `0xd3eec` / VA: `0xeb3eec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 16 instructions
- Body SHA256: `24b341d3a301107faf8083637494d1ea58c5431d040c7bf10fbb92c7b7594913`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3eec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3eec.txt`

<!-- procedure-contracts: 0xd3eec -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:3, jne:2, pop:2, ret:2, cmp:2, push:1, call:1, test:1, xor:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb3eff, 0xeb3f11, 0xeb3efb

## Supported behavioral claims
A 16-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, jne:2, pop:2, ret:2, cmp:2, push:1, call:1, test:1, xor:1, je:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3eec; no runtime behavior is claimed.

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
00eb3eec push ebp
00eb3eed mov ebp esp
00eb3eef mov ecx dword ptr [ebp + 8]
00eb3ef2 call 0xdeb37d
00eb3ef7 test eax eax
00eb3ef9 jne 0xeb3eff
00eb3efb xor al al
00eb3efd pop ebp
00eb3efe ret
00eb3eff cmp dword ptr [eax + 0x440] 5
00eb3f06 je 0xeb3f11
00eb3f08 cmp dword ptr [eax + 0x458] 5
00eb3f0f jne 0xeb3efb
00eb3f11 mov al 1
00eb3f13 pop ebp
00eb3f14 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
