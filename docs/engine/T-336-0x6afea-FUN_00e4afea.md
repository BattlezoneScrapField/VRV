# FUN_00e4afea (0x6afea)

- Ticket: T-336
- RVA: `0x6afea` / VA: `0xe4afea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 16 instructions
- Body SHA256: `e4ea7348eed9c9e1ccbd6d8a7bf9f3293d9c4c3dce8a7b5cac166a6146dd1c34`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x6afea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6afea.txt`

<!-- procedure-contracts: 0x6afea -->

## Observed static contract
- Direct callees observed: 0x6af67 (FUN_00e4af67), 0x16fb9 (FUN_00df6fb9)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:2, call:2, test:2, jmp:2, pop:2, push:1, je:1, lea:1, jne:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe4af67, 0xe4b00f, 0xdf6fb9, 0xe4b006, 0xe4b009, 0xe457c6

## Supported behavioral claims
This body a 16-instruction body over 39 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, call:2, test:2, jmp:2, pop:2, push:1, je:1, lea:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x6af67 (FUN_00e4af67), 0x16fb9 (FUN_00df6fb9). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6afea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e4afea push esi
00e4afeb mov esi ecx
00e4afed call 0xe4af67
00e4aff2 test al al
00e4aff4 je 0xe4b00f
00e4aff6 lea ecx [esi + 0x3c]
00e4aff9 call 0xdf6fb9
00e4affe test al al
00e4b000 jne 0xe4b006
00e4b002 xor ecx ecx
00e4b004 jmp 0xe4b009
00e4b006 mov ecx dword ptr [esi + 0x44]
00e4b009 pop esi
00e4b00a jmp 0xe457c6
00e4b00f pop esi
00e4b010 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
