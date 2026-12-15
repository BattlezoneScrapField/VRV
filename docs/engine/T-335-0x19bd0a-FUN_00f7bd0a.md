# FUN_00f7bd0a (0x19bd0a)

- Ticket: T-335
- RVA: `0x19bd0a` / VA: `0xf7bd0a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 116 bytes, decoded 116 bytes, 38 instructions
- Body SHA256: `7547a13f117bdafa58657afa59cdbd77d42b25be48a6016eef913b6a0ae30912`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x19bd0a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19bd0a.txt`

<!-- procedure-contracts: 0x19bd0a -->

## Observed static contract
- Direct callees observed: 0x22828 (FUN_00e02828)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, test:6, je:5, push:4, jne:3, shr:3, pop:3, cmp:2, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf7bd78, 0xe02828, 0xf7bd2c, 0xf7bd78, 0xf7bd78, 0xf7bd78, 0xf7bd78, 0xf7bd78

## Supported behavioral claims
This body a 38-instruction body over 116 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, test:6, je:5, push:4, jne:3, shr:3, pop:3, cmp:2. Branch census: {"calls_direct": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22828 (FUN_00e02828). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19bd0a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00f7bd0a push ebp
00f7bd0b mov ebp esp
00f7bd0d push esi
00f7bd0e mov esi dword ptr [ebp + 8]
00f7bd11 test esi esi
00f7bd13 je 0xf7bd78
00f7bd15 mov ecx esi
00f7bd17 call 0xe02828
00f7bd1c test al al
00f7bd1e je 0xf7bd2c
00f7bd20 test dword ptr [esi + 0x2e8] 0x2000
00f7bd2a jne 0xf7bd78
00f7bd2c mov eax dword ptr [esi + 0x2e0]
00f7bd32 cmp eax dword ptr [0x1285860]
00f7bd38 je 0xf7bd78
00f7bd3a mov ecx dword ptr [esi + 0x46c]
00f7bd40 mov eax ecx
00f7bd42 shr eax 3
00f7bd45 test al 1
00f7bd47 je 0xf7bd78
00f7bd49 shr ecx 1
00f7bd4b test cl 1
00f7bd4e jne 0xf7bd78
00f7bd50 mov eax dword ptr [esi + 0x478]
00f7bd56 cmp byte ptr [eax + 0x16d5] 0
00f7bd5d jne 0xf7bd78
00f7bd5f mov ax word ptr [esi + 0x4a0]
00f7bd66 mov cx word ptr [0x123d72c]
00f7bd6d shr ax cl
00f7bd70 test al 1
00f7bd72 je 0xf7bd78
00f7bd74 push 2
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
