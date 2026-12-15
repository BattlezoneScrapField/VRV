# FUN_00fb9b3b (0x1d9b3b)

- Ticket: T-337
- RVA: `0x1d9b3b` / VA: `0xfb9b3b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 25 instructions
- Body SHA256: `2393b58643776c08e32c2ba7881a686e6c58f83311c23dca871a533ca52c1efd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1d9b3b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d9b3b.txt`

<!-- procedure-contracts: 0x1d9b3b -->

## Observed static contract
- Direct callees observed: 0x1d93d7 (FUN_00fb93d7)
- Direct callers observed (1 total): 0x1dd327 (FUN_00fbd2bc)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:10, mov:6, movzx:1, lea:1, shr:1, add:1, call:1, inc:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xfb93d7

## Supported behavioral claims
This body a 25-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: push:10, mov:6, movzx:1, lea:1, shr:1, add:1, call:1, inc:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1d93d7 (FUN_00fb93d7). Direct callers (sample): 0x1dd327 (FUN_00fbd2bc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d9b3b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00fb9b3b push ebp
00fb9b3c mov ebp esp
00fb9b3e push ecx
00fb9b3f mov edx dword ptr [ebp + 8]
00fb9b42 push esi
00fb9b43 push ecx
00fb9b44 push dword ptr [ebp + 0x10]
00fb9b47 mov al byte ptr [edx]
00fb9b49 mov byte ptr [ebp + 8] al
00fb9b4c movzx esi al
00fb9b4f mov al byte ptr [ecx + 0x23c]
00fb9b55 push ecx
00fb9b56 mov byte ptr [ebp - 4] al
00fb9b59 lea eax [edx + 1]
00fb9b5c push eax
00fb9b5d push dword ptr [ebp + 8]
00fb9b60 shr esi 5
00fb9b63 push dword ptr [ebp - 4]
00fb9b66 add esi dword ptr [ecx + 0x238]
00fb9b6c push esi
00fb9b6d call 0xfb93d7
00fb9b72 inc eax
00fb9b73 pop esi
00fb9b74 leave
00fb9b75 ret 0x10
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
