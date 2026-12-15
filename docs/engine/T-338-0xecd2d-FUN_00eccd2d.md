# FUN_00eccd2d (0xecd2d)

- Ticket: T-338
- RVA: `0xecd2d` / VA: `0xeccd2d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 152 bytes, decoded 152 bytes, 52 instructions
- Body SHA256: `336e1b917677e4a984d67bbea1728a0f8f2bf9a8753f31afeb6e2a81e997b787`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xecd2d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecd2d.txt`

<!-- procedure-contracts: 0xecd2d -->

## Observed static contract
- Direct callees observed: 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d), 0xc9d6 (FUN_00dec9d6), 0xa437c (FUN_00e8437c), 0xa4a0e (FUN_00e84a0e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, push:7, pop:6, call:5, test:4, cmp:2, jne:2, movzx:2, movss:1, addss:1, cvttss2si:1, add:1
- SSE/FPU mnemonics: addss, cvttss2si, movss
- Stack memory operands: 1
- Image immediates referenced: 0x11fd1d4, 0xeccd89, 0xf36ad3, 0xdeb37d, 0xeccd89, 0xdec9d6, 0xeccdbc, 0xe8437c

## Supported behavioral claims
This body a 52-instruction body over 152 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, push:7, pop:6, call:5, test:4, cmp:2, jne:2, movzx:2. Branch census: {"calls_direct": 5, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x156ad3 (FUN_00f36ad3), 0xb37d (FUN_00deb37d), 0xc9d6 (FUN_00dec9d6), 0xa437c (FUN_00e8437c), 0xa4a0e (FUN_00e84a0e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss. These are static observations from the retained linear decode of 0xecd2d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00eccd2d push ebp
00eccd2e mov ebp esp
00eccd30 mov edx dword ptr [0x12a8e18]
00eccd36 push ebx
00eccd37 push esi
00eccd38 push edi
00eccd39 movss xmm0 dword ptr [edx + 0xc8]
00eccd41 mov edi ecx
00eccd43 addss xmm0 dword ptr [0x11fd1d4]
00eccd4b mov ecx dword ptr [edi + 0x34]
00eccd4e cvttss2si eax xmm0
00eccd52 mov ebx dword ptr [ecx + 0x478]
00eccd58 add eax dword ptr [ecx + 0x53c]
00eccd5e cmp eax dword ptr [edx + 0x60]
00eccd61 jle 0xeccd89
00eccd63 call 0xf36ad3
00eccd68 mov ecx eax
00eccd6a call 0xdeb37d
00eccd6f mov esi eax
00eccd71 test esi esi
00eccd73 je 0xeccd89
00eccd75 mov ecx dword ptr [edi + 0x34]
00eccd78 push esi
00eccd79 call 0xdec9d6
00eccd7e xor ecx ecx
00eccd80 test al al
00eccd82 cmove esi ecx
00eccd85 test esi esi
00eccd87 jne 0xeccdbc
00eccd89 mov ecx dword ptr [edi + 0x34]
00eccd8c call 0xe8437c
00eccd91 mov esi eax
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
