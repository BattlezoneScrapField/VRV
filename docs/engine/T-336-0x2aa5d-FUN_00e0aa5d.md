# FUN_00e0aa5d (0x2aa5d)

- Ticket: T-336
- RVA: `0x2aa5d` / VA: `0xe0aa5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 151 bytes, decoded 151 bytes, 60 instructions
- Body SHA256: `10f1eae74ef4b00d2f64c551e2a62f76bcee6697434a98068f138b8b59548e9b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2aa5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aa5d.txt`

<!-- procedure-contracts: 0x2aa5d -->

## Observed static contract
- Direct callees observed: 0x2a76d (FUN_00e0a76d), 0x2a91d (FUN_00e0a91d)
- Direct callers observed (1 total): 0x2bd1e (FUN_00e0bc68)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:9, pop:7, and:3, lea:3, movaps:2, or:2, inc:2, xorps:2, call:2, add:1, sub:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 10
- Image immediates referenced: 0xe0aab3, 0xe0aaa5, 0xe0aaeb, 0xe0aac7, 0x11ff170, 0xe0a76d, 0xe0a91d

## Supported behavioral claims
This body a 60-instruction body over 151 retained bytes with 1 observed direct callers. Mnemonic profile: mov:18, push:9, pop:7, and:3, lea:3, movaps:2, or:2, inc:2. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2a76d (FUN_00e0a76d), 0x2a91d (FUN_00e0a91d). Direct callers (sample): 0x2bd1e (FUN_00e0bc68). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x2aa5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00e0aa5d push ebx
00e0aa5e mov ebx esp
00e0aa60 push ecx
00e0aa61 push ecx
00e0aa62 and esp 0xfffffff8
00e0aa65 add esp 4
00e0aa68 push ebp
00e0aa69 mov ebp dword ptr [ebx + 4]
00e0aa6c mov dword ptr [esp + 4] ebp
00e0aa70 mov ebp esp
00e0aa72 sub esp 0x10
00e0aa75 push esi
00e0aa76 movaps xmm1 xmm2
00e0aa79 mov dword ptr [ebp - 4] edx
00e0aa7c push edi
00e0aa7d movsd qword ptr [ebp - 0x10] xmm1
00e0aa82 mov edi ecx
00e0aa84 mov ecx dword ptr [ebp - 0xc]
00e0aa87 mov eax ecx
00e0aa89 mov esi dword ptr [ebp - 0x10]
00e0aa8c and eax 0x7fffffff
00e0aa91 or esi eax
00e0aa93 jne 0xe0aab3
00e0aa95 and ecx 0x80000000
00e0aa9b xor eax eax
00e0aa9d or eax ecx
00e0aa9f je 0xe0aaa5
00e0aaa1 mov byte ptr [edi] 0x2d
00e0aaa4 inc edi
00e0aaa5 mov word ptr [edi] 0x2e30
00e0aaaa lea eax [edi + 3]
00e0aaad mov byte ptr [edi + 2] 0x30
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
