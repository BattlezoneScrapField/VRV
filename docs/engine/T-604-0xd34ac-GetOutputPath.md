# GetOutputPath (0xd34ac)

- Ticket: T-604
- RVA: `0xd34ac` / VA: `0xeb34ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 26 instructions
- Body SHA256: `7507b330c3ee714860642b273ed9462945f8fc9dcbeba899bd20866628bcb173`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd34ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd34ac.txt`

<!-- procedure-contracts: 0xd34ac -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:3, call:2, cmp:2, inc:1, je:1, jb:1, add:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x113394c, 0xeb34df, 0xeb34df, 0x1133948, 0xeb34e3

## Supported behavioral claims
A 26-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, pop:3, call:2, cmp:2, inc:1, je:1, jb:1, add:1, jmp:1, xor:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd34ac; no runtime behavior is claimed.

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
00eb34ac push ebp
00eb34ad mov ebp esp
00eb34af push esi
00eb34b0 mov esi 0x12619a0
00eb34b5 push esi
00eb34b6 call dword ptr [0x113394c]
00eb34bc pop ecx
00eb34bd mov ecx dword ptr [ebp + 8]
00eb34c0 inc eax
00eb34c1 cmp dword ptr [ebp + 0xc] 0
00eb34c5 je 0xeb34df
00eb34c7 mov edx dword ptr [ecx]
00eb34c9 cmp edx eax
00eb34cb jb 0xeb34df
00eb34cd push esi
00eb34ce push edx
00eb34cf push dword ptr [ebp + 0xc]
00eb34d2 call dword ptr [0x1133948]
00eb34d8 add esp 0xc
00eb34db mov al 1
00eb34dd jmp 0xeb34e3
00eb34df mov dword ptr [ecx] eax
00eb34e1 xor al al
00eb34e3 pop esi
00eb34e4 pop ebp
00eb34e5 ret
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
