# FUN_00f8ae5a (0x1aae5a)

- Ticket: T-545
- RVA: `0x1aae5a` / VA: `0xf8ae5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 15 instructions
- Body SHA256: `36c5c6aa558516e9dd276d901a3147b612272fac6f26290bb5a3c7e7fe20b25c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-545-0x1aae5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aae5a.txt`

<!-- procedure-contracts: 0x1aae5a -->

## Observed static contract
- Direct callees observed: 0x22097a (FUN_0100097a), 0x22273e (FUN_0100273e)
- Direct callers observed (1 total): 0x118aa5 (FUN_00ef8a0c)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, push:2, call:2, xor:1, xorps:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x100097a, 0x100273e

## Supported behavioral claims
A 15-instruction body over 53 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:2, call:2, xor:1, xorps:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x22097a (FUN_0100097a), 0x22273e (FUN_0100273e). Direct callers (sample): 0x118aa5 (FUN_00ef8a0c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aae5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00f8ae5a push ebx
00f8ae5b call 0x100097a
00f8ae60 mov ecx dword ptr [0x12a8e18]
00f8ae66 xor ebx ebx
00f8ae68 push ebx
00f8ae69 xorps xmm2 xmm2
00f8ae6c call 0x100273e
00f8ae71 mov eax dword ptr [0x12a8e18]
00f8ae76 mov byte ptr [0x128a0c3] bl
00f8ae7c mov byte ptr [0x126c337] bl
00f8ae82 mov dword ptr [eax + 0x64] ebx
00f8ae85 mov eax dword ptr [0x12a8e18]
00f8ae8a mov dword ptr [eax + 0x68] ebx
00f8ae8d pop ebx
00f8ae8e ret
```

## Acceptance
The per-RVA result in [acceptance-t545.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t545.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-545` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
