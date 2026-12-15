# GetQueuedItem (0xd219f)

- Ticket: T-338
- RVA: `0xd219f` / VA: `0xeb219f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 126 bytes, decoded 126 bytes, 43 instructions
- Body SHA256: `0216e25ec9d2c439383a5513fb281134b5d3f586a6f334f77b13b2380755fac5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd219f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd219f.txt`

<!-- procedure-contracts: 0xd219f -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x14d65b (FUN_00f2d65b), 0x12b7db (FUN_00f0b7db)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 4, "returns": 2}`
- Mnemonic profile: mov:8, cmp:7, jne:4, je:4, jmp:4, push:3, call:3, pop:2, ret:2, test:1, xor:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xdeb37d, 0xeb21b2, 0xeb2208, 0xeb21f6, 0xeb21e8, 0xeb21de, 0xeb2204, 0xf2d65b

## Supported behavioral claims
This body a 43-instruction body over 126 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, cmp:7, jne:4, je:4, jmp:4, push:3, call:3, pop:2. Branch census: {"calls_direct": 3, "jumps_conditional": 8, "jumps_direct": 4, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x14d65b (FUN_00f2d65b), 0x12b7db (FUN_00f0b7db). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd219f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00eb219f push ebp
00eb21a0 mov ebp esp
00eb21a2 mov ecx dword ptr [ebp + 8]
00eb21a5 call 0xdeb37d
00eb21aa mov ecx eax
00eb21ac test ecx ecx
00eb21ae jne 0xeb21b2
00eb21b0 pop ebp
00eb21b1 ret
00eb21b2 mov eax dword ptr [ecx + 0x478]
00eb21b8 mov eax dword ptr [eax + 0x20]
00eb21bb cmp eax 0x41524d52
00eb21c0 je 0xeb2208
00eb21c2 cmp eax 0x434e5354
00eb21c7 je 0xeb21f6
00eb21c9 cmp eax 0x434e5454
00eb21ce je 0xeb21e8
00eb21d0 cmp eax 0x46414354
00eb21d5 je 0xeb21de
00eb21d7 cmp eax 0x52435943
00eb21dc jne 0xeb2204
00eb21de push dword ptr [ebp + 0xc]
00eb21e1 call 0xf2d65b
00eb21e6 jmp 0xeb2210
00eb21e8 cmp dword ptr [ebp + 0xc] 0
00eb21ec jne 0xeb2204
00eb21ee mov ecx dword ptr [ecx + 0xa04]
00eb21f4 jmp 0xeb2212
00eb21f6 cmp dword ptr [ebp + 0xc] 0
00eb21fa jne 0xeb2204
00eb21fc mov ecx dword ptr [ecx + 0x934]
00eb2202 jmp 0xeb2212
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
