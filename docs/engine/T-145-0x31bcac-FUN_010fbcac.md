# FUN_010fbcac at `0x31bcac`

`FUN_010fbcac`, RVA `0x31bcac`: 656 bytes, 192 instructions, decoded 656 bytes (VA `0x10fbcac`).

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e624919c1e12a66792cd486bd3060ae33e5e76452f2d269fb97ee9141cc18740`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x31bcac.txt), [scout](../../../../_BZ_REA/evidence/deep/coverage/scout-T-145-0x31bcac.json).

<!-- procedure-contracts: 0x31bcac -->

## Observed contract
Static instruction-level observations from retained disassembly/scout:
- 192 instructions decode to 656 bytes over the inventoried span (656 bytes).
- Branch/call profile: {'calls_direct': 12, 'calls_indirect': 5, 'jumps_conditional': 19, 'jumps_direct': 6, 'returns': 1}. Direct calls: 12. Callers observed: 1.
- Mnemonics/counts: mov=61, push=26, call=17, cmp=11, lea=9, add=9, test=8, jne=8, pop=7, jmp=6, inc=5, je=5
- Stack memory operands (ebp/esp-based): 24. SSE mnemonics observed: (none).
- Observed callers (scout):
- 0x31c2a3 (sub_31c2a3)
- Direct call/callee references:
- site 0x31bcb6 -> 0x73a29 (__EH_prolog3_GS)
- site 0x31bd2b -> 0x73ae0 (__alloca_probe_16)
- site 0x31bd6e -> 0x32dd81 (FUN_0110dd81)
- site 0x31bd74 -> 0x33344a (FUN_0111344a)
- site 0x31bddd -> 0x72e5d (FUN_00e52e5d)
- site 0x31bdef -> 0x58bec (FUN_00e38bec)
- site 0x31be2c -> 0x117a5 (FUN_00df17a5)
- site 0x31be41 -> 0x59bd8 (FUN_00e39bd8)
- site 0x31be59 -> 0x32dd81 (FUN_0110dd81)
- site 0x31be7a -> 0x59bd8 (FUN_00e39bd8)
- site 0x31be81 -> 0x72e5d (FUN_00e52e5d)
- site 0x31bf34 -> 0x739d3 (FUN_00e539d3)
- Immediate/image references (sample):
- 0x31bcb1 value 0x34dbdf section .text
- 0x31bcb6 value 0x73a29 section .text
- 0x31bcdd value 0x31bd14 section .text
- 0x31bce8 value 0x353910 section .rdata
- 0x31bcf1 value 0x31bd0e section .text
- 0x31bcf7 value 0x41a7e4 section .rdata
- 0x31bcfc value 0x3535d8 section .rdata
- 0x31bd06 value 0x31bd0e section .text
- 0x31bd0c value 0x31bce1 section .text
- 0x31bd24 value 0x31bd1f section .text
- 0x31bd2b value 0x73ae0 section .text
- 0x31bd3f value 0x35395c section .rdata
- 0x31bd4e value 0x3535f0 section .rdata
- 0x31bd5f value 0x31bd92 section .text
- 0x31bd6e value 0x32dd81 section .text
- 0x31bd74 value 0x33344a section .text
- 0x31bd7e value 0x31bd8b section .text
- 0x31bd84 value 0x31bd8b section .text
- 0x31bd89 value 0x31bd98 section .text
- 0x31bd8d value 0x31bf2e section .text
- ... (45 total)

Representative retained disassembly excerpt:
```asm
0031bcac push 0x21c
0031bcb1 mov eax, 0x112dbdf
0031bcb6 call 0xe53a29
0031bcbb mov ebx, ecx
0031bcbd mov dword ptr [ebp - 0x214], ebx
0031bcc3 lea ecx, [ebx + 0x2c0]
0031bcc9 add ecx, dword ptr [ebx + 0x344]
0031bccf lea edi, [ebx + 0x2c0]
0031bcd5 add edi, dword ptr [ebx + 0x340]
0031bcdb cmp edi, ecx
0031bcdd jbe 0x10fbd14
0031bcdf mov ebx, ecx
0031bce1 lea esi, [edi - 1]
0031bce4 movsx eax, byte ptr [esi]
0031bce7 push eax
0031bce8 call dword ptr [0x1133910]
0031bcee pop ecx
0031bcef test eax, eax
0031bcf1 jne 0x10fbd0e
0031bcf3 movsx eax, byte ptr [esi]
0031bcf6 push eax
0031bcf7 push 0x11fa7e4
0031bcfc call dword ptr [0x11335d8]
0031bd02 pop ecx
0031bd03 pop ecx
0031bd04 test eax, eax
0031bd06 jne 0x10fbd0e
0031bd08 mov edi, esi
0031bd0a cmp edi, ebx
0031bd0c ja 0x10fbce1
0031bd0e mov ebx, dword ptr [ebp - 0x214]
0031bd14 mov esi, edi
0031bd16 mov dword ptr [ebx + 0x4334], edi
0031bd1c lea ecx, [esi + 1]
0031bd1f mov al, byte ptr [esi]
0031bd21 inc esi
0031bd22 test al, al
0031bd24 jne 0x10fbd1f
0031bd26 sub esi, ecx
0031bd28 inc esi
```

## Limits and unknowns
- Semantic role, higher-level API intent, and external side effects beyond directly observed instructions/calls are not fully proven statically.
- Indirect targets, runtime values, dynamic object layouts, and unseen callers/contexts are not established by this static evidence.
- No runtime observation or GPU candidate supports these claims.
