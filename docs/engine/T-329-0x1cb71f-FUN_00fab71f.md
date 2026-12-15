# FUN_00fab71f (0x1cb71f)

- Ticket: T-329
- RVA: `0x1cb71f` / VA: `0xfab71f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 180 bytes, decoded 180 bytes, 66 instructions
- Body SHA256: `6f6dc7e2b801cf527125a32ba874ba9dc26382e71f2be6e9d735aecd21c5ed79`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1cb71f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cb71f.txt`

<!-- procedure-contracts: 0x1cb71f -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1c6bcc (FUN_00fa6bcc), 0x1c63e4 (FUN_00fa63e4)
- Direct callers observed (2 total): 0x1cb6d3 (FUN_00fab59f), 0x1cb6e4 (FUN_00fab59f)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, call:12, push:11, pop:8, and:2, jne:2, inc:2, cmp:2, xor:2, test:2, je:2, bt:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x111344a, 0x111426b, 0x111344a, 0x111426b, 0xfab760, 0xfab766, 0xfab755, 0x111344a

## Supported behavioral claims
This body a 66-instruction body over 180 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, call:12, push:11, pop:8, and:2, jne:2, inc:2, cmp:2. Branch census: {"calls_direct": 12, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1cb6d3 (FUN_00fab59f), 0x1cb6e4 (FUN_00fab59f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cb71f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 66 instructions)
```asm
00fab71f push ebx
00fab720 push esi
00fab721 push edi
00fab722 mov edi ecx
00fab724 mov ebx edx
00fab726 push dword ptr [edi*4 + 0x129b910]
00fab72d call 0x111344a
00fab732 pop ecx
00fab733 mov ecx eax
00fab735 call 0x111426b
00fab73a push dword ptr [0x129b920]
00fab740 mov esi eax
00fab742 call 0x111344a
00fab747 pop ecx
00fab748 mov ecx eax
00fab74a call 0x111426b
00fab74f and esi ebx
00fab751 jne 0xfab760
00fab753 and eax ebx
00fab755 bt eax esi
00fab758 jb 0xfab766
00fab75a inc esi
00fab75b cmp esi 0x20
00fab75e jl 0xfab755
00fab760 xor al al
00fab762 pop edi
00fab763 pop esi
00fab764 pop ebx
00fab765 ret
00fab766 xor eax eax
00fab768 mov ecx esi
00fab76a inc eax
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
