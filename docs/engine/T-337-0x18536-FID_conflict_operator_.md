# FID_conflict:operator= (0x18536)

- Ticket: T-337
- RVA: `0x18536` / VA: `0xdf8536`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 25 instructions
- Body SHA256: `69ea74efbbf96125038f2c3e0ebaf9a0e17432d819951da8d7f0090f4734dc56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x18536.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18536.txt`

<!-- procedure-contracts: 0x18536 -->

## Observed static contract
- Direct callees observed: 0xb2b8 (FID_conflict:_Tidy_deallocate)
- Direct callers observed (3 total): 0x18224 (FUN_00df8219), 0x209f57 (FUN_00fe9e00), 0x21d642 (FUN_00ffd130)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:5, pop:5, cmp:1, je:1, call:1, rep movsd:1, and:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdf8566, 0xdeb2b8

## Supported behavioral claims
This body a 25-instruction body over 55 retained bytes with 3 observed direct callers. Mnemonic profile: mov:8, push:5, pop:5, cmp:1, je:1, call:1, rep movsd:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb2b8 (FID_conflict:_Tidy_deallocate). Direct callers (sample): 0x18224 (FUN_00df8219), 0x209f57 (FUN_00fe9e00), 0x21d642 (FUN_00ffd130). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18536; no runtime behavior is claimed.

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
00df8536 push ebp
00df8537 mov ebp esp
00df8539 push ebx
00df853a mov ebx ecx
00df853c cmp ebx dword ptr [ebp + 8]
00df853f je 0xdf8566
00df8541 push esi
00df8542 push edi
00df8543 call 0xdeb2b8
00df8548 mov eax dword ptr [ebp + 8]
00df854b mov edi ebx
00df854d push 6
00df854f pop ecx
00df8550 mov esi eax
00df8552 rep movsd dword ptr es:[edi] dword ptr [esi]
00df8554 and dword ptr [eax + 0x10] 0
00df8558 xor ecx ecx
00df855a pop edi
00df855b mov dword ptr [eax + 0x14] 7
00df8562 mov word ptr [eax] cx
00df8565 pop esi
00df8566 mov eax ebx
00df8568 pop ebx
00df8569 pop ebp
00df856a ret 4
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
