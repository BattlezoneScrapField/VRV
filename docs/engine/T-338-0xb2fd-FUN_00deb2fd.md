# FUN_00deb2fd (0xb2fd)

- Ticket: T-338
- RVA: `0xb2fd` / VA: `0xdeb2fd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 22 instructions
- Body SHA256: `98066d54898d0b0eefc4163f857f2fb84ddaf57034f597dbd3479eb59e3a53ba`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xb2fd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb2fd.txt`

<!-- procedure-contracts: 0xb2fd -->

## Observed static contract
- Direct callees observed: 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:4, test:2, call:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x1185d3c, 0xdeb32c, 0xdeb322, 0x110c88b, 0xdeb32c, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:5, pop:4, test:2, call:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb2fd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00deb2fd push ebp
00deb2fe mov ebp esp
00deb300 test byte ptr [ebp + 8] 1
00deb304 push esi
00deb305 mov esi ecx
00deb307 mov dword ptr [esi] 0x1185d3c
00deb30d je 0xdeb32c
00deb30f test byte ptr [ebp + 8] 4
00deb313 jne 0xdeb322
00deb315 push esi
00deb316 mov ecx 0xb6430d0
00deb31b call 0x110c88b
00deb320 jmp 0xdeb32c
00deb322 push 0x10
00deb324 push esi
00deb325 call 0xdeabb0
00deb32a pop ecx
00deb32b pop ecx
00deb32c mov eax esi
00deb32e pop esi
00deb32f pop ebp
00deb330 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
