# FUN_010f8fbb (0x318fbb)

- Ticket: T-511
- RVA: `0x318fbb` / VA: `0x10f8fbb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 60 instructions
- Body SHA256: `74b0b416eec8c7797e0ba87e499321e3cd22a3457216efb10bec7a2ccc54d3ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-511-0x318fbb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x318fbb.txt`

<!-- procedure-contracts: 0x318fbb -->

## Observed static contract
- Direct callees observed: 0x5996d (FUN_00e3996d), 0x59765 (FUN_00e39765), 0x59719 (FUN_00e39719), 0x5996d (FUN_00e3996d), 0x59765 (FUN_00e39765), 0x59719 (FUN_00e39719)
- Direct callers observed (2 total): 0x319208 (FUN_010f91c1), 0x319241 (FUN_010f91c1)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:9, test:8, call:6, je:6, jne:4, pop:3, xor:2, cmp:2, jmp:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe3996d, 0x10f8fe0, 0x10f8fe0, 0x10f8fe2, 0x10f9006, 0x10f9046, 0xe39765, 0x10f9006

## Supported behavioral claims
A 60-instruction body over 145 retained bytes with 2 observed direct callers. Mnemonic profile: mov:17, push:9, test:8, call:6, je:6, jne:4, pop:3, xor:2, cmp:2, jmp:2, ret:1. Branch census: {"calls_direct": 6, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x5996d (FUN_00e3996d), 0x59765 (FUN_00e39765), 0x59719 (FUN_00e39719), 0x5996d (FUN_00e3996d), 0x59765 (FUN_00e39765), 0x59719 (FUN_00e39719). Direct callers (sample): 0x319208 (FUN_010f91c1), 0x319241 (FUN_010f91c1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x318fbb; no runtime behavior is claimed.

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
010f8fbb push ebx
010f8fbc push esi
010f8fbd push edi
010f8fbe mov edi edx
010f8fc0 mov esi ecx
010f8fc2 mov edx 0xb641870
010f8fc7 xor ebx ebx
010f8fc9 push esi
010f8fca mov ecx edx
010f8fcc mov byte ptr [edi] bl
010f8fce call 0xe3996d
010f8fd3 test eax eax
010f8fd5 je 0x10f8fe0
010f8fd7 cmp dword ptr [eax] esi
010f8fd9 jne 0x10f8fe0
010f8fdb mov eax dword ptr [eax + 4]
010f8fde jmp 0x10f8fe2
010f8fe0 mov eax ebx
010f8fe2 test eax eax
010f8fe4 je 0x10f9006
010f8fe6 test byte ptr [eax + 0x114] 1
010f8fed mov byte ptr [edi] 1
010f8ff0 jne 0x10f9046
010f8ff2 push esi
010f8ff3 mov ecx edx
010f8ff5 call 0xe39765
010f8ffa test eax eax
010f8ffc je 0x10f9006
010f8ffe push ecx
010f8fff mov ecx eax
010f9001 call 0xe39719
010f9006 mov edx 0xb641868
```

## Acceptance
The per-RVA result in [acceptance-t511.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t511.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-511` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
