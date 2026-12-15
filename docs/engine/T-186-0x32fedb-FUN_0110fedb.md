# FUN_0110fedb (0x32fedb)

- Ticket: T-186
- RVA: `0x32fedb` / VA: `0x110fedb` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 342 bytes, decoded 342 bytes, 135 instructions
- Body SHA256: `83a0dfdeb1dadd58da63892910a3fa4ddbff5356f43f0a80118517bad366d2cb`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-186-0x32fedb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32fedb.txt`

<!-- procedure-contracts: 0x32fedb -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:13, jumps_direct:3, returns:1
- Direct callees observed: 0x33212a (FUN_0111212a), 0x33201f (FUN_0111201f), 0x330a50 (FUN_01110a50), 0x330a50 (FUN_01110a50)
- Direct callers observed (24 total, sample): 0x408d3 (FUN_00e20890), 0x5429b (FUN_00e34260), 0x57c7e (FUN_00e37c30), 0x58245 (FUN_00e381f0), 0x583a5 (FUN_00e38350), 0x5853b (FUN_00e38500)
- Mnemonic profile (top): mov:31, or:10, lea:9, test:9, push:8, pop:8, je:8, cmp:7, and:7, xor:6, sub:6, add:5
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 3
- Image immediates referenced (sample): 0x110ff02, 0x110ff00, 0x110fefa, 0x111002a, 0x111212a, 0x111002a, 0x110ff58, 0x110ff56

## Supported behavioral claims
This body a 135-instruction size-rounding and growth routine with no data-string reference. It clamps edx to a minimum of 0x10 via cmovae, rounds a value up to a multiple of 8 with lea/and 0xfffffff8, and doubles with add eax eax in a loop until it reaches the target. It computes a capacity from [ebp+8] plus 0xb rounded to 8, guards the tiny case with cmovb, and calls the in-family helper 0x33212a, storing its return in ebx. It then calls 0x33201f and twice 0x330a50, with 13 conditional jumps and 3 direct jumps. The scout census records 4 direct call sites and 8 observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references in this family were read as
NUL-terminated text where possible: the two __FILE__ paths 0x11fc334 and 0x11fc7a0
resolve to dlmalloc.cpp and varitem.cpp, and the NODELETE/CRC-collision formats are
quoted from those bytes. No claim is made about runtime behavior. The shared helpers named above are only identified by their call edges;
their own semantics are not claimed here.

The twelve bodies form two directly evidenced source-module families. The dlmalloc cluster
(0x32fedb, 0x330031, 0x3303f4, 0x330a50, 0x331dc0, 0x331f1d, 0x33212a, 0x332439,
0x33250b) rounds sizes to 8-byte multiples, masks chunk size words with 0xfffffff8 and flag
bits with 3, checks against the arena bound [0xb6d7840], and calls the in-set helpers 0x32d53a
and 0x33201f; seven of its nine members carry direct references to dlmalloc.cpp. The
varitem cluster (0x333aeb, 0x333c69, 0x333db4) tests bit 0x8000 of [esi+0x18] for NODELETE,
scans the global table [0x11847e0] up to 0x8e0 for a key, reports destroy/clear/CRC-collision
formats tied to varitem.cpp, and dispatches on the type word [esi+0x1c]. All groupings rest
on observed call edges, operands, readable data bytes and mnemonics from the retained
disassembly and scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 135)
```asm
0110fedb push ebp
0110fedc mov ebp esp
0110fede push ebx
0110fedf push esi
0110fee0 push edi
0110fee1 push 0x10
0110fee3 pop edi
0110fee4 xor ebx ebx
0110fee6 mov esi edi
0110fee8 cmp edx edi
0110feea cmovae esi edx
0110feed lea eax [esi - 1]
0110fef0 test esi eax
0110fef2 je 0x110ff02
0110fef4 mov eax edi
0110fef6 cmp esi edi
0110fef8 jbe 0x110ff00
0110fefa add eax eax
0110fefc cmp eax esi
0110fefe jb 0x110fefa
0110ff00 mov esi eax
0110ff02 mov ecx dword ptr [ebp + 8]
0110ff05 push -0x40
0110ff07 pop eax
0110ff08 sub eax esi
0110ff0a cmp ecx eax
0110ff0c jae 0x111002a
0110ff12 lea eax [ecx + 0xb]
0110ff15 and eax 0xfffffff8
0110ff18 cmp ecx 0xb
0110ff1b cmovb eax edi
0110ff1e mov dword ptr [ebp + 8] eax
```

## Acceptance
The per-RVA result in [T-186 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t186.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t186.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
