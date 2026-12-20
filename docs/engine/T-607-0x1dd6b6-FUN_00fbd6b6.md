# FUN_00fbd6b6 (0x1dd6b6)

- Ticket: T-607
- RVA: `0x1dd6b6` / VA: `0xfbd6b6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 381 bytes, decoded 381 bytes, 79 instructions
- Body SHA256: `d54b378d8cad157ede123d4290469608777cbe481c33209c68d1f1de55438a0d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1dd6b6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd6b6.txt`

<!-- procedure-contracts: 0x1dd6b6 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x1dd833 (FUN_00fbd833), 0x65205 (FUN_00e45205), 0x32d6a8 (FUN_0110d6a8), 0xaf2c (FUN_00deaf2c), 0x32d6a8 (FUN_0110d6a8), 0x120ed (FUN_00df20ed), 0x739d3 (FUN_00e539d3)
- Direct callers observed (1 total): 0x1de780 (FUN_00fbe763)
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:23, mov:21, call:10, lea:9, cmp:3, add:3, je:2, cmovae:2, pop:2, xor:1, test:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0x1124a1d, 0xe53a29, 0xfbd833, 0x1247376, 0xfbd82d, 0x11aeae8, 0x11b27dc, 0xe45205

## Supported behavioral claims
A 79-instruction body over 381 retained bytes with 1 observed direct caller. Mnemonic profile: push:23, mov:21, call:10, lea:9, cmp:3, add:3, je:2, cmovae:2, pop:2, xor:1, test:1, jmp:1. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x1dd833 (FUN_00fbd833), 0x65205 (FUN_00e45205), 0x32d6a8 (FUN_0110d6a8), 0xaf2c (FUN_00deaf2c), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1de780 (FUN_00fbe763). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd6b6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
00fbd6b6 push 0x434
00fbd6bb mov eax 0x1124a1d
00fbd6c0 call 0xe53a29
00fbd6c5 call 0xfbd833
00fbd6ca cmp byte ptr [0x1247376] 0
00fbd6d1 je 0xfbd82d
00fbd6d7 xor eax eax
00fbd6d9 mov dword ptr [ebp - 0x428] 0xf
00fbd6e3 mov dword ptr [ebp - 0x42c] eax
00fbd6e9 mov byte ptr [ebp - 0x43c] al
00fbd6ef push 1
00fbd6f1 push 0x11aeae8
00fbd6f6 mov dword ptr [ebp - 4] eax
00fbd6f9 lea eax [ebp - 0x43c]
00fbd6ff push 0x11b27dc
00fbd704 push eax
00fbd705 call 0xe45205
00fbd70a cmp dword ptr [ebp - 0x428] 0x10
00fbd711 lea eax [ebp - 0x43c]
00fbd717 push -1
00fbd719 cmovae eax dword ptr [ebp - 0x43c]
00fbd720 push eax
00fbd721 push 0x104
00fbd726 lea eax [ebp - 0x21c]
00fbd72c push eax
00fbd72d lea eax [ebp - 0x440]
00fbd733 push eax
00fbd734 call dword ptr [0x11336f4]
00fbd73a add esp 0x24
00fbd73d mov dword ptr [0xb64205c] 0x688
00fbd747 cmp dword ptr [ebp - 0x428] 0x10
00fbd74e lea eax [ebp - 0x43c]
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
