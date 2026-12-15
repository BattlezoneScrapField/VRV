# FUN_00edb6ca (0xfb6ca)

- Ticket: T-332
- RVA: `0xfb6ca` / VA: `0xedb6ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 138 bytes, decoded 138 bytes, 44 instructions
- Body SHA256: `321d7e19762112169763d4a40d67f88021606ff7150903e48d40fbc869de6e7f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfb6ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb6ca.txt`

<!-- procedure-contracts: 0xfb6ca -->

## Observed static contract
- Direct callees observed: 0x2b75b0 (FUN_010975b0), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xfbb19 (FUN_00edb8f8)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:14, push:5, xor:3, test:3, lea:3, call:3, je:2, inc:2, pop:2, sub:1, and:1, jle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xedb748, 0xedb747, 0x10975b0, 0xedb746, 0xedb71d, 0xe52e4c

## Supported behavioral claims
This body a 44-instruction body over 138 retained bytes with 1 observed direct callers. Mnemonic profile: mov:14, push:5, xor:3, test:3, lea:3, call:3, je:2, inc:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x2b75b0 (FUN_010975b0), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfbb19 (FUN_00edb8f8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfb6ca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00edb6ca push ebp
00edb6cb mov ebp esp
00edb6cd sub esp 0x18
00edb6d0 mov eax dword ptr [0x123c034]
00edb6d5 xor eax ebp
00edb6d7 mov dword ptr [ebp - 4] eax
00edb6da mov edx dword ptr [0xb684bfc]
00edb6e0 mov dword ptr [0xb65b6cc] edx
00edb6e6 test edx edx
00edb6e8 je 0xedb748
00edb6ea push esi
00edb6eb mov esi dword ptr [0x65ff3f4]
00edb6f1 test esi esi
00edb6f3 je 0xedb747
00edb6f5 push edi
00edb6f6 lea ecx [ebp - 0x18]
00edb6f9 call 0x10975b0
00edb6fe mov eax dword ptr [edx + 0x2e8]
00edb704 xor edi edi
00edb706 and eax 0xf
00edb709 inc dword ptr [0x12fae54]
00edb70f mov eax dword ptr [eax*4 + 0x16ae4e0]
00edb716 mov dword ptr [ebp - 0xc] eax
00edb719 test esi esi
00edb71b jle 0xedb746
00edb71d mov ecx dword ptr [edi*4 + 0xb65b3d0]
00edb724 mov eax dword ptr [ecx + 0x154]
00edb72a mov dword ptr [ebp - 0x10] eax
00edb72d lea eax [ecx + 0x25c]
00edb733 mov edx dword ptr [ecx]
00edb735 push eax
00edb736 lea eax [ebp - 0x18]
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
