# FUN_00fbd21b (0x1dd21b)

- Ticket: T-335
- RVA: `0x1dd21b` / VA: `0xfbd21b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 49 instructions
- Body SHA256: `6f7337502c1c56264b369e6deacc4f95981de64bb120317b4cfbd7dabc4cb062`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1dd21b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd21b.txt`

<!-- procedure-contracts: 0x1dd21b -->

## Observed static contract
- Direct callees observed: 0x1dd3ea (FUN_00fbd3ea), 0x1dd3ea (FUN_00fbd3ea), 0x1db527 (FUN_00fbb527)
- Direct callers observed (10 total): 0x1c3830 (FUN_00fa37f0), 0x1d980c (FUN_00fb93d7), 0x1da989 (FUN_00fba904), 0x1dae1f (FUN_00fbad79), 0x1db606 (FUN_00fbb579), 0x1db66f (FUN_00fbb579), 0x1db6f9 (FUN_00fbb579), 0x1db835 (FUN_00fbb579)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:9, call:4, cmp:4, pop:4, xor:2, cmovle:1, test:1, jle:1, jne:1, sub:1, imul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x123d9fc, 0xfbd3ea, 0x123da00, 0xfbd3ea, 0xfbd29b, 0xfbd290, 0xfbb527, 0x11339c0

## Supported behavioral claims
This body a 49-instruction body over 139 retained bytes with 10 observed direct callers. Mnemonic profile: mov:13, push:9, call:4, cmp:4, pop:4, xor:2, cmovle:1, test:1. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1dd3ea (FUN_00fbd3ea), 0x1dd3ea (FUN_00fbd3ea), 0x1db527 (FUN_00fbb527). Direct callers (sample): 0x1c3830 (FUN_00fa37f0), 0x1d980c (FUN_00fb93d7), 0x1da989 (FUN_00fba904), 0x1dae1f (FUN_00fbad79), 0x1db606 (FUN_00fbb579), 0x1db66f (FUN_00fbb579). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd21b; no runtime behavior is claimed.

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
00fbd21b push ebp
00fbd21c mov ebp esp
00fbd21e push ecx
00fbd21f push ebx
00fbd220 push esi
00fbd221 push edi
00fbd222 push dword ptr [0x123d9fc]
00fbd228 mov dword ptr [ebp - 4] ecx
00fbd22b call 0xfbd3ea
00fbd230 push dword ptr [0x123da00]
00fbd236 mov esi eax
00fbd238 call 0xfbd3ea
00fbd23d mov ecx dword ptr [0x129aa58]
00fbd243 mov ebx eax
00fbd245 cmp ebx esi
00fbd247 cmovle ebx esi
00fbd24a xor esi esi
00fbd24c test ecx ecx
00fbd24e jle 0xfbd29b
00fbd250 mov edi esi
00fbd252 mov eax dword ptr [0x129aa54]
00fbd257 cmp dword ptr [edi + eax + 0xc] 5
00fbd25c jne 0xfbd290
00fbd25e mov ecx dword ptr [ebp - 4]
00fbd261 push esi
00fbd262 call 0xfbb527
00fbd267 mov ecx ebx
00fbd269 sub ecx eax
00fbd26b push ecx
00fbd26c call dword ptr [0x11339c0]
00fbd272 pop ecx
00fbd273 mov ecx dword ptr [0x12a8e18]
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
