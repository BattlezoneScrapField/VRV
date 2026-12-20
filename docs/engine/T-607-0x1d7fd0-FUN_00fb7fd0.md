# FUN_00fb7fd0 (0x1d7fd0)

- Ticket: T-607
- RVA: `0x1d7fd0` / VA: `0xfb7fd0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 330 bytes, decoded 330 bytes, 110 instructions
- Body SHA256: `359d99e7c7931e84ccbb930c5dfa47cd5b790cac909adbad3dc389c12fd89b74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d7fd0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d7fd0.txt`

<!-- procedure-contracts: 0x1d7fd0 -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1d7ec3 (FUN_00fb7ec3), 0x74575 (memcpy), 0x1d843e (FUN_00fb843e), 0x1d86ab (FUN_00fb86ab), 0x1d7e83 (FUN_00fb7e83)
- Direct callers observed (1 total): 0x1c2fec (FUN_00fa2cd0)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 10, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:29, push:14, add:11, call:6, test:6, cmp:5, lea:5, pop:4, movzx:4, js:3, xor:3, jmp:3
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0xfc0187, 0xfb80f9, 0xfb80f9, 0xfb80a8, 0xfb8037, 0xfb8051, 0xfb8051, 0xfb7ec3

## Supported behavioral claims
A 110-instruction body over 330 retained bytes with 1 observed direct caller. Mnemonic profile: mov:29, push:14, add:11, call:6, test:6, cmp:5, lea:5, pop:4, movzx:4, js:3, xor:3, jmp:3. Branch census: {"calls_direct": 6, "jumps_conditional": 10, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187), 0x1d7ec3 (FUN_00fb7ec3), 0x74575 (memcpy), 0x1d843e (FUN_00fb843e), 0x1d86ab (FUN_00fb86ab), 0x1d7e83 (FUN_00fb7e83). Direct callers (sample): 0x1c2fec (FUN_00fa2cd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d7fd0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 110 instructions)
```asm
00fb7fd0 push ebp
00fb7fd1 mov ebp esp
00fb7fd3 sub esp 0x14
00fb7fd6 push ebx
00fb7fd7 push esi
00fb7fd8 push edi
00fb7fd9 mov edi ecx
00fb7fdb push 6
00fb7fdd pop ebx
00fb7fde mov cl byte ptr [edi + 4]
00fb7fe1 call 0xfc0187
00fb7fe6 cmp byte ptr [edi + 3] 0x98
00fb7fea mov dword ptr [ebp - 0x10] eax
00fb7fed sete byte ptr [ebp - 0x14]
00fb7ff1 test eax eax
00fb7ff3 js 0xfb80f9
00fb7ff9 cmp byte ptr [edi + 5] 0
00fb7ffd mov byte ptr [ebp - 1] 0
00fb8001 jbe 0xfb80f9
00fb8007 lea edx [ebx + edi]
00fb800a movzx eax word ptr [edx]
00fb800d mov ecx eax
00fb800f mov esi eax
00fb8011 and esi 0x3fff
00fb8017 test eax 0x4000
00fb801c je 0xfb80a8
00fb8022 xor eax eax
00fb8024 mov dword ptr [ebp - 8] eax
00fb8027 test cx cx
00fb802a jns 0xfb8037
00fb802c mov ecx dword ptr [ebp - 0x10]
00fb802f lea esi [esi + ecx*8]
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
