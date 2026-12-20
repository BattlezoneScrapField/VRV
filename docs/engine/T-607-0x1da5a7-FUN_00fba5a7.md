# FUN_00fba5a7 (0x1da5a7)

- Ticket: T-607
- RVA: `0x1da5a7` / VA: `0xfba5a7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 273 bytes, decoded 273 bytes, 82 instructions
- Body SHA256: `877a4d82cba5757995dabb84ccbabbd15c73a57542103954b057202631d8cb4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1da5a7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da5a7.txt`

<!-- procedure-contracts: 0x1da5a7 -->

## Observed static contract
- Direct callees observed: 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (2 total): 0x1d9be2 (FUN_00fb9b78), 0x1dc161 (FUN_00fbbfa1)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:24, push:21, call:10, cmp:5, add:5, pop:5, jne:3, jge:2, and:2, sub:1, imul:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xfba6b1, 0x123d9fc, 0xfbd3ea, 0xfbd416, 0xdf0844, 0xf9f1e2, 0x123da00, 0xfbd3ea

## Supported behavioral claims
A 82-instruction body over 273 retained bytes with 2 observed direct callers. Mnemonic profile: mov:24, push:21, call:10, cmp:5, add:5, pop:5, jne:3, jge:2, and:2, sub:1, imul:1, lea:1. Branch census: {"calls_direct": 10, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416). Direct callers (sample): 0x1d9be2 (FUN_00fb9b78), 0x1dc161 (FUN_00fbbfa1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1da5a7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 82 instructions)
```asm
00fba5a7 push ebp
00fba5a8 mov ebp esp
00fba5aa sub esp 0x18
00fba5ad push ebx
00fba5ae push esi
00fba5af push edi
00fba5b0 mov edi dword ptr [ebp + 8]
00fba5b3 mov dword ptr [ebp - 4] ecx
00fba5b6 cmp edi 0x10
00fba5b9 jge 0xfba6b1
00fba5bf mov eax dword ptr [0x12a8e18]
00fba5c4 push edi
00fba5c5 imul ebx edi 0xf70
00fba5cb mov esi dword ptr [eax + 0x68]
00fba5ce mov eax dword ptr [0x123d9fc]
00fba5d3 mov dword ptr [ebp + 8] eax
00fba5d6 call 0xfbd3ea
00fba5db push eax
00fba5dc push edi
00fba5dd call 0xfbd416
00fba5e2 push eax
00fba5e3 mov eax dword ptr [0x129aa54]
00fba5e8 add eax 0x14
00fba5eb add eax ebx
00fba5ed push eax
00fba5ee push dword ptr [0xb65d188]
00fba5f4 push 0x129aa60
00fba5f9 call 0xdf0844
00fba5fe add esp 0x10
00fba601 mov ecx 0x129aa60
00fba606 mov eax esp
00fba608 and dword ptr [eax] 0
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
