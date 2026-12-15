# FUN_00e0aaf4 (0x2aaf4)

- Ticket: T-379
- RVA: `0x2aaf4` / VA: `0xe0aaf4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 214 bytes, decoded 214 bytes, 61 instructions
- Body SHA256: `458bc17e28ddf08146944c8fa760c1faa648fd23ac22a8571b33366ef75a79cd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-379-0x2aaf4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aaf4.txt`

<!-- procedure-contracts: 0x2aaf4 -->

## Observed static contract
- Direct callees observed: 0x29220e (FUN_0107220e), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8), 0x1e3164 (FUN_00fc3164), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:19, mov:14, call:7, lea:4, xor:3, movzx:2, cmp:2, jne:2, add:2, pop:2, sub:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x11b2e68, 0xe0ab43, 0xe0ab13, 0x107220e, 0x1185e58, 0x11b2e74, 0x10724d2

## Supported behavioral claims
This body a 61-instruction body over 214 retained bytes with 0 observed direct callers. Mnemonic profile: push:19, mov:14, call:7, lea:4, xor:3, movzx:2, cmp:2, jne:2, add:2, pop:2, sub:1, inc:1. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x29220e (FUN_0107220e), 0x2924d2 (FUN_010724d2), 0x2924d2 (FUN_010724d2), 0x32d6a8 (FUN_0110d6a8), 0x1e3164 (FUN_00fc3164), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aaf4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 61 instructions)
```asm
00e0aaf4 push ebp
00e0aaf5 mov ebp esp
00e0aaf7 sub esp 0x104
00e0aafd mov eax dword ptr [0x123c034]
00e0ab02 xor eax ebp
00e0ab04 mov dword ptr [ebp - 4] eax
00e0ab07 push esi
00e0ab08 push edi
00e0ab09 mov edi dword ptr [ebp + 8]
00e0ab0c mov edx 0x11b2e68
00e0ab11 xor ecx ecx
00e0ab13 movzx eax byte ptr [edi + ecx]
00e0ab17 cmp al byte ptr [edx + ecx]
00e0ab1a jne 0xe0ab43
00e0ab1c inc ecx
00e0ab1d cmp ecx 0xa
00e0ab20 jne 0xe0ab13
00e0ab22 push ecx
00e0ab23 mov ecx dword ptr [0x12a21a0]
00e0ab29 lea eax [ebp - 0x104]
00e0ab2f push eax
00e0ab30 push 0
00e0ab32 add ecx 0x63c
00e0ab38 call 0x107220e
00e0ab3d lea edi [ebp - 0x104]
00e0ab43 mov esi dword ptr [ebp + 0xc]
00e0ab46 movzx eax si
00e0ab49 push eax
00e0ab4a push edi
00e0ab4b push ecx
00e0ab4c push 1
00e0ab4e lea ecx [ebp + 0x38]
```

## Acceptance
The per-RVA result in [acceptance-t379.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t379.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-379` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
