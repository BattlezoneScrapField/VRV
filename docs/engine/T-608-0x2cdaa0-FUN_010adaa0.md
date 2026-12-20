# FUN_010adaa0 (0x2cdaa0)

- Ticket: T-608
- RVA: `0x2cdaa0` / VA: `0x10adaa0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 535 bytes, decoded 535 bytes, 133 instructions
- Body SHA256: `cb92b89bdee80728ec9c76662cae6b9e3c027096b38497677ca8f66c48c9cf99`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2cdaa0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2cdaa0.txt`

<!-- procedure-contracts: 0x2cdaa0 -->

## Observed static contract
- Direct callees observed: 0x2cd170 (FUN_010ad170), 0x32c613 (FUN_0110c613), 0x4dd30 (FUN_00e2dd30), 0x4dd30 (FUN_00e2dd30), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x72e9b (FUN_00e52e9b), 0x2cd270 (FUN_010ad270)
- Direct callers observed (14 total): 0xfa63a (FUN_00ed9f53), 0x105560 (FUN_00ee5205), 0x10913a (FUN_00ee8de2), 0x10d6f8 (FUN_00eed383), 0x1aec89 (FUN_00f8e9c7), 0x1af074 (FUN_00f8ecce), 0x1af36b (FUN_00f8f0b3), 0x1af62d (FUN_00f8f3ab)
- Branch census: `{"calls_direct": 11, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:56, push:20, call:11, add:8, jne:6, pop:5, sub:4, lea:4, test:4, xor:3, je:2, cmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 14
- Image immediates referenced: 0x112c44c, 0x123c034, 0x10adaed, 0x10adca3, 0x10ad170, 0x110c613, 0x10adb81, 0x1258a10

## Supported behavioral claims
A 133-instruction body over 535 retained bytes with 14 observed direct callers. Mnemonic profile: mov:56, push:20, call:11, add:8, jne:6, pop:5, sub:4, lea:4, test:4, xor:3, je:2, cmp:2. Branch census: {"calls_direct": 11, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2cd170 (FUN_010ad170), 0x32c613 (FUN_0110c613), 0x4dd30 (FUN_00e2dd30), 0x4dd30 (FUN_00e2dd30), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0xfa63a (FUN_00ed9f53), 0x105560 (FUN_00ee5205), 0x10913a (FUN_00ee8de2), 0x10d6f8 (FUN_00eed383), 0x1aec89 (FUN_00f8e9c7), 0x1af074 (FUN_00f8ecce). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2cdaa0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 133 instructions)
```asm
010adaa0 push ebx
010adaa1 mov ebx esp
010adaa3 sub esp 8
010adaa6 and esp 0xfffffff8
010adaa9 add esp 4
010adaac push ebp
010adaad mov ebp dword ptr [ebx + 4]
010adab0 mov dword ptr [esp + 4] ebp
010adab4 mov ebp esp
010adab6 push -1
010adab8 push 0x112c44c
010adabd mov eax dword ptr fs:[0]
010adac3 push eax
010adac4 push ebx
010adac5 sub esp 8
010adac8 push esi
010adac9 push edi
010adaca mov eax dword ptr [0x123c034]
010adacf xor eax ebp
010adad1 push eax
010adad2 lea eax [ebp - 0xc]
010adad5 mov dword ptr fs:[0] eax
010adadb mov eax dword ptr [0x13dc3a0]
010adae0 test eax eax
010adae2 je 0x10adaed
010adae4 cmp dword ptr [eax] 0
010adae7 jne 0x10adca3
010adaed mov ecx 0x13dc3a0
010adaf2 call 0x10ad170
010adaf7 push 0x20
010adaf9 mov ecx 0x67801c8
010adafe call 0x110c613
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
