# BuildObject (0xd9f4d)

- Ticket: T-605
- RVA: `0xd9f4d` / VA: `0xeb9f4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 77 bytes, decoded 77 bytes, 31 instructions
- Body SHA256: `698b7f552c814530fd82d477e163425b2bea6d8c4c665e9fb14d4604de20047a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9f4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9f4d.txt`

<!-- procedure-contracts: 0xd9f4d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa30ea (FUN_00e830ea), 0xda8b0 (SetBestGroup)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, push:5, pop:5, call:4, je:4, test:3, xor:1, lea:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb9f95, 0xdeabb1, 0xe830ea, 0xeb9f95, 0xeb9f95, 0x123ce42, 0xeb9f95

## Supported behavioral claims
A 31-instruction body over 77 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:5, pop:5, call:4, je:4, test:3, xor:1, lea:1, cmp:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xa30ea (FUN_00e830ea), 0xda8b0 (SetBestGroup). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd9f4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00eb9f4d push ebp
00eb9f4e mov ebp esp
00eb9f50 mov ecx dword ptr [ebp + 0x10]
00eb9f53 push esi
00eb9f54 xor esi esi
00eb9f56 call 0xdeb37d
00eb9f5b test eax eax
00eb9f5d je 0xeb9f95
00eb9f5f mov ecx eax
00eb9f61 call 0xdeabb1
00eb9f66 mov edx dword ptr [ebp + 8]
00eb9f69 lea ecx [eax + 0x30]
00eb9f6c push ecx
00eb9f6d push dword ptr [ebp + 0xc]
00eb9f70 call 0xe830ea
00eb9f75 pop ecx
00eb9f76 pop ecx
00eb9f77 test eax eax
00eb9f79 je 0xeb9f95
00eb9f7b mov esi dword ptr [eax + 0x2e0]
00eb9f81 test esi esi
00eb9f83 je 0xeb9f95
00eb9f85 cmp byte ptr [0x123ce42] 0
00eb9f8c je 0xeb9f95
00eb9f8e push esi
00eb9f8f call 0xeba8b0
00eb9f94 pop ecx
00eb9f95 mov eax esi
00eb9f97 pop esi
00eb9f98 pop ebp
00eb9f99 ret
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
