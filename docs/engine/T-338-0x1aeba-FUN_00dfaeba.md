# FUN_00dfaeba (0x1aeba)

- Ticket: T-338
- RVA: `0x1aeba` / VA: `0xdfaeba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 71 bytes, decoded 71 bytes, 30 instructions
- Body SHA256: `3b421e835494c91addef3b147e8af1e4777af24bb9390da0e18755cefc2bac12`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1aeba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aeba.txt`

<!-- procedure-contracts: 0x1aeba -->

## Observed static contract
- Direct callees observed: 0x1ee6f1 (FUN_00fce6f1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1185e00, 0xfce6f1

## Supported behavioral claims
This body a 30-instruction body over 71 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:9, pop:4, call:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x1ee6f1 (FUN_00fce6f1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aeba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00dfaeba push ebp
00dfaebb mov ebp esp
00dfaebd push ebx
00dfaebe push esi
00dfaebf mov esi dword ptr [ebp + 8]
00dfaec2 mov ebx 0x1185e00
00dfaec7 push edi
00dfaec8 mov edi ecx
00dfaeca mov ecx esi
00dfaecc push ebx
00dfaecd mov edx dword ptr [esi]
00dfaecf push 4
00dfaed1 lea eax [edi + 0x160]
00dfaed7 push eax
00dfaed8 call dword ptr [edx + 0x88]
00dfaede mov edx dword ptr [esi]
00dfaee0 lea eax [edi + 0x164]
00dfaee6 push ebx
00dfaee7 push 4
00dfaee9 push eax
00dfaeea mov ecx esi
00dfaeec call dword ptr [edx + 0x88]
00dfaef2 push esi
00dfaef3 mov ecx edi
00dfaef5 call 0xfce6f1
00dfaefa pop edi
00dfaefb pop esi
00dfaefc pop ebx
00dfaefd pop ebp
00dfaefe ret 4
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
