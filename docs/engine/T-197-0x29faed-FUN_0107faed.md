# FUN_0107faed (0x29faed)

- Ticket: T-197
- RVA: `0x29faed` / VA: `0x107faed` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 229 bytes, decoded 229 bytes, 81 instructions
- Body SHA256: `1714d12e743d77c00d0ca8f38ab6628081cf6fa48ee4045c9d8fada51598da24`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-197-0x29faed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x29faed.txt`

<!-- procedure-contracts: 0x29faed -->

## Observed static contract
- Branches: calls_direct:14, calls_indirect:0, jumps_conditional:0, jumps_direct:0, returns:1
- Direct callees observed: 0x2a07dc (FUN_010807dc), 0x2a047a (FUN_0108047a), 0x2a047a (FUN_0108047a), 0x2a047a (FUN_0108047a), 0x2a047a (FUN_0108047a), 0x2a07ad (FUN_010807ad), 0x2a0741 (FUN_01080741), 0x2a07dc (FUN_010807dc)
- Direct callers observed (5 total, sample): 0x29f341 (FUN_0107f142), 0x29f36c (FUN_0107f142), 0x29f3c0 (FUN_0107f142), 0x29f4ea (FUN_0107f3d4), 0x29f545 (FUN_0107f3d4)
- Mnemonic profile (top): mov:33, push:25, call:14, lea:5, pop:3, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x10807dc, 0x108047a, 0x108047a, 0x108047a, 0x108047a, 0x10807ad, 0x1080741, 0x10807dc

## Supported behavioral claims
This body an 81-instruction indexed buffer writer. It takes esi=[esp+0xc] and edi=ecx, computes eax = esi + [edi+0x18]*4 and calls the in-family helper 0x10807dc with [edi+0x3c] and that address, then reuses [edi+0x3c]. The scout census records 81 decoded instructions, the scaled index and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced indexed-buffer family of BZCC
2.0.185. They all compute scaled addresses of the form edx = base + [object+off]*4
with off among +0x18, +0x1c and +0x20, then pass the result and one of the
buffer fields +0x2c/+0x30/+0x34/+0x3c into the in-family helpers 0x108047a,
0x10804ea, 0x108053a, 0x10806d0 or 0x10807dc. 0x29fa15 and 0x2a00c6 write two
or three values into such buffers; 0x29faed/0x29fbd2 and 0x29fd2b/0x29fe60 are
pairs of parallel writer/reader routines; 0x29ffa9 and 0x2a0057 test an indexed
dword against 1 and conditionally call 0x1081667; 0x2a0295 compares two scaled
indices; 0x2a053a computes affine index expressions eax*4-0x14 and eax*4-0x10
and multiplies by [ebx+4]. 0x29f596 is the largest array-processing member.
All groupings rest on observed call edges, operands and mnemonics from the
retained disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 81)
```asm
0107faed push ecx
0107faee push esi
0107faef mov esi dword ptr [esp + 0xc]
0107faf3 mov edx esi
0107faf5 push edi
0107faf6 mov edi ecx
0107faf8 mov eax dword ptr [edi + 0x18]
0107fafb push dword ptr [edi + 0x3c]
0107fafe lea eax [esi + eax*4]
0107fb01 push eax
0107fb02 call 0x10807dc
0107fb07 mov edx dword ptr [edi + 0x3c]
0107fb0a mov ecx edi
0107fb0c push edx
0107fb0d call 0x108047a
0107fb12 push dword ptr [edi + 0x2c]
0107fb15 mov edx esi
0107fb17 mov ecx edi
0107fb19 call 0x108047a
0107fb1e mov eax dword ptr [edi + 0x18]
0107fb21 mov ecx edi
0107fb23 push dword ptr [edi + 0x30]
0107fb26 lea edx [esi + eax*4]
0107fb29 call 0x108047a
0107fb2e mov eax dword ptr [edi + 0x20]
0107fb31 mov ecx edi
0107fb33 push dword ptr [edi + 0x34]
0107fb36 lea edx [esi + eax*4]
0107fb39 call 0x108047a
0107fb3e mov edx dword ptr [edi + 0x34]
0107fb41 mov ecx edi
0107fb43 push edx
```

## Acceptance
The per-RVA result in [T-197 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t197.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t197.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
