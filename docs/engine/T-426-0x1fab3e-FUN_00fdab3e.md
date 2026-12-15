# FUN_00fdab3e (0x1fab3e)

- Ticket: T-426
- RVA: `0x1fab3e` / VA: `0xfdab3e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 193 bytes, decoded 193 bytes, 46 instructions
- Body SHA256: `d98ed1eb3b2a2017b6c851feeee30191f8d9c2fa9c9a29ca9bfbaae604f3e6df`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-426-0x1fab3e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fab3e.txt`

<!-- procedure-contracts: 0x1fab3e -->

## Observed static contract
- Direct callees observed: 0x204722 (FUN_00fe4722), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:16, push:6, call:5, test:4, je:4, inc:3, pop:3, and:2, xor:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfe4722, 0xfdabfd, 0x11b82b4, 0xfdab7c, 0x11b82bc, 0xfdaba3, 0x11b82c4, 0x110dd81

## Supported behavioral claims
This body a 46-instruction body over 193 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, push:6, call:5, test:4, je:4, inc:3, pop:3, and:2, xor:1, or:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x204722 (FUN_00fe4722), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fab3e; no runtime behavior is claimed.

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
00fdab3e push esi
00fdab3f mov esi ecx
00fdab41 call 0xfe4722
00fdab46 and dword ptr [esi + 0x4b0] 0
00fdab4d mov ecx dword ptr [esi + 0x414]
00fdab53 test ecx ecx
00fdab55 je 0xfdabfd
00fdab5b mov eax dword ptr [ecx]
00fdab5d push 0x11b82b4
00fdab62 call dword ptr [eax + 0x3c]
00fdab65 test eax eax
00fdab67 je 0xfdab7c
00fdab69 mov ecx dword ptr [esi + 0x4b0]
00fdab6f mov dword ptr [esi + ecx*4 + 0x4b4] eax
00fdab76 inc dword ptr [esi + 0x4b0]
00fdab7c mov ecx dword ptr [esi + 0x414]
00fdab82 push 0x11b82bc
00fdab87 mov eax dword ptr [ecx]
00fdab89 call dword ptr [eax + 0x3c]
00fdab8c test eax eax
00fdab8e je 0xfdaba3
00fdab90 mov ecx dword ptr [esi + 0x4b0]
00fdab96 mov dword ptr [esi + ecx*4 + 0x4b4] eax
00fdab9d inc dword ptr [esi + 0x4b0]
00fdaba3 push 0
00fdaba5 push 0x11b82c4
00fdabaa call 0x110dd81
00fdabaf pop ecx
00fdabb0 pop ecx
00fdabb1 mov ecx dword ptr [esi + 0x414]
00fdabb7 push eax
00fdabb8 call 0x1099c50
```

## Acceptance
The per-RVA result in [acceptance-t426.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t426.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-426` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
