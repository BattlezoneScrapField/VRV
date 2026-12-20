# FUN_00fb8ae7 (0x1d8ae7)

- Ticket: T-607
- RVA: `0x1d8ae7` / VA: `0xfb8ae7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 136 bytes, decoded 136 bytes, 40 instructions
- Body SHA256: `bdceab965bff737ca577faaa2b59c513e13e55b40fc08556c28b7924d4657393`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d8ae7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8ae7.txt`

<!-- procedure-contracts: 0x1d8ae7 -->

## Observed static contract
- Direct callees observed: 0x1d8b6f (FUN_00fb8b6f), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1c2c36 (FUN_00fa2c36)
- Direct callers observed (2 total): 0x1dc82a (FUN_00fbc677), 0x1e20a8 (FUN_00fc1e27)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:8, pop:5, call:4, jne:2, lea:1, and:1, test:1, cmp:1, jmp:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xfb8b6f, 0xfb8b5c, 0xfb8b6a, 0x11b2070, 0x11b2000, 0x1185e58, 0x110d6a8, 0x110d53a

## Supported behavioral claims
A 40-instruction body over 136 retained bytes with 2 observed direct callers. Mnemonic profile: mov:14, push:8, pop:5, call:4, jne:2, lea:1, and:1, test:1, cmp:1, jmp:1, leave:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1d8b6f (FUN_00fb8b6f), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1c2c36 (FUN_00fa2c36). Direct callers (sample): 0x1dc82a (FUN_00fbc677), 0x1e20a8 (FUN_00fc1e27). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8ae7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fb8ae7 push ebp
00fb8ae8 mov ebp esp
00fb8aea push ecx
00fb8aeb push ecx
00fb8aec mov edx dword ptr [ebp + 0xc]
00fb8aef lea eax [ebp - 4]
00fb8af2 and dword ptr [ebp - 4] 0
00fb8af6 push esi
00fb8af7 mov esi dword ptr [ebp + 8]
00fb8afa mov ecx esi
00fb8afc push eax
00fb8afd call 0xfb8b6f
00fb8b02 pop ecx
00fb8b03 test al al
00fb8b05 jne 0xfb8b5c
00fb8b07 cmp byte ptr [esi + 3] 0x8a
00fb8b0b jne 0xfb8b6a
00fb8b0d push 0x11b2070
00fb8b12 mov esi 0x11b2000
00fb8b17 mov dword ptr [0xb642060] 0x1185e58
00fb8b21 push 0xb642054
00fb8b26 mov dword ptr [0xb642058] esi
00fb8b2c mov dword ptr [0xb64205c] 0xe5
00fb8b36 mov dword ptr [0xb642064] 1
00fb8b40 mov byte ptr [0xb642069] 1
00fb8b47 call 0x110d6a8
00fb8b4c pop ecx
00fb8b4d pop ecx
00fb8b4e mov edx 0xe6
00fb8b53 mov ecx esi
00fb8b55 call 0x110d53a
00fb8b5a jmp 0xfb8b6a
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
