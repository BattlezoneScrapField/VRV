# GetPlayerODF (0xd4992)

- Ticket: T-604
- RVA: `0xd4992` / VA: `0xeb4992`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 437 bytes, decoded 437 bytes, 119 instructions
- Body SHA256: `b3cf0755bb2aa50a27c637c112988a63ccf8cb170a69081c93db11780babb6e3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4992.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4992.txt`

<!-- procedure-contracts: 0xd4992 -->

## Observed static contract
- Direct callees observed: 0xd5d04 (GetCVarItemInt), 0x1d5dcc (FUN_00fb5dcc), 0x1c6432 (FUN_00fa6432), 0x222262 (FUN_01002262), 0x1c6432 (FUN_00fa6432), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 14, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:35, push:18, pop:9, cmp:9, call:7, test:5, jne:5, jmp:5, je:5, inc:3, xor:2, and:2
- SSE/FPU mnemonics: cvtdq2ps, cvttss2si
- Stack memory operands: 11
- Image immediates referenced: 0xeb49b9, 0xeb5d04, 0xeb4a8a, 0xeb49e3, 0xeb49e3, 0x118dad8, 0xeb4ace, 0xfb5dcc

## Supported behavioral claims
A 119-instruction body over 437 retained bytes with 0 observed direct callers. Mnemonic profile: mov:35, push:18, pop:9, cmp:9, call:7, test:5, jne:5, jmp:5, je:5, inc:3, xor:2, and:2. Branch census: {"calls_direct": 7, "jumps_conditional": 14, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xd5d04 (GetCVarItemInt), 0x1d5dcc (FUN_00fb5dcc), 0x1c6432 (FUN_00fa6432), 0x222262 (FUN_01002262), 0x1c6432 (FUN_00fa6432), 0x32d6a8 (FUN_0110d6a8). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, cvttss2si. These are static observations from the retained linear decode of 0xd4992; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 119 instructions)
```asm
00eb4992 push ebp
00eb4993 mov ebp esp
00eb4995 sub esp 0x84
00eb499b push ebx
00eb499c push esi
00eb499d mov esi dword ptr [ebp + 0xc]
00eb49a0 push edi
00eb49a1 xor edi edi
00eb49a3 test esi esi
00eb49a5 jne 0xeb49b9
00eb49a7 push 1
00eb49a9 push dword ptr [ebp + 8]
00eb49ac call 0xeb5d04
00eb49b1 pop ecx
00eb49b2 pop ecx
00eb49b3 push eax
00eb49b4 jmp 0xeb4a8a
00eb49b9 push 2
00eb49bb pop ebx
00eb49bc cmp esi 1
00eb49bf je 0xeb49e3
00eb49c1 cmp esi ebx
00eb49c3 je 0xeb49e3
00eb49c5 mov dword ptr [0xb64205c] 0x14af
00eb49cf mov dword ptr [0xb642064] 1
00eb49d9 push 0x118dad8
00eb49de jmp 0xeb4ace
00eb49e3 mov ecx dword ptr [ebp + 8]
00eb49e6 call 0xfb5dcc
00eb49eb mov cl al
00eb49ed mov dword ptr [ebp - 4] edi
00eb49f0 mov eax edi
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
