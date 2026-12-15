# FUN_00ebce02 (0xdce02)

- Ticket: T-338
- RVA: `0xdce02` / VA: `0xebce02`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 123 bytes, decoded 123 bytes, 27 instructions
- Body SHA256: `bc5b28642446ea4763e894b726c2d66b122dc4cad3d93d882f9569eb83cc4a09`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdce02.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdce02.txt`

<!-- procedure-contracts: 0xdce02 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2}`
- Mnemonic profile: mov:9, cmp:2, jne:2, movss:2, mulss:2, jmp:2, push:1, call:1, test:1, je:1, addss:1, cvttss2si:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xebce75, 0xf36c88, 0xebce4d, 0xebce4d, 0x11fd5e4, 0xebce63, 0x11fd520, 0x11fd1d4

## Supported behavioral claims
This body a 27-instruction body over 123 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, cmp:2, jne:2, movss:2, mulss:2, jmp:2, push:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xdce02; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00ebce02 push esi
00ebce03 mov esi ecx
00ebce05 mov ecx dword ptr [esi + 0x34]
00ebce08 mov eax dword ptr [ecx + 0x478]
00ebce0e cmp byte ptr [eax + 0x16df] 0
00ebce15 jne 0xebce75
00ebce17 mov ecx dword ptr [ecx + 0x428]
00ebce1d call 0xf36c88
00ebce22 test eax eax
00ebce24 je 0xebce4d
00ebce26 mov eax dword ptr [eax + 0x478]
00ebce2c cmp dword ptr [eax + 0x20] 0x41504300
00ebce33 jne 0xebce4d
00ebce35 mov ecx dword ptr [0x12a8e18]
00ebce3b movss xmm0 dword ptr [ecx + 0xc8]
00ebce43 mulss xmm0 dword ptr [0x11fd5e4]
00ebce4b jmp 0xebce63
00ebce4d mov ecx dword ptr [0x12a8e18]
00ebce53 movss xmm0 dword ptr [ecx + 0xc8]
00ebce5b mulss xmm0 dword ptr [0x11fd520]
00ebce63 addss xmm0 dword ptr [0x11fd1d4]
00ebce6b cvttss2si eax xmm0
00ebce6f add eax dword ptr [ecx + 0x60]
00ebce72 mov dword ptr [esi + 0x5c] eax
00ebce75 mov ecx esi
00ebce77 pop esi
00ebce78 jmp 0xec279a
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
