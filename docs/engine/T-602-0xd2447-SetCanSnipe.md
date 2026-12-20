# SetCanSnipe (0xd2447)

- Ticket: T-602
- RVA: `0xd2447` / VA: `0xeb2447`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 28 instructions
- Body SHA256: `0a7a63b38862c6ae7b4281ece4b7bf2ba7622d33dbe08b7c9212b88a2b33f2e5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2447.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2447.txt`

<!-- procedure-contracts: 0xd2447 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, and:3, push:2, test:2, xor:2, pop:2, call:1, je:1, jns:1, movzx:1, shl:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb24a1, 0xeb2484, 0xeb24a1

## Supported behavioral claims
A 28-instruction body over 93 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, and:3, push:2, test:2, xor:2, pop:2, call:1, je:1, jns:1, movzx:1, shl:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2447; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eb2447 push ebp
00eb2448 mov ebp esp
00eb244a mov ecx dword ptr [ebp + 8]
00eb244d push esi
00eb244e mov esi dword ptr [ebp + 0xc]
00eb2451 call 0xdeb37d
00eb2456 mov edx eax
00eb2458 test edx edx
00eb245a je 0xeb24a1
00eb245c test esi esi
00eb245e jns 0xeb2484
00eb2460 mov ecx dword ptr [edx + 0x478]
00eb2466 movzx ecx byte ptr [ecx + 0x16da]
00eb246d shl ecx 0xf
00eb2470 xor ecx dword ptr [edx + 0x2e8]
00eb2476 and ecx 0x8000
00eb247c xor dword ptr [edx + 0x2e8] ecx
00eb2482 jmp 0xeb24a1
00eb2484 mov eax dword ptr [edx + 0x2e8]
00eb248a neg esi
00eb248c sbb esi esi
00eb248e and eax 0xffff7fff
00eb2493 and esi 0x8000
00eb2499 or esi eax
00eb249b mov dword ptr [edx + 0x2e8] esi
00eb24a1 pop esi
00eb24a2 pop ebp
00eb24a3 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
