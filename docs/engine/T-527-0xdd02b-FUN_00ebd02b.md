# FUN_00ebd02b (0xdd02b)

- Ticket: T-527
- RVA: `0xdd02b` / VA: `0xebd02b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 19 instructions
- Body SHA256: `a7c4dcd74506f8e47be5a75fcaacef1ef38afe6181ac2001a75b9b52f744a337`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-527-0xdd02b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd02b.txt`

<!-- procedure-contracts: 0xdd02b -->

## Observed static contract
- Direct callees observed: 0xe7c2b (FUN_00ec7c2b), 0xe7bab (FUN_00ec7bab), 0xe7a15 (FUN_00ec7a15)
- Direct callers observed (3 total): 0xdd1f8 (FUN_00ebd1bd), 0xdd222 (FUN_00ebd208), 0xdd241 (unnamed)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:3, sub:3, call:3, push:2, je:2, jmp:2, dec:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xebd051, 0xebd04a, 0xebd060, 0xec7c2b, 0xebd060, 0xec7bab, 0xebd060, 0xec7a15

## Supported behavioral claims
A 19-instruction body over 57 retained bytes with 3 observed direct callers. Mnemonic profile: mov:3, sub:3, call:3, push:2, je:2, jmp:2, dec:1, jne:1, pop:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xe7c2b (FUN_00ec7c2b), 0xe7bab (FUN_00ec7bab), 0xe7a15 (FUN_00ec7a15). Direct callers (sample): 0xdd1f8 (FUN_00ebd1bd), 0xdd222 (FUN_00ebd208), 0xdd241 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdd02b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ebd02b push ebp
00ebd02c mov ebp esp
00ebd02e mov eax dword ptr [ebp + 8]
00ebd031 sub eax 0
00ebd034 je 0xebd051
00ebd036 sub eax 1
00ebd039 je 0xebd04a
00ebd03b dec eax
00ebd03c sub eax 1
00ebd03f jne 0xebd060
00ebd041 push 1
00ebd043 call 0xec7c2b
00ebd048 jmp 0xebd060
00ebd04a call 0xec7bab
00ebd04f jmp 0xebd060
00ebd051 mov dword ptr [ecx + 0x12c] 8
00ebd05b call 0xec7a15
00ebd060 pop ebp
00ebd061 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t527.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t527.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-527` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
