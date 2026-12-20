# FUN_00ea9b4f (0xc9b4f)

- Ticket: T-656
- RVA: `0xc9b4f` / VA: `0xea9b4f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 26 instructions
- Body SHA256: `f79f5916ba17605d28a448e07f20868b7d2a86421d8a174245555e9b170818a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-656-0xc9b4f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9b4f.txt`

<!-- procedure-contracts: 0xc9b4f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xc9ea9 (FUN_00ea9e7e)
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: je:7, sub:7, dec:4, jmp:3, mov:1, cmp:1, jg:1, ret:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xea9b79, 0xea9b8e, 0xea9b89, 0xea9b74, 0xea9b8e, 0xea9b8e, 0xec6a84, 0xea9b89

## Supported behavioral claims
A 26-instruction body over 68 retained bytes with 1 observed direct caller. Mnemonic profile: je:7, sub:7, dec:4, jmp:3, mov:1, cmp:1, jg:1, ret:1, jne:1. Branch census: {"jumps_conditional": 9, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xc9ea9 (FUN_00ea9e7e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9b4f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00ea9b4f mov eax dword ptr [ecx + 0x11c]
00ea9b55 cmp eax 0xa
00ea9b58 jg 0xea9b79
00ea9b5a je 0xea9b8e
00ea9b5c dec eax
00ea9b5d sub eax 1
00ea9b60 je 0xea9b89
00ea9b62 sub eax 1
00ea9b65 je 0xea9b74
00ea9b67 dec eax
00ea9b68 sub eax 1
00ea9b6b je 0xea9b8e
00ea9b6d dec eax
00ea9b6e sub eax 1
00ea9b71 je 0xea9b8e
00ea9b73 ret
00ea9b74 jmp 0xec6a84
00ea9b79 sub eax 0xc
00ea9b7c je 0xea9b89
00ea9b7e sub eax 3
00ea9b81 je 0xea9b8e
00ea9b83 dec eax
00ea9b84 sub eax 1
00ea9b87 jne 0xea9b73
00ea9b89 jmp 0xec7be5
00ea9b8e jmp 0xec6042
```

## Acceptance
The per-RVA result in [acceptance-t656.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t656.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-656` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
