# FUN_00fbbfa1 (0x1dbfa1)

- Ticket: T-607
- RVA: `0x1dbfa1` / VA: `0xfbbfa1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 650 bytes, decoded 650 bytes, 194 instructions
- Body SHA256: `29a4068dbfebb5af1af8da226ef003579543ba121ff3b76e8db1436ee4738b89`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dbfa1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dbfa1.txt`

<!-- procedure-contracts: 0x1dbfa1 -->

## Observed static contract
- Direct callees observed: 0x1d78f6 (FUN_00fb78f6), 0x1dd416 (FUN_00fbd416), 0x1d78f6 (FUN_00fb78f6), 0x1dcdb9 (FUN_00fbcdb9), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x1df4dd (FUN_00fbf4dd)
- Direct callers observed (1 total): 0x1d0b92 (FUN_00fb096a)
- Branch census: `{"calls_direct": 13, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:50, push:26, cmp:15, call:13, test:12, pop:10, add:10, je:8, and:6, sub:5, jle:5, jl:5
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 36
- Image immediates referenced: 0xfbc222, 0xfbc222, 0x123da00, 0xfbc00c, 0xfb78f6, 0xfbc020, 0xfbbff9, 0xfbc222

## Supported behavioral claims
A 194-instruction body over 650 retained bytes with 1 observed direct caller. Mnemonic profile: mov:50, push:26, cmp:15, call:13, test:12, pop:10, add:10, je:8, and:6, sub:5, jle:5, jl:5. Branch census: {"calls_direct": 13, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x1d78f6 (FUN_00fb78f6), 0x1dd416 (FUN_00fbd416), 0x1d78f6 (FUN_00fb78f6), 0x1dcdb9 (FUN_00fbcdb9), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): 0x1d0b92 (FUN_00fb096a). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0x1dbfa1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 194 instructions)
```asm
00fbbfa1 push ebp
00fbbfa2 mov ebp esp
00fbbfa4 and esp 0xfffffff8
00fbbfa7 sub esp 0x24
00fbbfaa mov edx dword ptr [ebp + 8]
00fbbfad mov eax 0x96
00fbbfb2 sub edx dword ptr [0xb6d8e8c]
00fbbfb8 push ebx
00fbbfb9 mov bl byte ptr [0x129aa0d]
00fbbfbf push esi
00fbbfc0 push edi
00fbbfc1 push 0x23
00fbbfc3 test bl bl
00fbbfc5 mov dword ptr [esp + 0x14] ecx
00fbbfc9 pop ecx
00fbbfca cmovne eax ecx
00fbbfcd cmp edx eax
00fbbfcf jb 0xfbc222
00fbbfd5 mov edi dword ptr [0x12a8e18]
00fbbfdb xor edx edx
00fbbfdd mov eax dword ptr [edi + 0x68]
00fbbfe0 mov dword ptr [esp + 0x14] eax
00fbbfe4 cmp dword ptr [0x129aa58] edx
00fbbfea jle 0xfbc222
00fbbff0 mov esi dword ptr [0x129aa54]
00fbbff6 add esi 0xc
00fbbff9 cmp edx dword ptr [0x123da00]
00fbbfff je 0xfbc00c
00fbc001 mov ecx dword ptr [esi]
00fbc003 call 0xfb78f6
00fbc008 test al al
00fbc00a jne 0xfbc020
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
