# Ally (0xd86d4)

- Ticket: T-605
- RVA: `0xd86d4` / VA: `0xeb86d4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 55 instructions
- Body SHA256: `c79f45f39db010ce720411ff7ff328efefff61e94f3ae70e94cda668a47a7c6d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd86d4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd86d4.txt`

<!-- procedure-contracts: 0xd86d4 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, test:5, pop:5, push:4, cmp:4, ja:4, xor:3, je:3, jmp:2, inc:2, shl:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb86f2, 0xeb86f4, 0xeb8718, 0xeb8718, 0xeb8716, 0xeb8724, 0xeb8743, 0xeb8743

## Supported behavioral claims
A 55-instruction body over 126 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, test:5, pop:5, push:4, cmp:4, ja:4, xor:3, je:3, jmp:2, inc:2, shl:2, jne:2. Branch census: {"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd86d4; no runtime behavior is claimed.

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
00eb86d4 push ebp
00eb86d5 mov ebp esp
00eb86d7 mov ecx dword ptr [ebp + 0xc]
00eb86da xor edx edx
00eb86dc push ebx
00eb86dd push esi
00eb86de push edi
00eb86df mov edi dword ptr [ebp + 8]
00eb86e2 mov bl dl
00eb86e4 cmp edi 0xf
00eb86e7 ja 0xeb86f2
00eb86e9 mov esi dword ptr [edi*4 + 0x126d940]
00eb86f0 jmp 0xeb86f4
00eb86f2 mov esi edx
00eb86f4 test esi esi
00eb86f6 je 0xeb8718
00eb86f8 mov eax dword ptr [esi + 0x14]
00eb86fb mov dword ptr [ebp + 0xc] eax
00eb86fe xor eax eax
00eb8700 inc eax
00eb8701 shl eax cl
00eb8703 test dword ptr [ebp + 0xc] eax
00eb8706 jne 0xeb8718
00eb8708 cmp ecx 0xf
00eb870b ja 0xeb8716
00eb870d mov eax dword ptr [ebp + 0xc]
00eb8710 bts eax ecx
00eb8713 mov dword ptr [esi + 0x14] eax
00eb8716 mov bl 1
00eb8718 cmp ecx 0xf
00eb871b ja 0xeb8724
00eb871d mov edx dword ptr [ecx*4 + 0x126d940]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
