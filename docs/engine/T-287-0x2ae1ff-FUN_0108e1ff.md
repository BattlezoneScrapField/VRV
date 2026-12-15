# FUN_0108e1ff (0x2ae1ff)

- Ticket: T-287
- RVA: `0x2ae1ff` / VA: `0x108e1ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 183 bytes, decoded 183 bytes, 57 instructions
- Body SHA256: `57beb6265f168daf5a8c2225b2ac5b629a6b1bcdcdb5e2f22fd72a64fcc0cbea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-287-0x2ae1ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ae1ff.txt`

<!-- procedure-contracts: 0x2ae1ff -->

## Observed static contract
- Direct callees observed: 0x29b909 (FUN_0107b909), 0x4ab29 (FUN_00e2ab29), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x2ad3cd (FUN_0108d353), 0x2aed3d (FUN_0108eb68), 0x2af5f1 (FUN_0108eb68)
- Branch census: `{"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:15, lea:6, call:6, pop:4, xor:2, add:2, shr:2, sub:1, cmp:1, je:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 17
- Image immediates referenced: 0x123c034, 0x108e24e, 0x107b909, 0xe2ab29, 0x1072501, 0x1072572, 0x11cbdb8, 0xe52e4c

## Supported behavioral claims
This body a 57-instruction body over 183 retained bytes with 3 observed direct callers. Mnemonic profile: mov:15, push:15, lea:6, call:6, pop:4, xor:2, add:2, shr:2. Branch census: {"calls_direct": 5, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x29b909 (FUN_0107b909), 0x4ab29 (FUN_00e2ab29), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x2ad3cd (FUN_0108d353), 0x2aed3d (FUN_0108eb68), 0x2af5f1 (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ae1ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
0108e1ff sub esp 0x2c
0108e202 mov eax dword ptr [0x123c034]
0108e207 xor eax esp
0108e209 mov dword ptr [esp + 0x24] eax
0108e20d push ebx
0108e20e push ebp
0108e20f mov ebp dword ptr [esp + 0x38]
0108e213 mov ebx ecx
0108e215 push esi
0108e216 push edi
0108e217 mov edi dword ptr [esp + 0x48]
0108e21b mov esi dword ptr [edi]
0108e21d add esi 7
0108e220 shr esi 3
0108e223 cmp byte ptr [ebx + 0x1350] 0
0108e22a mov dword ptr [esp + 0x10] esi
0108e22e je 0x108e24e
0108e230 lea eax [esp + 0x10]
0108e234 push eax
0108e235 mov eax dword ptr [edi + 4]
0108e238 lea ecx [ebx + 0x1078]
0108e23e shr eax 3
0108e241 push eax
0108e242 push dword ptr [edi + 0xc]
0108e245 call 0x107b909
0108e24a mov esi dword ptr [esp + 0x10]
0108e24e push 0
0108e250 push esi
0108e251 push dword ptr [esp + 0x5c]
0108e255 lea ecx [ebx + 0x1030]
0108e25b push dword ptr [esp + 0x5c]
0108e25f call 0xe2ab29
```

## Acceptance
The per-RVA result in [acceptance-t287.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t287.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-287` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
