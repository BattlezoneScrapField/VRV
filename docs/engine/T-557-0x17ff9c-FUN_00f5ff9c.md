# FUN_00f5ff9c (0x17ff9c)

- Ticket: T-557
- RVA: `0x17ff9c` / VA: `0xf5ff9c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 130 bytes, decoded 130 bytes, 34 instructions
- Body SHA256: `765c5388d5bc39166f764b81f560e1ed7a4d9299f0e415b73077f7a33c8e9e1a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-557-0x17ff9c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17ff9c.txt`

<!-- procedure-contracts: 0x17ff9c -->

## Observed static contract
- Direct callees observed: 0x1326f4 (FUN_00f126f4)
- Direct callers observed (1 total): 0x467c (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:8, stosd:5, pop:3, call:1, xor:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a57a0, 0xf126f4, 0x11a57ac

## Supported behavioral claims
A 34-instruction body over 130 retained bytes with 1 observed direct caller. Mnemonic profile: mov:14, push:8, stosd:5, pop:3, call:1, xor:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1326f4 (FUN_00f126f4). Direct callers (sample): 0x467c (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17ff9c; no runtime behavior is claimed.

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
00f5ff9c push ebp
00f5ff9d mov ebp esp
00f5ff9f push ecx
00f5ffa0 push esi
00f5ffa1 push edi
00f5ffa2 push 8
00f5ffa4 push 0x11a57a0
00f5ffa9 mov esi 0x15d5830
00f5ffae push 0x53494c4f
00f5ffb3 mov ecx esi
00f5ffb5 call 0xf126f4
00f5ffba xor eax eax
00f5ffbc mov dword ptr [0x15d5830] 0x11a57ac
00f5ffc6 mov edi 0x15d7f80
00f5ffcb push 3
00f5ffcd pop ecx
00f5ffce stosd dword ptr es:[edi] eax
00f5ffcf stosd dword ptr es:[edi] eax
00f5ffd0 stosd dword ptr es:[edi] eax
00f5ffd1 stosd dword ptr es:[edi] eax
00f5ffd2 stosd dword ptr es:[edi] eax
00f5ffd3 mov eax esi
00f5ffd5 pop edi
00f5ffd6 mov word ptr [0x15d6f08] 0x101
00f5ffdf mov dword ptr [0x15d5ea4] ecx
00f5ffe5 mov dword ptr [0x15d5ea8] ecx
00f5ffeb mov dword ptr [0x15d7f80] 0x41200000
00f5fff5 mov dword ptr [0x15d7f84] 0x41200000
00f5ffff mov dword ptr [0x15d7f88] 0xa
00f60009 mov word ptr [0x15d7f8c] 1
00f60012 mov byte ptr [0x15d7f90] 1
00f60019 pop esi
```

## Acceptance
The per-RVA result in [acceptance-t557.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t557.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-557` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
