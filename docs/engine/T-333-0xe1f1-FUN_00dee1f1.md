# FUN_00dee1f1 (0xe1f1)

- Ticket: T-333
- RVA: `0xe1f1` / VA: `0xdee1f1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 56 bytes, decoded 56 bytes, 22 instructions
- Body SHA256: `af3b54505dd59682ae31f390497a24a8a3033ee8dbc13f235823120bfc1a3fb7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xe1f1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe1f1.txt`

<!-- procedure-contracts: 0xe1f1 -->

## Observed static contract
- Direct callees observed: 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8163f, 0xdee222, 0xdee215, 0x110c88b, 0xdee222, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 56 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xa163f (FUN_00e8163f), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe1f1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00dee1f1 push ebp
00dee1f2 mov ebp esp
00dee1f4 push esi
00dee1f5 mov esi ecx
00dee1f7 call 0xe8163f
00dee1fc test byte ptr [ebp + 8] 1
00dee200 je 0xdee222
00dee202 test byte ptr [ebp + 8] 4
00dee206 jne 0xdee215
00dee208 push esi
00dee209 mov ecx 0x149f568
00dee20e call 0x110c88b
00dee213 jmp 0xdee222
00dee215 push 0x1a4
00dee21a push esi
00dee21b call 0xdeabb0
00dee220 pop ecx
00dee221 pop ecx
00dee222 mov eax esi
00dee224 pop esi
00dee225 pop ebp
00dee226 ret 4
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
