# FUN_00fbea5f (0x1dea5f)

- Ticket: T-631
- RVA: `0x1dea5f` / VA: `0xfbea5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 12 instructions
- Body SHA256: `d52c28784be8b06d97d02bd1421bf6faf29066da3f42491d1ab6100e8926e125`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-631-0x1dea5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dea5f.txt`

<!-- procedure-contracts: 0x1dea5f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1d4670 (FUN_00fb451e), 0x1e9ea7 (FUN_00fc9e6a)
- Branch census: `{"jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: mov:3, cmp:2, ret:2, test:1, js:1, jg:1, jl:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123dc48, 0xfbea7f, 0xfbea7f, 0x123da00, 0xfbea7f

## Supported behavioral claims
A 12-instruction body over 35 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, cmp:2, ret:2, test:1, js:1, jg:1, jl:1, xor:1. Branch census: {"jumps_conditional": 3, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1d4670 (FUN_00fb451e), 0x1e9ea7 (FUN_00fc9e6a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dea5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00fbea5f mov ecx dword ptr [0x123dc48]
00fbea65 test ecx ecx
00fbea67 js 0xfbea7f
00fbea69 mov eax dword ptr [0x12a8e18]
00fbea6e cmp ecx dword ptr [eax + 0x64]
00fbea71 jg 0xfbea7f
00fbea73 cmp dword ptr [0x123da00] 0
00fbea7a jl 0xfbea7f
00fbea7c mov al 1
00fbea7e ret
00fbea7f xor al al
00fbea81 ret
```

## Acceptance
The per-RVA result in [acceptance-t631.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t631.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-631` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
