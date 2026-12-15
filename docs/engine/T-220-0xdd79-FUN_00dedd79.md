# FUN_00dedd79 (0xdd79)

- Ticket: T-220
- RVA: `0xdd79` / VA: `0xdedd79` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 28 instructions
- Body SHA256: `5a623cdd4a438d8f92f99dcb2172ee32e8d4124bd08f67c98e259e7fcbe4734f`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-220-0xdd79.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd79.txt`

<!-- procedure-contracts: 0xdd79 -->

## Observed static contract
- Branches: calls_direct:1, calls_indirect:0, jumps_conditional:2, jumps_direct:0, returns:1
- Direct callees observed: 0xde96 (FUN_00dede96)
- Direct callers observed (1 total, sample): 0xdc63 (FUN_00dedbc0)
- Mnemonic profile (top): push:9, mov:7, pop:3, cmp:2, lea:2, je:1, call:1, jne:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 1
- Image immediates referenced (sample): 0xdedda8, 0xdede96, 0xdedd8d

## Supported behavioral claims
This body a 28-instruction routine that compares [eax] to eax, calls the shared 0xde96 and compares esi to edi before returning. The scout census records 28 decoded instructions and the one call edge.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The nine bodies form one directly evidenced search/dispatch/SSE-helper
family of BZCC 2.0.185. 0xbee3 is a high-fan-in search body with 34 callers;
0xc1fc is a recursive dispatcher reaching 0xc528 and 0xc58e which both use
0xc6f7; 0xdc6d, 0xdd79 and 0xddab share the helper 0xde96/0xe038; and 0xf5c3
is a five-subss float helper. All groupings rest on observed call edges,
operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 28)
```asm
00dedd79 push ebp
00dedd7a mov ebp esp
00dedd7c push ecx
00dedd7d push ecx
00dedd7e push ebx
00dedd7f mov ebx ecx
00dedd81 mov eax dword ptr [ebx + 4]
00dedd84 cmp dword ptr [eax] eax
00dedd86 je 0xdedda8
00dedd88 push esi
00dedd89 push edi
00dedd8a mov edi dword ptr [eax + 4]
00dedd8d mov esi dword ptr [ebx + 4]
00dedd90 mov ecx ebx
00dedd92 mov esi dword ptr [esi]
00dedd94 push esi
00dedd95 lea eax [esi + 8]
00dedd98 push eax
00dedd99 lea eax [ebp - 8]
00dedd9c push eax
00dedd9d call 0xdede96
00dedda2 cmp esi edi
00dedda4 jne 0xdedd8d
00dedda6 pop edi
00dedda7 pop esi
00dedda8 pop ebx
00dedda9 leave
00deddaa ret
```

## Acceptance
The per-RVA result in [T-220 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t220.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t220.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All nine pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
