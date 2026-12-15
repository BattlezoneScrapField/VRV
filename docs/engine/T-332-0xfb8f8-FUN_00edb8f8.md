# FUN_00edb8f8 (0xfb8f8)

- Ticket: T-332
- RVA: `0xfb8f8` / VA: `0xedb8f8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 675 bytes, decoded 675 bytes, 199 instructions
- Body SHA256: `5b0ae65ded08a50a1fd596ac6db352c28cdef783169ced00f96f583078556a0c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfb8f8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb8f8.txt`

<!-- procedure-contracts: 0xfb8f8 -->

## Observed static contract
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x27027a (FUN_0105027a), 0x2b4420 (FUN_01094420), 0x2c5bd0 (FUN_010a5bd0), 0x7458d (memset), 0x2b59b0 (FUN_010959b0), 0xfb8f8 (FUN_00edb8f8), 0x2b5c70 (FUN_01095c70)
- Direct callers observed (3 total): 0xf9d2d (FUN_00ed9bdf), 0xfb8b3 (FUN_00edb88c), 0xfba04 (FUN_00edb8f8)
- Branch census: `{"calls_direct": 21, "jumps_conditional": 26, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:48, push:24, cmp:23, call:21, pop:15, je:14, jne:6, xor:5, lea:5, jl:5, jmp:4, movzx:4
- SSE/FPU mnemonics: movss
- Stack memory operands: 24
- Image immediates referenced: 0x111f8e4, 0x1118d38, 0xedb942, 0xedb942, 0xedb942, 0x105027a, 0xedb946, 0xedb96b

## Supported behavioral claims
This body a 199-instruction body over 675 retained bytes with 3 observed direct callers. Mnemonic profile: mov:48, push:24, cmp:23, call:21, pop:15, je:14, jne:6, xor:5. Branch census: {"calls_direct": 21, "jumps_conditional": 26, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x338d38 (__EH_prolog3_GS_align), 0x27027a (FUN_0105027a), 0x2b4420 (FUN_01094420), 0x2c5bd0 (FUN_010a5bd0), 0x7458d (memset), 0x2b59b0 (FUN_010959b0). Direct callers (sample): 0xf9d2d (FUN_00ed9bdf), 0xfb8b3 (FUN_00edb88c), 0xfba04 (FUN_00edb8f8). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xfb8f8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 199 instructions)
```asm
00edb8f8 push 0x10
00edb8fa push 0x88
00edb8ff mov eax 0x111f8e4
00edb904 call 0x1118d38
00edb909 mov edi edx
00edb90b mov dword ptr [ebp - 0x84] edi
00edb911 mov esi ecx
00edb913 mov ecx dword ptr [0x12a2ec0]
00edb919 cmp byte ptr [ecx + 0x20be] 0
00edb920 je 0xedb942
00edb922 cmp byte ptr [ebx + 0x1c] 0
00edb926 jne 0xedb942
00edb928 cmp byte ptr [ebx + 0x18] 0
00edb92c jne 0xedb942
00edb92e push ecx
00edb92f mov ecx esi
00edb931 call 0x105027a
00edb936 pop ecx
00edb937 mov ecx dword ptr [0x12a2ec0]
00edb93d mov byte ptr [ebp - 0x7c] al
00edb940 jmp 0xedb946
00edb942 mov byte ptr [ebp - 0x7c] 0
00edb946 xor eax eax
00edb948 push 2
00edb94a pop edx
00edb94b cmp byte ptr [ecx + 0x20bb] al
00edb951 je 0xedb96b
00edb953 movzx ecx byte ptr [ecx + 0x20c0]
00edb95a sub ecx edx
00edb95c je 0xedb968
00edb95e sub ecx 1
00edb961 jne 0xedb96b
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
