# FUN_00ded79e (0xd79e)

- Ticket: T-335
- RVA: `0xd79e` / VA: `0xded79e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 322 bytes, decoded 322 bytes, 106 instructions
- Body SHA256: `1a8be61ccb53060fe9da3cd685f615a0efa5b3ae1d12845e4ee1ff109b85c1b4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xd79e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd79e.txt`

<!-- procedure-contracts: 0xd79e -->

## Observed static contract
- Direct callees observed: 0xbc59 (FUN_00debc59), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9)
- Direct callers observed (2 total): 0xd6da (FUN_00ded676), 0xd744 (FUN_00ded676)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:56, cmp:12, push:10, jne:8, call:6, jmp:4, pop:4, je:3, jb:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xded7c0, 0xdebc59, 0x1185ec4, 0x1133360, 0xded7ef, 0xded816, 0xded805, 0xded816

## Supported behavioral claims
This body a 106-instruction body over 322 retained bytes with 2 observed direct callers. Mnemonic profile: mov:56, cmp:12, push:10, jne:8, call:6, jmp:4, pop:4, je:3. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 12, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xbc59 (FUN_00debc59), 0xbaf9 (FUN_00debaf9), 0xbab3 (FUN_00debab3), 0xbab3 (FUN_00debab3), 0xbaf9 (FUN_00debaf9). Direct callers (sample): 0xd6da (FUN_00ded676), 0xd744 (FUN_00ded676). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd79e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 106 instructions)
```asm
00ded79e push ebp
00ded79f mov ebp esp
00ded7a1 mov eax dword ptr [0x65edbe8]
00ded7a6 cmp eax 0xaaaaaa9
00ded7ab jb 0xded7c0
00ded7ad push dword ptr [ebp + 0x18]
00ded7b0 call 0xdebc59
00ded7b5 push 0x1185ec4
00ded7ba call dword ptr [0x1133360]
00ded7c0 push esi
00ded7c1 push edi
00ded7c2 mov edi dword ptr [ebp + 0x18]
00ded7c5 inc eax
00ded7c6 mov dword ptr [0x65edbe8] eax
00ded7cb mov eax dword ptr [ebp + 0x10]
00ded7ce mov dword ptr [edi + 4] eax
00ded7d1 mov ecx dword ptr [0x65edbe4]
00ded7d7 cmp eax ecx
00ded7d9 jne 0xded7ef
00ded7db mov dword ptr [ecx + 4] edi
00ded7de mov eax dword ptr [0x65edbe4]
00ded7e3 mov dword ptr [eax] edi
00ded7e5 mov eax dword ptr [0x65edbe4]
00ded7ea mov dword ptr [eax + 8] edi
00ded7ed jmp 0xded816
00ded7ef cmp byte ptr [ebp + 0xc] 0
00ded7f3 je 0xded805
00ded7f5 mov dword ptr [eax] edi
00ded7f7 mov ecx dword ptr [0x65edbe4]
00ded7fd cmp eax dword ptr [ecx]
00ded7ff jne 0xded816
00ded801 mov dword ptr [ecx] edi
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
