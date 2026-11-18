# FUN_00fe9abe (0x209abe)

- Ticket: T-157
- RVA: `0x209abe` / VA: `0xfe9abe` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 522 bytes, decoded 522 bytes, 150 instructions
- Body SHA256: `a2f3032cd5d88bc9f6a010ee8a82954cd49c77239473c3d76dd9b25a7707d4fa`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-157-0x209abe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x209abe.txt`

<!-- procedure-contracts: 0x209abe -->

## Observed static contract
- Branches: calls_direct:30, calls_indirect:2, jumps_conditional:12, jumps_direct:1, returns:1
- Direct callees observed: 0x0x73a29 (__EH_prolog3_GS), 0x0x20946b (FUN_00fe946b), 0x0x120ed (FUN_00df20ed), 0x0x25c2a (FUN_00e05c2a), 0x0x18738 (FUN_00df8738), 0x0x274df (FUN_00e074df), 0x0x25d10 (FUN_00e05d10), 0x0x21f83f (FUN_00fff83f)
- Direct callers observed (1 total, sample): 0x0x72b88 (FUN_00e529fb)
- Mnemonic profile (top): call:32, lea:28, mov:26, push:21, jne:8, cmp:7, test:6, add:4, and:3, pop:3, jb:3, or:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 32
- Image immediates referenced (sample): 0x1126f27, 0xe53a29, 0xfe946b, 0xdf20ed, 0xe05c2a, 0xdf8738, 0x11b1c50, 0x113394c

## Supported behavioral claims
This body a restart/session event dispatcher: it reads the keyed values `restart`, `restartType`, `NONE` and the event name `network.session.mymodchanged`, calls 0xfe946b and the report helper 0xdf20ed, and reaches 0xe05c2a/0xe074df/0xe05d10 string handling plus 0xdf8738. Its single caller is 0xe529fb.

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

## Disassembly excerpt (first 32 instructions of 150)
```asm
00fe9abe push 0xa0
00fe9ac3 mov eax 0x1126f27
00fe9ac8 call 0xe53a29
00fe9acd mov ebx ecx
00fe9acf mov eax dword ptr [ebx]
00fe9ad1 lea ecx [ebp - 0xac]
00fe9ad7 push ecx
00fe9ad8 mov ecx ebx
00fe9ada call dword ptr [eax + 8]
00fe9add and dword ptr [ebp - 4] 0
00fe9ae1 push eax
00fe9ae2 call 0xfe946b
00fe9ae7 or dword ptr [ebp - 4] 0xffffffff
00fe9aeb lea ecx [ebp - 0xac]
00fe9af1 call 0xdf20ed
00fe9af6 push 9
00fe9af8 pop ecx
00fe9af9 xor eax eax
00fe9afb lea edi [ebp - 0x7c]
00fe9afe rep stosd dword ptr es:[edi] eax
00fe9b00 sub esp 0xc
00fe9b03 lea ecx [ebp - 0x7c]
00fe9b06 call 0xe05c2a
00fe9b0b push 0x12621c0
00fe9b10 lea ecx [ebp - 0x28]
00fe9b13 mov dword ptr [ebp - 4] 1
00fe9b1a call 0xdf8738
00fe9b1f mov esi 0x11b1c50
00fe9b24 mov byte ptr [ebp - 4] 2
00fe9b28 push esi
00fe9b29 call dword ptr [0x113394c]
00fe9b2f pop ecx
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
