# FUN_00fce40f (0x1ee40f)

- Ticket: T-335
- RVA: `0x1ee40f` / VA: `0xfce40f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 36 instructions
- Body SHA256: `7cac05719b95abecf786854e4590513ec7de5953509b001e5913093d05e7e957`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1ee40f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ee40f.txt`

<!-- procedure-contracts: 0x1ee40f -->

## Observed static contract
- Direct callees observed: 0x2b8e10 (FUN_01098e10), 0x281416 (FUN_01061416)
- Direct callers observed (2 total): 0x1f040a (FUN_00fd0346), 0x1f0c98 (FUN_00fd0ae5)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 7, "returns": 1}`
- Mnemonic profile: cmp:5, mov:4, push:3, test:3, jne:3, je:3, pop:3, call:2, xor:2, cmove:2, inc:1, movzx:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfce481, 0xfce42e, 0xfce481, 0x1098e10, 0xfce45b, 0xfce45b, 0xfce481, 0xfce481

## Supported behavioral claims
This body a 36-instruction body over 119 retained bytes with 2 observed direct callers. Mnemonic profile: cmp:5, mov:4, push:3, test:3, jne:3, je:3, pop:3, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 7, "returns": 1}. Resolved callees (sample): 0x2b8e10 (FUN_01098e10), 0x281416 (FUN_01061416). Direct callers (sample): 0x1f040a (FUN_00fd0346), 0x1f0c98 (FUN_00fd0ae5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ee40f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00fce40f push esi
00fce410 mov esi ecx
00fce412 push edi
00fce413 test dword ptr [esi + 0x2e8] 0x10000000
00fce41d jne 0xfce481
00fce41f mov eax dword ptr [0x126aed8]
00fce424 test eax eax
00fce426 je 0xfce42e
00fce428 cmp dword ptr [eax + 0x24] 0
00fce42c jne 0xfce481
00fce42e call 0x1098e10
00fce433 mov edx dword ptr [0x12a2ec0]
00fce439 xor edi edi
00fce43b inc edi
00fce43c movzx eax byte ptr [edx + 0x20c0]
00fce443 cmp eax edi
00fce445 jbe 0xfce45b
00fce447 mov ecx dword ptr [esi + 0x3cc]
00fce44d test ecx ecx
00fce44f je 0xfce45b
00fce451 cmp byte ptr [ecx + 0xb5] 0
00fce458 cmove eax edi
00fce45b xor ecx ecx
00fce45d cmp byte ptr [edx + 0x20bb] cl
00fce463 cmove eax ecx
00fce466 sub eax 1
00fce469 jne 0xfce481
00fce46b cmp dword ptr [esi + 0x3b0] -1
00fce472 je 0xfce481
00fce474 lea eax [esi + 0x398]
00fce47a push eax
00fce47b call 0x1061416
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
