# FUN_00f55bab (0x175bab)

- Ticket: T-326
- RVA: `0x175bab` / VA: `0xf55bab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 175 bytes, decoded 175 bytes, 39 instructions
- Body SHA256: `211be3e79b36e24cca604e24224812a4f271c69f04a0cf3c9d3e2c885e2b638a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x175bab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x175bab.txt`

<!-- procedure-contracts: 0x175bab -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x14d33a (FUN_00f2d33a), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x175cbe (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x112294b, 0xe539f5, 0xf2d33a, 0x11a38a8, 0xf55c34, 0x11a385c, 0x11a3888, 0x11879b4

## Supported behavioral claims
This body a 39-instruction body over 175 retained bytes with 1 observed direct callers. Mnemonic profile: mov:18, push:8, call:5, add:2, and:1, cmp:1, jae:1, pop:1. Branch census: {"calls_direct": 5, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x14d33a (FUN_00f2d33a), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x739be (__EH_epilog3). Direct callers (sample): 0x175cbe (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x175bab; no runtime behavior is claimed.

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
00f55bab push 4
00f55bad mov eax 0x112294b
00f55bb2 call 0xe539f5
00f55bb7 mov esi ecx
00f55bb9 mov dword ptr [ebp - 0x10] esi
00f55bbc push dword ptr [ebp + 8]
00f55bbf call 0xf2d33a
00f55bc4 and dword ptr [ebp - 4] 0
00f55bc8 mov ecx 0x920
00f55bcd mov eax dword ptr [0x12a23b0]
00f55bd2 mov dword ptr [esi] 0x11a38a8
00f55bd8 cmp eax ecx
00f55bda jae 0xf55c34
00f55bdc push eax
00f55bdd mov edi 0x11a385c
00f55be2 mov dword ptr [0xb642060] 0x11a3888
00f55bec mov dword ptr [0xb642058] edi
00f55bf2 mov dword ptr [0xb64205c] 0x1b
00f55bfc mov dword ptr [0xb642064] 1
00f55c06 mov byte ptr [0xb642069] 1
00f55c0d mov eax dword ptr [esi + 0x478]
00f55c13 push ecx
00f55c14 add eax 0x28
00f55c17 push eax
00f55c18 push 0x11879b4
00f55c1d push 0xb642054
00f55c22 call 0x110d6a8
00f55c27 add esp 0x14
00f55c2a mov ecx edi
00f55c2c push 0x1c
00f55c2e pop edx
00f55c2f call 0x110d53a
```

## Acceptance
The per-RVA result in [acceptance-t326.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t326.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-326` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
