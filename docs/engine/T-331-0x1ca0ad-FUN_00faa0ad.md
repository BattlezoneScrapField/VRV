# FUN_00faa0ad (0x1ca0ad)

- Ticket: T-331
- RVA: `0x1ca0ad` / VA: `0xfaa0ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 385 bytes, decoded 385 bytes, 133 instructions
- Body SHA256: `240fa311de9e1fdde61e7d21e3d7753e05d4b779639a58d32f7f7e57857b0da1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x1ca0ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca0ad.txt`

<!-- procedure-contracts: 0x1ca0ad -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225)
- Direct callers observed (2 total): 0x1c9535 (FUN_00fa8c86), 0x1ce942 (FUN_00fae88a)
- Branch census: `{"calls_direct": 6, "calls_indirect": 14, "jumps_conditional": 17, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:36, push:24, call:20, je:14, test:12, pop:6, cmp:5, xor:2, inc:2, or:2, jmp:2, and:2
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xfaa22b, 0xfaa18a, 0xfaa1dd, 0xfaa114, 0xfaa124, 0x111344a, 0x111344a, 0xfaa16c

## Supported behavioral claims
This body a 133-instruction body over 385 retained bytes with 2 observed direct callers. Mnemonic profile: mov:36, push:24, call:20, je:14, test:12, pop:6, cmp:5, xor:2. Branch census: {"calls_direct": 6, "calls_indirect": 14, "jumps_conditional": 17, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1c9535 (FUN_00fa8c86), 0x1ce942 (FUN_00fae88a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ca0ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 133 instructions)
```asm
00faa0ad push ebp
00faa0ae mov ebp esp
00faa0b0 push ecx
00faa0b1 push ebx
00faa0b2 mov bl cl
00faa0b4 mov ecx dword ptr [0x129a934]
00faa0ba mov byte ptr [ebp - 1] bl
00faa0bd test ecx ecx
00faa0bf je 0xfaa22b
00faa0c5 mov eax dword ptr [ecx]
00faa0c7 push esi
00faa0c8 xor esi esi
00faa0ca inc esi
00faa0cb push edi
00faa0cc push esi
00faa0cd test bl bl
00faa0cf je 0xfaa18a
00faa0d5 call dword ptr [eax + 0x38]
00faa0d8 mov ecx dword ptr [0x129a928]
00faa0de push esi
00faa0df mov eax dword ptr [ecx]
00faa0e1 call dword ptr [eax + 0x38]
00faa0e4 mov ecx dword ptr [0x129a9ac]
00faa0ea push esi
00faa0eb mov eax dword ptr [ecx]
00faa0ed call dword ptr [eax + 0x38]
00faa0f0 mov ecx dword ptr [0x129a99c]
00faa0f6 test ecx ecx
00faa0f8 je 0xfaa1dd
00faa0fe mov eax dword ptr [ecx]
00faa100 push esi
00faa101 call dword ptr [eax + 0x34]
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
