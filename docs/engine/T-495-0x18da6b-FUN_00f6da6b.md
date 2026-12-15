# FUN_00f6da6b (0x18da6b)

- Ticket: T-495
- RVA: `0x18da6b` / VA: `0xf6da6b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 97 bytes, decoded 97 bytes, 37 instructions
- Body SHA256: `43bf8e71ea62eaaf8073450236ba760cffb8a74bc439a6e183c5d538ea43219e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-495-0x18da6b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18da6b.txt`

<!-- procedure-contracts: 0x18da6b -->

## Observed static contract
- Direct callees observed: 0x1564ea (FUN_00f364ea), 0x1ef860 (FUN_00fcf860), 0x1ef860 (FUN_00fcf860)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:12, mov:6, test:5, je:5, call:3, pop:2, and:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0xf364ea, 0xf6dac3, 0xf6da9f, 0xfcf860, 0xf6dac3, 0xf6dabb, 0xfcf860, 0xf6dac3

## Supported behavioral claims
A 37-instruction body over 97 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:6, test:5, je:5, call:3, pop:2, and:1, jmp:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1564ea (FUN_00f364ea), 0x1ef860 (FUN_00fcf860), 0x1ef860 (FUN_00fcf860). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18da6b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00f6da6b push ebp
00f6da6c mov ebp esp
00f6da6e and esp 0xfffffff8
00f6da71 push ecx
00f6da72 push esi
00f6da73 push dword ptr [ebp + 0x10]
00f6da76 mov esi ecx
00f6da78 push dword ptr [ebp + 0xc]
00f6da7b push dword ptr [ebp + 8]
00f6da7e call 0xf364ea
00f6da83 test al al
00f6da85 je 0xf6dac3
00f6da87 mov ecx dword ptr [esi + 0x878]
00f6da8d test ecx ecx
00f6da8f je 0xf6da9f
00f6da91 push dword ptr [ebp + 0x10]
00f6da94 push dword ptr [ebp + 0xc]
00f6da97 push dword ptr [ebp + 8]
00f6da9a call 0xfcf860
00f6da9f test al al
00f6daa1 je 0xf6dac3
00f6daa3 mov ecx dword ptr [esi + 0x87c]
00f6daa9 test ecx ecx
00f6daab je 0xf6dabb
00f6daad push dword ptr [ebp + 0x10]
00f6dab0 push dword ptr [ebp + 0xc]
00f6dab3 push dword ptr [ebp + 8]
00f6dab6 call 0xfcf860
00f6dabb test al al
00f6dabd je 0xf6dac3
00f6dabf mov al 1
00f6dac1 jmp 0xf6dac5
```

## Acceptance
The per-RVA result in [acceptance-t495.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t495.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-495` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
