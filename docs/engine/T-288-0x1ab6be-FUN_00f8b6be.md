# FUN_00f8b6be (0x1ab6be)

- Ticket: T-288
- RVA: `0x1ab6be` / VA: `0xf8b6be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 413 bytes, decoded 413 bytes, 115 instructions
- Body SHA256: `cf3de64255922773757c6fbbce5f5e18cf861f186856c9cd0122bd6cb1ca6f80`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-288-0x1ab6be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ab6be.txt`

<!-- procedure-contracts: 0x1ab6be -->

## Observed static contract
- Direct callees observed: 0x1ab401 (FUN_00f8b401), 0x1d359a (FUN_00fb359a), 0x1bbc2d (FUN_00f9bc2d), 0x226ef (FUN_00e026ef), 0x1d32b (FUN_00dfd32b), 0x1d5e2c (FUN_00fb5e2c), 0x10825 (FUN_00df0825), 0x1eba04 (FUN_00fcba04)
- Direct callers observed (1 total): 0xe9dbe (FUN_00ec9971)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:34, push:17, call:12, lea:6, pop:6, test:5, cmp:5, and:5, je:4, jne:4, xor:3, add:3
- SSE/FPU mnemonics: none
- Stack memory operands: 22
- Image immediates referenced: 0x123c034, 0xf8b401, 0xf8b84c, 0xf8b84c, 0x123d72c, 0xf8b72e, 0xf8b82d, 0x123d730

## Supported behavioral claims
This body a 115-instruction body over 413 retained bytes with 1 observed direct callers. Mnemonic profile: mov:34, push:17, call:12, lea:6, pop:6, test:5, cmp:5, and:5. Branch census: {"calls_direct": 12, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1ab401 (FUN_00f8b401), 0x1d359a (FUN_00fb359a), 0x1bbc2d (FUN_00f9bc2d), 0x226ef (FUN_00e026ef), 0x1d32b (FUN_00dfd32b), 0x1d5e2c (FUN_00fb5e2c). Direct callers (sample): 0xe9dbe (FUN_00ec9971). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ab6be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 115 instructions)
```asm
00f8b6be push ebp
00f8b6bf mov ebp esp
00f8b6c1 sub esp 0x9c
00f8b6c7 mov eax dword ptr [0x123c034]
00f8b6cc xor eax ebp
00f8b6ce mov dword ptr [ebp - 4] eax
00f8b6d1 push ebx
00f8b6d2 push esi
00f8b6d3 mov esi dword ptr [ebp + 0xc]
00f8b6d6 mov ebx edx
00f8b6d8 push edi
00f8b6d9 mov edi ecx
00f8b6db mov dword ptr [ebp - 0x9c] esi
00f8b6e1 mov ecx dword ptr [ebp + 8]
00f8b6e4 mov dword ptr [ebp - 0x94] ecx
00f8b6ea mov ecx edi
00f8b6ec mov dword ptr [ebp - 0x98] edi
00f8b6f2 call 0xf8b401
00f8b6f7 mov eax dword ptr [ebp - 0x94]
00f8b6fd test eax eax
00f8b6ff je 0xf8b84c
00f8b705 test esi esi
00f8b707 je 0xf8b84c
00f8b70d mov ecx dword ptr [0x123d72c]
00f8b713 cmp ecx edi
00f8b715 je 0xf8b72e
00f8b717 mov eax dword ptr [eax + 0x2e8]
00f8b71d and eax 0xf
00f8b720 cmp ecx eax
00f8b722 jne 0xf8b82d
00f8b728 mov eax dword ptr [ebp - 0x94]
00f8b72e cmp dword ptr [0x123d730] 0
```

## Acceptance
The per-RVA result in [acceptance-t288.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t288.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-288` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
