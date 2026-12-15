# FUN_00fad72a (0x1cd72a)

- Ticket: T-331
- RVA: `0x1cd72a` / VA: `0xfad72a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 25 instructions
- Body SHA256: `29d61afd25ee12b982232d383530d2ad1ed71f72cb910a7cc11d58342b0be23f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cd72a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cd72a.txt`

<!-- procedure-contracts: 0x1cd72a -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2), 0x217b9b (FUN_00ff7b9b)
- Direct callers observed (1 total): 0x1cd027 (FUN_00face1e)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:7, push:6, call:4, pop:4, ret:2, test:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11afa54, 0x1106e78, 0xfad762, 0x11006c3, 0x11007a2, 0x11afa70, 0xff7b9b

## Supported behavioral claims
This body a 25-instruction body over 72 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:6, call:4, pop:4, ret:2, test:1, je:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2), 0x217b9b (FUN_00ff7b9b). Direct callers (sample): 0x1cd027 (FUN_00face1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cd72a; no runtime behavior is claimed.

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
00fad72a push esi
00fad72b push 0
00fad72d push 0x11afa54
00fad732 call 0x1106e78
00fad737 mov esi eax
00fad739 test esi esi
00fad73b je 0xfad762
00fad73d mov ecx esi
00fad73f call 0x11006c3
00fad744 push 0
00fad746 mov ecx esi
00fad748 call 0x11007a2
00fad74d mov eax dword ptr [0x12a8e18]
00fad752 mov dword ptr [0xb673b20] esi
00fad758 mov eax dword ptr [eax + 0x78]
00fad75b mov dword ptr [0xb673b24] eax
00fad760 pop esi
00fad761 ret
00fad762 push 0x11afa70
00fad767 push 1
00fad769 call 0xff7b9b
00fad76e pop ecx
00fad76f pop ecx
00fad770 pop esi
00fad771 ret
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
