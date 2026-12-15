# FUN_00ebffaf (0xdffaf)

- Ticket: T-316
- RVA: `0xdffaf` / VA: `0xebffaf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 34 instructions
- Body SHA256: `0498356f28775d11df001d683aa283e5b8bb4e045274a5c9aadf1bad3ae86abd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-316-0xdffaf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdffaf.txt`

<!-- procedure-contracts: 0xdffaf -->

## Observed static contract
- Direct callees observed: 0xe868 (FUN_00dee868), 0xe0091 (FUN_00ec0091), 0xe0009 (FUN_00ec0009)
- Direct callers observed (1 total): 0xe0422 (FUN_00ec00e5)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:7, je:5, cmp:4, call:4, test:3, push:2, jne:2, jmp:2, pop:2, and:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xec0002, 0xebffc7, 0xec0002, 0xebffdd, 0xebffdd, 0xec0002, 0xdee868, 0xebfffb

## Supported behavioral claims
This body a 34-instruction body over 90 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, je:5, cmp:4, call:4, test:3, push:2, jne:2, jmp:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe868 (FUN_00dee868), 0xe0091 (FUN_00ec0091), 0xe0009 (FUN_00ec0009). Direct callers (sample): 0xe0422 (FUN_00ec00e5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdffaf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00ebffaf push ebp
00ebffb0 mov ebp esp
00ebffb2 push esi
00ebffb3 mov esi ecx
00ebffb5 cmp dword ptr [esi + 0x1c] 0
00ebffb9 je 0xec0002
00ebffbb cmp dword ptr [ebp + 8] 3
00ebffbf je 0xebffc7
00ebffc1 cmp dword ptr [ebp + 8] 9
00ebffc5 jne 0xec0002
00ebffc7 cmp dword ptr [esi + 0x28] 0
00ebffcb je 0xebffdd
00ebffcd mov ecx dword ptr [esi + 0x38]
00ebffd0 test ecx ecx
00ebffd2 je 0xebffdd
00ebffd4 mov eax dword ptr [ecx]
00ebffd6 call dword ptr [eax + 0x18]
00ebffd9 test al al
00ebffdb jne 0xec0002
00ebffdd mov eax dword ptr [esi + 0x34]
00ebffe0 mov ecx dword ptr [eax + 0x2e8]
00ebffe6 and ecx 0xf
00ebffe9 call 0xdee868
00ebffee mov ecx esi
00ebfff0 test eax eax
00ebfff2 je 0xebfffb
00ebfff4 call 0xec0091
00ebfff9 jmp 0xec0004
00ebfffb call 0xec0009
00ec0000 jmp 0xec0004
00ec0002 xor al al
00ec0004 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t316.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t316.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-316` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
