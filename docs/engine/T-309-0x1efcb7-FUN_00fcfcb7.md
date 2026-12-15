# FUN_00fcfcb7 (0x1efcb7)

- Ticket: T-309
- RVA: `0x1efcb7` / VA: `0xfcfcb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 236 bytes, decoded 236 bytes, 88 instructions
- Body SHA256: `e1a5ef716ac103241bac0d20ac94b9f1c50a0509b3e88ce3e5f0a58c7b03bb78`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1efcb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efcb7.txt`

<!-- procedure-contracts: 0x1efcb7 -->

## Observed static contract
- Direct callees observed: 0x2b8390 (FUN_01098390), 0x1ee978 (FUN_00fce978), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1f0117 (FUN_00fd005c), 0x217a4d (FUN_00ff7a3a)
- Branch census: `{"calls_direct": 3, "calls_indirect": 8, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:32, mov:26, call:11, lea:8, pop:4, xor:2, cmp:1, jne:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x123c034, 0x1098390, 0x11b66dc, 0xfcfd8b, 0x11b66e4, 0x11b66f0, 0x11b66fc, 0x11b6708

## Supported behavioral claims
This body a 88-instruction body over 236 retained bytes with 2 observed direct callers. Mnemonic profile: push:32, mov:26, call:11, lea:8, pop:4, xor:2, cmp:1, jne:1. Branch census: {"calls_direct": 3, "calls_indirect": 8, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2b8390 (FUN_01098390), 0x1ee978 (FUN_00fce978), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1f0117 (FUN_00fd005c), 0x217a4d (FUN_00ff7a3a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1efcb7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 88 instructions)
```asm
00fcfcb7 push ebp
00fcfcb8 mov ebp esp
00fcfcba push ecx
00fcfcbb push ecx
00fcfcbc mov eax dword ptr [0x123c034]
00fcfcc1 xor eax ebp
00fcfcc3 mov dword ptr [ebp - 4] eax
00fcfcc6 push esi
00fcfcc7 mov esi dword ptr [ebp + 8]
00fcfcca push edi
00fcfccb mov edi ecx
00fcfccd call 0x1098390
00fcfcd2 push 0x11b66dc
00fcfcd7 mov byte ptr [ebp - 5] al
00fcfcda lea ecx [ebp - 5]
00fcfcdd mov eax dword ptr [esi]
00fcfcdf push 1
00fcfce1 push ecx
00fcfce2 mov ecx esi
00fcfce4 call dword ptr [eax + 0x4c]
00fcfce7 cmp byte ptr [ebp - 5] 0
00fcfceb jne 0xfcfd8b
00fcfcf1 mov al byte ptr [edi + 0x24c]
00fcfcf7 mov ecx esi
00fcfcf9 mov edx dword ptr [esi]
00fcfcfb and al 1
00fcfcfd push ebx
00fcfcfe push 0x11b66e4
00fcfd03 push 4
00fcfd05 pop ebx
00fcfd06 mov byte ptr [ebp - 6] al
00fcfd09 lea eax [edi + 0x254]
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
