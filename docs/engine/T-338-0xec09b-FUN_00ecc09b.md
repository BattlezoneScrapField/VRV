# FUN_00ecc09b (0xec09b)

- Ticket: T-338
- RVA: `0xec09b` / VA: `0xecc09b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 17 instructions
- Body SHA256: `e2f5404effdbdfa75010c02510e186af6dcedbd9ad577af7ca996575e878cbbb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xec09b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xec09b.txt`

<!-- procedure-contracts: 0xec09b -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xec10e (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:3, call:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x11901b0

## Supported behavioral claims
This body a 17-instruction body over 54 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:3, call:1, and:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xec10e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xec09b; no runtime behavior is claimed.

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
00ecc09b push ebp
00ecc09c mov ebp esp
00ecc09e push ecx
00ecc09f push esi
00ecc0a0 mov esi ecx
00ecc0a2 mov dword ptr [ebp - 4] esi
00ecc0a5 call 0xec6ab8
00ecc0aa mov dword ptr [esi] 0x11901b0
00ecc0b0 mov byte ptr [esi + 0x158] 1
00ecc0b7 mov eax dword ptr [0x12a8e18]
00ecc0bc mov eax dword ptr [eax + 0x60]
00ecc0bf and dword ptr [esi + 0x160] 0
00ecc0c6 mov dword ptr [esi + 0x15c] eax
00ecc0cc mov eax esi
00ecc0ce pop esi
00ecc0cf leave
00ecc0d0 ret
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
