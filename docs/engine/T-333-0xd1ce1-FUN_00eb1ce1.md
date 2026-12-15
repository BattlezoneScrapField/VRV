# FUN_00eb1ce1 (0xd1ce1)

- Ticket: T-333
- RVA: `0xd1ce1` / VA: `0xeb1ce1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 304 bytes, decoded 304 bytes, 98 instructions
- Body SHA256: `70afb359217e4277c281e062f3744e6255296d83370e6845b74efa5e4dfb6f3e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd1ce1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd1ce1.txt`

<!-- procedure-contracts: 0xd1ce1 -->

## Observed static contract
- Direct callees observed: 0xd10c6 (FUN_00eb10c6), 0xe0866 (FUN_00ec0866), 0x156c88 (FUN_00f36c88), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x156a15 (FUN_00f36a15), 0xe17b4 (FUN_00ec17b4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 15, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:29, push:12, je:8, jmp:8, sub:7, jne:7, call:7, pop:6, cmp:5, test:3, xor:3, dec:2
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb1dfe, 0xeb1dc1, 0xeb1d66, 0xeb1d66, 0xeb1e05, 0xeb10c6, 0xeb1d2f, 0xec0866

## Supported behavioral claims
This body a 98-instruction body over 304 retained bytes with 0 observed direct callers. Mnemonic profile: mov:29, push:12, je:8, jmp:8, sub:7, jne:7, call:7, pop:6. Branch census: {"calls_direct": 7, "jumps_conditional": 15, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0xd10c6 (FUN_00eb10c6), 0xe0866 (FUN_00ec0866), 0x156c88 (FUN_00f36c88), 0xe0866 (FUN_00ec0866), 0xe0866 (FUN_00ec0866), 0x156a15 (FUN_00f36a15). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd1ce1; no runtime behavior is claimed.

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
00eb1ce1 push ebp
00eb1ce2 mov ebp esp
00eb1ce4 mov eax dword ptr [ebp + 8]
00eb1ce7 push esi
00eb1ce8 mov esi ecx
00eb1cea sub eax 0
00eb1ced je 0xeb1dfe
00eb1cf3 sub eax 1
00eb1cf6 je 0xeb1dc1
00eb1cfc dec eax
00eb1cfd sub eax 1
00eb1d00 je 0xeb1d66
00eb1d02 sub eax 4
00eb1d05 je 0xeb1d66
00eb1d07 sub eax 0xd
00eb1d0a jne 0xeb1e05
00eb1d10 call 0xeb10c6
00eb1d15 test eax eax
00eb1d17 jne 0xeb1d2f
00eb1d19 push ecx
00eb1d1a mov ecx dword ptr [esi + 0x34]
00eb1d1d xor dl dl
00eb1d1f push 0x16
00eb1d21 call 0xec0866
00eb1d26 mov dword ptr [esi + 0x24] 3
00eb1d2d jmp 0xeb1da4
00eb1d2f mov edx dword ptr [eax + 0x2ec]
00eb1d35 mov ecx dword ptr [esi + 0x34]
00eb1d38 cmp edx 0xb
00eb1d3b jne 0xeb1d4b
00eb1d3d mov eax dword ptr [eax + 0x2e0]
00eb1d43 mov dword ptr [ecx + 0x45c] eax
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
