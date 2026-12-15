# FUN_00effd5e (0x11fd5e)

- Ticket: T-335
- RVA: `0x11fd5e` / VA: `0xeffd5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 143 bytes, decoded 143 bytes, 39 instructions
- Body SHA256: `0fcd1e23791a8690544ca8e4047214b72155840993909d4960d9aa7de29fe4d1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11fd5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11fd5e.txt`

<!-- procedure-contracts: 0x11fd5e -->

## Observed static contract
- Direct callees observed: 0x9f990 (IFace_GetString), 0xaf2c (FUN_00deaf2c), 0x11d0e7 (FUN_00efd0e7), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:14, lea:7, call:6, mov:4, add:3, xor:2, sub:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x1198690, 0xe7f990, 0x11336f4, 0x1185ba4, 0xdeaf2c, 0x1133754, 0xefd0e7

## Supported behavioral claims
This body a 39-instruction body over 143 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, lea:7, call:6, mov:4, add:3, xor:2, sub:1, leave:1. Branch census: {"calls_direct": 4, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x9f990 (IFace_GetString), 0xaf2c (FUN_00deaf2c), 0x11d0e7 (FUN_00efd0e7), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11fd5e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00effd5e push ebp
00effd5f mov ebp esp
00effd61 sub esp 0x4a4
00effd67 mov eax dword ptr [0x123c034]
00effd6c xor eax ebp
00effd6e mov dword ptr [ebp - 8] eax
00effd71 push 0x80
00effd76 lea eax [ebp - 0x8c]
00effd7c push eax
00effd7d push 0x1198690
00effd82 call 0xe7f990
00effd87 add esp 0xc
00effd8a lea eax [ebp - 0x8c]
00effd90 push -1
00effd92 push eax
00effd93 push 0x104
00effd98 lea eax [ebp - 0x294]
00effd9e push eax
00effd9f lea eax [ebp - 0x4a0]
00effda5 push eax
00effda6 call dword ptr [0x11336f4]
00effdac add esp 0x14
00effdaf lea eax [ebp - 0x294]
00effdb5 push eax
00effdb6 push 0x12629e0
00effdbb lea eax [ebp - 0x49c]
00effdc1 push 0x1185ba4
00effdc6 push eax
00effdc7 call 0xdeaf2c
00effdcc lea eax [ebp - 0x49c]
00effdd2 push eax
00effdd3 call dword ptr [0x1133754]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
