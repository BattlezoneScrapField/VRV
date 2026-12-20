# GetGroup (0xd3f28)

- Ticket: T-604
- RVA: `0xd3f28` / VA: `0xeb3f28`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 35 instructions
- Body SHA256: `c1a9cc1e2334a3f2edaccc3ad8cf2da8c5dc03565982f58a059ab4c25c1357a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3f28.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3f28.txt`

<!-- procedure-contracts: 0xd3f28 -->

## Observed static contract
- Direct callees observed: 0x1a4dc2 (FUN_00f84dc2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:6, mov:6, add:4, je:3, sub:3, cmp:2, ja:2, call:2, jmp:2, pop:2, test:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb3f7b, 0xeb3f7b, 0xf84dc2, 0xeb3f7b, 0xeb3f69, 0xeb3f64, 0xeb3f7b, 0xeb3f6c

## Supported behavioral claims
A 35-instruction body over 86 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, add:4, je:3, sub:3, cmp:2, ja:2, call:2, jmp:2, pop:2, test:1, jne:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1a4dc2 (FUN_00f84dc2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3f28; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00eb3f28 push ebp
00eb3f29 mov ebp esp
00eb3f2b mov ecx dword ptr [ebp + 8]
00eb3f2e mov edx dword ptr [ebp + 0xc]
00eb3f31 push esi
00eb3f32 mov esi dword ptr [ebp + 0x14]
00eb3f35 mov byte ptr [esi] 0
00eb3f38 cmp ecx 0xf
00eb3f3b ja 0xeb3f7b
00eb3f3d cmp edx 9
00eb3f40 ja 0xeb3f7b
00eb3f42 call 0xf84dc2
00eb3f47 test eax eax
00eb3f49 je 0xeb3f7b
00eb3f4b mov ecx dword ptr [ebp + 0x10]
00eb3f4e sub ecx 0
00eb3f51 je 0xeb3f69
00eb3f53 sub ecx 1
00eb3f56 je 0xeb3f64
00eb3f58 sub ecx 1
00eb3f5b jne 0xeb3f7b
00eb3f5d add eax 0x620
00eb3f62 jmp 0xeb3f6c
00eb3f64 add eax 0x68
00eb3f67 jmp 0xeb3f6c
00eb3f69 add eax 0x28
00eb3f6c push -1
00eb3f6e push eax
00eb3f6f push 0x40
00eb3f71 push esi
00eb3f72 call dword ptr [0x1133958]
00eb3f78 add esp 0x10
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
