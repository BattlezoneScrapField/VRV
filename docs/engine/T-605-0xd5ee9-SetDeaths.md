# SetDeaths (0xd5ee9)

- Ticket: T-605
- RVA: `0xd5ee9` / VA: `0xeb5ee9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 12 instructions
- Body SHA256: `e867eae146c2c5c7b7c8af7229940e33eb2f22a955c6db43897ebf26d8af3fdf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5ee9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5ee9.txt`

<!-- procedure-contracts: 0xd5ee9 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xeb5f07, 0xfb5ef9

## Supported behavioral claims
A 12-instruction body over 32 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, pop:2, push:1, call:1, test:1, je:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5ee9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00eb5ee9 push ebp
00eb5eea mov ebp esp
00eb5eec mov ecx dword ptr [ebp + 8]
00eb5eef call 0xf36c88
00eb5ef4 test eax eax
00eb5ef6 je 0xeb5f07
00eb5ef8 mov edx dword ptr [ebp + 0xc]
00eb5efb mov ecx dword ptr [eax + 0x420]
00eb5f01 pop ebp
00eb5f02 jmp 0xfb5ef9
00eb5f07 pop ebp
00eb5f08 ret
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
