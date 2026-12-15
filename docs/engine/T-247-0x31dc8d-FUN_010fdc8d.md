# FUN_010fdc8d (0x31dc8d)

- Ticket: T-247
- RVA: `0x31dc8d` / VA: `0x10fdc8d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 291 bytes, decoded 291 bytes, 91 instructions
- Body SHA256: `7f8516698b364386de7d7e48606716b76191fc0cfe7f62f6fd4c5ce07ff653c1`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-247-0x31dc8d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31dc8d.txt`

<!-- procedure-contracts: 0x31dc8d -->

## Observed static contract
- Branches: calls_direct:13, calls_indirect:0, jumps_conditional:9, jumps_direct:0, returns:1
- Direct callees observed: 0x31e884 (FUN_010fe884), 0x31ff16 (FUN_010fff16), 0x595c9 (FUN_00e395c9), 0x59d99 (FUN_00e39d99), 0x59ddf (FUN_00e39ddf), 0x72ea4 (free), 0x72ea4 (free), 0x32f8b8 (FUN_0110f8b8)
- Direct callers observed (7 total, sample): 0x59c38 (FUN_00e39c32), 0x5a01d (FUN_00e3a011), 0x5a23b (FUN_00e3a235), 0x5a3cf (FUN_00e3a3c9), 0x31828e (FUN_010f81f2), 0x31b94f (FUN_010fb8f2)
- Mnemonic profile (top): mov:25, push:18, call:13, je:9, pop:7, lea:5, cmp:5, test:4, xor:2, add:1, leave:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 2
- Image immediates referenced (sample): 0x112dc58, 0x123c034, 0x11fad24, 0x10fdcca, 0x10fe884, 0x10fff16, 0x10fdcef, 0xe395c9

## Supported behavioral claims
This body a 91-instruction SEH-framed routine with seven callers. It tests byte [esi+0x118] against 0x10, calls 0x31e884, 0x31ff16 and 0xe395c9 with pointer tests, with 13 calls, and returns after restoring ebp. The scout census records 91 decoded instructions and the call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced object-state/hash-dispatch
family of BZCC 2.0.185. Every member resolves [object+0x14] through 0xdeabb1;
the field copiers 0xe6a84 and 0xe7a15 copy the three dwords at [resolved+0x30/
0x34/0x38] into different destination offsets. 0xe3777 and 0xe5182 are shared
float helpers reached by 0xe59c0, 0xe39aa and 0xe5c0f. 0xe48fa is the most
SSE-heavy body with 46 movss and 24 mulss, and 0xe7a4c reaches the in-family
0xe6069. All groupings rest on observed call edges, operands and mnemonics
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

## Disassembly excerpt (first 32 instructions of 91)
```asm
010fdc8d push ebp
010fdc8e mov ebp esp
010fdc90 push -1
010fdc92 push 0x112dc58
010fdc97 mov eax dword ptr fs:[0]
010fdc9d push eax
010fdc9e push ebx
010fdc9f push esi
010fdca0 push edi
010fdca1 mov eax dword ptr [0x123c034]
010fdca6 xor eax ebp
010fdca8 push eax
010fdca9 lea eax [ebp - 0xc]
010fdcac mov dword ptr fs:[0] eax
010fdcb2 mov esi ecx
010fdcb4 test byte ptr [esi + 0x118] 0x10
010fdcbb mov dword ptr [esi] 0x11fad24
010fdcc1 je 0x10fdcca
010fdcc3 push 1
010fdcc5 call 0x10fe884
010fdcca mov ecx esi
010fdccc call 0x10fff16
010fdcd1 mov ecx dword ptr [esi + 0x154]
010fdcd7 xor ebx ebx
010fdcd9 test ecx ecx
010fdcdb je 0x10fdcef
010fdcdd push esi
010fdcde add ecx 0x17c
010fdce4 call 0xe395c9
010fdce9 mov dword ptr [esi + 0x154] ebx
010fdcef lea edi [esi + 0x298]
010fdcf5 cmp dword ptr [edi] ebx
```

## Acceptance
The per-RVA result in [T-247 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t247.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t247.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
