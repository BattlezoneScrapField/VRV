# FUN_00ea47ef (0xc47ef)

- Ticket: T-332
- RVA: `0xc47ef` / VA: `0xea47ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `7bc2189a794c489e100a761097a8c1b781c7a19c510e3e0539aa29d0e5555c6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xc47ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc47ef.txt`

<!-- procedure-contracts: 0xc47ef -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xc47db (FUN_00ea47db)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xea481f, 0xe5458d, 0xea47db, 0xea4821

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xc47db (FUN_00ea47db). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc47ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ea47ef push ebp
00ea47f0 mov ebp esp
00ea47f2 push ecx
00ea47f3 push esi
00ea47f4 push 0x64
00ea47f6 mov ecx 0x14ad768
00ea47fb call 0x110c613
00ea4800 mov esi eax
00ea4802 mov dword ptr [ebp - 4] esi
00ea4805 test esi esi
00ea4807 je 0xea481f
00ea4809 push 0x64
00ea480b push 0
00ea480d push esi
00ea480e call 0xe5458d
00ea4813 add esp 0xc
00ea4816 mov ecx esi
00ea4818 call 0xea47db
00ea481d jmp 0xea4821
00ea481f xor eax eax
00ea4821 pop esi
00ea4822 leave
00ea4823 ret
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
