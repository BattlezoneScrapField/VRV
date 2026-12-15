# FUN_00f09edb (0x129edb)

- Ticket: T-336
- RVA: `0x129edb` / VA: `0xf09edb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 186 bytes, decoded 186 bytes, 57 instructions
- Body SHA256: `e6e4603f1c046c4944563abe0709460cf3e95d74823e03efa199ea741ba923d2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x129edb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x129edb.txt`

<!-- procedure-contracts: 0x129edb -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x13e098 (FUN_00f1e098)
- Direct callers observed (1 total): 0x18efd (FUN_00df8ef7)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:20, push:10, pop:4, call:3, xor:2, lea:2, cmp:2, test:2, je:2, jle:1, movss:1, mulss:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 6
- Image immediates referenced: 0x11203b9, 0x123c034, 0x11994f0, 0xf09f78, 0xf36c88, 0xf09f6c, 0xf09f6c, 0x11fd1d4

## Supported behavioral claims
This body a 57-instruction body over 186 retained bytes with 1 observed direct callers. Mnemonic profile: mov:20, push:10, pop:4, call:3, xor:2, lea:2, cmp:2, test:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x13e098 (FUN_00f1e098). Direct callers (sample): 0x18efd (FUN_00df8ef7). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0x129edb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00f09edb push ebp
00f09edc mov ebp esp
00f09ede push -1
00f09ee0 push 0x11203b9
00f09ee5 mov eax dword ptr fs:[0]
00f09eeb push eax
00f09eec push ecx
00f09eed push ecx
00f09eee push ebx
00f09eef push esi
00f09ef0 push edi
00f09ef1 mov eax dword ptr [0x123c034]
00f09ef6 xor eax ebp
00f09ef8 push eax
00f09ef9 lea eax [ebp - 0xc]
00f09efc mov dword ptr fs:[0] eax
00f09f02 mov esi ecx
00f09f04 mov eax dword ptr [esi + 0x478]
00f09f0a xor edi edi
00f09f0c mov dword ptr [esi] 0x11994f0
00f09f12 mov dword ptr [ebp - 0x10] eax
00f09f15 cmp dword ptr [esi + 0x930] edi
00f09f1b jle 0xf09f78
00f09f1d lea ebx [esi + 0x934]
00f09f23 mov ecx dword ptr [ebx]
00f09f25 call 0xf36c88
00f09f2a mov dword ptr [ebp - 0x14] eax
00f09f2d test eax eax
00f09f2f je 0xf09f6c
00f09f31 mov edx dword ptr [eax]
00f09f33 mov ecx eax
00f09f35 call dword ptr [edx + 0xd4]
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
