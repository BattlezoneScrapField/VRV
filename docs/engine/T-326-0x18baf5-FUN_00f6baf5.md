# FUN_00f6baf5 (0x18baf5)

- Ticket: T-326
- RVA: `0x18baf5` / VA: `0xf6baf5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1022 bytes, decoded 1022 bytes, 241 instructions
- Body SHA256: `be5487c3b527f647a33cc3d48d66e8b3df12f2a65ea6660a47435251bdf76a39`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-326-0x18baf5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18baf5.txt`

<!-- procedure-contracts: 0x18baf5 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x146ab1 (FUN_00f26ab1), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50), 0x18f32 (FUN_00df8f32), 0x2b75e0 (FUN_010975e0)
- Direct callers observed (3 total): 0x12d19b (FUN_00f0d186), 0x1622e9 (FUN_00f422d5), 0x18d813 (unnamed)
- Branch census: `{"calls_direct": 23, "jumps_conditional": 14, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:67, push:42, call:23, movss:20, and:18, je:10, xor:9, cmp:9, add:7, inc:6, xorps:5, test:5
- SSE/FPU mnemonics: divss, movss
- Stack memory operands: 29
- Image immediates referenced: 0x112363c, 0xe539f5, 0xf26ab1, 0x11a6e50, 0xf6bb87, 0x11a6df8, 0x11a6dcc, 0x11879b4

## Supported behavioral claims
This body a 241-instruction body over 1022 retained bytes with 3 observed direct callers. Mnemonic profile: mov:67, push:42, call:23, movss:20, and:18, je:10, xor:9, cmp:9. Branch census: {"calls_direct": 23, "jumps_conditional": 14, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x146ab1 (FUN_00f26ab1), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50). Direct callers (sample): 0x12d19b (FUN_00f0d186), 0x1622e9 (FUN_00f422d5), 0x18d813 (unnamed). SSE/FPU mnemonics: divss, movss. These are static observations from the retained linear decode of 0x18baf5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 241 instructions)
```asm
00f6baf5 push 0x10
00f6baf7 mov eax 0x112363c
00f6bafc call 0xe539f5
00f6bb01 mov esi ecx
00f6bb03 mov dword ptr [ebp - 0x1c] esi
00f6bb06 push dword ptr [ebp + 8]
00f6bb09 call 0xf26ab1
00f6bb0e and dword ptr [ebp - 4] 0
00f6bb12 xor edx edx
00f6bb14 mov edi dword ptr [0x12a23b0]
00f6bb1a inc edx
00f6bb1b mov ecx 0x990
00f6bb20 mov dword ptr [esi] 0x11a6e50
00f6bb26 mov dword ptr [ebp - 0x10] edx
00f6bb29 cmp edi ecx
00f6bb2b jae 0xf6bb87
00f6bb2d push edi
00f6bb2e mov dword ptr [0xb642060] 0x11a6df8
00f6bb38 mov dword ptr [0xb642058] 0x11a6dcc
00f6bb42 mov dword ptr [0xb64205c] 0x91
00f6bb4c mov dword ptr [0xb642064] edx
00f6bb52 mov byte ptr [0xb642069] dl
00f6bb58 mov eax dword ptr [esi + 0x478]
00f6bb5e push ecx
00f6bb5f add eax 0x28
00f6bb62 push eax
00f6bb63 push 0x11879b4
00f6bb68 push 0xb642054
00f6bb6d call 0x110d6a8
00f6bb72 add esp 0x14
00f6bb75 mov edx 0x92
00f6bb7a mov ecx 0x11a6dcc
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
