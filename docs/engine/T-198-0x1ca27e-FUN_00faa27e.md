# FUN_00faa27e (0x1ca27e)

- Ticket: T-198
- RVA: `0x1ca27e` / VA: `0xfaa27e` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 583 bytes, decoded 583 bytes, 174 instructions
- Body SHA256: `a7600336f120c8a931d81efa04c72df779dd19841c47ab30ca8fb7259076979c`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-198-0x1ca27e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ca27e.txt`

<!-- procedure-contracts: 0x1ca27e -->

## Observed static contract
- Branches: calls_direct:17, calls_indirect:2, jumps_conditional:23, jumps_direct:2, returns:1
- Direct callees observed: 0x6502c (FUN_00e4502c), 0x1d356b (FUN_00fb356b), 0x1d3386 (FUN_00fb3386), 0x7458d (memset), 0x24170 (FUN_00e04170), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total, sample): 0x1214ca (unnamed), 0x1c9ebe (FUN_00fa9ebd), 0x1d4289 (unnamed)
- Mnemonic profile (top): mov:31, push:23, call:19, cmp:14, je:13, xor:11, test:10, lea:9, pop:8, add:6, movzx:5, jne:5
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 15
- Image immediates referenced (sample): 0x123c034, 0x123da00, 0xfaa386, 0xfaa386, 0x1133958, 0xe4502c, 0xfaa30f, 0x11aec00

## Supported behavioral claims
This body a 174-instruction cookie-framed routine with a 0x214-byte stack. It zeroes eax, compares the global [0x123da00] against zero, clears byte [0xb673d30], sets ebx=1, reads byte [0x129aa29] and continues with further global-dependent work. The scout census records 174 decoded instructions, the two global gates and the observed call edges.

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

## Disassembly excerpt (first 32 instructions of 174)
```asm
00faa27e push ebp
00faa27f mov ebp esp
00faa281 sub esp 0x214
00faa287 mov eax dword ptr [0x123c034]
00faa28c xor eax ebp
00faa28e mov dword ptr [ebp - 4] eax
00faa291 xor eax eax
00faa293 cmp dword ptr [0x123da00] 0
00faa29a push ebx
00faa29b mov byte ptr [0xb673d30] al
00faa2a0 push esi
00faa2a1 lea ebx [eax + 1]
00faa2a4 movzx eax byte ptr [0x129aa29]
00faa2ab push edi
00faa2ac mov dword ptr [ebp - 0x210] eax
00faa2b2 jl 0xfaa386
00faa2b8 cmp dword ptr [0x129a9e4] 0
00faa2bf je 0xfaa386
00faa2c5 mov esi dword ptr [0x1133958]
00faa2cb lea eax [ebp - 0x208]
00faa2d1 push -1
00faa2d3 push 0x12a22a8
00faa2d8 push 0x100
00faa2dd push eax
00faa2de call esi
00faa2e0 lea eax [ebp - 0x208]
00faa2e6 push eax
00faa2e7 call 0xe4502c
00faa2ec add esp 0x14
00faa2ef test al al
00faa2f1 jne 0xfaa30f
00faa2f3 lea edx [ebp - 0x208]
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
