# FUN_010f9efb (0x319efb)

- Ticket: T-272
- RVA: `0x319efb` / VA: `0x10f9efb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 748 bytes, decoded 748 bytes, 204 instructions
- Body SHA256: `fda64b2965aad6c29301619d9d784189fd2cf78780d0a95acea11347f70225df`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-272-0x319efb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x319efb.txt`

<!-- procedure-contracts: 0x319efb -->

## Observed static contract
- Direct callees observed: 0x2c7680 (FUN_010a7680), 0x319c5e (FUN_010f9c5e), 0x319c06 (FUN_010f9c06), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0), 0x2c9440 (FUN_010a9440), 0x2c93e0 (FUN_010a93e0)
- Direct callers observed (3 total): 0x27fb9e (FUN_0105fb70), 0x27fc1a (FUN_0105fbf8), 0x32b071 (FUN_0110afec)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 15, "returns": 1}`
- Mnemonic profile: mov:55, push:25, movss:25, je:11, test:9, call:9, cmp:7, movd:7, cvtdq2ps:7, addss:7, lea:6, pop:5
- SSE/FPU mnemonics: addss, comiss, cvtdq2ps, movss
- Stack memory operands: 44
- Image immediates referenced: 0x10fa1e0, 0x10fa1e0, 0x10fa1e0, 0x10a7680, 0x10fa1e0, 0x10fa1e0, 0x10fa179, 0x10f9c5e

## Supported behavioral claims
This body a 204-instruction body over 748 retained bytes with 3 observed direct callers. Mnemonic profile: mov:55, push:25, movss:25, je:11, test:9, call:9, cmp:7, movd:7. Branch census: {"calls_direct": 9, "jumps_conditional": 15, "returns": 1}. Resolved callees (sample): 0x2c7680 (FUN_010a7680), 0x319c5e (FUN_010f9c5e), 0x319c06 (FUN_010f9c06), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0). Direct callers (sample): 0x27fb9e (FUN_0105fb70), 0x27fc1a (FUN_0105fbf8), 0x32b071 (FUN_0110afec). SSE/FPU mnemonics: addss, comiss, cvtdq2ps, movss. These are static observations from the retained linear decode of 0x319efb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 204 instructions)
```asm
010f9efb push ebp
010f9efc mov ebp esp
010f9efe sub esp 0x14
010f9f01 push ebx
010f9f02 push esi
010f9f03 push edi
010f9f04 mov edi ecx
010f9f06 mov ecx dword ptr [ebp + 0x14]
010f9f09 test ecx ecx
010f9f0b je 0x10fa1e0
010f9f11 mov eax dword ptr [ebp + 0x10]
010f9f14 test eax eax
010f9f16 je 0x10fa1e0
010f9f1c xor esi esi
010f9f1e cmp word ptr [eax] si
010f9f21 je 0x10fa1e0
010f9f27 push esi
010f9f28 lea eax [ebp - 0xc]
010f9f2b mov ebx 0x2aa9
010f9f30 push eax
010f9f31 cmp ecx ebx
010f9f33 lea eax [ebp - 0x14]
010f9f36 push eax
010f9f37 cmovbe ebx ecx
010f9f3a push 4
010f9f3c mov ecx ebx
010f9f3e push 0x1c
010f9f40 shl ecx 2
010f9f43 pop edx
010f9f44 call 0x10a7680
010f9f49 add esp 0x10
010f9f4c mov dword ptr [ebp + 0x14] eax
```

## Acceptance
The per-RVA result in [acceptance-t272.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t272.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-272` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
