# FUN_00eccfe1 (0xecfe1)

- Ticket: T-331
- RVA: `0xecfe1` / VA: `0xeccfe1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 108 bytes, decoded 108 bytes, 36 instructions
- Body SHA256: `3362084f35444cfb91056a29da5599666a90b9c56fd7ebb674f869e5b9cbd01c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xecfe1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecfe1.txt`

<!-- procedure-contracts: 0xecfe1 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0xed394 (FUN_00ecd394)
- Direct callers observed (4 total): 0x1184f (FUN_00df1849), 0x11887 (`scalar_deleting_destructor'), 0x11aaf (FUN_00df1aa9), 0x11ae7 (FUN_00df1ae1)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:8, call:3, pop:3, xor:1, lea:1, and:1, test:1, je:1, movzx:1, btr:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f66e, 0x123c034, 0x1190a94, 0xf36c88, 0xecd037, 0xf35399, 0xecd394

## Supported behavioral claims
This body a 36-instruction body over 108 retained bytes with 4 observed direct callers. Mnemonic profile: mov:13, push:8, call:3, pop:3, xor:1, lea:1, and:1, test:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399), 0xed394 (FUN_00ecd394). Direct callers (sample): 0x1184f (FUN_00df1849), 0x11887 (`scalar_deleting_destructor'), 0x11aaf (FUN_00df1aa9), 0x11ae7 (FUN_00df1ae1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecfe1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00eccfe1 push ebp
00eccfe2 mov ebp esp
00eccfe4 push -1
00eccfe6 push 0x111f66e
00eccfeb mov eax dword ptr fs:[0]
00eccff1 push eax
00eccff2 push esi
00eccff3 push edi
00eccff4 mov eax dword ptr [0x123c034]
00eccff9 xor eax ebp
00eccffb push eax
00eccffc lea eax [ebp - 0xc]
00eccfff mov dword ptr fs:[0] eax
00ecd005 mov esi ecx
00ecd007 mov eax dword ptr [esi + 0x14]
00ecd00a mov ecx dword ptr [esi + 0x7c]
00ecd00d mov dword ptr [esi] 0x1190a94
00ecd013 mov edi dword ptr [eax + 0x2e8]
00ecd019 and edi 0xf
00ecd01c call 0xf36c88
00ecd021 test eax eax
00ecd023 je 0xecd037
00ecd025 movzx ecx word ptr [eax + 0x4a8]
00ecd02c btr ecx edi
00ecd02f push ecx
00ecd030 mov ecx eax
00ecd032 call 0xf35399
00ecd037 mov ecx esi
00ecd039 call 0xecd394
00ecd03e mov ecx dword ptr [ebp - 0xc]
00ecd041 mov dword ptr fs:[0] ecx
00ecd048 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
