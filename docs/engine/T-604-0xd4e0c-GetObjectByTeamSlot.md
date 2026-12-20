# GetObjectByTeamSlot (0xd4e0c)

- Ticket: T-604
- RVA: `0xd4e0c` / VA: `0xeb4e0c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 124 bytes, decoded 124 bytes, 56 instructions
- Body SHA256: `44cb58784bc1a3dc049507c227430a03d4e517557814e9f4f5bde0aae5eb8cbe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4e0c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4e0c.txt`

<!-- procedure-contracts: 0xd4e0c -->

## Observed static contract
- Direct callees observed: 0x182aed (FUN_00f62aed)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 14, "jumps_indirect": 1, "returns": 1}`
- Mnemonic profile: push:16, jmp:15, mov:7, pop:4, cmp:2, ja:2, test:2, je:2, xor:2, lea:1, inc:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb4e83, 0xeb4e83, 0xeb4e6d, 0xeb4e88, 0xeb4e6f, 0xeb4e6f, 0xeb4e3e, 0xeb4e3e

## Supported behavioral claims
A 56-instruction body over 124 retained bytes with 0 observed direct callers. Mnemonic profile: push:16, jmp:15, mov:7, pop:4, cmp:2, ja:2, test:2, je:2, xor:2, lea:1, inc:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 14, "jumps_indirect": 1, "returns": 1}. Resolved callees (sample): 0x182aed (FUN_00f62aed). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4e0c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 56 instructions)
```asm
00eb4e0c push ebp
00eb4e0d mov ebp esp
00eb4e0f mov eax dword ptr [ebp + 8]
00eb4e12 push esi
00eb4e13 cmp eax 0xf
00eb4e16 ja 0xeb4e83
00eb4e18 mov esi dword ptr [eax*4 + 0x126d940]
00eb4e1f test esi esi
00eb4e21 je 0xeb4e83
00eb4e23 mov ecx dword ptr [ebp + 0xc]
00eb4e26 push 0xd
00eb4e28 pop eax
00eb4e29 lea edx [ecx - 1]
00eb4e2c cmp edx eax
00eb4e2e ja 0xeb4e6d
00eb4e30 jmp dword ptr [edx*4 + 0xeb4e88]
00eb4e37 xor eax eax
00eb4e39 inc eax
00eb4e3a jmp 0xeb4e6f
00eb4e3c push 2
00eb4e3e pop eax
00eb4e3f jmp 0xeb4e6f
00eb4e41 push 3
00eb4e43 jmp 0xeb4e3e
00eb4e45 push 0xa
00eb4e47 jmp 0xeb4e3e
00eb4e49 push 0xb
00eb4e4b jmp 0xeb4e3e
00eb4e4d push 0xc
00eb4e4f jmp 0xeb4e3e
00eb4e51 push 0xe
00eb4e53 jmp 0xeb4e3e
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
