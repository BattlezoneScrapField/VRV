# FUN_00fad7ba (0x1cd7ba)

- Ticket: T-331
- RVA: `0x1cd7ba` / VA: `0xfad7ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 159 bytes, decoded 159 bytes, 58 instructions
- Body SHA256: `40f5146456f34895fc984c8257f41cc2eee7616529abcb3ea7d06112f0b84321`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1cd7ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cd7ba.txt`

<!-- procedure-contracts: 0x1cd7ba -->

## Observed static contract
- Direct callees observed: 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2)
- Direct callers observed (1 total): 0x1cd0dc (FUN_00face1e)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:10, cmp:4, je:4, test:4, call:4, jne:3, add:3, pop:3, xor:2, jmp:2, jl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfad853, 0xfad853, 0xfad800, 0xfad7fc, 0xfad800, 0xfad7e0, 0xfad805, 0xfad853

## Supported behavioral claims
This body a 58-instruction body over 159 retained bytes with 1 observed direct callers. Mnemonic profile: mov:15, push:10, cmp:4, je:4, test:4, call:4, jne:3, add:3. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 8, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x326e78 (FUN_01106e78), 0x3206c3 (FUN_011006c3), 0x3207a2 (FUN_011007a2). Direct callers (sample): 0x1cd0dc (FUN_00face1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cd7ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00fad7ba push ecx
00fad7bb mov eax dword ptr [edx + 0xa0]
00fad7c1 push esi
00fad7c2 mov esi ecx
00fad7c4 push edi
00fad7c5 cmp eax 0x9c4
00fad7ca je 0xfad853
00fad7d0 cmp eax 0x1f4
00fad7d5 jl 0xfad853
00fad7d7 mov edi 0xb6d8e28
00fad7dc mov eax esi
00fad7de mov ecx edi
00fad7e0 mov dl byte ptr [eax]
00fad7e2 cmp dl byte ptr [ecx]
00fad7e4 jne 0xfad800
00fad7e6 test dl dl
00fad7e8 je 0xfad7fc
00fad7ea mov dl byte ptr [eax + 1]
00fad7ed cmp dl byte ptr [ecx + 1]
00fad7f0 jne 0xfad800
00fad7f2 add eax 2
00fad7f5 add ecx 2
00fad7f8 test dl dl
00fad7fa jne 0xfad7e0
00fad7fc xor eax eax
00fad7fe jmp 0xfad805
00fad800 sbb eax eax
00fad802 or eax 1
00fad805 test eax eax
00fad807 je 0xfad853
00fad809 push -1
00fad80b push esi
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
