# FUN_010f9dfa (0x319dfa)

- Ticket: T-272
- RVA: `0x319dfa` / VA: `0x10f9dfa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 257 bytes, decoded 257 bytes, 86 instructions
- Body SHA256: `67004e11a2223edfe7840cf34a855c6ba5336cc23495083afc80a99b87a65355`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-272-0x319dfa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x319dfa.txt`

<!-- procedure-contracts: 0x319dfa -->

## Observed static contract
- Direct callees observed: 0x319c5e (FUN_010f9c5e), 0x319c5e (FUN_010f9c5e), 0x319c5e (FUN_010f9c5e), 0x319c06 (FUN_010f9c06), 0x3165ca (FUN_010f65ca), 0x3165ca (FUN_010f65ca)
- Direct callers observed (18 total): 0x27fbc9 (FUN_0105fba9), 0x27fc9d (FUN_0105fc72), 0x31853d (FUN_010f8478), 0x3187be (FUN_010f8707), 0x31b05c (FUN_010fad55), 0x31b0c5 (FUN_010fad55), 0x31b647 (FUN_010fad55), 0x31dead (FUN_010fde03)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 9, "returns": 1}`
- Mnemonic profile: mov:14, push:11, cmp:6, call:6, pop:5, test:5, movzx:3, movsx:3, add:3, jle:2, lea:2, cmovae:2
- SSE/FPU mnemonics: addss, cvtdq2ps, movsd, subsd
- Stack memory operands: 13
- Image immediates referenced: 0x10f9ea5, 0x10f9e50, 0x10f9c5e, 0x10f9e5d, 0x10f9c5e, 0x10f9e5d, 0x10f9c5e, 0x10f9e9a

## Supported behavioral claims
This body a 86-instruction body over 257 retained bytes with 18 observed direct callers. Mnemonic profile: mov:14, push:11, cmp:6, call:6, pop:5, test:5, movzx:3, movsx:3. Branch census: {"calls_direct": 6, "jumps_conditional": 9, "returns": 1}. Resolved callees (sample): 0x319c5e (FUN_010f9c5e), 0x319c5e (FUN_010f9c5e), 0x319c5e (FUN_010f9c5e), 0x319c06 (FUN_010f9c06), 0x3165ca (FUN_010f65ca), 0x3165ca (FUN_010f65ca). Direct callers (sample): 0x27fbc9 (FUN_0105fba9), 0x27fc9d (FUN_0105fc72), 0x31853d (FUN_010f8478), 0x3187be (FUN_010f8707), 0x31b05c (FUN_010fad55), 0x31b0c5 (FUN_010fad55). SSE/FPU mnemonics: addss, cvtdq2ps, movsd, subsd. These are static observations from the retained linear decode of 0x319dfa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 86 instructions)
```asm
010f9dfa push ebp
010f9dfb mov ebp esp
010f9dfd sub esp 0x18
010f9e00 push ebx
010f9e01 push esi
010f9e02 xor esi esi
010f9e04 mov eax ecx
010f9e06 push edi
010f9e07 mov edi esi
010f9e09 mov dword ptr [ebp - 8] eax
010f9e0c cmp dword ptr [ebp + 0xc] esi
010f9e0f jle 0x10f9ea5
010f9e15 lea ecx [eax + 0xc]
010f9e18 mov edx 0x100
010f9e1d mov dword ptr [ebp - 0x10] ecx
010f9e20 mov eax dword ptr [ebp + 8]
010f9e23 push 0x41
010f9e25 lea eax [eax + edi*2]
010f9e28 movzx ebx word ptr [eax]
010f9e2b cmp bx dx
010f9e2e mov dword ptr [ebp - 0xc] eax
010f9e31 pop eax
010f9e32 cmovae ebx eax
010f9e35 test edi edi
010f9e37 jne 0x10f9e50
010f9e39 push ebx
010f9e3a call 0x10f9c5e
010f9e3f test al al
010f9e41 jns 0x10f9e5d
010f9e43 push ebx
010f9e44 call 0x10f9c5e
010f9e49 movsx esi al
```

## Acceptance
The per-RVA result in [acceptance-t272.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t272.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-272` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
