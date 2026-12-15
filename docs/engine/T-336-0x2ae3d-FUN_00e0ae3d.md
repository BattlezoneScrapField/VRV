# FUN_00e0ae3d (0x2ae3d)

- Ticket: T-336
- RVA: `0x2ae3d` / VA: `0xe0ae3d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 16 instructions
- Body SHA256: `8a4fcb66088d31ce66b42a4071f735e02428109c46a8350445d22eab6aa6873e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2ae3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ae3d.txt`

<!-- procedure-contracts: 0x2ae3d -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11b546c, 0xe0ae59, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 35 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ae3d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e0ae3d push ebp
00e0ae3e mov ebp esp
00e0ae40 test byte ptr [ebp + 8] 1
00e0ae44 push esi
00e0ae45 mov esi ecx
00e0ae47 mov dword ptr [esi] 0x11b546c
00e0ae4d je 0xe0ae59
00e0ae4f push 4
00e0ae51 push esi
00e0ae52 call 0xe52e8d
00e0ae57 pop ecx
00e0ae58 pop ecx
00e0ae59 mov eax esi
00e0ae5b pop esi
00e0ae5c pop ebp
00e0ae5d ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
