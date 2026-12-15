# FUN_00ecd85b (0xed85b)

- Ticket: T-332
- RVA: `0xed85b` / VA: `0xecd85b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 618 bytes, decoded 618 bytes, 158 instructions
- Body SHA256: `6c3080e04ddd8fec14693a28896c32e369924f077c129d044a39dc841b566878`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xed85b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xed85b.txt`

<!-- procedure-contracts: 0xed85b -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x68416 (FUN_00e48416), 0x68468 (FUN_00e48468), 0x6850e (FUN_00e4850e), 0x685df (FUN_00e485df), 0x6851b (FUN_00e4851b), 0x121d8 (FUN_00df21d8), 0x1204d (FUN_00df204d)
- Direct callers observed (1 total): 0x119296 (unnamed)
- Branch census: `{"calls_direct": 16, "calls_indirect": 3, "jumps_conditional": 13, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:43, push:23, call:19, lea:13, cmp:9, je:6, add:5, jmp:4, jb:4, stosd:4, test:4, pop:3
- SSE/FPU mnemonics: none
- Stack memory operands: 29
- Image immediates referenced: 0x111f723, 0xe53a29, 0xecda10, 0xecda0e, 0xecd899, 0x11338f8, 0x1190ce4, 0x11338fc

## Supported behavioral claims
This body a 158-instruction body over 618 retained bytes with 1 observed direct callers. Mnemonic profile: mov:43, push:23, call:19, lea:13, cmp:9, je:6, add:5, jmp:4. Branch census: {"calls_direct": 16, "calls_indirect": 3, "jumps_conditional": 13, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x68416 (FUN_00e48416), 0x68468 (FUN_00e48468), 0x6850e (FUN_00e4850e), 0x685df (FUN_00e485df), 0x6851b (FUN_00e4851b). Direct callers (sample): 0x119296 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xed85b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 158 instructions)
```asm
00ecd85b push 0x244
00ecd860 mov eax 0x111f723
00ecd865 call 0xe53a29
00ecd86a mov esi dword ptr [0x14b854c]
00ecd870 xor ebx ebx
00ecd872 mov eax dword ptr [0x14b8550]
00ecd877 push 0x1c
00ecd879 mov dword ptr [0x126ab84] ebx
00ecd87f pop ecx
00ecd880 jmp 0xecda10
00ecd885 cmp byte ptr [esi + 0x18] 0
00ecd889 je 0xecda0e
00ecd88f cmp dword ptr [esi + 0x14] 8
00ecd893 mov eax esi
00ecd895 jb 0xecd899
00ecd897 mov eax dword ptr [esi]
00ecd899 push -1
00ecd89b push eax
00ecd89c lea eax [ebp - 0x218]
00ecd8a2 push 0x104
00ecd8a7 push eax
00ecd8a8 call dword ptr [0x11338f8]
00ecd8ae push -1
00ecd8b0 push 0x1190ce4
00ecd8b5 lea eax [ebp - 0x218]
00ecd8bb push 0x104
00ecd8c0 push eax
00ecd8c1 call dword ptr [0x11338fc]
00ecd8c7 xor eax eax
00ecd8c9 lea edi [ebp - 0x228]
00ecd8cf stosd dword ptr es:[edi] eax
00ecd8d0 lea ecx [ebp - 0x228]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
