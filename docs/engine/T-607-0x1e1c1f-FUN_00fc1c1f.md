# FUN_00fc1c1f (0x1e1c1f)

- Ticket: T-607
- RVA: `0x1e1c1f` / VA: `0xfc1c1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 520 bytes, decoded 520 bytes, 130 instructions
- Body SHA256: `84423de00048d6bd32cad9337692acddfdce04f3d11a24686b4805c6da51583e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e1c1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e1c1f.txt`

<!-- procedure-contracts: 0x1e1c1f -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x2af96 (FUN_00e0af96), 0x2c633 (FUN_00e0c633), 0x32d6a8 (FUN_0110d6a8), 0x2b112 (FUN_00e0b112), 0x2bb71 (FUN_00e0bb71), 0x2bb71 (FUN_00e0bb71)
- Direct callers observed (1 total): 0x1e2d7d (FUN_00fc2a8f)
- Branch census: `{"calls_direct": 16, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:39, push:26, call:17, lea:11, pop:6, test:6, jmp:6, je:6, jne:3, cmp:3, xor:2, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x1124bd3, 0xe53a29, 0xe5458d, 0xe0af96, 0x11335d8, 0xfc1c76, 0x11b3ce0, 0xfc1cc5

## Supported behavioral claims
A 130-instruction body over 520 retained bytes with 1 observed direct caller. Mnemonic profile: mov:39, push:26, call:17, lea:11, pop:6, test:6, jmp:6, je:6, jne:3, cmp:3, xor:2, or:1. Branch census: {"calls_direct": 16, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x7458d (memset), 0x2af96 (FUN_00e0af96), 0x2c633 (FUN_00e0c633), 0x32d6a8 (FUN_0110d6a8), 0x2b112 (FUN_00e0b112). Direct callers (sample): 0x1e2d7d (FUN_00fc2a8f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e1c1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 130 instructions)
```asm
00fc1c1f push 0x48
00fc1c21 mov eax 0x1124bd3
00fc1c26 call 0xe53a29
00fc1c2b mov esi ecx
00fc1c2d mov edi dword ptr [ebp + 8]
00fc1c30 lea eax [ebp - 0x54]
00fc1c33 push 0x38
00fc1c35 xor ebx ebx
00fc1c37 push ebx
00fc1c38 push eax
00fc1c39 call 0xe5458d
00fc1c3e lea ecx [ebp - 0x54]
00fc1c41 call 0xe0af96
00fc1c46 push 0x7b
00fc1c48 mov dword ptr [ebp - 4] ebx
00fc1c4b push edi
00fc1c4c mov byte ptr [esi + 0x4c] bl
00fc1c4f call dword ptr [0x11335d8]
00fc1c55 pop ecx
00fc1c56 pop ecx
00fc1c57 test eax eax
00fc1c59 jne 0xfc1c76
00fc1c5b mov dword ptr [0xb64205c] 0x946
00fc1c65 mov dword ptr [0xb642064] 3
00fc1c6f push 0x11b3ce0
00fc1c74 jmp 0xfc1cc5
00fc1c76 mov dword ptr [ebp - 0x1c] eax
00fc1c79 lea ecx [ebp - 0x54]
00fc1c7c mov dword ptr [ebp - 0x18] eax
00fc1c7f lea eax [ebp - 0x1c]
00fc1c82 push eax
00fc1c83 call 0xe0c633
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
