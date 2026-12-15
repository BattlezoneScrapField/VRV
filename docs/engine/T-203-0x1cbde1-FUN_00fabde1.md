# FUN_00fabde1 (0x1cbde1)

- Ticket: T-203
- RVA: `0x1cbde1` / VA: `0xfabde1` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 164 bytes, decoded 164 bytes, 45 instructions
- Body SHA256: `b65d5b7ec8f0d0d87fe6e050de9803595e3e5e5b73a7a9a6168ddaa443b0f5da`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-203-0x1cbde1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cbde1.txt`

<!-- procedure-contracts: 0x1cbde1 -->

## Observed static contract
- Branches: calls_direct:10, calls_indirect:1, jumps_conditional:1, jumps_direct:0, returns:1
- Direct callees observed: 0x1d58b6 (FUN_00fb58b6), 0x1e57ba (FUN_00fc57ba), 0x1cbe85 (FUN_00fabe85), 0x1cca41 (FUN_00faca41), 0x1d2a49 (FUN_00fb2a49), 0x1c65ca (FUN_00fa65ca), 0x318847 (FUN_010f8847), 0x318e53 (FUN_010f8e53)
- Direct callers observed (1 total, sample): 0x1c7948 (unnamed)
- Mnemonic profile (top): mov:14, call:11, push:7, xor:2, pop:2, and:1, inc:1, test:1, movzx:1, cmove:1, or:1, cmp:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 0
- Image immediates referenced (sample): 0x124737c, 0xfb58b6, 0xfc57ba, 0x123d9e8, 0xfabe85, 0xfaca41, 0xfb2a49, 0xfabe64

## Supported behavioral claims
This body a 45-instruction global-initializer. It reads [0x12a8e18], stores [0x124737c] into [eax+0xbc], sets the byte [0x129aa0e] to 1, then calls 0xfb58b6, 0xfc57ba with 2, the in-family 0xfabe85, 0xfaca41, 0xfb2a49, 0xfa65ca, 0x10f8847, 0x10f8e53 and 0xfae072 and 0xfe7695. The scout census records 45 decoded instructions and 11 call edges.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Absolute data references are reported as image-base-relative
addresses; no quoted message or decoded parameter-name text is claimed unless the text itself
is present in the retained evidence. No claim is made about runtime behavior. The shared
helpers named above are identified only by their call edges; their own semantics are not
claimed here.

The twelve bodies form one directly evidenced string/state registry and
global-initialization family of BZCC 2.0.185. The shared string-lookup routine
0x1106e78 is called by 0x1c7005, 0x1c81a4, 0x1c835c, 0x1c8bed, 0x1ca22e,
0x1cbaef and the bulk initializer 0x1cbe85, which stores results into the
global slots [0x129aa00]/[0x129a988]/[0x129a9a4] and adjacent addresses using
the pointers 0x11afce0/0x11af870/0x11afcf8/0x11afd24. 0x1c7005 reaches the
in-family helpers 0xfa81a4 and 0xfac29f; 0x1c81a4 reaches 0xfaa22e; 0x1c835c
reaches 0xfa8bed; and 0x1cbde1 calls 0xfa65ca and 0xfabe85. The 0x10f8exx
helper cluster is shared by 0x1c65ca and 0x1c9fba. All groupings rest on
observed call edges, operands and mnemonics from the retained disassembly and
scout census; no runtime game behavior is claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- Several absolute data references (jump tables, pointer tables) are not readable text;
  they remain as addresses only and carry no quoted message.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 45)
```asm
00fabde1 push ebp
00fabde2 mov ebp esp
00fabde4 and esp 0xfffffff8
00fabde7 push ecx
00fabde8 mov eax dword ptr [0x12a8e18]
00fabded mov ecx dword ptr [0x124737c]
00fabdf3 push ebx
00fabdf4 xor ebx ebx
00fabdf6 inc ebx
00fabdf7 mov byte ptr [0x129aa0e] bl
00fabdfd mov dword ptr [eax + 0xbc] ecx
00fabe03 xor cl cl
00fabe05 call 0xfb58b6
00fabe0a mov ecx dword ptr [0x12a21a0]
00fabe10 push 2
00fabe12 call 0xfc57ba
00fabe17 mov al byte ptr [0x12a2392]
00fabe1c test al al
00fabe1e movzx ecx al
00fabe21 mov byte ptr [0x129a9fc] bl
00fabe27 cmove ecx ebx
00fabe2a or dword ptr [0x123d9e8] 0xffffffff
00fabe31 mov byte ptr [0x12a2392] cl
00fabe37 call 0xfabe85
00fabe3c call 0xfaca41
00fabe41 call 0xfb2a49
00fabe46 cmp dword ptr [0x129a9b4] 0
00fabe4d je 0xfabe64
00fabe4f push -1
00fabe51 push ecx
00fabe52 call 0xfa65ca
00fabe57 mov ecx dword ptr [0x129a9b4]
```

## Acceptance
The per-RVA result in [T-203 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t203.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t203.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
