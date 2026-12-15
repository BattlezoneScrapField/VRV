# FUN_00ebeb26 (0xdeb26)

- Ticket: T-292
- RVA: `0xdeb26` / VA: `0xebeb26`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 240 bytes, decoded 240 bytes, 64 instructions
- Body SHA256: `27b85d3f3ee48b619af4abc5573f89eb42450b3def862cf116c267918202cea1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xdeb26.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdeb26.txt`

<!-- procedure-contracts: 0xdeb26 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xe6069 (FUN_00ec6069), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 2, "returns": 4}`
- Mnemonic profile: mov:24, pop:6, sub:5, je:5, ret:4, jne:3, call:3, push:2, jmp:2, test:2, dec:1, movss:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xebeba1, 0xebeb68, 0xebeb9b, 0xebeb6e, 0xebec14, 0xec7a4c, 0x11fd520, 0x11fd1d4

## Supported behavioral claims
This body a 64-instruction body over 240 retained bytes with 0 observed direct callers. Mnemonic profile: mov:24, pop:6, sub:5, je:5, ret:4, jne:3, call:3, push:2. Branch census: {"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 2, "returns": 4}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xe6069 (FUN_00ec6069), 0xabb1 (FUN_00deabb1). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xdeb26; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 64 instructions)
```asm
00ebeb26 push esi
00ebeb27 mov esi ecx
00ebeb29 mov eax dword ptr [esi + 0x11c]
00ebeb2f sub eax 1
00ebeb32 je 0xebeba1
00ebeb34 sub eax 1
00ebeb37 je 0xebeb68
00ebeb39 sub eax 4
00ebeb3c je 0xebeb9b
00ebeb3e dec eax
00ebeb3f sub eax 1
00ebeb42 je 0xebeb6e
00ebeb44 sub eax 4
00ebeb47 jne 0xebec14
00ebeb4d mov eax dword ptr [esi + 0x158]
00ebeb53 mov dword ptr [esi + 0x1c] eax
00ebeb56 mov eax dword ptr [esi + 0x15c]
00ebeb5c mov dword ptr [esi + 0x20] eax
00ebeb5f mov eax dword ptr [esi + 0x160]
00ebeb65 mov dword ptr [esi + 0x24] eax
00ebeb68 pop esi
00ebeb69 jmp 0xec7a4c
00ebeb6e mov ecx dword ptr [0x12a8e18]
00ebeb74 movss xmm0 dword ptr [ecx + 0xc8]
00ebeb7c mulss xmm0 dword ptr [0x11fd520]
00ebeb84 addss xmm0 dword ptr [0x11fd1d4]
00ebeb8c cvttss2si eax xmm0
00ebeb90 add eax dword ptr [ecx + 0x60]
00ebeb93 mov dword ptr [esi + 0xd4] eax
00ebeb99 pop esi
00ebeb9a ret
00ebeb9b pop esi
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
