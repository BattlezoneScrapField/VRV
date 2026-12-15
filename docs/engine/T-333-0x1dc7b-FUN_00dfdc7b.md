# FUN_00dfdc7b (0x1dc7b)

- Ticket: T-333
- RVA: `0x1dc7b` / VA: `0xdfdc7b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `457b4ac9b4d6ca2f0f92c17f9bda114241659495ca2af1141e74d131368aa6fc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x1dc7b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc7b.txt`

<!-- procedure-contracts: 0x1dc7b -->

## Observed static contract
- Direct callees observed: 0x165480 (FUN_00f45480), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf45480, 0xdfdcaf, 0xdfdca2, 0xfceb03, 0xdfdcaf, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 59 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:3, test:2, je:1, jne:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x165480 (FUN_00f45480), 0x1eeb03 (FUN_00fceb03), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc7b; no runtime behavior is claimed.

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
00dfdc7b push ebp
00dfdc7c mov ebp esp
00dfdc7e push esi
00dfdc7f mov esi ecx
00dfdc81 call 0xf45480
00dfdc86 test byte ptr [ebp + 8] 1
00dfdc8a je 0xdfdcaf
00dfdc8c test byte ptr [ebp + 8] 4
00dfdc90 jne 0xdfdca2
00dfdc92 and dword ptr [esi + 0x2e0] 0
00dfdc99 mov ecx esi
00dfdc9b call 0xfceb03
00dfdca0 jmp 0xdfdcaf
00dfdca2 push 0x920
00dfdca7 push esi
00dfdca8 call 0xdeabb0
00dfdcad pop ecx
00dfdcae pop ecx
00dfdcaf mov eax esi
00dfdcb1 pop esi
00dfdcb2 pop ebp
00dfdcb3 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
