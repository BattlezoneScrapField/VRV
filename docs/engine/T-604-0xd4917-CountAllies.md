# CountAllies (0xd4917)

- Ticket: T-604
- RVA: `0xd4917` / VA: `0xeb4917`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 78 bytes, decoded 78 bytes, 35 instructions
- Body SHA256: `e2ea7d2a91a761d992eda488b5ac5152557af920c497f5d4a96425e4760e72b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4917.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4917.txt`

<!-- procedure-contracts: 0xd4917 -->

## Observed static contract
- Direct callees observed: 0xd48f0 (GetFirstAlliedTeam), 0xd48c9 (GetLastAlliedTeam), 0x1d61d7 (FUN_00fb61d7), 0xd48c9 (GetLastAlliedTeam)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: push:6, pop:6, mov:4, call:4, cmp:3, xor:2, ret:2, je:2, inc:2, jne:1, jmp:1, test:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb4927, 0xeb48f0, 0xeb48c9, 0xeb495a, 0xeb4951, 0xfb61d7, 0xeb4951, 0xeb48c9

## Supported behavioral claims
A 35-instruction body over 78 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, pop:6, mov:4, call:4, cmp:3, xor:2, ret:2, je:2, inc:2, jne:1, jmp:1, test:1. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0xd48f0 (GetFirstAlliedTeam), 0xd48c9 (GetLastAlliedTeam), 0x1d61d7 (FUN_00fb61d7), 0xd48c9 (GetLastAlliedTeam). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4917; no runtime behavior is claimed.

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
00eb4917 push ebp
00eb4918 mov ebp esp
00eb491a cmp byte ptr [0x129aa29] 0
00eb4921 jne 0xeb4927
00eb4923 xor eax eax
00eb4925 pop ebp
00eb4926 ret
00eb4927 push ebx
00eb4928 push esi
00eb4929 push dword ptr [ebp + 8]
00eb492c xor ebx ebx
00eb492e call 0xeb48f0
00eb4933 push dword ptr [ebp + 8]
00eb4936 mov esi eax
00eb4938 call 0xeb48c9
00eb493d pop ecx
00eb493e jmp 0xeb495a
00eb4940 cmp esi dword ptr [ebp + 8]
00eb4943 je 0xeb4951
00eb4945 mov ecx esi
00eb4947 call 0xfb61d7
00eb494c test al al
00eb494e je 0xeb4951
00eb4950 inc ebx
00eb4951 push dword ptr [ebp + 8]
00eb4954 inc esi
00eb4955 call 0xeb48c9
00eb495a pop ecx
00eb495b cmp esi eax
00eb495d jle 0xeb4940
00eb495f pop esi
00eb4960 mov eax ebx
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
