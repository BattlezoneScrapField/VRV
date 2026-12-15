# FUN_0103ccde (0x25ccde)

- Ticket: T-276
- RVA: `0x25ccde` / VA: `0x103ccde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 138 bytes, decoded 138 bytes, 54 instructions
- Body SHA256: `27742bf60789cfa2dcef66ecca0d6e075192d1797d5396651ced5ef47fb61001`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-276-0x25ccde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x25ccde.txt`

<!-- procedure-contracts: 0x25ccde -->

## Observed static contract
- Direct callees observed: 0x3f47b (FUN_00e1f47b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x25d772 (FUN_0103d61c)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:7, sub:3, pop:3, xor:2, jmp:2, cmp:2, add:2, sar:2, test:2, lea:2, call:2
- SSE/FPU mnemonics: movss
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x103cd02, 0x103cd08, 0x103ccfb, 0x103cd5c, 0x103cd59, 0xe1f47b, 0x103cd2c

## Supported behavioral claims
This body a 54-instruction body over 138 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:7, sub:3, pop:3, xor:2, jmp:2, cmp:2, add:2. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x3f47b (FUN_00e1f47b), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x25d772 (FUN_0103d61c). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x25ccde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 54 instructions)
```asm
0103ccde push ebp
0103ccdf mov ebp esp
0103cce1 sub esp 0x10
0103cce4 mov eax dword ptr [0x123c034]
0103cce9 xor eax ebp
0103cceb mov dword ptr [ebp - 4] eax
0103ccee mov eax dword ptr [0x16bba24]
0103ccf3 mov edx dword ptr [0x16bba28]
0103ccf9 jmp 0x103cd02
0103ccfb cmp dword ptr [eax] ecx
0103ccfd je 0x103cd08
0103ccff add eax 8
0103cd02 cmp eax edx
0103cd04 jne 0x103ccfb
0103cd06 jmp 0x103cd5c
0103cd08 push ebx
0103cd09 push esi
0103cd0a push edi
0103cd0b movss dword ptr [eax + 4] xmm1
0103cd10 mov edi dword ptr [0x16bba28]
0103cd16 mov ebx dword ptr [0x16bba24]
0103cd1c sub edi ebx
0103cd1e sar edi 3
0103cd21 mov esi edi
0103cd23 sar esi 1
0103cd25 test esi esi
0103cd27 jle 0x103cd59
0103cd29 lea ecx [ebx + esi*8]
0103cd2c sub ecx 8
0103cd2f dec esi
0103cd30 mov dword ptr [ebp - 8] ecx
0103cd33 mov edx esi
```

## Acceptance
The per-RVA result in [acceptance-t276.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t276.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-276` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
