# FUN_00f7bd7e (0x19bd7e)

- Ticket: T-606
- RVA: `0x19bd7e` / VA: `0xf7bd7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 487 bytes, decoded 487 bytes, 148 instructions
- Body SHA256: `e32d61c1f8b44bb7d1336cb23f32a7965b4e6e47b07a23f203e18583a889f3f9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x19bd7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19bd7e.txt`

<!-- procedure-contracts: 0x19bd7e -->

## Observed static contract
- Direct callees observed: 0x1a49b4 (FUN_00f849b4), 0x1aac7c (FUN_00f8ac7c), 0x15cb50 (FUN_00f3cb50), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c)
- Direct callers observed (1 total): 0x19fe34 (FUN_00f7fd01)
- Branch census: `{"calls_direct": 28, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:56, call:28, push:17, pop:10, cmp:6, lea:5, jmp:4, add:4, xor:3, je:3, test:2, jne:2
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x123c034, 0xf849b4, 0xf7bdb3, 0xf7bdb5, 0xf8ac7c, 0xf7be93, 0x123d72c, 0xf3cb50

## Supported behavioral claims
A 148-instruction body over 487 retained bytes with 1 observed direct caller. Mnemonic profile: mov:56, call:28, push:17, pop:10, cmp:6, lea:5, jmp:4, add:4, xor:3, je:3, test:2, jne:2. Branch census: {"calls_direct": 28, "jumps_conditional": 8, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x1a49b4 (FUN_00f849b4), 0x1aac7c (FUN_00f8ac7c), 0x15cb50 (FUN_00f3cb50), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c), 0x19f99c (FUN_00f7f99c). Direct callers (sample): 0x19fe34 (FUN_00f7fd01). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19bd7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 148 instructions)
```asm
00f7bd7e push ebp
00f7bd7f mov ebp esp
00f7bd81 sub esp 0x4c
00f7bd84 mov eax dword ptr [0x123c034]
00f7bd89 xor eax ebp
00f7bd8b mov dword ptr [ebp - 4] eax
00f7bd8e push ebx
00f7bd8f push esi
00f7bd90 push edi
00f7bd91 call 0xf849b4
00f7bd96 xor ebx ebx
00f7bd98 mov esi 0x1607770
00f7bd9d mov byte ptr [0x126e1d6] bl
00f7bda3 mov edi ebx
00f7bda5 cmp edi 0xa
00f7bda8 ja 0xf7bdb3
00f7bdaa mov eax dword ptr [edi*4 + 0x1607dcc]
00f7bdb1 jmp 0xf7bdb5
00f7bdb3 mov eax ebx
00f7bdb5 push edi
00f7bdb6 mov dword ptr [esi + 0x68] eax
00f7bdb9 call 0xf8ac7c
00f7bdbe mov edx eax
00f7bdc0 mov dword ptr [esi + 0x70] ebx
00f7bdc3 mov dword ptr [esi + 0x6c] edx
00f7bdc6 mov dword ptr [esi + 0x74] ebx
00f7bdc9 mov dword ptr [esi + 0x7c] ebx
00f7bdcc mov dword ptr [esi + 0x78] ebx
00f7bdcf cmp edx 0x37
00f7bdd2 jb 0xf7be93
00f7bdd8 mov ecx dword ptr [0x123d72c]
00f7bdde call 0xf3cb50
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
