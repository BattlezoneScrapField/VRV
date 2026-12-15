# FUN_00e9aeec (0xbaeec)

- Ticket: T-330
- RVA: `0xbaeec` / VA: `0xe9aeec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 19 instructions
- Body SHA256: `7ebb329d8aa335818f871447529e4c76395b65e7c3eef28d97818e59152e1dce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0xbaeec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbaeec.txt`

<!-- procedure-contracts: 0xbaeec -->

## Observed static contract
- Direct callees observed: 0xa309e (FUN_00e8309e), 0x1a4e4f (FUN_00f84e4f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:5, push:4, pop:4, call:2, test:1, js:1, xorps:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9af12, 0xe8309e, 0xf84e4f, 0xf32c47

## Supported behavioral claims
This body a 19-instruction body over 47 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:4, pop:4, call:2, test:1, js:1, xorps:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0xa309e (FUN_00e8309e), 0x1a4e4f (FUN_00f84e4f). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbaeec; no runtime behavior is claimed.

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
00e9aeec push esi
00e9aeed mov esi ecx
00e9aeef push edi
00e9aef0 mov edi dword ptr [esi + 0xa14]
00e9aef6 test edi edi
00e9aef8 js 0xe9af12
00e9aefa call 0xe8309e
00e9aeff push 0
00e9af01 push 0
00e9af03 xorps xmm3 xmm3
00e9af06 mov edx edi
00e9af08 mov ecx dword ptr [eax + 0x18]
00e9af0b call 0xf84e4f
00e9af10 pop ecx
00e9af11 pop ecx
00e9af12 pop edi
00e9af13 mov ecx esi
00e9af15 pop esi
00e9af16 jmp 0xf32c47
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
