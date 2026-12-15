# FUN_00ebcf73 (0xdcf73)

- Ticket: T-332
- RVA: `0xdcf73` / VA: `0xebcf73`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 184 bytes, decoded 184 bytes, 46 instructions
- Body SHA256: `36a0e928a257298dec4852d6df5bbbf34c32e9628ee9450499351d24af51585b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdcf73.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdcf73.txt`

<!-- procedure-contracts: 0xdcf73 -->

## Observed static contract
- Direct callees observed: 0xe6069 (FUN_00ec6069), 0xa5dbd (FUN_00e85dbd), 0xe6212 (FUN_00ec6212), 0xe6042 (FUN_00ec6042), 0xe5f77 (FUN_00ec5f77)
- Direct callers observed (3 total): 0xdd1ed (FUN_00ebd1bd), 0xdd21a (FUN_00ebd208), 0xdd239 (unnamed)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, call:5, push:4, sub:3, je:3, movss:3, jmp:2, and:2, pop:2, dec:1, jne:1, test:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss
- Stack memory operands: 1
- Image immediates referenced: 0xebcfcd, 0xebcfc6, 0xebd026, 0xec6069, 0xebcfbc, 0xe85dbd, 0xec6212, 0xebd026

## Supported behavioral claims
This body a 46-instruction body over 184 retained bytes with 3 observed direct callers. Mnemonic profile: mov:13, call:5, push:4, sub:3, je:3, movss:3, jmp:2, and:2. Branch census: {"calls_direct": 5, "jumps_conditional": 5, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe6069 (FUN_00ec6069), 0xa5dbd (FUN_00e85dbd), 0xe6212 (FUN_00ec6212), 0xe6042 (FUN_00ec6042), 0xe5f77 (FUN_00ec5f77). Direct callers (sample): 0xdd1ed (FUN_00ebd1bd), 0xdd21a (FUN_00ebd208), 0xdd239 (unnamed). SSE/FPU mnemonics: addss, comiss, movss, mulss. These are static observations from the retained linear decode of 0xdcf73; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ebcf73 push ebp
00ebcf74 mov ebp esp
00ebcf76 mov eax dword ptr [ebp + 8]
00ebcf79 push esi
00ebcf7a mov esi ecx
00ebcf7c sub eax 0
00ebcf7f je 0xebcfcd
00ebcf81 sub eax 1
00ebcf84 je 0xebcfc6
00ebcf86 dec eax
00ebcf87 sub eax 1
00ebcf8a jne 0xebd026
00ebcf90 push eax
00ebcf91 call 0xec6069
00ebcf96 mov byte ptr [esi + 0x14c] al
00ebcf9c test al al
00ebcf9e je 0xebcfbc
00ebcfa0 movss xmm2 dword ptr [esi + 0x114]
00ebcfa8 mov edx dword ptr [esi + 0xc0]
00ebcfae mov ecx dword ptr [esi + 0x14]
00ebcfb1 call 0xe85dbd
00ebcfb6 mov byte ptr [esi + 0x151] al
00ebcfbc push ecx
00ebcfbd mov ecx esi
00ebcfbf call 0xec6212
00ebcfc4 jmp 0xebd026
00ebcfc6 call 0xec6042
00ebcfcb jmp 0xebd026
00ebcfcd mov eax dword ptr [esi + 0x14]
00ebcfd0 and dword ptr [esi + 0xf4] 0
00ebcfd7 mov ecx dword ptr [eax + 0x2e0]
00ebcfdd mov eax dword ptr [0x12a8e18]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
