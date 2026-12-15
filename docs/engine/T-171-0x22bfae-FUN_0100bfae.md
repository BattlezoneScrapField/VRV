# FUN_0100bfae (0x22bfae)

- Ticket: T-171
- RVA: `0x22bfae` / VA: `0x100bfae` (image-base-relative VA recorded in scout)
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 324 bytes, decoded 324 bytes, 85 instructions
- Body SHA256: `3ec5c12a3232a4155d1a50b9d59f686d85bea7dfeafa680457d321b19b528dd3`

## Evidence
- Scout: `evidence/deep/coverage/scout-T-171-0x22bfae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x22bfae.txt`

<!-- procedure-contracts: 0x22bfae -->

## Observed static contract
- Branches: calls_direct:9, calls_indirect:0, jumps_conditional:4, jumps_direct:1, returns:1
- Direct callees observed: 0x0x739f5 (__EH_prolog3), 0x0x22c67f (FUN_0100c67f), 0x0x32dd81 (FUN_0110dd81), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16a83c (FUN_00f4a83c), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x16b0a5 (FUN_00f4b0a5), 0x0x22bd45 (FUN_0100bd45)
- Direct callers observed (2 total, sample): 0x0x619d (unnamed), 0x0x22bd38 (unnamed)
- Mnemonic profile (top): mov:25, push:14, call:9, and:7, lea:6, movss:6, pop:3, je:3, add:3, test:2, cmp:2, xor:1
- SSE/FPU mnemonics observed: movss
- Stack/frame memory operands: 8
- Image immediates referenced (sample): 0x1128148, 0xe539f5, 0x100c67f, 0x11bf550, 0x100c0a2, 0x110dd81, 0xf4b0a5, 0xf4a83c

## Supported behavioral claims
This body an 85-instruction routine entered through __EH_prolog3 with push 4 / mov eax 0x1128148 / call 0xe539f5, using an EH frame and no stack cookie. It saves ecx into [ebp - 0x10], calls 0x100c67f with [ebp + 0xc] and [ebp + 8], zeroes [ebp - 4], and clears six dwords at [ebx + 0x5b0] with push 6 / xor eax eax / rep stosd after writing 0x11bf550 to [ebx]. On a non-null [ebp + 8] it calls 0x110dd81 on [ebx + 0x60] and performs three float transfers via movss xmm0 from [edi + 0x5b0], [edi + 0x5c0] and [edi + 0x5c4] into [esp], each followed by push of 0xafbc9e06, 0x1f16ad27 or 0x128305a3 and call 0xf4b0a5, plus a three-dword copy from [edi + 0x5b4] through [edi + 0x5bc] with push 0xac84752 / call 0xf4a83c. The null path at 0x100c0a2 ands those fields with eax and writes 0x3dcccccd to [ebx + 0x59c]; a tail check of byte [0x126b05d] and dword [0x12f8c78] may call 0x100bd45 before mov eax ebx / call 0xe539be and ret 8.

These claims are static instruction-level observations over the full decoded body, retained
disassembly and scout census. No literal string is quoted: the absolute data references in
this family did not resolve to readable NUL-terminated text in this capture, so every claim
rests on decoded operands, call targets and mnemonics only. No claim is made about behavior
at runtime. The shared helpers named above are only identified by their call edges; their
own semantics are not claimed here.

The twelve bodies share a directly observed float-update, configuration-population and object-construction spine.
Float-transform routines (0x2286a9, 0x229ff0, 0x22a693) run subss/comiss and movss/mulss loops over linked fields with thresholds and globals near 0x123d730/0x123d740, wrapped by the security cookie 0x123c034 and epilogue 0xe52e4c. A configuration populator 0x228994 writes hashed-key/float-constant pairs through 0xf4b0a5 and 0xf4ac31 with cmov/clamp logic, while a construction routine 0x22a2fe uses SEH/GS prologue 0xe53a29, rep stosd zero-fills and indirect calls through 0x1133958/0x1133360. A drainer 0x22a611 walks a list via 0xdeae50/0x100a29d and a count field at [esi+0x144], and in-set edges show 0x229ff0 calling 0x22a693, 0x22bfae calling 0x22c67f and a self-recursive edge at 0x22aa34. The remaining bodies (0x22a855, 0x22aa34, 0x22bfae, 0x22c158, 0x22c67f, 0x22cfa4) continue the same family with cookie-framed float/reconciliation loops and helper calls; all groupings rest on observed call edges, operands and mnemonics, with no runtime game behavior claimed.

## Unknowns
- The internal structure layouts and exact argument types are not established from bytes
  alone; only observed operands and call targets are reported.
- No stack layout, calling-convention detail beyond observed operands, or return-value
  contract is inferred where the disassembly does not show it.
- The absolute data references could not be read as text; no message or file tag is claimed.
- No runtime observation, allocation-size semantic or GPU/runtime equivalence is claimed.

## Disassembly excerpt (first 32 instructions of 85)
```asm
0100bfae push 4
0100bfb0 mov eax 0x1128148
0100bfb5 call 0xe539f5
0100bfba mov ebx ecx
0100bfbc mov dword ptr [ebp - 0x10] ebx
0100bfbf push dword ptr [ebp + 0xc]
0100bfc2 push dword ptr [ebp + 8]
0100bfc5 call 0x100c67f
0100bfca and dword ptr [ebp - 4] 0
0100bfce lea edx [ebx + 0x5b0]
0100bfd4 push 6
0100bfd6 xor eax eax
0100bfd8 mov dword ptr [ebx] 0x11bf550
0100bfde pop ecx
0100bfdf mov edi edx
0100bfe1 rep stosd dword ptr es:[edi] eax
0100bfe3 mov edi dword ptr [ebp + 8]
0100bfe6 test edi edi
0100bfe8 je 0x100c0a2
0100bfee push eax
0100bfef lea eax [ebx + 0x60]
0100bff2 push eax
0100bff3 call 0x110dd81
0100bff8 movss xmm0 dword ptr [edi + 0x5b0]
0100c000 add esp 4
0100c003 mov ecx dword ptr [ebx + 0x1c]
0100c006 mov esi eax
0100c008 lea eax [ebx + 0x5b0]
0100c00e mov edx esi
0100c010 movss dword ptr [esp] xmm0
0100c015 push eax
0100c016 push 0xafbc9e06
```

## Acceptance
The per-RVA result in [T-171 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t171.json) binds this
page, the capture, the exact body and an independent instruction-level review.
`python tools/check_t171.py --record` reproduces the byte, decode, call and page checks; a
structural PASS is not a semantic acceptance. All twelve pages share one boundary gate run at
the batch boundary.

## Limits
No page in this family counts a GPU candidate as accepted semantics; every claim above is
static instruction-level evidence, and no runtime observation supports any statement here.
