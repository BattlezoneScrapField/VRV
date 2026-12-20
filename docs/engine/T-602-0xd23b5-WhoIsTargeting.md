# WhoIsTargeting (0xd23b5)

- Ticket: T-602
- RVA: `0xd23b5` / VA: `0xeb23b5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 47 instructions
- Body SHA256: `77cb23f7323457650f6ca92308dd2b5d03b87587be32a18a5883f9ebf149cffa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd23b5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd23b5.txt`

<!-- procedure-contracts: 0xd23b5 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:8, cmp:4, pop:3, je:2, xor:2, jne:2, inc:2, test:1, jb:1, call:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb241f, 0xeb241f, 0xe5458d, 0xeb2418, 0xeb2409, 0xeb23f7, 0xeb2423

## Supported behavioral claims
A 47-instruction body over 114 retained bytes with 0 observed direct callers. Mnemonic profile: mov:17, push:8, cmp:4, pop:3, je:2, xor:2, jne:2, inc:2, test:1, jb:1, call:1, add:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd23b5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00eb23b5 push ebp
00eb23b6 mov ebp esp
00eb23b8 push ecx
00eb23b9 push ebx
00eb23ba mov ebx dword ptr [ebp + 0xc]
00eb23bd mov eax 0x1000
00eb23c2 push edi
00eb23c3 mov edi dword ptr [ebp + 8]
00eb23c6 mov dword ptr [ebp - 4] edi
00eb23c9 test ebx ebx
00eb23cb je 0xeb241f
00eb23cd cmp dword ptr [edi] eax
00eb23cf jb 0xeb241f
00eb23d1 push esi
00eb23d2 push 0x4000
00eb23d7 xor esi esi
00eb23d9 push esi
00eb23da push ebx
00eb23db call 0xe5458d
00eb23e0 mov edx dword ptr [0x126d8c4]
00eb23e6 add esp 0xc
00eb23e9 mov eax dword ptr [edx + 4]
00eb23ec mov ecx dword ptr [eax + 0xc]
00eb23ef cmp ecx dword ptr [edx + 0xc]
00eb23f2 je 0xeb2418
00eb23f4 mov edi dword ptr [ebp + 0x10]
00eb23f7 cmp dword ptr [ecx + 0x570] edi
00eb23fd jne 0xeb2409
00eb23ff mov ecx dword ptr [ecx + 0x2e0]
00eb2405 mov dword ptr [ebx + esi*4] ecx
00eb2408 inc esi
00eb2409 mov eax dword ptr [eax + 4]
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
