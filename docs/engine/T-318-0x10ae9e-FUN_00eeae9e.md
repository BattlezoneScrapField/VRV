# FUN_00eeae9e (0x10ae9e)

- Ticket: T-318
- RVA: `0x10ae9e` / VA: `0xeeae9e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 531 bytes, decoded 531 bytes, 159 instructions
- Body SHA256: `dd43e06798636b8d457edaed8d9e55cfcbccd2cb81967b08c82a41b4fe369da8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-318-0x10ae9e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10ae9e.txt`

<!-- procedure-contracts: 0x10ae9e -->

## Observed static contract
- Direct callees observed: 0x2c7680 (FUN_010a7680), 0x2cdcc0 (FUN_010adcc0), 0x2cde60 (FUN_010ade60), 0x27254d (FUN_0105254d), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0), 0x2c93e0 (FUN_010a93e0)
- Direct callers observed (5 total): 0x10b526 (FUN_00eeb4ef), 0x10b58d (FUN_00eeb553), 0x10b616 (FUN_00eeb5df), 0x10b6c1 (unnamed), 0x10b7eb (unnamed)
- Branch census: `{"calls_direct": 10, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:54, push:20, cmp:10, call:10, pop:7, lea:6, add:5, je:5, movss:5, test:3, sub:2, jge:2
- SSE/FPU mnemonics: addss, cvtdq2ps, movss, mulss
- Stack memory operands: 45
- Image immediates referenced: 0xeeb0ac, 0xeeb094, 0x10a7680, 0xeeb0ac, 0xeeb0ac, 0x10adcc0, 0xeeb0a4, 0xeeb0a4

## Supported behavioral claims
This body a 159-instruction body over 531 retained bytes with 5 observed direct callers. Mnemonic profile: mov:54, push:20, cmp:10, call:10, pop:7, lea:6, add:5, je:5. Branch census: {"calls_direct": 10, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x2c7680 (FUN_010a7680), 0x2cdcc0 (FUN_010adcc0), 0x2cde60 (FUN_010ade60), 0x27254d (FUN_0105254d), 0x2c76c0 (FUN_010a76c0), 0x32df68 (FUN_0110df68). Direct callers (sample): 0x10b526 (FUN_00eeb4ef), 0x10b58d (FUN_00eeb553), 0x10b616 (FUN_00eeb5df), 0x10b6c1 (unnamed), 0x10b7eb (unnamed). SSE/FPU mnemonics: addss, cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0x10ae9e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 159 instructions)
```asm
00eeae9e push ebp
00eeae9f mov ebp esp
00eeaea1 sub esp 0x3c
00eeaea4 mov eax dword ptr [0x126c0b4]
00eeaea9 push ebx
00eeaeaa mov ebx dword ptr [0x126c0ac]
00eeaeb0 mov dword ptr [ebp - 0x28] ecx
00eeaeb3 mov dword ptr [ebp - 0x24] ebx
00eeaeb6 push esi
00eeaeb7 push edi
00eeaeb8 cmp ebx eax
00eeaeba jge 0xeeb0ac
00eeaec0 mov ecx dword ptr [0x126c0b0]
00eeaec6 push 0x1c
00eeaec8 pop edx
00eeaec9 mov edi dword ptr [0x126c0a8]
00eeaecf mov dword ptr [ebp - 8] edi
00eeaed2 cmp edi ecx
00eeaed4 jge 0xeeb094
00eeaeda lea eax [edi + 0x10]
00eeaedd mov dword ptr [ebp - 0x1c] eax
00eeaee0 push 0
00eeaee2 lea eax [ebp - 0xc]
00eeaee5 mov ecx 0x123
00eeaeea push eax
00eeaeeb lea eax [ebp - 0x38]
00eeaeee push eax
00eeaeef push 7
00eeaef1 call 0x10a7680
00eeaef6 add esp 0x10
00eeaef9 mov dword ptr [ebp - 0x20] eax
00eeaefc cmp dword ptr [ebp - 0xc] 0
```

## Acceptance
The per-RVA result in [acceptance-t318.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t318.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-318` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
