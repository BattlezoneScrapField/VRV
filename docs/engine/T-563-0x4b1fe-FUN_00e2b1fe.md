# FUN_00e2b1fe (0x4b1fe)

- Ticket: T-563
- RVA: `0x4b1fe` / VA: `0xe2b1fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 226 bytes, decoded 226 bytes, 87 instructions
- Body SHA256: `b833a016eabaa75c47e751124e111206f91f1cb68e33e186d3a79137e1b9814f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-563-0x4b1fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4b1fe.txt`

<!-- procedure-contracts: 0x4b1fe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2ad1d1 (FUN_0108d1a2)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:42, push:13, jne:5, cmp:5, pop:4, call:3, test:2, inc:2, dec:2, jmp:2, jle:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2b275, 0xe2b23f, 0xe2b23f, 0xe2b259, 0xe2b2db, 0xe2b2db, 0xe2b2db, 0xe2b2db

## Supported behavioral claims
A 87-instruction body over 226 retained bytes with 1 observed direct caller. Mnemonic profile: mov:42, push:13, jne:5, cmp:5, pop:4, call:3, test:2, inc:2, dec:2, jmp:2, jle:1, lea:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ad1d1 (FUN_0108d1a2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4b1fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 87 instructions)
```asm
00e2b1fe mov eax dword ptr [esp + 4]
00e2b202 push esi
00e2b203 push edi
00e2b204 mov edi ecx
00e2b206 mov esi dword ptr [eax + 8]
00e2b209 mov ecx dword ptr [esi + 4]
00e2b20c mov edx dword ptr [esi]
00e2b20e test ecx ecx
00e2b210 jne 0xe2b275
00e2b212 mov dword ptr [edx] eax
00e2b214 inc dword ptr [esi + 4]
00e2b217 dec dword ptr [edi + 0xc]
00e2b21a mov ecx dword ptr [esi + 0xc]
00e2b21d mov eax dword ptr [esi + 0x10]
00e2b220 mov dword ptr [ecx + 0x10] eax
00e2b223 mov ecx dword ptr [esi + 0x10]
00e2b226 mov eax dword ptr [esi + 0xc]
00e2b229 mov dword ptr [ecx + 0xc] eax
00e2b22c cmp dword ptr [edi + 0xc] 0
00e2b230 jle 0xe2b23f
00e2b232 mov eax dword ptr [edi + 4]
00e2b235 cmp esi eax
00e2b237 jne 0xe2b23f
00e2b239 mov eax dword ptr [eax + 0xc]
00e2b23c mov dword ptr [edi + 4] eax
00e2b23f mov ecx dword ptr [edi + 8]
00e2b242 lea eax [ecx + 1]
00e2b245 mov dword ptr [edi + 8] eax
00e2b248 test ecx ecx
00e2b24a jne 0xe2b259
00e2b24c mov dword ptr [edi] esi
00e2b24e mov dword ptr [esi + 0xc] esi
```

## Acceptance
The per-RVA result in [acceptance-t563.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t563.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-563` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
