# FUN_00fba6b8 (0x1da6b8)

- Ticket: T-269
- RVA: `0x1da6b8` / VA: `0xfba6b8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 588 bytes, decoded 588 bytes, 153 instructions
- Body SHA256: `b3f5301164123690aba0a9fa1d6ed90daeeee0b161b2e5effd335d3388aa7c01`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1da6b8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1da6b8.txt`

<!-- procedure-contracts: 0x1da6b8 -->

## Observed static contract
- Direct callees observed: 0x1d6d91 (FUN_00fb6d91), 0x32d6a8 (FUN_0110d6a8), 0x1dcdb9 (FUN_00fbcdb9), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1e06f4 (FUN_00fc06f4), 0x1e07bc (FUN_00fc07bc), 0x1d8e59 (FUN_00fb8e59)
- Direct callers observed (3 total): 0x1da57f (FUN_00fba4f9), 0x1dbf07 (FUN_00fbbe4b), 0x1dc55a (FUN_00fbc4c2)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:42, push:27, add:10, call:8, cmp:6, imul:6, je:5, movzx:4, movd:4, cvtdq2ps:4, mulss:4, cvttss2si:4
- SSE/FPU mnemonics: cvtdq2ps, cvttss2si, movsd, movss, mulss
- Stack memory operands: 26
- Image immediates referenced: 0xfba8fd, 0xfba787, 0xfb6d91, 0xfba787, 0x1185e58, 0x11b20a4, 0x11b22b0, 0x110d6a8

## Supported behavioral claims
This body a 153-instruction body over 588 retained bytes with 3 observed direct callers. Mnemonic profile: mov:42, push:27, add:10, call:8, cmp:6, imul:6, je:5, movzx:4. Branch census: {"calls_direct": 8, "jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1d6d91 (FUN_00fb6d91), 0x32d6a8 (FUN_0110d6a8), 0x1dcdb9 (FUN_00fbcdb9), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1e06f4 (FUN_00fc06f4). Direct callers (sample): 0x1da57f (FUN_00fba4f9), 0x1dbf07 (FUN_00fbbe4b), 0x1dc55a (FUN_00fbc4c2). SSE/FPU mnemonics: cvtdq2ps, cvttss2si, movsd, movss, mulss. These are static observations from the retained linear decode of 0x1da6b8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 153 instructions)
```asm
00fba6b8 push ebp
00fba6b9 mov ebp esp
00fba6bb sub esp 0x18
00fba6be push ebx
00fba6bf push esi
00fba6c0 mov esi dword ptr [ebp + 8]
00fba6c3 mov ebx ecx
00fba6c5 push edi
00fba6c6 cmp esi 0x10
00fba6c9 jge 0xfba8fd
00fba6cf mov edi dword ptr [ebp + 0xc]
00fba6d2 mov ecx edi
00fba6d4 and ecx 0x1ff
00fba6da cmp byte ptr [0x129aa2b] 0
00fba6e1 mov dword ptr [ebp - 8] ecx
00fba6e4 jne 0xfba787
00fba6ea call 0xfb6d91
00fba6ef test eax eax
00fba6f1 je 0xfba787
00fba6f7 imul eax dword ptr [ebp - 8] 0x1f0
00fba6fe imul edx esi 0x3e010
00fba704 mov dword ptr [0xb642060] 0x1185e58
00fba70e mov dword ptr [0xb642058] 0x11b20a4
00fba718 mov dword ptr [0xb64205c] 0x55b
00fba722 mov dword ptr [0xb642064] 3
00fba72c add edx eax
00fba72e mov byte ptr [0xb642069] 1
00fba735 mov ecx dword ptr [ebx + 0x1f0]
00fba73b movzx eax byte ptr [edx + ecx + 0x29]
00fba740 push eax
00fba741 movzx eax byte ptr [edx + ecx + 0x2a]
00fba746 push eax
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
