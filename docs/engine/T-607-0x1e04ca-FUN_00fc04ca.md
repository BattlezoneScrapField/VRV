# FUN_00fc04ca (0x1e04ca)

- Ticket: T-607
- RVA: `0x1e04ca` / VA: `0xfc04ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 176 bytes, decoded 176 bytes, 68 instructions
- Body SHA256: `a0b2e714db49946f6c7ed491d484d0890cfca91d5c99ce1e03dff07e96805d6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e04ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e04ca.txt`

<!-- procedure-contracts: 0x1e04ca -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x72e9b (FUN_00e52e9b), 0x74575 (memcpy), 0x27deb (FUN_00e07deb)
- Direct callers observed (1 total): 0x1daf0f (FUN_00fbaeb5)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:26, push:11, pop:6, call:4, add:3, lea:3, cmp:2, movsd:2, je:2, movzx:2, sub:2, movsw:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 5
- Image immediates referenced: 0xfc0514, 0xe52ea4, 0xfc0544, 0xe52e9b, 0xe54575, 0xe07deb, 0xfc0552

## Supported behavioral claims
A 68-instruction body over 176 retained bytes with 1 observed direct caller. Mnemonic profile: mov:26, push:11, pop:6, call:4, add:3, lea:3, cmp:2, movsd:2, je:2, movzx:2, sub:2, movsw:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x72e9b (FUN_00e52e9b), 0x74575 (memcpy), 0x27deb (FUN_00e07deb). Direct callers (sample): 0x1daf0f (FUN_00fbaeb5). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1e04ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 68 instructions)
```asm
00fc04ca push ebp
00fc04cb mov ebp esp
00fc04cd push ebx
00fc04ce push esi
00fc04cf mov esi dword ptr [ebp + 8]
00fc04d2 mov ebx ecx
00fc04d4 push edi
00fc04d5 mov edi ebx
00fc04d7 cmp dword ptr [ebx + 0x10] 0
00fc04db movsd dword ptr es:[edi] dword ptr [esi]
00fc04dc movsd dword ptr es:[edi] dword ptr [esi]
00fc04dd movsw word ptr es:[edi] word ptr [esi]
00fc04df mov esi dword ptr [ebp + 8]
00fc04e2 mov eax dword ptr [esi + 0xc]
00fc04e5 mov dword ptr [ebx + 0xc] eax
00fc04e8 mov al byte ptr [esi + 0x18]
00fc04eb mov byte ptr [ebx + 0x18] al
00fc04ee mov al byte ptr [esi + 0x19]
00fc04f1 mov byte ptr [ebx + 0x19] al
00fc04f4 mov al byte ptr [esi + 0x1a]
00fc04f7 mov byte ptr [ebx + 0x1a] al
00fc04fa mov al byte ptr [esi + 0x1b]
00fc04fd mov byte ptr [ebx + 0x1b] al
00fc0500 je 0xfc0514
00fc0502 push dword ptr [ebx + 0x10]
00fc0505 call 0xe52ea4
00fc050a and dword ptr [ebx + 0x10] 0
00fc050e xor eax eax
00fc0510 pop ecx
00fc0511 mov dword ptr [ebx + 0x14] eax
00fc0514 cmp dword ptr [esi + 0x10] 0
00fc0518 je 0xfc0544
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
