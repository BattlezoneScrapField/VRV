# FUN_00ebdb6f (0xddb6f)

- Ticket: T-308
- RVA: `0xddb6f` / VA: `0xebdb6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 26 instructions
- Body SHA256: `f2279ee5ee28731069fc6b434ab5197e0237f75d20f3f8b5c8816b01d3173a1e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xddb6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xddb6f.txt`

<!-- procedure-contracts: 0xddb6f -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xde93f (FUN_00ebe93f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:7, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xebdbac, 0xe5458d, 0xebe93f, 0x118e5a8, 0xebdbae

## Supported behavioral claims
This body a 26-instruction body over 68 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, push:7, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xde93f (FUN_00ebe93f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xddb6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ebdb6f push ebp
00ebdb70 mov ebp esp
00ebdb72 push ecx
00ebdb73 push esi
00ebdb74 push 0x54
00ebdb76 mov ecx 0x14b3860
00ebdb7b call 0x110c613
00ebdb80 mov esi eax
00ebdb82 mov dword ptr [ebp - 4] esi
00ebdb85 test esi esi
00ebdb87 je 0xebdbac
00ebdb89 push 0x54
00ebdb8b push 0
00ebdb8d push esi
00ebdb8e call 0xe5458d
00ebdb93 add esp 0xc
00ebdb96 mov ecx esi
00ebdb98 call 0xebe93f
00ebdb9d mov dword ptr [esi] 0x118e5a8
00ebdba3 mov dword ptr [esi + 0x3c] 0x41200000
00ebdbaa jmp 0xebdbae
00ebdbac xor esi esi
00ebdbae mov eax esi
00ebdbb0 pop esi
00ebdbb1 leave
00ebdbb2 ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
