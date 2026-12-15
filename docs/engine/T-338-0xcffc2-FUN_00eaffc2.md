# FUN_00eaffc2 (0xcffc2)

- Ticket: T-338
- RVA: `0xcffc2` / VA: `0xeaffc2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 25 instructions
- Body SHA256: `9b78729b23362c620bd9362f0bceb3fc09f35186adf730eb310c17c07e877fa4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xcffc2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcffc2.txt`

<!-- procedure-contracts: 0xcffc2 -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xeafff8, 0xe5458d, 0xec0c2a, 0x118c25c, 0xeafffa

## Supported behavioral claims
This body a 25-instruction body over 61 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:7, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcffc2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00eaffc2 push ebp
00eaffc3 mov ebp esp
00eaffc5 push ecx
00eaffc6 push esi
00eaffc7 push 0x60
00eaffc9 mov ecx 0x14b3170
00eaffce call 0x110c613
00eaffd3 mov esi eax
00eaffd5 mov dword ptr [ebp - 4] esi
00eaffd8 test esi esi
00eaffda je 0xeafff8
00eaffdc push 0x60
00eaffde push 0
00eaffe0 push esi
00eaffe1 call 0xe5458d
00eaffe6 add esp 0xc
00eaffe9 mov ecx esi
00eaffeb call 0xec0c2a
00eafff0 mov dword ptr [esi] 0x118c25c
00eafff6 jmp 0xeafffa
00eafff8 xor esi esi
00eafffa mov eax esi
00eafffc pop esi
00eafffd leave
00eafffe ret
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
