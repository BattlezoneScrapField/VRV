# FUN_00ecbb1f (0xebb1f)

- Ticket: T-222
- RVA: `0xebb1f` / VA: `0xecbb1f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 892 bytes, decoded 892 bytes, 226 instructions
- Body SHA256: `8965498fcf7026e63fc6a4e7b67708132d95b99184520f638ce6fdc15663b744`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-222-0xebb1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xebb1f.txt`

<!-- procedure-contracts: 0xebb1f -->

## Observed static contract
- Branches: calls_direct:22, calls_indirect:0, jumps_conditional:27, jumps_direct:9, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa1bb7 (FUN_00e81bb7), 0xca48 (FUN_00deca48), 0xe6069 (FUN_00ec6069), 0xe6514 (FUN_00ec6514), 0xe6069 (FUN_00ec6069), 0xa3023 (FUN_00e83023), 0xabb1 (FUN_00deabb1)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:73, call:22, push:16, je:15, cmp:11, movss:10, jmp:9, mulss:8, pop:7, test:7, subss:6, lea:5
- SSE/FPU mnemonics observed: addss, comiss, cvttss2si, movss, mulss, subss
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0xecbb4e, 0xecbb4e, 0xecbe98, 0xdeb37d, 0xe81bb7, 0xecbe8c, 0xdeca48, 0xecbe8c

## Supported behavioral claims
This body a 226-instruction routine with no observed callers. It compares the byte [edi+0x158] and [edi+0x160], checks [edi+0x11c] against 0x13, calls 0xb37d, 0xe81bb7, 0xca48, 0xe6069 twice and 0xe6514, with 22 call instructions and a wide SSE profile including cvttss2si. The scout census records 226 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced SSE state/field-update family
of BZCC 2.0.185. Three 12-14 instruction forwarders (0xeb56d..0xeb5cd) read a
pointer from [esi+0x34/0x3c] and store a result to [esi+0x38]; 0xeaf59,
0xeb70e and 0xebb1f share the helper set 0xb37d/0xe81bb7/0xca48/0xe6069;
0xe5476, 0xe84ac and 0xec803 are SSE-heavy float-field bodies. All groupings
rest on observed call edges, operands and mnemonics
from the retained disassembly and scout census; no runtime game behavior is
claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 226)
```asm
00ecbb1f push ebp
00ecbb20 mov ebp esp
00ecbb22 push ecx
00ecbb23 push ecx
00ecbb24 push edi
00ecbb25 mov edi ecx
00ecbb27 cmp byte ptr [edi + 0x158] 0
00ecbb2e jne 0xecbb4e
00ecbb30 mov eax dword ptr [0x12a8e18]
00ecbb35 mov eax dword ptr [eax + 0x60]
00ecbb38 cmp eax dword ptr [edi + 0x160]
00ecbb3e jle 0xecbb4e
00ecbb40 and dword ptr [edi + 0x160] 0
00ecbb47 mov byte ptr [edi + 0x158] 1
00ecbb4e cmp dword ptr [edi + 0x11c] 0x13
00ecbb55 je 0xecbe98
00ecbb5b push ebx
00ecbb5c push esi
00ecbb5d lea esi [edi + 0x124]
00ecbb63 mov ecx dword ptr [esi]
00ecbb65 lea ebx [edi + 0xb4]
00ecbb6b call 0xdeb37d
00ecbb70 mov ecx dword ptr [edi + 0x14]
00ecbb73 mov edx ebx
00ecbb75 push esi
00ecbb76 mov dword ptr [ebx] eax
00ecbb78 call 0xe81bb7
00ecbb7d pop ecx
00ecbb7e mov ecx dword ptr [ebx]
00ecbb80 test ecx ecx
00ecbb82 je 0xecbe8c
00ecbb88 mov esi dword ptr [edi + 0x14]
```

## Acceptance
The per-RVA result in [T-222 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t222.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t222.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
