# FUN_00ebbbd4 (0xdbbd4)

- Ticket: T-659
- RVA: `0xdbbd4` / VA: `0xebbbd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 21 instructions
- Body SHA256: `89438f51b991dc62d27e8971990bd321e1afb914c2e31b72c901955ed7f67206`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-659-0xdbbd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbbd4.txt`

<!-- procedure-contracts: 0xdbbd4 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xdbcf1 (FUN_00ebbcba)
- Branch census: `{"jumps_conditional": 6, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: sub:6, je:5, jmp:5, mov:1, dec:1, jne:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebbc13, 0xebbc0e, 0xebbc09, 0xebbbfe, 0xebbc09, 0xebbc18, 0xec6042, 0xdf143d

## Supported behavioral claims
A 21-instruction body over 69 retained bytes with 1 observed direct caller. Mnemonic profile: sub:6, je:5, jmp:5, mov:1, dec:1, jne:1, add:1, ret:1. Branch census: {"jumps_conditional": 6, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xdbcf1 (FUN_00ebbcba). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdbbd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00ebbbd4 mov eax dword ptr [ecx + 0x11c]
00ebbbda sub eax 1
00ebbbdd je 0xebbc13
00ebbbdf sub eax 1
00ebbbe2 je 0xebbc0e
00ebbbe4 sub eax 1
00ebbbe7 je 0xebbc09
00ebbbe9 sub eax 1
00ebbbec je 0xebbbfe
00ebbbee dec eax
00ebbbef sub eax 1
00ebbbf2 je 0xebbc09
00ebbbf4 sub eax 3
00ebbbf7 jne 0xebbc18
00ebbbf9 jmp 0xec6042
00ebbbfe add ecx 0xa0
00ebbc04 jmp 0xdf143d
00ebbc09 jmp 0xec7bab
00ebbc0e jmp 0xec7be5
00ebbc13 jmp 0xec7b84
00ebbc18 ret
```

## Acceptance
The per-RVA result in [acceptance-t659.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t659.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-659` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
