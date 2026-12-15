# FUN_00eace2e (0xcce2e)

- Ticket: T-332
- RVA: `0xcce2e` / VA: `0xeace2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 32 instructions
- Body SHA256: `baaa3f632b2cd962e9687eb33adeafbdf52ce88f4d9a679fe726d6aca642ef87`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xcce2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcce2e.txt`

<!-- procedure-contracts: 0xcce2e -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcc9cc (FUN_00eac9cc), 0x739be (__EH_epilog3)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:7, call:6, test:2, je:2, xor:1, add:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e5c9, 0xe539f5, 0xdeb37d, 0xeace86, 0x110c613, 0xeace81, 0xe5458d, 0xeac9cc

## Supported behavioral claims
This body a 32-instruction body over 101 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:7, call:6, test:2, je:2, xor:1, add:1, jmp:1. Branch census: {"calls_direct": 6, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xb37d (FUN_00deb37d), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xcc9cc (FUN_00eac9cc), 0x739be (__EH_epilog3). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcce2e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00eace2e push 4
00eace30 mov eax 0x111e5c9
00eace35 call 0xe539f5
00eace3a mov esi ecx
00eace3c mov ecx dword ptr [esi + 0x28]
00eace3f call 0xdeb37d
00eace44 mov ebx eax
00eace46 test ebx ebx
00eace48 je 0xeace86
00eace4a push 0x180
00eace4f mov ecx 0x14ae8b0
00eace54 call 0x110c613
00eace59 mov edi eax
00eace5b mov dword ptr [ebp - 0x10] edi
00eace5e xor eax eax
00eace60 mov dword ptr [ebp - 4] eax
00eace63 test edi edi
00eace65 je 0xeace81
00eace67 push 0x180
00eace6c push eax
00eace6d push edi
00eace6e call 0xe5458d
00eace73 add esp 0xc
00eace76 mov ecx edi
00eace78 push ebx
00eace79 push dword ptr [esi + 0x14]
00eace7c call 0xeac9cc
00eace81 mov dword ptr [esi + 0x18] eax
00eace84 jmp 0xeace8d
00eace86 mov dword ptr [esi + 0x34] 1
00eace8d call 0xe539be
00eace92 ret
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
