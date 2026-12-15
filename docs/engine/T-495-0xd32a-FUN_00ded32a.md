# FUN_00ded32a (0xd32a)

- Ticket: T-495
- RVA: `0xd32a` / VA: `0xded32a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 34 instructions
- Body SHA256: `4e69b87d1ada7bf92cff53981a89dc21c2e886112190423726ad83ebfb7b7123`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-495-0xd32a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd32a.txt`

<!-- procedure-contracts: 0xd32a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (13 total): 0xae4d7 (FUN_00e8e278), 0x14bc4e (FUN_00f2b966), 0x14d0c0 (FUN_00f2cfc7), 0x15229c (FUN_00f31e54), 0x15230e (FUN_00f31e54), 0x1570d1 (FUN_00f36fa3), 0x1f2f0e (FUN_00fd2e7f), 0x1f2f87 (FUN_00fd2e7f)
- Branch census: `{"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, cmp:5, push:4, pop:4, jae:2, je:2, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xded35e, 0xded353, 0xded357, 0xded349, 0xded369, 0xded36b

## Supported behavioral claims
A 34-instruction body over 75 retained bytes with 13 observed direct callers. Mnemonic profile: mov:14, cmp:5, push:4, pop:4, jae:2, je:2, jne:1, jmp:1, ret:1. Branch census: {"jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xae4d7 (FUN_00e8e278), 0x14bc4e (FUN_00f2b966), 0x14d0c0 (FUN_00f2cfc7), 0x15229c (FUN_00f31e54), 0x15230e (FUN_00f31e54), 0x1570d1 (FUN_00f36fa3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd32a; no runtime behavior is claimed.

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
00ded32a push ebp
00ded32b mov ebp esp
00ded32d mov edx dword ptr [0x65edbe4]
00ded333 mov ecx edx
00ded335 push esi
00ded336 mov esi dword ptr [ebp + 8]
00ded339 push edi
00ded33a mov eax dword ptr [ecx + 4]
00ded33d mov edi dword ptr [ebp + 0xc]
00ded340 cmp byte ptr [eax + 0xd] 0
00ded344 jne 0xded35e
00ded346 push ebx
00ded347 mov ebx dword ptr [edi]
00ded349 cmp dword ptr [eax + 0x10] ebx
00ded34c jae 0xded353
00ded34e mov eax dword ptr [eax + 8]
00ded351 jmp 0xded357
00ded353 mov ecx eax
00ded355 mov eax dword ptr [eax]
00ded357 cmp byte ptr [eax + 0xd] 0
00ded35b je 0xded349
00ded35d pop ebx
00ded35e cmp ecx edx
00ded360 je 0xded369
00ded362 mov eax dword ptr [edi]
00ded364 cmp eax dword ptr [ecx + 0x10]
00ded367 jae 0xded36b
00ded369 mov ecx edx
00ded36b pop edi
00ded36c mov dword ptr [esi] ecx
00ded36e mov eax esi
00ded370 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t495.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t495.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-495` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
