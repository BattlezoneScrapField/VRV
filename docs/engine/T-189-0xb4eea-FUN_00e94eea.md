# FUN_00e94eea (0xb4eea)

- Ticket: T-189
- RVA: `0xb4eea` / VA: `0xe94eea` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 28 instructions
- Body SHA256: `9b890964c1b8c7bd6fea64ff82654cfdffc4c9f2e8ee0cb91024072cb2e9a58d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-189-0xb4eea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb4eea.txt`

<!-- procedure-contracts: 0xb4eea -->

## Observed static contract
- Branches: calls_direct:4, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total, sample): 0xb3424 (FUN_00e933b2)
- Mnemonic profile (top): mov:5, call:4, movss:3, push:2, test:2, je:2, subss:2, mulss:2, pop:2, lea:1, addss:1, jmp:1
- SSE/FPU mnemonics observed: addss, movss, mulss, subss
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xdeb37d, 0xdeb37d, 0xe94f36, 0xe94f36, 0xdeabb1, 0xdeabb1, 0xe94f3e, 0x11fd7b4

## Supported behavioral claims
This body a 28-instruction squared-distance helper. It calls 0xdeb37d twice, once on the object in ecx and once on the object in edx, exits with the default float [0x11fd7b4] when either is null, otherwise resolves both through 0xdeabb1 and reads their +0x30 and +0x38 floats. It computes the squared differences with subss/mulss and addss and returns the sum in xmm0. The scout census records 28 decoded instructions and the two resolver calls.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced 3D-object behavior/appearance family of
BZCC 2.0.185. The seed 0xb344d resolves the owner through 0xdeb37d and dispatches on a
mode word [esi+0x198], calling the in-family helpers 0xe943eb, 0xe942f9, 0xb3a76,
0xb3b8b, 0xb3f21 and 0xb407c. Five initializers (0xb39a0, 0xb3a76, 0xb3d33, 0xb407c,
0xb40d6) write float constants 0x43480000/0x43960000/0x471c4000 into +0x60/+0x64/+0x68,
resolve a pointer through 0xdeabb1, copy the three floats at +0x30/+0x34/+0x38 into the
object vector at +0x40, and call 0xe936f5/0xe93841; 0xb40d6 additionally subtracts
globals [0x11fd604]-scaled fields from the vector. Two members (0xb39a0, 0xb4eea) compute
component-wise or squared differences of those float vectors with subss/mulss/addss;
0xb3b8b and 0xb3f21 build stack vectors from global-scaled parameters; 0xb44bd is a switch
dispatcher over the argument [ebp+8] with branches at 0x2e, 0xc and a decremented chain;
0xb33b2 and 0xb4f41 are cookie-framed query helpers reached from the seed. All groupings
rest on observed call edges, operands and mnemonics from the retained disassembly and scout
census; no runtime game behavior is claimed.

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
00e94eea push esi
00e94eeb push edi
00e94eec mov esi edx
00e94eee call 0xdeb37d
00e94ef3 mov ecx esi
00e94ef5 mov edi eax
00e94ef7 call 0xdeb37d
00e94efc test edi edi
00e94efe je 0xe94f36
00e94f00 test eax eax
00e94f02 je 0xe94f36
00e94f04 mov ecx eax
00e94f06 call 0xdeabb1
00e94f0b mov ecx edi
00e94f0d lea esi [eax + 0x30]
00e94f10 call 0xdeabb1
00e94f15 movss xmm1 dword ptr [eax + 0x30]
00e94f1a movss xmm0 dword ptr [eax + 0x38]
00e94f1f subss xmm0 dword ptr [esi + 8]
00e94f24 subss xmm1 dword ptr [esi]
00e94f28 mulss xmm0 xmm0
00e94f2c mulss xmm1 xmm1
00e94f30 addss xmm0 xmm1
00e94f34 jmp 0xe94f3e
00e94f36 movss xmm0 dword ptr [0x11fd7b4]
00e94f3e pop edi
00e94f3f pop esi
00e94f40 ret
```

## Acceptance
The per-RVA result in [T-189 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t189.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t189.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
