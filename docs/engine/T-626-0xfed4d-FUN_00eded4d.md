# FUN_00eded4d (0xfed4d)

- Ticket: T-626
- RVA: `0xfed4d` / VA: `0xeded4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 15 instructions
- Body SHA256: `41bd494293a13b43c14e845309a718f2e1b26cfd2053b64815e87afcd2528f33`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-626-0xfed4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfed4d.txt`

<!-- procedure-contracts: 0xfed4d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0xfea48 (FUN_00edea38), 0x101223 (unnamed)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, test:2, jns:1, xor:1, jmp:1, push:1, pop:1, cmp:1, cmovg:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xeded55, 0xeded5d, 0xeded70

## Supported behavioral claims
A 15-instruction body over 42 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, test:2, jns:1, xor:1, jmp:1, push:1, pop:1, cmp:1, cmovg:1, jne:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfea48 (FUN_00edea38), 0x101223 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfed4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00eded4d test ecx ecx
00eded4f jns 0xeded55
00eded51 xor ecx ecx
00eded53 jmp 0xeded5d
00eded55 push 2
00eded57 pop eax
00eded58 cmp ecx eax
00eded5a cmovg ecx eax
00eded5d mov eax dword ptr [0x12a2ec0]
00eded62 test dl dl
00eded64 jne 0xeded70
00eded66 mov byte ptr [eax + 0xe] 1
00eded6a mov byte ptr [eax + 0xcb8] cl
00eded70 mov byte ptr [eax + 0x20b8] cl
00eded76 ret
```

## Acceptance
The per-RVA result in [acceptance-t626.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t626.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-626` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
