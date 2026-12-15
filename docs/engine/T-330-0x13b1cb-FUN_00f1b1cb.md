# FUN_00f1b1cb (0x13b1cb)

- Ticket: T-330
- RVA: `0x13b1cb` / VA: `0xf1b1cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 55 instructions
- Body SHA256: `03358137c5f240158545d417dc3136a36859795e2cca6a009cd5cb69cb08e8b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x13b1cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13b1cb.txt`

<!-- procedure-contracts: 0x13b1cb -->

## Observed static contract
- Direct callees observed: 0x13ba7c (FUN_00f1ba7c), 0x32dd5e (FUN_0110dd5e), 0x1480fb (FUN_00f280fb)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:15, push:14, call:5, pop:4, cmp:3, je:3, xor:2, test:2, inc:2, jl:2, lea:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xf1b225, 0xf1ba7c, 0xf1b1fd, 0xf1b1e4, 0xf1b1e2, 0xf1b225, 0x110dd5e, 0xf280fb

## Supported behavioral claims
This body a 55-instruction body over 125 retained bytes with 0 observed direct callers. Mnemonic profile: mov:15, push:14, call:5, pop:4, cmp:3, je:3, xor:2, test:2. Branch census: {"calls_direct": 3, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x13ba7c (FUN_00f1ba7c), 0x32dd5e (FUN_0110dd5e), 0x1480fb (FUN_00f280fb). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13b1cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00f1b1cb push ebp
00f1b1cc mov ebp esp
00f1b1ce push ecx
00f1b1cf cmp byte ptr [ebp + 0xc] 0
00f1b1d3 mov eax ecx
00f1b1d5 push esi
00f1b1d6 mov esi dword ptr [ebp + 8]
00f1b1d9 mov dword ptr [ebp - 4] eax
00f1b1dc je 0xf1b225
00f1b1de push ebx
00f1b1df push edi
00f1b1e0 xor edi edi
00f1b1e2 xor ebx ebx
00f1b1e4 push ebx
00f1b1e5 push edi
00f1b1e6 mov ecx eax
00f1b1e8 call 0xf1ba7c
00f1b1ed mov ecx eax
00f1b1ef test ecx ecx
00f1b1f1 je 0xf1b1fd
00f1b1f3 mov eax dword ptr [ecx]
00f1b1f5 push 0
00f1b1f7 push esi
00f1b1f8 call dword ptr [eax + 0x24]
00f1b1fb mov esi eax
00f1b1fd mov eax dword ptr [ebp - 4]
00f1b200 inc ebx
00f1b201 cmp ebx 0xa
00f1b204 jl 0xf1b1e4
00f1b206 inc edi
00f1b207 cmp edi 0xa
00f1b20a jl 0xf1b1e2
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
