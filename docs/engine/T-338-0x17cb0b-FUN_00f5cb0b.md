# FUN_00f5cb0b (0x17cb0b)

- Ticket: T-338
- RVA: `0x17cb0b` / VA: `0xf5cb0b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 17 instructions
- Body SHA256: `17c2765ae5370665044a290658950798afc5e3586113b8ce06cf48e26f4b4487`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x17cb0b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17cb0b.txt`

<!-- procedure-contracts: 0x17cb0b -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x175976 (FUN_00f55976)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110dd5e, 0xf55976

## Supported behavioral claims
This body a 17-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, pop:4, mov:3, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x175976 (FUN_00f55976). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17cb0b; no runtime behavior is claimed.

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
00f5cb0b push ebp
00f5cb0c mov ebp esp
00f5cb0e push esi
00f5cb0f push dword ptr [ebp + 8]
00f5cb12 mov esi ecx
00f5cb14 push 0xc
00f5cb16 pop edx
00f5cb17 lea ecx [esi + 0x27d0]
00f5cb1d call 0x110dd5e
00f5cb22 pop ecx
00f5cb23 push dword ptr [ebp + 0xc]
00f5cb26 mov ecx esi
00f5cb28 push eax
00f5cb29 call 0xf55976
00f5cb2e pop esi
00f5cb2f pop ebp
00f5cb30 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
