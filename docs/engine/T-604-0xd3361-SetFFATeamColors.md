# SetFFATeamColors (0xd3361)

- Ticket: T-604
- RVA: `0xd3361` / VA: `0xeb3361`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 63 bytes, decoded 63 bytes, 25 instructions
- Body SHA256: `2bc136ef2815fd801f8eac69e3acabeecb7fa064ef9277b065a0dd156531a197`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3361.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3361.txt`

<!-- procedure-contracts: 0xd3361 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:4, pop:4, sub:3, je:2, jmp:2, jne:1, rep movsd:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb338d, 0xeb3386, 0xeb339c, 0xeb3392, 0x1247a90, 0xeb3392, 0x1247a50

## Supported behavioral claims
A 25-instruction body over 63 retained bytes with 0 observed direct callers. Mnemonic profile: mov:7, push:4, pop:4, sub:3, je:2, jmp:2, jne:1, rep movsd:1, ret:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3361; no runtime behavior is claimed.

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
00eb3361 push ebp
00eb3362 mov ebp esp
00eb3364 mov eax dword ptr [ebp + 8]
00eb3367 mov byte ptr [0x188fe1e] 1
00eb336e push esi
00eb336f push edi
00eb3370 sub eax 0
00eb3373 je 0xeb338d
00eb3375 sub eax 1
00eb3378 je 0xeb3386
00eb337a sub eax 1
00eb337d jne 0xeb339c
00eb337f mov esi 0x14b82a0
00eb3384 jmp 0xeb3392
00eb3386 mov esi 0x1247a90
00eb338b jmp 0xeb3392
00eb338d mov esi 0x1247a50
00eb3392 push 0x10
00eb3394 pop ecx
00eb3395 mov edi 0x16ae4e0
00eb339a rep movsd dword ptr es:[edi] dword ptr [esi]
00eb339c pop edi
00eb339d pop esi
00eb339e pop ebp
00eb339f ret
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
