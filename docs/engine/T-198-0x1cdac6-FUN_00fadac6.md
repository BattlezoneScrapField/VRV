# FUN_00fadac6 (0x1cdac6)

- Ticket: T-198
- RVA: `0x1cdac6` / VA: `0xfadac6` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 364 bytes, decoded 364 bytes, 121 instructions
- Body SHA256: `654cae8095c785c1ed2cd66d3c6aa6f7caa608323e7882ed672eb5786824e768`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1cdac6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cdac6.txt`

<!-- procedure-contracts: 0x1cdac6 -->

## Observed static contract
- Branches: calls_direct:18, calls_indirect:8, jumps_conditional:7, jumps_direct:0, returns:1
- Direct callees observed: 0x318e53 (FUN_010f8e53), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x318847 (FUN_010f8847), 0x326e78 (FUN_01106e78), 0x326e78 (FUN_01106e78), 0x1ce88a (FUN_00fae88a), 0x33344a (FUN_0111344a)
- Direct callers observed (3 total, sample): 0x1c9e3b (FUN_00fa9df9), 0x1cd8ac (FUN_00fad859), 0x1e9a59 (FUN_00fc9a00)
- Mnemonic profile (top): mov:35, push:29, call:26, pop:8, test:4, je:4, cmp:4, jl:3, xor:2, inc:2, add:2, setne:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0xfadc2e, 0x10f8e53, 0xdf0844, 0xf9f1e2, 0x10f8847, 0x11b1260, 0x1106e78, 0xfadb48

## Supported behavioral claims
This body a 121-instruction global-object routine. It reads the object [0x129aa00], exits when null, sets ebx=1 and byte [0x129a9fc]=1, calls 0x10f8e53, then pushes [0xb65cc90] and the constant 0xb6745a8 with esi=0x129aa60 into further calls. The scout census records 121 decoded instructions, the null gate and all call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced global-flag conditional family
of BZCC 2.0.185. Most members begin by testing one or more global dwords or
bytes: the seed 0x1cc29f gates on [0x123da00] and [0x12a219c]; 0x1ca27e and
0x1cc8ab also test [0x123da00]; 0x1cb59f and 0x1cc8ab read byte [0x129aa29];
0x1cb59f, 0x1cc946 test [0x129aa0d]; 0x1cb7d3 and 0x1ccaf3 test [0x129b31c];
0x1cbc24 and 0x1cc628 read objects [0x129b320]/[0x129aa58]; 0x1cdac6 reads
[0x129aa00] and sets byte [0x129a9fc]. 0x1cb59f and 0x1cfa31 call the pair
0x111344a/0x111426b with values 0x129b920 and 0x7dca4afd respectively; 0x1cb37f
calls the in-family helper 0xfacbfd; 0x1cc946 calls 0xfaf9de/0xf9e27f/0xfe7695.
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

## Disassembly excerpt (first 32 instructions of 121)
```asm
00fadac6 mov ecx dword ptr [0x129aa00]
00fadacc push ebx
00fadacd push esi
00fadace push edi
00fadacf test ecx ecx
00fadad1 je 0xfadc2e
00fadad7 xor ebx ebx
00fadad9 inc ebx
00fadada mov byte ptr [0x129a9fc] bl
00fadae0 call 0x10f8e53
00fadae5 push 0xb6745a8
00fadaea push dword ptr [0xb65cc90]
00fadaf0 mov esi 0x129aa60
00fadaf5 push esi
00fadaf6 call 0xdf0844
00fadafb pop ecx
00fadafc pop ecx
00fadafd mov eax esp
00fadaff xor edi edi
00fadb01 mov ecx esi
00fadb03 mov dword ptr [eax] edi
00fadb05 call 0xf9f1e2
00fadb0a pop ecx
00fadb0b mov ecx dword ptr [0x129aa00]
00fadb11 push ebx
00fadb12 mov eax dword ptr [ecx]
00fadb14 call dword ptr [eax + 0x38]
00fadb17 mov ecx dword ptr [0x129aa00]
00fadb1d push ebx
00fadb1e mov eax dword ptr [ecx]
00fadb20 call dword ptr [eax + 0x34]
00fadb23 mov ecx dword ptr [0x129aa00]
```

## Acceptance
The per-RVA result in [T-198 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t198.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t198.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
