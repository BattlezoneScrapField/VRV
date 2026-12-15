# FUN_00fcfb0d (0x1efb0d)

- Ticket: T-309
- RVA: `0x1efb0d` / VA: `0xfcfb0d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 200 bytes, decoded 200 bytes, 77 instructions
- Body SHA256: `c9d030c40e5166de473496a05bec25f5c446100c12ff61f2c23870f29f867425`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1efb0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1efb0d.txt`

<!-- procedure-contracts: 0x1efb0d -->

## Observed static contract
- Direct callees observed: 0x1ef93e (FUN_00fcf93e), 0x72e4c (__security_check_cookie)
- Direct callers observed (4 total): 0x134898 (FUN_00f1486e), 0x135612 (FUN_00f155f9), 0x204634 (FUN_00fe45d3), 0x2422fb (FUN_010222b9)
- Branch census: `{"calls_direct": 2, "calls_indirect": 7, "returns": 1}`
- Mnemonic profile: push:29, mov:23, call:9, lea:7, pop:4, xor:2, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123c034, 0x11b66e4, 0x11b66f0, 0x11b66fc, 0x11b6708, 0x11b6714, 0x11b671c, 0x11b6728

## Supported behavioral claims
This body a 77-instruction body over 200 retained bytes with 4 observed direct callers. Mnemonic profile: push:29, mov:23, call:9, lea:7, pop:4, xor:2, and:1, leave:1. Branch census: {"calls_direct": 2, "calls_indirect": 7, "returns": 1}. Resolved callees (sample): 0x1ef93e (FUN_00fcf93e), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x134898 (FUN_00f1486e), 0x135612 (FUN_00f155f9), 0x204634 (FUN_00fe45d3), 0x2422fb (FUN_010222b9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1efb0d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 77 instructions)
```asm
00fcfb0d push ebp
00fcfb0e mov ebp esp
00fcfb10 push ecx
00fcfb11 push ecx
00fcfb12 mov eax dword ptr [0x123c034]
00fcfb17 xor eax ebp
00fcfb19 mov dword ptr [ebp - 4] eax
00fcfb1c push ebx
00fcfb1d push esi
00fcfb1e mov esi dword ptr [ebp + 8]
00fcfb21 push edi
00fcfb22 mov edi ecx
00fcfb24 mov ecx esi
00fcfb26 push 0x11b66e4
00fcfb2b mov edx dword ptr [esi]
00fcfb2d push 4
00fcfb2f mov al byte ptr [edi + 0x24c]
00fcfb35 and al 1
00fcfb37 pop ebx
00fcfb38 mov byte ptr [ebp - 5] al
00fcfb3b lea eax [edi + 0x254]
00fcfb41 push ebx
00fcfb42 push eax
00fcfb43 call dword ptr [edx + 0x34]
00fcfb46 mov edx dword ptr [esi]
00fcfb48 lea eax [edi + 0x258]
00fcfb4e push 0x11b66f0
00fcfb53 push ebx
00fcfb54 push eax
00fcfb55 mov ecx esi
00fcfb57 call dword ptr [edx + 8]
00fcfb5a mov eax dword ptr [esi]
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
