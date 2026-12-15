# FUN_00deca1e (0xca1e)

- Ticket: T-335
- RVA: `0xca1e` / VA: `0xdeca1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 20 instructions
- Body SHA256: `d929a45fab1aca0d8b6471344de1f45745f056c5a8ad238a9fa42491c4e3e300`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xca1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca1e.txt`

<!-- procedure-contracts: 0xca1e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (48 total): 0xca5c (FUN_00deca48), 0x1dd2f (FUN_00dfdd26), 0xa46b0 (FUN_00e845c5), 0xa46d4 (FUN_00e845c5), 0xa4863 (FUN_00e845c5), 0xa497f (FUN_00e8490d), 0xa4b52 (FUN_00e84a0e), 0xa4b76 (FUN_00e84a0e)
- Branch census: `{"jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:5, test:3, push:2, xor:2, pop:2, je:1, js:1, inc:1, shl:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeca3f, 0xdeca3f, 0xdeca41

## Supported behavioral claims
This body a 20-instruction body over 42 retained bytes with 48 observed direct callers. Mnemonic profile: mov:5, test:3, push:2, xor:2, pop:2, je:1, js:1, inc:1. Branch census: {"jumps_conditional": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xca5c (FUN_00deca48), 0x1dd2f (FUN_00dfdd26), 0xa46b0 (FUN_00e845c5), 0xa46d4 (FUN_00e845c5), 0xa4863 (FUN_00e845c5), 0xa497f (FUN_00e8490d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca1e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00deca1e push ebp
00deca1f mov ebp esp
00deca21 push esi
00deca22 mov esi dword ptr [ecx + 0x49c]
00deca28 test esi esi
00deca2a je 0xdeca3f
00deca2c mov ecx dword ptr [ebp + 8]
00deca2f test ecx ecx
00deca31 js 0xdeca3f
00deca33 xor edx edx
00deca35 inc edx
00deca36 mov eax edx
00deca38 shl eax cl
00deca3a test dword ptr [esi + 0x14] eax
00deca3d jne 0xdeca41
00deca3f xor dl dl
00deca41 mov al dl
00deca43 pop esi
00deca44 pop ebp
00deca45 ret 4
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
