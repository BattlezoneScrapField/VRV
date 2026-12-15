# FUN_00e03ecf (0x23ecf)

- Ticket: T-467
- RVA: `0x23ecf` / VA: `0xe03ecf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 12 instructions
- Body SHA256: `cfc1af7062280eef788a1038c0d8bf851be20abb13e7105d4c51f8385e3ef959`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-467-0x23ecf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23ecf.txt`

<!-- procedure-contracts: 0x23ecf -->

## Observed static contract
- Direct callees observed: 0x16338 (FUN_00df6338)
- Direct callers observed (3 total): 0x1bee48 (FUN_00f9ee17), 0x1bee79 (FUN_00f9ee17), 0x315f2b (FUN_010f5e5f)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:3, cmp:1, jb:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe03edf, 0xdf6338

## Supported behavioral claims
This body a 12-instruction body over 29 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, push:3, cmp:1, jb:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x16338 (FUN_00df6338). Direct callers (sample): 0x1bee48 (FUN_00f9ee17), 0x1bee79 (FUN_00f9ee17), 0x315f2b (FUN_010f5e5f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23ecf; no runtime behavior is claimed.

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
00e03ecf push ebp
00e03ed0 mov ebp esp
00e03ed2 mov eax dword ptr [ebp + 8]
00e03ed5 mov edx eax
00e03ed7 cmp dword ptr [eax + 0x14] 0x10
00e03edb jb 0xe03edf
00e03edd mov edx dword ptr [eax]
00e03edf push dword ptr [eax + 0x10]
00e03ee2 push edx
00e03ee3 call 0xdf6338
00e03ee8 pop ebp
00e03ee9 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t467.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t467.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-467` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
