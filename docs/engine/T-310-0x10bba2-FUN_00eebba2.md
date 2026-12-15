# FUN_00eebba2 (0x10bba2)

- Ticket: T-310
- RVA: `0x10bba2` / VA: `0xeebba2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 735 bytes, decoded 735 bytes, 202 instructions
- Body SHA256: `1e081afbe4a9ebc6d666322f3bc752c48a5db1678ab9da99ff7d592d482f47ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-310-0x10bba2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10bba2.txt`

<!-- procedure-contracts: 0x10bba2 -->

## Observed static contract
- Direct callees observed: 0x2701b1 (FUN_010501b1), 0x333a35 (FUN_01113a35), 0x333966 (FUN_01113966), 0x271b54 (FUN_01051b54), 0x72e5d (FUN_00e52e5d), 0x1114d2 (FUN_00ef14d2), 0x1114f5 (FUN_00ef14f5), 0x1112b4 (FUN_00ef12b4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 26, "calls_indirect": 5, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:62, call:31, push:25, test:11, je:10, cmp:7, movss:7, pop:7, xor:5, jne:5, lea:5, add:4
- SSE/FPU mnemonics: comiss, movss, subss
- Stack memory operands: 30
- Image immediates referenced: 0x123c034, 0xeebe6d, 0xeebe6d, 0xeebe6d, 0xeebe6d, 0xeebe6d, 0xeebc1e, 0x10501b1

## Supported behavioral claims
This body a 202-instruction body over 735 retained bytes with 0 observed direct callers. Mnemonic profile: mov:62, call:31, push:25, test:11, je:10, cmp:7, movss:7, pop:7. Branch census: {"calls_direct": 26, "calls_indirect": 5, "jumps_conditional": 19, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2701b1 (FUN_010501b1), 0x333a35 (FUN_01113a35), 0x333966 (FUN_01113966), 0x271b54 (FUN_01051b54), 0x72e5d (FUN_00e52e5d), 0x1114d2 (FUN_00ef14d2). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, subss. These are static observations from the retained linear decode of 0x10bba2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 202 instructions)
```asm
00eebba2 push ebp
00eebba3 mov ebp esp
00eebba5 and esp 0xfffffff0
00eebba8 sub esp 0xb8
00eebbae mov eax dword ptr [0x123c034]
00eebbb3 xor eax esp
00eebbb5 mov dword ptr [esp + 0xb4] eax
00eebbbc cmp dword ptr [0x126c0bc] 0
00eebbc3 push esi
00eebbc4 push edi
00eebbc5 je 0xeebe6d
00eebbcb mov ecx dword ptr [0x126c0c0]
00eebbd1 test ecx ecx
00eebbd3 je 0xeebe6d
00eebbd9 mov eax dword ptr [ecx]
00eebbdb call dword ptr [eax + 0x10]
00eebbde test al al
00eebbe0 je 0xeebe6d
00eebbe6 cmp byte ptr [0x126b3ff] 0
00eebbed je 0xeebe6d
00eebbf3 cmp dword ptr [ebp + 8] 0
00eebbf7 jne 0xeebe6d
00eebbfd mov eax dword ptr [0x126c0c0]
00eebc02 cmp byte ptr [eax + 0x16d4] 0
00eebc09 je 0xeebc1e
00eebc0b mov ecx dword ptr [0x126c0bc]
00eebc11 call 0x10501b1
00eebc16 test al al
00eebc18 je 0xeebe6d
00eebc1e mov ecx 0x1247be8
00eebc23 call 0x1113a35
00eebc28 push -1
```

## Acceptance
The per-RVA result in [acceptance-t310.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t310.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-310` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
