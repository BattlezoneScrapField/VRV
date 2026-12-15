# FUN_00ec6bc0 (0xe6bc0)

- Ticket: T-180
- RVA: `0xe6bc0` / VA: `0xec6bc0` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 245 bytes, decoded 245 bytes, 54 instructions
- Body SHA256: `5b8b68fb8a197712c3b98f601b8dbbf414cac0c34562344a2fda4048560ff201`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-180-0xe6bc0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe6bc0.txt`

<!-- procedure-contracts: 0xe6bc0 -->

## Observed static contract
- Branches: calls_direct:7, calls_indirect:0, jumps_conditional:2, jumps_direct:1, returns:1
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa1910 (FUN_00e81910), 0x11409 (FUN_00df1409), 0xe3ee5 (FUN_00ec3ee5), 0xcd23 (FUN_00decd23), 0xe8b94 (FUN_00ec8b94), 0x739be (__EH_epilog3)
- Direct callers observed (45 total, sample): 0xa7d6d (FUN_00e87d5b), 0xa8b69 (FUN_00e88b51), 0xa9fd6 (FUN_00e89fc6), 0xac464 (FUN_00e8c452), 0xad153 (FUN_00e8d142), 0xadc53 (FUN_00e8dc3b)
- Mnemonic profile (top): mov:30, call:7, and:6, push:2, test:2, lea:1, jne:1, jmp:1, xor:1, or:1, js:1, ret:1
- SSE/FPU mnemonics observed: none
- Stack/frame memory operands: 5
- Image immediates referenced (sample): 0x111f371, 0xe539f5, 0xe81910, 0x118f6e0, 0xdf1409, 0xec3ee5, 0xec6c09, 0xec6c15

## Supported behavioral claims
This body a 54-instruction extended interface initializer, sharing 0xe81910, 0xdf1409 and 0xec3ee5 with 0xe6ab8. It stores 0x118f6e0 into [edi], copies [argument + 0x2e0] into [edi + 0x124], zeroes fields of [ebx + 0x748], copies dwords from [ebx + 0x478] at offsets 0x2e7c, 0x2de8, 0x2df0, 0x2dfc and [ebx + 0x714] into edi fields, calls 0xdecd23 and 0xec8b94, and stores 0x41700000 into [edi + 0x110]. It returns with ret 8. The scout census records 7 direct call sites and no observed callers.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies form a directly observed interface-action object and selection-mask family. Five small wrappers 0xe4c8f, 0xe4cd4, 0xe4d1f, 0xe5918 and 0xe595c allocate 0x158-byte objects through 0x110c613 with distinct class pointers, zero them via 0xe5458d and call their own constructors. Two initializers 0xe6ab8 and 0xe6bc0 share 0xe81910, 0xdf1409 and 0xec3ee5, with 0xe6bc0 adding field copies from [ebx + 0x478]. The dispatcher 0xe4f28 calls the in-set helpers 0xe595c, 0xe4d1f and 0xe5918 and performs virtual dispatch; 0xe50eb applies float bounds with comiss before virtual calls. The selection routines 0xe5d58, 0xe882e and 0xe9679 walk mask arrays at [object + 0xac] bounded by [object + 0xa8], resolving entries with 0xf14818 and 0xf146cb and reporting through virtuals. All groupings rest on observed call edges, operands and mnemonics from the retained disassembly and scout census, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 54)
```asm
00ec6bc0 push 4
00ec6bc2 mov eax 0x111f371
00ec6bc7 call 0xe539f5
00ec6bcc mov edi ecx
00ec6bce mov dword ptr [ebp - 0x10] edi
00ec6bd1 mov ebx dword ptr [ebp + 8]
00ec6bd4 push ebx
00ec6bd5 call 0xe81910
00ec6bda and dword ptr [ebp - 4] 0
00ec6bde lea ecx [edi + 0xa0]
00ec6be4 mov dword ptr [edi] 0x118f6e0
00ec6bea call 0xdf1409
00ec6bef mov ecx edi
00ec6bf1 mov byte ptr [ebp - 4] 1
00ec6bf5 call 0xec3ee5
00ec6bfa mov eax dword ptr [ebp + 0xc]
00ec6bfd test eax eax
00ec6bff jne 0xec6c09
00ec6c01 and dword ptr [edi + 0x124] eax
00ec6c07 jmp 0xec6c15
00ec6c09 mov eax dword ptr [eax + 0x2e0]
00ec6c0f mov dword ptr [edi + 0x124] eax
00ec6c15 mov eax dword ptr [ebx + 0x748]
00ec6c1b xor ecx ecx
00ec6c1d and dword ptr [eax] 0
00ec6c20 and dword ptr [eax + 0x1c] 0
00ec6c24 mov word ptr [eax + 0x38] cx
00ec6c28 mov ecx edi
00ec6c2a mov byte ptr [eax + 0x24] 0
00ec6c2e or dword ptr [edi + 0x12c] 0xffffffff
00ec6c35 mov esi dword ptr [ebx + 0x478]
00ec6c3b mov eax dword ptr [esi + 0x2e7c]
```

## Acceptance
The per-RVA result in [T-180 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t180.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t180.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
