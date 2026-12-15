# GetTeamStratColor (0xd3176)

- Ticket: T-469
- RVA: `0xd3176` / VA: `0xeb3176`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 143 bytes, decoded 143 bytes, 45 instructions
- Body SHA256: `00c57542d8a2a0ed3375e4468cb0838e8b7b3678919b6eabb9051f8acb5538cb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-469-0xd3176.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3176.txt`

<!-- procedure-contracts: 0xd3176 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, movzx:9, push:4, pop:4, sub:3, je:2, jmp:2, xor:1, cmp:1, ja:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb3200, 0xeb31e2, 0xeb31c4, 0xeb3200, 0xeb31fe, 0x1247a4a, 0x1247a49, 0x1247a48

## Supported behavioral claims
A 45-instruction body over 143 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, movzx:9, push:4, pop:4, sub:3, je:2, jmp:2, xor:1, cmp:1, ja:1, jne:1, ret:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3176; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00eb3176 push ebp
00eb3177 mov ebp esp
00eb3179 mov edx dword ptr [ebp + 0x10]
00eb317c mov ecx dword ptr [ebp + 0xc]
00eb317f push ebx
00eb3180 push esi
00eb3181 mov esi dword ptr [ebp + 0x14]
00eb3184 xor ebx ebx
00eb3186 mov dword ptr [edx] ebx
00eb3188 push edi
00eb3189 mov edi dword ptr [ebp + 0x18]
00eb318c mov dword ptr [esi] ebx
00eb318e mov dword ptr [edi] ebx
00eb3190 cmp ecx 1
00eb3193 ja 0xeb3200
00eb3195 mov eax dword ptr [ebp + 8]
00eb3198 sub eax ebx
00eb319a je 0xeb31e2
00eb319c sub eax 1
00eb319f je 0xeb31c4
00eb31a1 sub eax 1
00eb31a4 jne 0xeb3200
00eb31a6 movzx eax byte ptr [ecx*4 + 0x14b8296]
00eb31ae mov dword ptr [edx] eax
00eb31b0 movzx eax byte ptr [ecx*4 + 0x14b8295]
00eb31b8 mov dword ptr [esi] eax
00eb31ba movzx eax byte ptr [ecx*4 + 0x14b8294]
00eb31c2 jmp 0xeb31fe
00eb31c4 movzx eax byte ptr [ecx*4 + 0x1247a4a]
00eb31cc mov dword ptr [edx] eax
00eb31ce movzx eax byte ptr [ecx*4 + 0x1247a49]
00eb31d6 mov dword ptr [esi] eax
```

## Acceptance
The per-RVA result in [acceptance-t469.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t469.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-469` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
