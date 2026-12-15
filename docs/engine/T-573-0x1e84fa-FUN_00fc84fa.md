# FUN_00fc84fa (0x1e84fa)

- Ticket: T-573
- RVA: `0x1e84fa` / VA: `0xfc84fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 55 instructions
- Body SHA256: `4dffdbc907636405ec490d35349737cc9e113dc3420a284230259462bde082fc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-573-0x1e84fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e84fa.txt`

<!-- procedure-contracts: 0x1e84fa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1e188b (FUN_00fc0dfc), 0x1e81e5 (FUN_00fc7f07)
- Branch census: `{"jumps_conditional": 7, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: xor:7, cmp:7, test:6, setne:6, jmp:6, add:5, je:4, push:3, pop:3, mov:2, jne:2, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfc8557, 0xfc854b, 0xfc853f, 0xfc8533, 0xfc8529, 0xfc8570, 0xfc8570, 0xfc8570

## Supported behavioral claims
A 55-instruction body over 121 retained bytes with 2 observed direct callers. Mnemonic profile: xor:7, cmp:7, test:6, setne:6, jmp:6, add:5, je:4, push:3, pop:3, mov:2, jne:2, lea:1. Branch census: {"jumps_conditional": 7, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e188b (FUN_00fc0dfc), 0x1e81e5 (FUN_00fc7f07). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e84fa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00fc84fa push ebp
00fc84fb mov ebp esp
00fc84fd xor eax eax
00fc84ff push esi
00fc8500 mov esi dword ptr [ebp + 8]
00fc8503 cmp ecx 1
00fc8506 jne 0xfc8557
00fc8508 cmp edx ecx
00fc850a je 0xfc854b
00fc850c cmp edx 2
00fc850f je 0xfc853f
00fc8511 cmp edx 3
00fc8514 je 0xfc8533
00fc8516 lea eax [edx - 5]
00fc8519 cmp eax ecx
00fc851b ja 0xfc8529
00fc851d xor eax eax
00fc851f test esi esi
00fc8521 setne al
00fc8524 add eax 9
00fc8527 jmp 0xfc8570
00fc8529 xor eax eax
00fc852b test esi esi
00fc852d setne al
00fc8530 inc eax
00fc8531 jmp 0xfc8570
00fc8533 xor eax eax
00fc8535 test esi esi
00fc8537 setne al
00fc853a add eax 7
00fc853d jmp 0xfc8570
00fc853f xor eax eax
```

## Acceptance
The per-RVA result in [acceptance-t573.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t573.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-573` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
