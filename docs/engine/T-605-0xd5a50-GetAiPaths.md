# GetAiPaths (0xd5a50)

- Ticket: T-605
- RVA: `0xd5a50` / VA: `0xeb5a50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 49 instructions
- Body SHA256: `2180b798e253262e10aa2d5d0df1679d4d8a161e51d56d9af7b8613de89c41c3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5a50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5a50.txt`

<!-- procedure-contracts: 0xd5a50 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:13, push:9, cmp:6, pop:6, je:3, call:3, and:2, add:2, jl:1, jae:1, inc:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb5a72, 0x1133770, 0xeb5a61, 0xe5458d, 0xeb5ad6, 0xeb5ad6, 0xeb5acf, 0x11338e8

## Supported behavioral claims
A 49-instruction body over 145 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, push:9, cmp:6, pop:6, je:3, call:3, and:2, add:2, jl:1, jae:1, inc:1, jne:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5a50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00eb5a50 push ebp
00eb5a51 mov ebp esp
00eb5a53 push ebx
00eb5a54 mov ebx dword ptr [ebp + 0xc]
00eb5a57 push esi
00eb5a58 push edi
00eb5a59 mov edi dword ptr [ebp + 8]
00eb5a5c mov esi 0xb6435d0
00eb5a61 cmp dword ptr [esi] 0
00eb5a64 je 0xeb5a72
00eb5a66 push dword ptr [esi]
00eb5a68 call dword ptr [0x1133770]
00eb5a6e and dword ptr [esi] 0
00eb5a71 pop ecx
00eb5a72 add esi 4
00eb5a75 cmp esi 0xb6445d0
00eb5a7b jl 0xeb5a61
00eb5a7d push 0x1000
00eb5a82 push 0
00eb5a84 push 0xb6435d0
00eb5a89 call 0xe5458d
00eb5a8e mov ecx dword ptr [0x1263dc0]
00eb5a94 add esp 0xc
00eb5a97 and dword ptr [edi] 0
00eb5a9a mov eax dword ptr [ecx + 4]
00eb5a9d mov esi dword ptr [eax]
00eb5a9f cmp esi eax
00eb5aa1 je 0xeb5ad6
00eb5aa3 cmp dword ptr [edi] 0x400
00eb5aa9 jae 0xeb5ad6
00eb5aab mov eax dword ptr [esi + 0xc]
00eb5aae cmp dword ptr [eax + 4] 0
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
