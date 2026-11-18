# FUN_00ed1a4d (0xf1a4d)

- Ticket: T-158
- RVA: `0xf1a4d` / VA: `0xed1a4d` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 972 bytes, decoded 972 bytes, 235 instructions
- Body SHA256: `0a3216eb3d1a5060ccc4d68bd796dda1742623eb63436730218cd44af8ff075d`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-158-0xf1a4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf1a4d.txt`

<!-- procedure-contracts: 0xf1a4d -->

## Observed static contract
- Branches: calls_direct:16, calls_indirect:1, jumps_conditional:32, jumps_direct:12, returns:1
- Direct callees observed: 0x0xedce3 (FUN_00ecdce3), 0x0xed41d (FUN_00ecd41d), 0x0xf1800 (FUN_00ed1800), 0x0x1f0eb1 (FUN_00fd0eb1), 0x0x12533 (FUN_00df2533), 0x0xf2b25 (FUN_00ed2b25), 0x0xf3723 (FUN_00ed3723), 0x0xf307a (FUN_00ed307a)
- Direct callers observed (26 total, sample): 0x0x119307 (unnamed), 0x0x1196df (FUN_00ef95e1), 0x0x11983a (FUN_00ef97d0), 0x0x119bb4 (FUN_00ef9b41), 0x0x119c74 (FUN_00ef9c28), 0x0x119d82 (FUN_00ef9cf5)
- Mnemonic profile (top): mov:39, movss:31, call:17, jne:16, test:16, cmp:13, jmp:12, push:10, je:10, pop:10, xor:9, lea:5
- SSE/FPU mnemonics observed: addss, comiss, minss, movsd, movss, mulss, subsd, subss
- Stack/frame memory operands: 23
- Image immediates referenced (sample): 0xed1a81, 0xecdce3, 0xecd41d, 0xed1abc, 0xed1e12, 0xed1ac5, 0xed1800, 0xed1adf

## Supported behavioral claims
This body a frame-update accumulator over the entity registry: it derives a millisecond delta from 0x13dc260 minus 0xb6d8bc0, doubles the stored delta-time at 0xb6d8bb8 via 0xecdce3/0xecd41d, optionally calls 0xed1800 when its bool argument is set, reads a 3-float component vector from 0x13dc298+0xc0, and then iterates the global array at 0x126ac90 calling the family helpers 0xed2b25/0xed3723/0xed307a/0xed3769/0xecf294/0xed01a6; it finishes through 0xed2d95. Twenty-six callers reference it.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. Every quoted message and compiler file tag was read as a
NUL-terminated string at the raw offset of the referenced absolute VA in this exact capture;
no claim is made about behavior at runtime. The common callee `0xdf20ed`
is a shared report/dispose helper reached by several members; its own semantics are not claimed
here. The `.rdata` build stamps and compiler file tags are observed string bytes, not proof
of a particular source revision.

The family is one of spatial contact / entity-list control: the members share the entity
array rooted at the global count `0x126ac74` and pointer table `0x126ac90`, the guarded
latch `0x126ac68`, and the common teardown leaf `0xed307a`. Several members use SSE scalar
float math (subss/mulss/addss/comiss) over per-entity fields and the global float constants,
and the larger members build or clamp scalar component vectors through shared constructors.
The family-level interpretation rests on these directly observed call edges and operands;
the absolute data references in this family are float/constant data, not diagnostic strings,
so no quoted message is claimed. Nothing here is a claim about runtime game behavior.

## Unknowns
- The internal control-object layout and the exact argument types are not established from
  bytes alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 235)
```asm
00ed1a4d push ebp
00ed1a4e mov ebp esp
00ed1a50 and esp 0xfffffff8
00ed1a53 sub esp 0x2c
00ed1a56 push ebx
00ed1a57 push esi
00ed1a58 mov esi dword ptr [0x13dc260]
00ed1a5e mov bl cl
00ed1a60 mov eax esi
00ed1a62 mov byte ptr [esp + 0xf] bl
00ed1a66 sub eax dword ptr [0xb6d8bc0]
00ed1a6c push edi
00ed1a6d cmp eax 0x3a98
00ed1a72 jbe 0xed1a81
00ed1a74 xor cl cl
00ed1a76 call 0xecdce3
00ed1a7b mov dword ptr [0xb6d8bc0] esi
00ed1a81 mov eax dword ptr [0x12a8e18]
00ed1a86 movsd xmm0 qword ptr [eax + 0x80]
00ed1a8e movaps xmm1 xmm0
00ed1a91 subsd xmm1 qword ptr [0xb6d8bb8]
00ed1a99 movsd qword ptr [0xb6d8bb8] xmm0
00ed1aa1 movsd qword ptr [esp + 0x20] xmm1
00ed1aa7 call 0xecd41d
00ed1aac cmp dword ptr [0x126ac68] 0
00ed1ab3 jne 0xed1abc
00ed1ab5 xor al al
00ed1ab7 jmp 0xed1e12
00ed1abc test bl bl
00ed1abe je 0xed1ac5
00ed1ac0 call 0xed1800
00ed1ac5 mov eax dword ptr [0x13dc298]
```

## Acceptance
The per-RVA result in [T-158 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t158.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t158.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
