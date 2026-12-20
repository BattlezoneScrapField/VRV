# HoppedOutOf (0xd6b4b)

- Ticket: T-605
- RVA: `0xd6b4b` / VA: `0xeb6b4b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 74 bytes, decoded 74 bytes, 28 instructions
- Body SHA256: `73569fdeb2adba93f01f910dc082669fcb392d3ff7431621b3de290f524f441f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6b4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6b4b.txt`

<!-- procedure-contracts: 0xd6b4b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:9, call:4, test:4, je:3, push:2, pop:2, jne:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb6b90, 0xeb6b79, 0xeb6b90, 0xdeb37d, 0xeb6b90, 0xeb6b92

## Supported behavioral claims
A 28-instruction body over 74 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, call:4, test:4, je:3, push:2, pop:2, jne:1, jmp:1, xor:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6b4b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00eb6b4b push ebp
00eb6b4c mov ebp esp
00eb6b4e mov ecx dword ptr [ebp + 8]
00eb6b51 push esi
00eb6b52 call 0xdeb37d
00eb6b57 mov esi eax
00eb6b59 test esi esi
00eb6b5b je 0xeb6b90
00eb6b5d mov edx dword ptr [esi]
00eb6b5f mov ecx esi
00eb6b61 call dword ptr [edx + 0xcc]
00eb6b67 test al al
00eb6b69 jne 0xeb6b79
00eb6b6b mov eax dword ptr [esi]
00eb6b6d mov ecx esi
00eb6b6f call dword ptr [eax + 0xd4]
00eb6b75 test al al
00eb6b77 je 0xeb6b90
00eb6b79 mov ecx dword ptr [esi + 0x594]
00eb6b7f call 0xdeb37d
00eb6b84 test eax eax
00eb6b86 je 0xeb6b90
00eb6b88 mov eax dword ptr [eax + 0x2e0]
00eb6b8e jmp 0xeb6b92
00eb6b90 xor eax eax
00eb6b92 pop esi
00eb6b93 pop ebp
00eb6b94 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
