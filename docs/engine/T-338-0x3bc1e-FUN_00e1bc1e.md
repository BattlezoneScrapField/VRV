# FUN_00e1bc1e (0x3bc1e)

- Ticket: T-338
- RVA: `0x3bc1e` / VA: `0xe1bc1e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 22 instructions
- Body SHA256: `45e606734f8a27768a523f4add43ce8de86fa5384fc3204db7982c8dfdafff13`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x3bc1e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3bc1e.txt`

<!-- procedure-contracts: 0x3bc1e -->

## Observed static contract
- Direct callees observed: 0x22e4d4 (FUN_0100e4d4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x100e4d4, 0xe1bc4c, 0xe1bc42, 0x110c88b, 0xe1bc4c, 0xdeabb0

## Supported behavioral claims
This body a 22-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:4, pop:4, call:3, test:2, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x22e4d4 (FUN_0100e4d4), 0x32c88b (FUN_0110c88b), 0xabb0 (guard_check_icall). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3bc1e; no runtime behavior is claimed.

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
00e1bc1e push ebp
00e1bc1f mov ebp esp
00e1bc21 push esi
00e1bc22 mov esi ecx
00e1bc24 call 0x100e4d4
00e1bc29 test byte ptr [ebp + 8] 1
00e1bc2d je 0xe1bc4c
00e1bc2f test byte ptr [ebp + 8] 4
00e1bc33 jne 0xe1bc42
00e1bc35 push esi
00e1bc36 mov ecx 0x18606c0
00e1bc3b call 0x110c88b
00e1bc40 jmp 0xe1bc4c
00e1bc42 push 0x2c
00e1bc44 push esi
00e1bc45 call 0xdeabb0
00e1bc4a pop ecx
00e1bc4b pop ecx
00e1bc4c mov eax esi
00e1bc4e pop esi
00e1bc4f pop ebp
00e1bc50 ret 4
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
