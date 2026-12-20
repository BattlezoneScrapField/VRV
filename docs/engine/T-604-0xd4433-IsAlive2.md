# IsAlive2 (0xd4433)

- Ticket: T-604
- RVA: `0xd4433` / VA: `0xeb4433`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 20 instructions
- Body SHA256: `618bc01a8547bb3ceb676ad7c87c29c9f5a194c8bc63bbf3017e668ba925401a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4433.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4433.txt`

<!-- procedure-contracts: 0xd4433 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: mov:4, je:3, test:2, cmp:2, pop:2, ret:2, push:1, call:1, dec:1, ja:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb445f, 0xdeb37d, 0xeb445f, 0xeb445b, 0xeb445f

## Supported behavioral claims
A 20-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, je:3, test:2, cmp:2, pop:2, ret:2, push:1, call:1, dec:1, ja:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4433; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00eb4433 push ebp
00eb4434 mov ebp esp
00eb4436 mov ecx dword ptr [ebp + 8]
00eb4439 test ecx ecx
00eb443b je 0xeb445f
00eb443d call 0xdeb37d
00eb4442 test eax eax
00eb4444 je 0xeb445f
00eb4446 mov ecx dword ptr [eax + 0x2ec]
00eb444c dec ecx
00eb444d cmp ecx 1
00eb4450 ja 0xeb445b
00eb4452 cmp dword ptr [eax + 0x47c] 0
00eb4459 je 0xeb445f
00eb445b mov al 1
00eb445d pop ebp
00eb445e ret
00eb445f xor al al
00eb4461 pop ebp
00eb4462 ret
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
