# FUN_00eabc7e (0xcbc7e)

- Ticket: T-337
- RVA: `0xcbc7e` / VA: `0xeabc7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 34 instructions
- Body SHA256: `b5bf811586909a590199f2be45ba5cd2755d6522c406dc1206d83fbcff0a2e07`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcbc7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbc7e.txt`

<!-- procedure-contracts: 0xcbc7e -->

## Observed static contract
- Direct callees observed: 0xca6da (FUN_00eaa6da)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, cmp:1, jl:1, jmp:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xeabcbe, 0xeabcc1, 0xeaa6da

## Supported behavioral claims
This body a 34-instruction body over 82 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, cmp:1, jl:1, jmp:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xca6da (FUN_00eaa6da). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbc7e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00eabc7e push ebp
00eabc7f mov ebp esp
00eabc81 push ebx
00eabc82 push esi
00eabc83 mov esi dword ptr [ebp + 8]
00eabc86 mov ebx 0x1185e00
00eabc8b push edi
00eabc8c mov edi ecx
00eabc8e mov ecx esi
00eabc90 push ebx
00eabc91 mov edx dword ptr [esi]
00eabc93 push 1
00eabc95 lea eax [edi + 0x7c]
00eabc98 push eax
00eabc99 call dword ptr [edx + 0xa4]
00eabc9f cmp dword ptr [esi + 4] 0x466
00eabca6 lea ecx [edi + 0x84]
00eabcac jl 0xeabcbe
00eabcae mov eax dword ptr [esi]
00eabcb0 push ebx
00eabcb1 push 4
00eabcb3 push ecx
00eabcb4 mov ecx esi
00eabcb6 call dword ptr [eax + 0x94]
00eabcbc jmp 0xeabcc1
00eabcbe and dword ptr [ecx] 0
00eabcc1 push esi
00eabcc2 mov ecx edi
00eabcc4 call 0xeaa6da
00eabcc9 pop edi
00eabcca pop esi
00eabccb pop ebx
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
