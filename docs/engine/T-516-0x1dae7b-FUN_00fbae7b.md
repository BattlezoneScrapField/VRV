# FUN_00fbae7b (0x1dae7b)

- Ticket: T-516
- RVA: `0x1dae7b` / VA: `0xfbae7b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 21 instructions
- Body SHA256: `4be7ddf9ac4118e00005c457aaad2db45e72b82d3a6b7b4361de4009f6ca4f74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x1dae7b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dae7b.txt`

<!-- procedure-contracts: 0x1dae7b -->

## Observed static contract
- Direct callees observed: 0x1bc406 (FUN_00f9c406), 0x74575 (memcpy), 0x1d8c57 (FUN_00fb8c57)
- Direct callers observed (1 total): 0x1dae0f (FUN_00fbad79)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:8, mov:5, call:3, pop:2, add:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xf9c406, 0xe54575, 0xfb8c57

## Supported behavioral claims
A 21-instruction body over 58 retained bytes with 1 observed direct caller. Mnemonic profile: push:8, mov:5, call:3, pop:2, add:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x1bc406 (FUN_00f9c406), 0x74575 (memcpy), 0x1d8c57 (FUN_00fb8c57). Direct callers (sample): 0x1dae0f (FUN_00fbad79). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dae7b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00fbae7b push ebp
00fbae7c mov ebp esp
00fbae7e push esi
00fbae7f mov ecx 0x88
00fbae84 call 0xf9c406
00fbae89 push dword ptr [ebp + 0xc]
00fbae8c mov esi eax
00fbae8e push dword ptr [ebp + 8]
00fbae91 push esi
00fbae92 call 0xe54575
00fbae97 add esp 0xc
00fbae9a mov byte ptr [esi + 3] 0x88
00fbae9e xor eax eax
00fbaea0 mov word ptr [esi + 1] ax
00fbaea4 push dword ptr [ebp + 0x10]
00fbaea7 push dword ptr [ebp + 0xc]
00fbaeaa push esi
00fbaeab call 0xfb8c57
00fbaeb0 pop esi
00fbaeb1 pop ebp
00fbaeb2 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
