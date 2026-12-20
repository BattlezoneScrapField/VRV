# FUN_00fcc91e (0x1ec91e)

- Ticket: T-607
- RVA: `0x1ec91e` / VA: `0xfcc91e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 2523 bytes, decoded 2523 bytes, 610 instructions
- Body SHA256: `8fe938a3972ceab26d8a78c7a4856d44055a1b9df4a1a73a8388853f4363de01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ec91e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ec91e.txt`

<!-- procedure-contracts: 0x1ec91e -->

## Observed static contract
- Direct callees observed: 0xe692 (FUN_00dee692), 0x1bf1e2 (FUN_00f9f1e2), 0x1dcdb9 (FUN_00fbcdb9), 0x192897 (FUN_00f72897), 0x22273e (FUN_0100273e), 0x222a6b (FUN_01002a6b), 0x22273e (FUN_0100273e), 0x1ead2a (FUN_00fcad2a)
- Direct callers observed (1 total): 0x1d45ce (FUN_00fb451e)
- Branch census: `{"calls_direct": 81, "jumps_conditional": 38, "jumps_direct": 8, "returns": 1}`
- Mnemonic profile: mov:196, push:114, call:81, lea:41, cmp:31, pop:31, add:21, je:20, xor:18, jmp:8, test:7, jne:7
- SSE/FPU mnemonics: none
- Stack memory operands: 42
- Image immediates referenced: 0x123c034, 0xfcc985, 0xdee692, 0xf9f1e2, 0x11b60e0, 0xfbcdb9, 0xfcc987, 0x123d730

## Supported behavioral claims
A 610-instruction body over 2523 retained bytes with 1 observed direct caller. Mnemonic profile: mov:196, push:114, call:81, lea:41, cmp:31, pop:31, add:21, je:20, xor:18, jmp:8, test:7, jne:7. Branch census: {"calls_direct": 81, "jumps_conditional": 38, "jumps_direct": 8, "returns": 1}. Resolved callees (sample): 0xe692 (FUN_00dee692), 0x1bf1e2 (FUN_00f9f1e2), 0x1dcdb9 (FUN_00fbcdb9), 0x192897 (FUN_00f72897), 0x22273e (FUN_0100273e), 0x222a6b (FUN_01002a6b). Direct callers (sample): 0x1d45ce (FUN_00fb451e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ec91e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 610 instructions)
```asm
00fcc91e push ebp
00fcc91f mov ebp esp
00fcc921 and esp 0xfffffff8
00fcc924 sub esp 0x220
00fcc92a mov eax dword ptr [0x123c034]
00fcc92f xor eax esp
00fcc931 mov dword ptr [esp + 0x21c] eax
00fcc938 cmp byte ptr [0x129aa2b] 0
00fcc93f mov eax dword ptr [0x12a219c]
00fcc944 push esi
00fcc945 push edi
00fcc946 mov dword ptr [esp + 0x14] eax
00fcc94a je 0xfcc985
00fcc94c push dword ptr [0xb65d0cc]
00fcc952 lea eax [esp + 0x24]
00fcc956 push eax
00fcc957 call 0xdee692
00fcc95c pop ecx
00fcc95d mov eax esp
00fcc95f lea ecx [esp + 0x24]
00fcc963 xor edi edi
00fcc965 mov dword ptr [eax] edi
00fcc967 call 0xf9f1e2
00fcc96c mov ecx dword ptr [0x12a1a50]
00fcc972 mov dword ptr [esp] 0x190
00fcc979 push 0x11b60e0
00fcc97e call 0xfbcdb9
00fcc983 jmp 0xfcc987
00fcc985 xor edi edi
00fcc987 cmp dword ptr [0x123d730] 0
00fcc98e je 0xfcc997
00fcc990 xor ecx ecx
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
