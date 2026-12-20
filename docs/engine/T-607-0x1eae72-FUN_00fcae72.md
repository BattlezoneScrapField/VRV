# FUN_00fcae72 (0x1eae72)

- Ticket: T-607
- RVA: `0x1eae72` / VA: `0xfcae72`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 146 bytes, decoded 146 bytes, 49 instructions
- Body SHA256: `bb5e59ccaa8f13d430f407776d481e010efb8c8361a60a1be7c8317ed0dacff3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1eae72.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eae72.txt`

<!-- procedure-contracts: 0x1eae72 -->

## Observed static contract
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2), 0x1c4269 (FUN_00fa4269)
- Direct callers observed (2 total): 0x1a5c12 (FUN_00f85ba4), 0x1ea1b6 (FUN_00fc9e6a)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:14, push:8, cmp:5, pop:4, je:2, jge:2, call:2, add:2, sub:1, xor:1, test:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xfcaeff, 0x123da00, 0xfcaef4, 0xfcaef4, 0xfcaef4, 0xfcaebd, 0xf9f1e2, 0x123da00

## Supported behavioral claims
A 49-instruction body over 146 retained bytes with 2 observed direct callers. Mnemonic profile: mov:14, push:8, cmp:5, pop:4, je:2, jge:2, call:2, add:2, sub:1, xor:1, test:1, jle:1. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x1bf1e2 (FUN_00f9f1e2), 0x1c4269 (FUN_00fa4269). Direct callers (sample): 0x1a5c12 (FUN_00f85ba4), 0x1ea1b6 (FUN_00fc9e6a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eae72; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00fcae72 push ebp
00fcae73 mov ebp esp
00fcae75 mov eax dword ptr [0x129aa58]
00fcae7a sub esp 0x10
00fcae7d push ebx
00fcae7e push esi
00fcae7f xor ebx ebx
00fcae81 push edi
00fcae82 mov edi ebx
00fcae84 test eax eax
00fcae86 jle 0xfcaeff
00fcae88 mov esi ebx
00fcae8a cmp edi dword ptr [0x123da00]
00fcae90 je 0xfcaef4
00fcae92 mov ecx dword ptr [0x129aa54]
00fcae98 cmp dword ptr [esi + ecx + 4] ebx
00fcae9c jge 0xfcaef4
00fcae9e cmp dword ptr [esi + ecx + 8] ebx
00fcaea2 jge 0xfcaef4
00fcaea4 cmp byte ptr [0x129a9fb] bl
00fcaeaa je 0xfcaebd
00fcaeac push ecx
00fcaead mov ecx dword ptr [0xb65d1a0]
00fcaeb3 mov eax esp
00fcaeb5 mov dword ptr [eax] ebx
00fcaeb7 call 0xf9f1e2
00fcaebc pop ecx
00fcaebd push dword ptr [0x123da00]
00fcaec3 mov eax dword ptr [0x129aa54]
00fcaec8 lea ecx [ebp - 0x10]
00fcaecb or dword ptr [ebp - 8] 0xffffffff
00fcaecf mov edx 0x11b5910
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
