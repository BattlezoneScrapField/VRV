# FUN_00ded23b (0xd23b)

- Ticket: T-334
- RVA: `0xd23b` / VA: `0xded23b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `90a2269e4503896b57fd727aaea88da6f200c63400405197f8ce640a8cbb9f28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xd23b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd23b.txt`

<!-- procedure-contracts: 0xd23b -->

## Observed static contract
- Direct callees observed: 0xac949 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe8c949, 0xded269, 0xded25f, 0x110c88b, 0xded269, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xac949 (~ExternalContextBase), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd23b; no runtime behavior is claimed.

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
00ded23b push ebp
00ded23c mov ebp esp
00ded23e push esi
00ded23f mov esi ecx
00ded241 call 0xe8c949
00ded246 test byte ptr [ebp + 8] 1
00ded24a je 0xded269
00ded24c test byte ptr [ebp + 8] 4
00ded250 jne 0xded25f
00ded252 push esi
00ded253 mov ecx 0x1498110
00ded258 call 0x110c88b
00ded25d jmp 0xded269
00ded25f push 0x70
00ded261 push esi
00ded262 call 0xdeabb0
00ded267 pop ecx
00ded268 pop ecx
00ded269 mov eax esi
00ded26b pop esi
00ded26c pop ebp
00ded26d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
