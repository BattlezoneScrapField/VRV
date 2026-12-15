# FUN_00eb0ea9 (0xd0ea9)

- Ticket: T-333
- RVA: `0xd0ea9` / VA: `0xeb0ea9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 304 bytes, decoded 304 bytes, 98 instructions
- Body SHA256: `d96f8b070b8d17e6e7033d8a6ddf58b4e89602690dfb60a04539e28f646ca34c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd0ea9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd0ea9.txt`

<!-- procedure-contracts: 0xd0ea9 -->

## Observed static contract
- Direct callees observed: 0xd029a (FUN_00eb029a), 0xe0866 (FUN_00ec0866), 0x156c88 (FUN_00f36c88), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x156a15 (FUN_00f36a15), 0xe17b4 (FUN_00ec17b4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 15, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:29, push:12, je:8, jmp:8, sub:7, jne:7, call:7, pop:6, cmp:5, test:3, xor:3, dec:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb0fc6, 0xeb0f89, 0xeb0f2e, 0xeb0f2e, 0xeb0fcd, 0xeb029a, 0xeb0ef7, 0xec0866

## Supported behavioral claims
This body a 98-instruction body over 304 retained bytes with 0 observed direct callers. Mnemonic profile: mov:29, push:12, je:8, jmp:8, sub:7, jne:7, call:7, pop:6. Branch census: {"calls_direct": 7, "jumps_conditional": 15, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0xd029a (FUN_00eb029a), 0xe0866 (FUN_00ec0866), 0x156c88 (FUN_00f36c88), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x156a15 (FUN_00f36a15). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd0ea9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 98 instructions)
```asm
00eb0ea9 push ebp
00eb0eaa mov ebp esp
00eb0eac mov eax dword ptr [ebp + 8]
00eb0eaf push esi
00eb0eb0 mov esi ecx
00eb0eb2 sub eax 0
00eb0eb5 je 0xeb0fc6
00eb0ebb sub eax 1
00eb0ebe je 0xeb0f89
00eb0ec4 dec eax
00eb0ec5 sub eax 1
00eb0ec8 je 0xeb0f2e
00eb0eca sub eax 4
00eb0ecd je 0xeb0f2e
00eb0ecf sub eax 0xd
00eb0ed2 jne 0xeb0fcd
00eb0ed8 call 0xeb029a
00eb0edd test eax eax
00eb0edf jne 0xeb0ef7
00eb0ee1 push ecx
00eb0ee2 mov ecx dword ptr [esi + 0x34]
00eb0ee5 xor dl dl
00eb0ee7 push 0x16
00eb0ee9 call 0xec0866
00eb0eee mov dword ptr [esi + 0x24] 3
00eb0ef5 jmp 0xeb0f6c
00eb0ef7 mov edx dword ptr [eax + 0x2ec]
00eb0efd mov ecx dword ptr [esi + 0x34]
00eb0f00 cmp edx 0xb
00eb0f03 jne 0xeb0f13
00eb0f05 mov eax dword ptr [eax + 0x2e0]
00eb0f0b mov dword ptr [ecx + 0x45c] eax
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
