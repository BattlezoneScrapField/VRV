# FlagScore (0xd533e)

- Ticket: T-331
- RVA: `0xd533e` / VA: `0xeb533e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 306 bytes, decoded 306 bytes, 88 instructions
- Body SHA256: `9b1f95883318c6e4b2786a71b4c5fe5aa2c4bb7f542a6cc54f3e6a067392ff8c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd533e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd533e.txt`

<!-- procedure-contracts: 0xd533e -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x155399 (FUN_00f35399), 0x10a9e (FUN_00df0a9e), 0x1d60a9 (FUN_00fb60a9), 0x182705 (FUN_00f62705), 0x7458d (memset)
- Direct callers observed (1 total): 0x14e9f0 (FUN_00f2e8e2)
- Branch census: `{"calls_direct": 14, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:23, push:14, call:14, pop:5, test:4, je:4, cmp:3, movss:3, add:3, lea:3, xor:2, jne:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0x123d730, 0xeb5461, 0xf36c88, 0xf36c88, 0xeb5461, 0xeb5461, 0xeb53b0

## Supported behavioral claims
This body a 88-instruction body over 306 retained bytes with 1 observed direct callers. Mnemonic profile: mov:23, push:14, call:14, pop:5, test:4, je:4, cmp:3, movss:3. Branch census: {"calls_direct": 14, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0x2256d5 (FUN_010056d5), 0x155399 (FUN_00f35399), 0x10a9e (FUN_00df0a9e), 0x1d60a9 (FUN_00fb60a9). Direct callers (sample): 0x14e9f0 (FUN_00f2e8e2). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd533e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 88 instructions)
```asm
00eb533e push ebp
00eb533f mov ebp esp
00eb5341 sub esp 0x404
00eb5347 mov eax dword ptr [0x123c034]
00eb534c xor eax ebp
00eb534e mov dword ptr [ebp - 4] eax
00eb5351 cmp dword ptr [0x123d730] 0
00eb5358 mov ecx dword ptr [ebp + 8]
00eb535b push ebx
00eb535c mov ebx dword ptr [ebp + 0xc]
00eb535f push esi
00eb5360 push edi
00eb5361 jne 0xeb5461
00eb5367 call 0xf36c88
00eb536c mov ecx ebx
00eb536e mov esi eax
00eb5370 call 0xf36c88
00eb5375 mov edi eax
00eb5377 test esi esi
00eb5379 je 0xeb5461
00eb537f test edi edi
00eb5381 je 0xeb5461
00eb5387 cmp edi dword ptr [0x126d8c8]
00eb538d jne 0xeb53b0
00eb538f movss xmm1 dword ptr [0x11fd520]
00eb5397 movss xmm0 dword ptr [0x11fd27c]
00eb539f push ecx
00eb53a0 mov eax esp
00eb53a2 mov dword ptr [eax] 0xff00
00eb53a8 call 0x10056d5
00eb53ad add esp 4
00eb53b0 push 0
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
