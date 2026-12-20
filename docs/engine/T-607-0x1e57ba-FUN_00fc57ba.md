# FUN_00fc57ba (0x1e57ba)

- Ticket: T-607
- RVA: `0x1e57ba` / VA: `0xfc57ba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1225 bytes, decoded 1225 bytes, 336 instructions
- Body SHA256: `6554566ab621532721f8db69ff542537a2793ba84dfd45721c6047e5d04b74c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e57ba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e57ba.txt`

<!-- procedure-contracts: 0x1e57ba -->

## Observed static contract
- Direct callees observed: 0x1e56f2 (FUN_00fc56f2), 0x2abbff (FUN_0108bbff), 0x29777d (FUN_0107777d), 0x2923e5 (FUN_010723e5), 0x292402 (FUN_01072402), 0x292402 (FUN_01072402), 0x1e437d (FUN_00fc437d), 0x72e5d (FUN_00e52e5d)
- Direct callers observed (7 total): 0x1cbe12 (FUN_00fabde1), 0x1cf943 (FUN_00faf8e3), 0x1d2617 (FUN_00fb2600), 0x1d293f (FUN_00fb27a9), 0x1d5150 (FUN_00fb501e), 0x1ea5e4 (FUN_00fca4b8), 0x1ea80b (FUN_00fca6d5)
- Branch census: `{"calls_direct": 27, "calls_indirect": 15, "jumps_conditional": 21, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:114, push:73, call:42, cmp:20, pop:16, lea:13, jne:13, add:10, xor:8, je:6, movzx:4, rep movsd:3
- SSE/FPU mnemonics: none
- Stack memory operands: 20
- Image immediates referenced: 0x123c034, 0xfc57e9, 0xfc5c72, 0xfc56f2, 0x108bbff, 0x1185748, 0x107777d, 0x113398c

## Supported behavioral claims
A 336-instruction body over 1225 retained bytes with 7 observed direct callers. Mnemonic profile: mov:114, push:73, call:42, cmp:20, pop:16, lea:13, jne:13, add:10, xor:8, je:6, movzx:4, rep movsd:3. Branch census: {"calls_direct": 27, "calls_indirect": 15, "jumps_conditional": 21, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1e56f2 (FUN_00fc56f2), 0x2abbff (FUN_0108bbff), 0x29777d (FUN_0107777d), 0x2923e5 (FUN_010723e5), 0x292402 (FUN_01072402), 0x292402 (FUN_01072402). Direct callers (sample): 0x1cbe12 (FUN_00fabde1), 0x1cf943 (FUN_00faf8e3), 0x1d2617 (FUN_00fb2600), 0x1d293f (FUN_00fb27a9), 0x1d5150 (FUN_00fb501e), 0x1ea5e4 (FUN_00fca4b8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e57ba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 336 instructions)
```asm
00fc57ba push ebp
00fc57bb mov ebp esp
00fc57bd sub esp 0x1f8
00fc57c3 mov eax dword ptr [0x123c034]
00fc57c8 xor eax ebp
00fc57ca mov dword ptr [ebp - 8] eax
00fc57cd push ebx
00fc57ce mov ebx ecx
00fc57d0 push esi
00fc57d1 push edi
00fc57d2 cmp dword ptr [ebx + 0x1c] 0
00fc57d6 je 0xfc57e9
00fc57d8 mov eax dword ptr [ebp + 8]
00fc57db cmp eax dword ptr [ebx + 0x28]
00fc57de je 0xfc5c72
00fc57e4 call 0xfc56f2
00fc57e9 inc dword ptr [ebx + 0x3c]
00fc57ec call 0x108bbff
00fc57f1 mov dword ptr [ebx + 0x1c] eax
00fc57f4 mov ecx eax
00fc57f6 push 1
00fc57f8 mov edx dword ptr [eax]
00fc57fa call dword ptr [edx + 0xb0]
00fc5800 mov eax dword ptr [ebx + 0x1c]
00fc5803 sub esp 0x14
00fc5806 mov esi 0x1185748
00fc580b mov edx dword ptr [eax]
00fc580d push 5
00fc580f pop ecx
00fc5810 mov edi esp
00fc5812 rep movsd dword ptr es:[edi] dword ptr [esi]
00fc5814 push 0x3a98
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
