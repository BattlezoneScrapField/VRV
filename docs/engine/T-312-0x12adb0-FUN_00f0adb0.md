# FUN_00f0adb0 (0x12adb0)

- Ticket: T-312
- RVA: `0x12adb0` / VA: `0xf0adb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 909 bytes, decoded 909 bytes, 214 instructions
- Body SHA256: `6e83b202d8ea90f06f3fe23bfd543342ac02abb8ce776fe453b5b93babf8d050`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x12adb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12adb0.txt`

<!-- procedure-contracts: 0x12adb0 -->

## Observed static contract
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x2b7d70 (FUN_01097d70), 0x107fc (FUN_00df07fc), 0x15cce7 (FUN_00f3cce7), 0x10aca (FUN_00df0aca), 0xa0621 (FUN_00e80621)
- Direct callers observed (1 total): 0x12b172 (FUN_00f0b13d)
- Branch census: `{"calls_direct": 18, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:49, push:24, mulss:24, movss:20, call:18, movaps:16, lea:11, subss:8, movups:4, and:4, je:3, addss:3
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 52
- Image immediates referenced: 0x1120473, 0x1118d38, 0xf36c88, 0xf0ae06, 0xdeabb1, 0x1097d70, 0x11fd330, 0x11fd0a0

## Supported behavioral claims
This body a 214-instruction body over 909 retained bytes with 1 observed direct callers. Mnemonic profile: mov:49, push:24, mulss:24, movss:20, call:18, movaps:16, lea:11, subss:8. Branch census: {"calls_direct": 18, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x338d38 (__EH_prolog3_GS_align), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x2b7d70 (FUN_01097d70), 0x107fc (FUN_00df07fc), 0x15cce7 (FUN_00f3cce7). Direct callers (sample): 0x12b172 (FUN_00f0b13d). SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x12adb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 214 instructions)
```asm
00f0adb0 push 0x10
00f0adb2 push 0xf8
00f0adb7 mov eax 0x1120473
00f0adbc call 0x1118d38
00f0adc1 mov edi ecx
00f0adc3 mov dword ptr [ebp - 0x108] edi
00f0adc9 mov eax dword ptr [edi + 0x478]
00f0adcf mov ecx dword ptr [edi + 0x8a4]
00f0add5 mov dword ptr [ebp - 0xfc] eax
00f0addb call 0xf36c88
00f0ade0 test eax eax
00f0ade2 je 0xf0ae06
00f0ade4 mov ecx eax
00f0ade6 call 0xdeabb1
00f0adeb mov ecx dword ptr [eax + 0x30]
00f0adee mov dword ptr [edi + 0x898] ecx
00f0adf4 mov ecx dword ptr [eax + 0x34]
00f0adf7 mov dword ptr [edi + 0x89c] ecx
00f0adfd mov eax dword ptr [eax + 0x38]
00f0ae00 mov dword ptr [edi + 0x8a0] eax
00f0ae06 mov ecx dword ptr [edi + 0x8a8]
00f0ae0c lea eax [ebp - 0xc0]
00f0ae12 push 0
00f0ae14 push eax
00f0ae15 call 0x1097d70
00f0ae1a mov esi eax
00f0ae1c movss xmm5 dword ptr [0x11fd330]
00f0ae24 lea eax [edi + 0x898]
00f0ae2a mov edx 0x5f375a86
00f0ae2f movss xmm6 dword ptr [eax]
00f0ae33 movaps xmm1 xmm5
00f0ae36 movss xmm7 dword ptr [eax + 8]
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
