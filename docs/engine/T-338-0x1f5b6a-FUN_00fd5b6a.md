# FUN_00fd5b6a (0x1f5b6a)

- Ticket: T-338
- RVA: `0x1f5b6a` / VA: `0xfd5b6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 98 bytes, decoded 98 bytes, 40 instructions
- Body SHA256: `16c949240f09e7b39a5cb416aa57057e994918253066a9b59632fb6a74d26de7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1f5b6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f5b6a.txt`

<!-- procedure-contracts: 0x1f5b6a -->

## Observed static contract
- Direct callees observed: 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, push:10, call:4, pop:4, je:3, test:2, jmp:2, cmp:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xfd5ba9, 0xfd5b8e, 0xfd5b91, 0xfd5bac, 0xfd5bac, 0x110dd5e, 0xfe52f6

## Supported behavioral claims
This body a 40-instruction body over 98 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, push:10, call:4, pop:4, je:3, test:2, jmp:2, cmp:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32dd5e (FUN_0110dd5e), 0x2052f6 (FUN_00fe52f6). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f5b6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fd5b6a push ebp
00fd5b6b mov ebp esp
00fd5b6d cmp byte ptr [ebp + 0xc] 0
00fd5b71 push esi
00fd5b72 mov esi ecx
00fd5b74 je 0xfd5ba9
00fd5b76 mov ecx dword ptr [esi + 0x750]
00fd5b7c test ecx ecx
00fd5b7e je 0xfd5b8e
00fd5b80 mov eax dword ptr [ecx]
00fd5b82 push 0
00fd5b84 push dword ptr [ebp + 8]
00fd5b87 call dword ptr [eax + 0x24]
00fd5b8a mov ecx eax
00fd5b8c jmp 0xfd5b91
00fd5b8e mov ecx dword ptr [ebp + 8]
00fd5b91 mov edx dword ptr [esi + 0x754]
00fd5b97 test edx edx
00fd5b99 je 0xfd5bac
00fd5b9b mov eax dword ptr [edx]
00fd5b9d push 0
00fd5b9f push ecx
00fd5ba0 mov ecx edx
00fd5ba2 call dword ptr [eax + 0x24]
00fd5ba5 mov ecx eax
00fd5ba7 jmp 0xfd5bac
00fd5ba9 mov ecx dword ptr [ebp + 8]
00fd5bac push ecx
00fd5bad push 0x20
00fd5baf lea ecx [esi + 0x730]
00fd5bb5 pop edx
00fd5bb6 call 0x110dd5e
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
