# FUN_00fc3aa1 (0x1e3aa1)

- Ticket: T-607
- RVA: `0x1e3aa1` / VA: `0xfc3aa1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 40 instructions
- Body SHA256: `c4f5a62c4a71e0f771e0c979110b2666cd187e93b71d45b87ac7ecd7bfe3232b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e3aa1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e3aa1.txt`

<!-- procedure-contracts: 0x1e3aa1 -->

## Observed static contract
- Direct callees observed: 0x294b63 (FUN_01074b63), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (1 total): 0x1dea56 (FUN_00fbe9cf)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:17, push:6, pop:5, movsd:4, lea:2, call:2, sub:1, test:1, jne:1, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 1
- Image immediates referenced: 0x1074b63, 0xfc3b2e, 0x11b37a4, 0x1185e58, 0x11b2e74, 0x110d6a8

## Supported behavioral claims
A 40-instruction body over 147 retained bytes with 1 observed direct caller. Mnemonic profile: mov:17, push:6, pop:5, movsd:4, lea:2, call:2, sub:1, test:1, jne:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x294b63 (FUN_01074b63), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): 0x1dea56 (FUN_00fbe9cf). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1e3aa1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00fc3aa1 push ebp
00fc3aa2 mov ebp esp
00fc3aa4 mov edx dword ptr [ebp + 8]
00fc3aa7 push esi
00fc3aa8 lea esi [ecx + 0x618]
00fc3aae mov byte ptr [0x129a9fe] 1
00fc3ab5 push edi
00fc3ab6 mov eax dword ptr [edx]
00fc3ab8 mov dword ptr [esi] eax
00fc3aba mov eax dword ptr [edx + 4]
00fc3abd mov dword ptr [esi + 4] eax
00fc3ac0 mov ax word ptr [edx + 8]
00fc3ac4 mov word ptr [esi + 8] ax
00fc3ac8 lea eax [ecx + 0x63c]
00fc3ace push eax
00fc3acf sub esp 0x10
00fc3ad2 mov dword ptr [ecx + 0x2c] 3
00fc3ad9 mov ecx dword ptr [ecx + 0x658]
00fc3adf mov edi esp
00fc3ae1 movsd dword ptr es:[edi] dword ptr [esi]
00fc3ae2 movsd dword ptr es:[edi] dword ptr [esi]
00fc3ae3 movsd dword ptr es:[edi] dword ptr [esi]
00fc3ae4 movsd dword ptr es:[edi] dword ptr [esi]
00fc3ae5 call 0x1074b63
00fc3aea test al al
00fc3aec jne 0xfc3b2e
00fc3aee push 0x11b37a4
00fc3af3 push 0xb642054
00fc3af8 mov dword ptr [0xb642060] 0x1185e58
00fc3b02 mov dword ptr [0xb642058] 0x11b2e74
00fc3b0c mov dword ptr [0xb64205c] 0x766
00fc3b16 mov dword ptr [0xb642064] 1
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
