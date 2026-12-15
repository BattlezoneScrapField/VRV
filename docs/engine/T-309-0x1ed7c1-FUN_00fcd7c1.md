# FUN_00fcd7c1 (0x1ed7c1)

- Ticket: T-309
- RVA: `0x1ed7c1` / VA: `0xfcd7c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 164 bytes, decoded 164 bytes, 48 instructions
- Body SHA256: `b01176d1bfeb6f52388e1b086b27723e40bff1307e678ce5e30e03d3196cb948`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1ed7c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ed7c1.txt`

<!-- procedure-contracts: 0x1ed7c1 -->

## Observed static contract
- Direct callees observed: 0x2f59b (FUN_00e0f59b), 0x2f59b (FUN_00e0f59b), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xfc171 (FUN_00edc0d4)
- Branch census: `{"calls_direct": 3, "calls_indirect": 4, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:15, lea:7, call:7, mov:5, xor:2, add:2, test:2, jne:2, sub:1, cmp:1, je:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0x11b6070, 0xe0f59b, 0x11331ec, 0xfcd858, 0xfcd83f, 0x11b6090, 0xe0f59b

## Supported behavioral claims
This body a 48-instruction body over 164 retained bytes with 1 observed direct callers. Mnemonic profile: push:15, lea:7, call:7, mov:5, xor:2, add:2, test:2, jne:2. Branch census: {"calls_direct": 3, "calls_indirect": 4, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2f59b (FUN_00e0f59b), 0x2f59b (FUN_00e0f59b), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc171 (FUN_00edc0d4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ed7c1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00fcd7c1 push ebp
00fcd7c2 mov ebp esp
00fcd7c4 sub esp 0x67c
00fcd7ca mov eax dword ptr [0x123c034]
00fcd7cf xor eax ebp
00fcd7d1 mov dword ptr [ebp - 4] eax
00fcd7d4 push esi
00fcd7d5 push 0x12619a0
00fcd7da lea eax [ebp - 0x218]
00fcd7e0 push 0x11b6070
00fcd7e5 push eax
00fcd7e6 call 0xe0f59b
00fcd7eb add esp 0xc
00fcd7ee lea eax [ebp - 0x678]
00fcd7f4 push eax
00fcd7f5 lea eax [ebp - 0x218]
00fcd7fb push eax
00fcd7fc call dword ptr [0x11331ec]
00fcd802 mov esi eax
00fcd804 cmp esi -1
00fcd807 je 0xfcd858
00fcd809 test byte ptr [ebp - 0x678] 0x10
00fcd810 jne 0xfcd83f
00fcd812 lea eax [ebp - 0x64c]
00fcd818 push eax
00fcd819 push 0x1261fb8
00fcd81e lea eax [ebp - 0x428]
00fcd824 push 0x11b6090
00fcd829 push eax
00fcd82a call 0xe0f59b
00fcd82f lea eax [ebp - 0x428]
00fcd835 push eax
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
