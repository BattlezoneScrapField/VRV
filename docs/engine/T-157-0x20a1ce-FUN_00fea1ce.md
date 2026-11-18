# FUN_00fea1ce (0x20a1ce)

- Ticket: T-157
- RVA: `0x20a1ce` / VA: `0xfea1ce` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 329 bytes, decoded 329 bytes, 100 instructions
- Body SHA256: `0f887d0c90c1b600e2a79890c964b3cc5bffa39bcfec698f98a01801875b4eb0`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-157-0x20a1ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x20a1ce.txt`

<!-- procedure-contracts: 0x20a1ce -->

## Observed static contract
- Branches: calls_direct:20, calls_indirect:1, jumps_conditional:6, jumps_direct:0, returns:1
- Direct callees observed: 0x0x73a29 (__EH_prolog3_GS), 0x0x25c2a (FUN_00e05c2a), 0x0x18738 (FUN_00df8738), 0x0x274df (FUN_00e074df), 0x0x25d10 (FUN_00e05d10), 0x0x21f83f (FUN_00fff83f), 0x0x16406 (FUN_00df6406), 0x0x21f83f (FUN_00fff83f)
- Direct callers observed (3 total, sample): 0x0x1c9e2c (FUN_00fa9df9), 0x0x1ce069 (FUN_00fadf3a), 0x0x1cf9d5 (FUN_00faf8e3)
- Mnemonic profile (top): call:21, push:18, lea:15, mov:12, cmp:7, xor:4, jne:4, pop:3, add:3, cmovae:2, jb:2, test:2
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 24
- Image immediates referenced (sample): 0x1127050, 0xe53a29, 0xe05c2a, 0xdf8738, 0x11b1c50, 0x113394c, 0xe074df, 0xe05d10

## Supported behavioral claims
This body a restart-mode resolver: it observes the literal `RESTART` at 0x1194344, calls 0xe05c2a/0xdf8738/0xe074df/0xe05d10, and branches into the session helpers 0xfeb477/0xfeb58d/0xfeb083 with a stack-cookie epilogue.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Every quoted message and compiler file tag was read as a
NUL-terminated string at the raw offset of the referenced absolute VA in this exact capture;
no claim is made about behavior at runtime. The common callee `0xdf20ed`
is a shared report/dispose helper reached by several members; its own semantics are not claimed
here. The `.rdata` build stamps and compiler file tags are observed string bytes, not proof
of a particular source revision.

The family is one of restart / multiplayer-session control: different members read session,
restart-mode and match-action string keys (each quoted only on the page whose own body
references it), and several members call the shared report helper `0xdf20ed` and string helpers
`0xe05c2a`/`0xdf8738`/`0xe074df`/`0xe05d10`. The family-level interpretation rests on these
directly observed call edges and string references. Nothing here is a claim about runtime game
behavior.

## Unknowns
- The internal control-object layout and the exact argument types are not established from
  bytes alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 100)
```asm
00fea1ce push 0x70
00fea1d0 mov eax 0x1127050
00fea1d5 call 0xe53a29
00fea1da push 9
00fea1dc pop ecx
00fea1dd xor eax eax
00fea1df lea edi [ebp - 0x7c]
00fea1e2 rep stosd dword ptr es:[edi] eax
00fea1e4 sub esp 0xc
00fea1e7 lea ecx [ebp - 0x7c]
00fea1ea call 0xe05c2a
00fea1ef and dword ptr [ebp - 4] 0
00fea1f3 lea ecx [ebp - 0x40]
00fea1f6 push 0x12621c0
00fea1fb call 0xdf8738
00fea200 xor ebx ebx
00fea202 mov esi 0x11b1c50
00fea207 inc ebx
00fea208 push esi
00fea209 mov byte ptr [ebp - 4] bl
00fea20c call dword ptr [0x113394c]
00fea212 pop ecx
00fea213 push eax
00fea214 push esi
00fea215 lea ecx [ebp - 0x40]
00fea218 call 0xe074df
00fea21d cmp dword ptr [ebp - 0x2c] 8
00fea221 lea eax [ebp - 0x40]
00fea224 lea ecx [ebp - 0x7c]
00fea227 cmovae eax dword ptr [ebp - 0x40]
00fea22b push eax
00fea22c call 0xe05d10
```

## Acceptance
The per-RVA result in [T-157 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t157.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t157.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
