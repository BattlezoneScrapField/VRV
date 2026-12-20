# IFace_ConsoleCmd (0xd477c)

- Ticket: T-604
- RVA: `0xd477c` / VA: `0xeb477c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 18 instructions
- Body SHA256: `b8986e9d3e7ec967941f6a5a459b2dd817e0f2e580bcfe4494daae2819108b36`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd477c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd477c.txt`

<!-- procedure-contracts: 0xd477c -->

## Observed static contract
- Direct callees observed: 0x33816b (FUN_0111816b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:3, pop:3, cmp:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xeb47aa, 0x111816b

## Supported behavioral claims
A 18-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:3, pop:3, cmp:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x33816b (FUN_0111816b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd477c; no runtime behavior is claimed.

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
00eb477c push ebp
00eb477d mov ebp esp
00eb477f cmp dword ptr [ebp + 8] 0
00eb4783 mov al byte ptr [ebp + 0xc]
00eb4786 push ebx
00eb4787 mov bl byte ptr [0x1494c94]
00eb478d mov bh byte ptr [0x1263510]
00eb4793 mov byte ptr [0x1494c94] al
00eb4798 mov byte ptr [0x1263510] 1
00eb479f je 0xeb47aa
00eb47a1 push dword ptr [ebp + 8]
00eb47a4 call 0x111816b
00eb47a9 pop ecx
00eb47aa mov byte ptr [0x1263510] bh
00eb47b0 mov byte ptr [0x1494c94] bl
00eb47b6 pop ebx
00eb47b7 pop ebp
00eb47b8 ret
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
