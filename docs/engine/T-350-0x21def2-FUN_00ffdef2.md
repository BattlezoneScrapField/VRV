# FUN_00ffdef2 (0x21def2)

- Ticket: T-350
- RVA: `0x21def2` / VA: `0xffdef2` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 19 instructions
- Body SHA256: `961f20a7315560105da96b1a66730df3ab68277f0d6790169a4e2037b947d691`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-350-0x21def2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21def2.txt`

<!-- procedure-contracts: 0x21def2 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:1, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): push:7, mov:6, call:2, add:1, xor:1, pop:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0x11b68c4, 0x11be3a4, 0x1133cc8, 0x11be3dc, 0x110d6a8

## Supported behavioral claims
This body a 19-instruction routine with 0 callers. It has 7 push, 6 mov, 2 call, 1 add, 1 xor, 1 pop, 1 ret; the census records 1 direct calls, 1 indirect calls, 1 returns. Resolved callees include 0x32d6a8 (FUN_0110d6a8). The scout census records 19 decoded instructions over 86 body bytes.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

Observed in-family call edges include 0x21cf79 reaches 0x21d941. 0x21ee19 is the largest body at 297 instructions; 0x21f53a has the most callers (36). All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 19)
```asm
00ffdef2 push ebp
00ffdef3 mov ebp esp
00ffdef5 push 0
00ffdef7 push -1
00ffdef9 push dword ptr [ebp + 8]
00ffdefc mov dword ptr [0xb642060] 0x11b68c4
00ffdf06 mov dword ptr [0xb642058] 0x11be3a4
00ffdf10 mov dword ptr [0xb64205c] 0x48
00ffdf1a mov dword ptr [0xb642064] 1
00ffdf24 mov byte ptr [0xb642069] 1
00ffdf2b call dword ptr [0x1133cc8]
00ffdf31 push eax
00ffdf32 push 0x11be3dc
00ffdf37 push 0xb642054
00ffdf3c call 0x110d6a8
00ffdf41 add esp 0x18
00ffdf44 xor eax eax
00ffdf46 pop ebp
00ffdf47 ret
```

## Acceptance
The per-RVA result in [T-350 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t350.json) binds this
page, the capture, the exact body and an author self-review.
`python tools/check_t350.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance, and an independent review remains required.
All twelve pages share one boundary gate run at the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
