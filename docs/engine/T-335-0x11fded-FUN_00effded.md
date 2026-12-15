# FUN_00effded (0x11fded)

- Ticket: T-335
- RVA: `0x11fded` / VA: `0xeffded`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 47 instructions
- Body SHA256: `e0ea6d6649d2555f183837265facfa87705502b13aec5d347933067de4bbdc56`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11fded.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11fded.txt`

<!-- procedure-contracts: 0x11fded -->

## Observed static contract
- Direct callees observed: 0x9f990 (IFace_GetString), 0x1882a (FUN_00df882a), 0x21cf5e (FUN_00ffcf5e), 0x2b3bf0 (FUN_01093bf0), 0x1a61b7 (FUN_00f861b7), 0x725d6 (FUN_00e525d6), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x120185 (unnamed)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:14, mov:8, call:8, lea:7, add:3, xor:2, sub:1, and:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x1198690, 0xe7f990, 0x11336f4, 0x1185ba4, 0xdf882a, 0xffcf5e, 0x1093bf0

## Supported behavioral claims
This body a 47-instruction body over 182 retained bytes with 1 observed direct callers. Mnemonic profile: push:14, mov:8, call:8, lea:7, add:3, xor:2, sub:1, and:1. Branch census: {"calls_direct": 7, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x9f990 (IFace_GetString), 0x1882a (FUN_00df882a), 0x21cf5e (FUN_00ffcf5e), 0x2b3bf0 (FUN_01093bf0), 0x1a61b7 (FUN_00f861b7), 0x725d6 (FUN_00e525d6). Direct callers (sample): 0x120185 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11fded; no runtime behavior is claimed.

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
00effded push ebp
00effdee mov ebp esp
00effdf0 sub esp 0x710
00effdf6 mov eax dword ptr [0x123c034]
00effdfb xor eax ebp
00effdfd mov dword ptr [ebp - 4] eax
00effe00 push 0xff
00effe05 lea eax [ebp - 0x108]
00effe0b push eax
00effe0c push 0x1198690
00effe11 call 0xe7f990
00effe16 add esp 0xc
00effe19 lea eax [ebp - 0x108]
00effe1f push -1
00effe21 push eax
00effe22 push 0x100
00effe27 lea eax [ebp - 0x308]
00effe2d push eax
00effe2e lea eax [ebp - 0x70c]
00effe34 push eax
00effe35 call dword ptr [0x11336f4]
00effe3b add esp 0x14
00effe3e lea eax [ebp - 0x308]
00effe44 push eax
00effe45 push 0x12629e0
00effe4a lea eax [ebp - 0x708]
00effe50 push 0x1185ba4
00effe55 push eax
00effe56 call 0xdf882a
00effe5b lea ecx [ebp - 0x708]
00effe61 call 0xffcf5e
00effe66 add esp 0xc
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
