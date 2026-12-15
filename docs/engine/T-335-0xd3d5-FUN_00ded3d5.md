# FUN_00ded3d5 (0xd3d5)

- Ticket: T-335
- RVA: `0xd3d5` / VA: `0xded3d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 641 bytes, decoded 641 bytes, 236 instructions
- Body SHA256: `7084d885f84422b3d48b40e1dd8fce7e25f2913a82fd981711f5f13b5c5b7712`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xd3d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3d5.txt`

<!-- procedure-contracts: 0xd3d5 -->

## Observed static contract
- Direct callees observed: 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3)
- Direct callers observed (13 total): 0xd3bc (FUN_00ded375), 0x1684b (FUN_00df679c), 0x16920 (FUN_00df6871), 0x16a10 (FUN_00df6946), 0x17a30 (FUN_00df7981), 0x1cf06 (FUN_00dfce2a), 0x24c53 (FUN_00e04b8b), 0x25ed2 (FUN_00e05e84)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 38, "jumps_direct": 14, "returns": 1}`
- Mnemonic profile: mov:122, cmp:37, jne:27, jmp:14, je:11, push:10, call:6, pop:3, sub:1, lea:1, test:1, dec:1
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0xded40d, 0xded405, 0xded424, 0xded3f8, 0xded424, 0xded421, 0xded415, 0xded443

## Supported behavioral claims
This body a 236-instruction body over 641 retained bytes with 13 observed direct callers. Mnemonic profile: mov:122, cmp:37, jne:27, jmp:14, je:11, push:10, call:6, pop:3. Branch census: {"calls_direct": 6, "jumps_conditional": 38, "jumps_direct": 14, "returns": 1}. Resolved callees (sample): 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3). Direct callers (sample): 0xd3bc (FUN_00ded375), 0x1684b (FUN_00df679c), 0x16920 (FUN_00df6871), 0x16a10 (FUN_00df6946), 0x17a30 (FUN_00df7981), 0x1cf06 (FUN_00dfce2a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3d5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 236 instructions)
```asm
00ded3d5 push ebp
00ded3d6 mov ebp esp
00ded3d8 sub esp 0xc
00ded3db mov eax dword ptr [ebp + 8]
00ded3de push ebx
00ded3df push esi
00ded3e0 mov dword ptr [ebp - 8] ecx
00ded3e3 mov ebx eax
00ded3e5 lea esi [eax + 8]
00ded3e8 mov edx dword ptr [esi]
00ded3ea mov dword ptr [ebp - 4] esi
00ded3ed cmp byte ptr [edx + 0xd] 0
00ded3f1 je 0xded40d
00ded3f3 mov edx dword ptr [eax + 4]
00ded3f6 jmp 0xded405
00ded3f8 cmp eax dword ptr [edx + 8]
00ded3fb jne 0xded424
00ded3fd mov eax edx
00ded3ff mov dword ptr [ebp + 8] eax
00ded402 mov edx dword ptr [edx + 4]
00ded405 cmp byte ptr [edx + 0xd] 0
00ded409 je 0xded3f8
00ded40b jmp 0xded424
00ded40d mov esi dword ptr [edx]
00ded40f cmp byte ptr [esi + 0xd] 0
00ded413 jne 0xded421
00ded415 mov eax dword ptr [esi]
00ded417 mov edx esi
00ded419 mov esi eax
00ded41b cmp byte ptr [eax + 0xd] 0
00ded41f je 0xded415
00ded421 mov esi dword ptr [ebp - 4]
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
