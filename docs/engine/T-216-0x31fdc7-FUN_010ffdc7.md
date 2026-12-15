# FUN_010ffdc7 (0x31fdc7)

- Ticket: T-216
- RVA: `0x31fdc7` / VA: `0x10ffdc7` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 182 bytes, decoded 182 bytes, 71 instructions
- Body SHA256: `c2ee05f4846d5e77c676b41d89966a26eff4ce46d4d8a5e882b670d022ed806d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-216-0x31fdc7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31fdc7.txt`

<!-- procedure-contracts: 0x31fdc7 -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:7, jumps_direct:4, returns:1
- Direct callees observed: 0x32013a (FUN_0110013a), 0x31fdc7 (FUN_010ffdc7), 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0x31670b (FUN_010f6689), 0x31fe3f (FUN_010ffdc7)
- Mnemonic profile (top): mov:20, push:10, test:8, je:6, xor:5, lea:4, call:4, jmp:4, pop:4, sub:1, and:1, jne:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 16
- Image immediates referenced (sample): 0x123c034, 0x10ffe6a, 0x10ffe0b, 0x110013a, 0x10ffe6a, 0x10ffe29, 0x10ffe2b, 0x10ffe59

## Supported behavioral claims
This body a 71-instruction routine testing the flag bytes [esi+0x118] and [esi+0x11c] against 0x10. It reads two stack arguments, calls the in-family 0x32013a in several branches, recurses into itself at 0x10ffdc7, calls the shared 0xe39554 and the stack-check 0xe52e4c, and returns ret 0xc. The scout census records 71 decoded instructions and the observed call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object-state flag/dispatch
family of BZCC 2.0.185. Most members test bits of the flag word [object+0x118]
and end through the shared stack-check helper 0xe52e4c. 0x3201c8 and 0x3206c3
update the single float at [object+0x254] from [object+0x24c/0x250] and
[object+0x244/0x248]. 0x31d345, 0x31fdc7 and 0x3200c2 recurse into themselves,
and 0x322f30 is the largest body with 204 decoded instructions. All groupings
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

## Disassembly excerpt (first 32 instructions of 71)
```asm
010ffdc7 push ebp
010ffdc8 mov ebp esp
010ffdca sub esp 0x14
010ffdcd mov eax dword ptr [0x123c034]
010ffdd2 xor eax ebp
010ffdd4 mov dword ptr [ebp - 4] eax
010ffdd7 mov edx dword ptr [ebp + 0xc]
010ffdda push ebx
010ffddb mov ebx dword ptr [ebp + 8]
010ffdde push esi
010ffddf mov esi ecx
010ffde1 mov dword ptr [ebp - 0x14] edx
010ffde4 push edi
010ffde5 mov edi dword ptr [ebp + 0x10]
010ffde8 test byte ptr [esi + 0x118] 0x10
010ffdef je 0x10ffe6a
010ffdf1 test edi edi
010ffdf3 je 0x10ffe0b
010ffdf5 lea eax [ebp - 0xc]
010ffdf8 mov dword ptr [ebp - 0xc] ebx
010ffdfb push eax
010ffdfc mov dword ptr [ebp - 8] edx
010ffdff call 0x110013a
010ffe04 test al al
010ffe06 je 0x10ffe6a
010ffe08 mov edx dword ptr [ebp - 0x14]
010ffe0b and dword ptr [ebp - 8] 0
010ffe0f lea eax [esi + 0x17c]
010ffe15 mov dword ptr [ebp - 0x10] eax
010ffe18 mov eax dword ptr [esi + 0x180]
010ffe1e mov dword ptr [ebp - 0xc] eax
010ffe21 test eax eax
```

## Acceptance
The per-RVA result in [T-216 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t216.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t216.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
