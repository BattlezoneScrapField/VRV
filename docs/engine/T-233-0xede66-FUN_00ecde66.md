# FUN_00ecde66 (0xede66)

- Ticket: T-233
- RVA: `0xede66` / VA: `0xecde66` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 152 bytes, decoded 152 bytes, 59 instructions
- Body SHA256: `e83c237a3e964e909fde52b739b766f2674504b5ef6a494ea04e735b27eb7529`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-233-0xede66.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xede66.txt`

<!-- procedure-contracts: 0xede66 -->

## Observed static contract
- Branches: calls_direct:6, calls_indirect:0, jumps_conditional:5, jumps_direct:3, returns:1
- Direct callees observed: 0x12242 (FUN_00df2242), 0x32c613 (FUN_0110c613), 0xee711 (FUN_00ece711), 0x122ab (FUN_00df22ab), 0xee085 (FUN_00ece085), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total, sample): 0xf093a (FUN_00ed0815), 0xf3062 (FUN_00ed305f)
- Mnemonic profile (top): mov:18, push:9, call:6, je:5, xor:4, lea:4, test:3, jmp:3, cmp:2, pop:2, sub:1, leave:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 11
- Image immediates referenced (sample): 0x123c034, 0xecdeee, 0xecdeee, 0xecdeee, 0xdf2242, 0xecdea9, 0xecdee2, 0x110c613

## Supported behavioral claims
This body a 59-instruction routine with two callers. It tests esi/edi, compares byte [edi] to zero, calls 0x12242, compares eax to [esi+4], calls 0x32c613, 0xee711, 0x122ab and 0xee085, and ends through 0xe52e4c. The scout census records 59 decoded instructions and the six call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-state/string-helper
family of BZCC 2.0.185. 0xedbde is a 54-caller probe over [0x1263dd6];
0xed41d/0xed6b8/0xedb20 share local helper 0xed36c4; 0xeeb6d/0xeee3c share
0xeede9; several bodies call 0x32c613/0xe5458d. All groupings rest on observed
call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 59)
```asm
00ecde66 push ebp
00ecde67 mov ebp esp
00ecde69 sub esp 0x18
00ecde6c mov eax dword ptr [0x123c034]
00ecde71 xor eax ebp
00ecde73 mov dword ptr [ebp - 4] eax
00ecde76 push esi
00ecde77 mov esi dword ptr [0x126ab94]
00ecde7d mov dword ptr [ebp - 8] edx
00ecde80 push edi
00ecde81 mov edi ecx
00ecde83 test esi esi
00ecde85 je 0xecdeee
00ecde87 test edi edi
00ecde89 je 0xecdeee
00ecde8b cmp byte ptr [edi] 0
00ecde8e je 0xecdeee
00ecde90 lea eax [ebp - 8]
00ecde93 push eax
00ecde94 lea eax [ebp - 0xc]
00ecde97 push eax
00ecde98 call 0xdf2242
00ecde9d mov eax dword ptr [eax]
00ecde9f cmp eax dword ptr [esi + 4]
00ecdea2 je 0xecdea9
00ecdea4 mov esi dword ptr [eax + 0xc]
00ecdea7 jmp 0xecdee2
00ecdea9 push 0xcc
00ecdeae mov ecx 0x14b43a8
00ecdeb3 call 0x110c613
00ecdeb8 mov dword ptr [ebp - 0xc] eax
00ecdebb test eax eax
```

## Acceptance
The per-RVA result in [T-233 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t233.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t233.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
