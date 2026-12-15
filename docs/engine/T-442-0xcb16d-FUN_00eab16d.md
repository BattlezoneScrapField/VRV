# FUN_00eab16d (0xcb16d)

- Ticket: T-442
- RVA: `0xcb16d` / VA: `0xeab16d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `ce2ef7443eb81522f6c1dbfc1b84cfa39c0f0ad4fc06083e04b174451e443d57`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-442-0xcb16d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb16d.txt`

<!-- procedure-contracts: 0xcb16d -->

## Observed static contract
- Direct callees observed: 0xc358a (FUN_00ea358a), 0x22211b (FUN_0100211b)
- Direct callers observed (1 total): 0xcb248 (FUN_00eab208)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:7, call:2, pop:2, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xea358a, 0x118b024, 0x100211b

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:7, call:2, pop:2, and:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xc358a (FUN_00ea358a), 0x22211b (FUN_0100211b). Direct callers (sample): 0xcb248 (FUN_00eab208). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb16d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00eab16d push ebp
00eab16e mov ebp esp
00eab170 push ecx
00eab171 push esi
00eab172 mov esi dword ptr [ebp + 8]
00eab175 push edi
00eab176 push 1
00eab178 push dword ptr [ebp + 0xc]
00eab17b mov edi ecx
00eab17d push esi
00eab17e mov dword ptr [ebp - 4] edi
00eab181 call 0xea358a
00eab186 mov dword ptr [edi] 0x118b024
00eab18c mov dword ptr [edi + 0x170] esi
00eab192 call 0x100211b
00eab197 and eax 7
00eab19a mov dword ptr [edi + 0x174] eax
00eab1a0 mov eax edi
00eab1a2 pop edi
00eab1a3 pop esi
00eab1a4 leave
00eab1a5 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t442.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t442.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-442` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
