# CameraObject (0xd62b0)

- Ticket: T-333
- RVA: `0xd62b0` / VA: `0xeb62b0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 198 bytes, decoded 198 bytes, 61 instructions
- Body SHA256: `1aadcb40e938dfd402ae231a5761ef263a9659c4f7744ca9c59ac0bd09cf5c1f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd62b0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd62b0.txt`

<!-- procedure-contracts: 0xd62b0 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xda5a7 (GetPosition), 0xda5fe (GetFront), 0x114274 (FUN_00ef4274)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:12, mov:7, call:6, movss:6, test:4, cmp:3, jne:3, je:3, lea:3, pop:3, xor:2, inc:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 13
- Image immediates referenced: 0x123d730, 0xeb636f, 0xeb636f, 0xeb630b, 0x11334e0, 0xeb630b, 0xdeb37d, 0xdeb37d

## Supported behavioral claims
This body a 61-instruction body over 198 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:7, call:6, movss:6, test:4, cmp:3, jne:3, je:3. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xda5a7 (GetPosition), 0xda5fe (GetFront), 0x114274 (FUN_00ef4274). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd62b0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00eb62b0 push ebp
00eb62b1 mov ebp esp
00eb62b3 sub esp 0xc
00eb62b6 push ebx
00eb62b7 xor ebx ebx
00eb62b9 push esi
00eb62ba inc ebx
00eb62bb cmp dword ptr [0x123d730] 0
00eb62c2 push edi
00eb62c3 jne 0xeb636f
00eb62c9 cmp byte ptr [0x188fe1d] 0
00eb62d0 jne 0xeb636f
00eb62d6 inc dword ptr [0x188fe6c]
00eb62dc cmp byte ptr [0x1263dd6] 0
00eb62e3 jne 0xeb630b
00eb62e5 push 0x20
00eb62e7 call dword ptr [0x11334e0]
00eb62ed test ax ax
00eb62f0 je 0xeb630b
00eb62f2 test dword ptr [0x186194c] 0x800
00eb62fc movzx eax byte ptr [0x1263dd6]
00eb6303 cmove eax ebx
00eb6306 mov byte ptr [0x1263dd6] al
00eb630b mov ecx dword ptr [ebp + 0x18]
00eb630e call 0xdeb37d
00eb6313 mov ecx dword ptr [ebp + 8]
00eb6316 mov edi eax
00eb6318 call 0xdeb37d
00eb631d mov esi eax
00eb631f test edi edi
00eb6321 je 0xeb636f
00eb6323 test esi esi
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
