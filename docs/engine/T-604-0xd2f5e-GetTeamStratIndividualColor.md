# GetTeamStratIndividualColor (0xd2f5e)

- Ticket: T-604
- RVA: `0xd2f5e` / VA: `0xeb2f5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 144 bytes, decoded 144 bytes, 46 instructions
- Body SHA256: `11b2690491f768901b0166cc6dfdbb02a4acc0b65530a787074032620f3d3114`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2f5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2f5e.txt`

<!-- procedure-contracts: 0xd2f5e -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:16, movzx:9, push:4, pop:4, sub:3, je:2, jmp:2, xor:1, dec:1, cmp:1, ja:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0xeb2fe9, 0xeb2fcb, 0xeb2fad, 0xeb2fe9, 0xeb2fe7, 0x1247b02, 0x1247b01, 0x1247b00

## Supported behavioral claims
A 46-instruction body over 144 retained bytes with 0 observed direct callers. Mnemonic profile: mov:16, movzx:9, push:4, pop:4, sub:3, je:2, jmp:2, xor:1, dec:1, cmp:1, ja:1, jne:1. Branch census: {"jumps_conditional": 4, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2f5e; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00eb2f5e push ebp
00eb2f5f mov ebp esp
00eb2f61 mov edx dword ptr [ebp + 0x10]
00eb2f64 mov ecx dword ptr [ebp + 0xc]
00eb2f67 push ebx
00eb2f68 push esi
00eb2f69 mov esi dword ptr [ebp + 0x14]
00eb2f6c xor ebx ebx
00eb2f6e push edi
00eb2f6f mov edi dword ptr [ebp + 0x18]
00eb2f72 dec ecx
00eb2f73 mov dword ptr [edx] ebx
00eb2f75 mov dword ptr [esi] ebx
00eb2f77 mov dword ptr [edi] ebx
00eb2f79 cmp ecx 9
00eb2f7c ja 0xeb2fe9
00eb2f7e mov eax dword ptr [ebp + 8]
00eb2f81 sub eax ebx
00eb2f83 je 0xeb2fcb
00eb2f85 sub eax 1
00eb2f88 je 0xeb2fad
00eb2f8a sub eax 1
00eb2f8d jne 0xeb2fe9
00eb2f8f movzx eax byte ptr [ecx*4 + 0x14b82e2]
00eb2f97 mov dword ptr [edx] eax
00eb2f99 movzx eax byte ptr [ecx*4 + 0x14b82e1]
00eb2fa1 mov dword ptr [esi] eax
00eb2fa3 movzx eax byte ptr [ecx*4 + 0x14b82e0]
00eb2fab jmp 0xeb2fe7
00eb2fad movzx eax byte ptr [ecx*4 + 0x1247b02]
00eb2fb5 mov dword ptr [edx] eax
00eb2fb7 movzx eax byte ptr [ecx*4 + 0x1247b01]
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
