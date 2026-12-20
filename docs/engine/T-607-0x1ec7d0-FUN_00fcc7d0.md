# FUN_00fcc7d0 (0x1ec7d0)

- Ticket: T-607
- RVA: `0x1ec7d0` / VA: `0xfcc7d0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 334 bytes, decoded 334 bytes, 95 instructions
- Body SHA256: `e000518f66891fe3aa4cd48648ea7ad0198c55ce86f2507b4c55261d8b3ca785`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ec7d0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ec7d0.txt`

<!-- procedure-contracts: 0x1ec7d0 -->

## Observed static contract
- Direct callees observed: 0x64275 (FUN_00e44275), 0x7458d (memset), 0x226ac (FUN_00e026ac), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1ecffb (FUN_00fcc91e), 0x1ed408 (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 4, "calls_indirect": 10, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: push:34, lea:14, call:14, mov:10, pop:5, add:5, test:4, xor:2, je:2, jne:2, sub:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 19
- Image immediates referenced: 0x123c034, 0x1133720, 0xfcc911, 0x11b60a8, 0x11aafdc, 0x113349c, 0xe44275, 0x1133730

## Supported behavioral claims
A 95-instruction body over 334 retained bytes with 2 observed direct callers. Mnemonic profile: push:34, lea:14, call:14, mov:10, pop:5, add:5, test:4, xor:2, je:2, jne:2, sub:1, leave:1. Branch census: {"calls_direct": 4, "calls_indirect": 10, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x64275 (FUN_00e44275), 0x7458d (memset), 0x226ac (FUN_00e026ac), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1ecffb (FUN_00fcc91e), 0x1ed408 (FUN_00fcd2f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ec7d0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 95 instructions)
```asm
00fcc7d0 push ebp
00fcc7d1 mov ebp esp
00fcc7d3 sub esp 0x84c
00fcc7d9 mov eax dword ptr [0x123c034]
00fcc7de xor eax ebp
00fcc7e0 mov dword ptr [ebp - 4] eax
00fcc7e3 push ebx
00fcc7e4 lea eax [ebp - 0x81c]
00fcc7ea mov dword ptr [ebp - 0x84c] ecx
00fcc7f0 push 0x208
00fcc7f5 push eax
00fcc7f6 mov ebx edx
00fcc7f8 call dword ptr [0x1133720]
00fcc7fe pop ecx
00fcc7ff pop ecx
00fcc800 test eax eax
00fcc802 je 0xfcc911
00fcc808 push 0x11b60a8
00fcc80d push 0x1261fb8
00fcc812 lea eax [ebp - 0x40c]
00fcc818 push 0x11aafdc
00fcc81d push eax
00fcc81e call dword ptr [0x113349c]
00fcc824 lea eax [ebp - 0x40c]
00fcc82a push eax
00fcc82b call 0xe44275
00fcc830 lea eax [ebp - 0x40c]
00fcc836 push eax
00fcc837 call dword ptr [0x1133730]
00fcc83d add esp 0x18
00fcc840 test eax eax
00fcc842 jne 0xfcc903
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
