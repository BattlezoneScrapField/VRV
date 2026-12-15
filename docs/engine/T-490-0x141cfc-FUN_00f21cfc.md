# FUN_00f21cfc (0x141cfc)

- Ticket: T-490
- RVA: `0x141cfc` / VA: `0xf21cfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 10 instructions
- Body SHA256: `567516ea49a4d7363afe1be891aa08cdfe27d94acdd3b28c8dcb246316487570`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-490-0x141cfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x141cfc.txt`

<!-- procedure-contracts: 0x141cfc -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (24 total): 0xb159a (FUN_00e913ad), 0xb1955 (FUN_00e9188c), 0xb2554 (FUN_00e92337), 0xb290f (FUN_00e92846), 0xb6311 (FUN_00e962e3), 0xb697e (FUN_00e9692f), 0xb6d67 (FUN_00e96d39), 0xb7962 (FUN_00e97774)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, je:2, test:1, cmp:1, xor:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf21d0f, 0xf21d0f, 0xf21d11

## Supported behavioral claims
A 10-instruction body over 28 retained bytes with 24 observed direct callers. Mnemonic profile: mov:3, je:2, test:1, cmp:1, xor:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb159a (FUN_00e913ad), 0xb1955 (FUN_00e9188c), 0xb2554 (FUN_00e92337), 0xb290f (FUN_00e92846), 0xb6311 (FUN_00e962e3), 0xb697e (FUN_00e9692f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x141cfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00f21cfc mov eax dword ptr [ecx + 0x590]
00f21d02 test eax eax
00f21d04 je 0xf21d0f
00f21d06 cmp eax 3
00f21d09 je 0xf21d0f
00f21d0b xor al al
00f21d0d jmp 0xf21d11
00f21d0f mov al 1
00f21d11 mov byte ptr [ecx + 0x721] al
00f21d17 ret
```

## Acceptance
The per-RVA result in [acceptance-t490.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t490.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-490` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
