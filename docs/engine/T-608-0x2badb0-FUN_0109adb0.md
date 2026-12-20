# FUN_0109adb0 (0x2badb0)

- Ticket: T-608
- RVA: `0x2badb0` / VA: `0x109adb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 243 bytes, decoded 243 bytes, 54 instructions
- Body SHA256: `4b24433c377f54d2c19a2de0cd9a76917580c4f3a328cf71023a146262cd4b1b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2badb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2badb0.txt`

<!-- procedure-contracts: 0x2badb0 -->

## Observed static contract
- Direct callees observed: 0x3358d0 (FUN_011158d0), 0x2c8fa0 (FUN_010a8fa0)
- Direct callers observed (5 total): 0x2ba407 (FUN_0109a3a0), 0x2be4ec (FUN_0109e330), 0x2be58f (FUN_0109e530), 0x2be65e (FUN_0109e5b0), 0x2c5c6d (FUN_010a5bd0)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:8, movss:8, push:4, call:4, movups:4, movaps:4, pop:3, sub:2, cvtps2pd:2, movsd:2, fstp:2, cvttss2si:2
- SSE/FPU mnemonics: cvtps2pd, cvttss2si, movsd, movss
- Stack memory operands: 6
- Image immediates referenced: 0x109ae9d, 0x12582e0, 0x11158d0, 0x109ae9d, 0x10a8fa0, 0x12582e0, 0x12582f0, 0x1258300

## Supported behavioral claims
A 54-instruction body over 243 retained bytes with 5 observed direct callers. Mnemonic profile: mov:8, movss:8, push:4, call:4, movups:4, movaps:4, pop:3, sub:2, cvtps2pd:2, movsd:2, fstp:2, cvttss2si:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x3358d0 (FUN_011158d0), 0x2c8fa0 (FUN_010a8fa0). Direct callers (sample): 0x2ba407 (FUN_0109a3a0), 0x2be4ec (FUN_0109e330), 0x2be58f (FUN_0109e530), 0x2be65e (FUN_0109e5b0), 0x2c5c6d (FUN_010a5bd0). SSE/FPU mnemonics: cvtps2pd, cvttss2si, movsd, movss. These are static observations from the retained linear decode of 0x2badb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
0109adb0 push ebp
0109adb1 mov ebp esp
0109adb3 and esp 0xfffffff8
0109adb6 sub esp 8
0109adb9 push esi
0109adba mov esi ecx
0109adbc push edi
0109adbd cmp dword ptr [0x13dc2a0] esi
0109adc3 jne 0x109ae9d
0109adc9 lea edi [esi + 0x1a0]
0109adcf mov ecx 0x12582e0
0109add4 push edi
0109add5 call 0x11158d0
0109adda test al al
0109addc je 0x109ae9d
0109ade2 xor cl cl
0109ade4 call 0x10a8fa0
0109ade9 movups xmm0 xmmword ptr [edi]
0109adec sub esp 8
0109adef movaps xmmword ptr [0x12582e0] xmm0
0109adf6 movups xmm0 xmmword ptr [edi + 0x10]
0109adfa movaps xmmword ptr [0x12582f0] xmm0
0109ae01 movups xmm0 xmmword ptr [edi + 0x20]
0109ae05 movaps xmmword ptr [0x1258300] xmm0
0109ae0c movups xmm0 xmmword ptr [edi + 0x30]
0109ae10 movaps xmmword ptr [0x1258310] xmm0
0109ae17 movss xmm0 dword ptr [esi + 0x1d0]
0109ae1f movss dword ptr [0x18684d4] xmm0
0109ae27 movss xmm0 dword ptr [esi + 0x1d4]
0109ae2f movss dword ptr [0x18684d8] xmm0
0109ae37 movss xmm0 dword ptr [esi + 0x1d8]
0109ae3f movss dword ptr [0x18684dc] xmm0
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
