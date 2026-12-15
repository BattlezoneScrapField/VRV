# FUN_00f8abca (0x1aabca)

- Ticket: T-416
- RVA: `0x1aabca` / VA: `0xf8abca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 18 instructions
- Body SHA256: `5053259984e551d15d19be2527c7269b80b87dd953877f2357653bd80f601e20`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-416-0x1aabca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aabca.txt`

<!-- procedure-contracts: 0x1aabca -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (2 total): 0x21b44c (FUN_00ffb419), 0x21b4ad (FUN_00ffb499)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, push:4, lea:1, call:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d

## Supported behavioral claims
This body a 18-instruction body over 59 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:4, lea:1, call:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): 0x21b44c (FUN_00ffb419), 0x21b4ad (FUN_00ffb499). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aabca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00f8abca push esi
00f8abcb mov esi ecx
00f8abcd push 0x54
00f8abcf push 0
00f8abd1 lea eax [esi + 4]
00f8abd4 push eax
00f8abd5 call 0xe5458d
00f8abda mov dword ptr [esi] 0x58
00f8abe0 add esp 0xc
00f8abe3 mov eax dword ptr [0x13dc264]
00f8abe8 mov dword ptr [esi + 4] eax
00f8abeb mov eax dword ptr [0x13dc268]
00f8abf0 mov dword ptr [esi + 8] eax
00f8abf3 mov eax esi
00f8abf5 mov dword ptr [esi + 0x20] 0x104
00f8abfc mov dword ptr [esi + 0x28] 0x200
00f8ac03 pop esi
00f8ac04 ret
```

## Acceptance
The per-RVA result in [acceptance-t416.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t416.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-416` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
