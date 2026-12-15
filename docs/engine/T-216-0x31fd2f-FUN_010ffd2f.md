# FUN_010ffd2f (0x31fd2f)

- Ticket: T-216
- RVA: `0x31fd2f` / VA: `0x10ffd2f` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 33 instructions
- Body SHA256: `6556a584dd11e58164e20ed25d9315cf5aa52ef79cf3a4fc1a11363efb23b77e`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-216-0x31fd2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31fd2f.txt`

<!-- procedure-contracts: 0x31fd2f -->

## Observed static contract
- Branches: calls_direct:2, calls_indirect:1, jumps_conditional:3, jumps_direct:2, returns:1
- Direct callees observed: 0x59554 (FUN_00e39554), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total, sample): 0x3166cc (FUN_010f6689)
- Mnemonic profile (top): mov:11, push:3, xor:3, test:3, je:3, call:3, jmp:2, sub:1, and:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 7
- Image immediates referenced (sample): 0x123c034, 0x1258cd8, 0x1258cd4, 0x10ffd5a, 0x10ffd5c, 0x10ffd7b, 0xe39554, 0x10ffd76

## Supported behavioral claims
This body a 33-instruction routine that reads the global [0x1258cd8] and builds a two-dword local from 0x1258cd4 and that value, looping while the dword is nonzero. It calls the shared 0xe39554 and the stack-check 0xe52e4c and returns with no stack bytes. The scout census records 33 decoded instructions and the two call edges.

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

## Disassembly excerpt (first 32 instructions of 33)
```asm
010ffd2f push ebp
010ffd30 mov ebp esp
010ffd32 sub esp 0x10
010ffd35 mov eax dword ptr [0x123c034]
010ffd3a xor eax ebp
010ffd3c mov dword ptr [ebp - 4] eax
010ffd3f mov eax dword ptr [0x1258cd8]
010ffd44 and dword ptr [ebp - 8] 0
010ffd48 mov dword ptr [ebp - 0x10] 0x1258cd4
010ffd4f mov dword ptr [ebp - 0xc] eax
010ffd52 test eax eax
010ffd54 je 0x10ffd5a
010ffd56 mov eax dword ptr [eax]
010ffd58 jmp 0x10ffd5c
010ffd5a xor eax eax
010ffd5c test eax eax
010ffd5e je 0x10ffd7b
010ffd60 push ecx
010ffd61 lea ecx [ebp - 0x10]
010ffd64 call 0xe39554
010ffd69 mov ecx eax
010ffd6b test ecx ecx
010ffd6d je 0x10ffd76
010ffd6f mov eax dword ptr [ecx]
010ffd71 push 1
010ffd73 call dword ptr [eax + 0x20]
010ffd76 mov eax dword ptr [ebp - 0xc]
010ffd79 jmp 0x10ffd52
010ffd7b mov ecx dword ptr [ebp - 4]
010ffd7e xor ecx ebp
010ffd80 call 0xe52e4c
010ffd85 leave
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
