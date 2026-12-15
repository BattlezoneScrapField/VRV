# FUN_010fd8fb (0x31d8fb)

- Ticket: T-216
- RVA: `0x31d8fb` / VA: `0x10fd8fb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 253 bytes, decoded 253 bytes, 72 instructions
- Body SHA256: `ab91021f3252e7b4067fa0284acb5a5c5577399213519c69f682d29b749b8a66`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-216-0x31d8fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31d8fb.txt`

<!-- procedure-contracts: 0x31d8fb -->

## Observed static contract
- Branches: calls_direct:3, calls_indirect:0, jumps_conditional:6, jumps_direct:4, returns:1
- Direct callees observed: 0x31e604 (FUN_010fe604), 0x59d4e (FUN_00e39d4e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total, sample): none observed
- Mnemonic profile (top): mov:16, add:11, push:6, xor:6, test:6, je:5, jmp:4, lea:4, pop:4, call:3, and:2, sub:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 18
- Image immediates referenced (sample): 0x123c034, 0x10fd939, 0x10fd93e, 0x10fd946, 0x10fd948, 0x10fd9e2, 0x10fd958, 0x10fd95a

## Supported behavioral claims
This body a 72-instruction 8-byte-aligned routine with an aligned 0x108-byte stack frame and stack-cookie load from [0x123c034]. It reads [ecx+0x188] and [ecx+0x17c], tests the result, walks a chain testing [obj+0x118] against 0x20, calls 0x10fe604, the shared 0xe39d4e and the stack-check 0xe52e4c, and returns ret 4. The scout census records 72 decoded instructions and the three call edges.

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

## Disassembly excerpt (first 32 instructions of 72)
```asm
010fd8fb push ebp
010fd8fc mov ebp esp
010fd8fe and esp 0xfffffff8
010fd901 sub esp 0x108
010fd907 mov eax dword ptr [0x123c034]
010fd90c xor eax esp
010fd90e mov dword ptr [esp + 0x104] eax
010fd915 mov eax dword ptr [ecx + 0x188]
010fd91b add ecx 0x17c
010fd921 mov dword ptr [esp + 4] ecx
010fd925 push esi
010fd926 push edi
010fd927 mov edx dword ptr [ecx + 8]
010fd92a mov dword ptr [esp + 0x10] edx
010fd92e test eax eax
010fd930 je 0x10fd939
010fd932 dec eax
010fd933 mov dword ptr [esp + 0x14] eax
010fd937 jmp 0x10fd93e
010fd939 and dword ptr [esp + 0x14] 0
010fd93e test edx edx
010fd940 je 0x10fd946
010fd942 mov eax dword ptr [edx]
010fd944 jmp 0x10fd948
010fd946 xor eax eax
010fd948 test eax eax
010fd94a je 0x10fd9e2
010fd950 test edx edx
010fd952 je 0x10fd958
010fd954 mov eax dword ptr [edx]
010fd956 jmp 0x10fd95a
010fd958 xor eax eax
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
