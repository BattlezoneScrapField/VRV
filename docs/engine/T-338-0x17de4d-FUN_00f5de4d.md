# FUN_00f5de4d (0x17de4d)

- Ticket: T-338
- RVA: `0x17de4d` / VA: `0xf5de4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 39 instructions
- Body SHA256: `caa4378295413698dfb201a535ef1d6430afbb09ec4e2ad0720b9f819b6f667a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x17de4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17de4d.txt`

<!-- procedure-contracts: 0x17de4d -->

## Observed static contract
- Direct callees observed: 0x22f31a (FUN_0100f31a), 0x22f344 (FUN_0100f344), 0x160994 (FUN_00f40994)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:14, mov:12, call:5, pop:3, lea:2, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x100f31a, 0x1185e00, 0x100f344, 0x1185e00, 0xf40994

## Supported behavioral claims
This body a 39-instruction body over 100 retained bytes with 0 observed direct callers. Mnemonic profile: push:14, mov:12, call:5, pop:3, lea:2, add:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x22f31a (FUN_0100f31a), 0x22f344 (FUN_0100f344), 0x160994 (FUN_00f40994). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17de4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00f5de4d push ebp
00f5de4e mov ebp esp
00f5de50 push ecx
00f5de51 push ebx
00f5de52 mov ebx dword ptr [ebp + 8]
00f5de55 push esi
00f5de56 mov esi ecx
00f5de58 push edi
00f5de59 push ebx
00f5de5a mov dword ptr [ebp - 4] esi
00f5de5d lea edi [esi + 0x924]
00f5de63 mov ecx edi
00f5de65 call 0x100f31a
00f5de6a mov eax dword ptr [ebx]
00f5de6c add esi 0x930
00f5de72 push 0x1185e00
00f5de77 push 0x40
00f5de79 push esi
00f5de7a mov ecx ebx
00f5de7c call dword ptr [eax + 0x74]
00f5de7f push esi
00f5de80 mov ecx edi
00f5de82 call 0x100f344
00f5de87 mov esi dword ptr [ebp - 4]
00f5de8a mov ecx ebx
00f5de8c mov edx dword ptr [ebx]
00f5de8e push 0x1185e00
00f5de93 push 4
00f5de95 lea eax [esi + 0x970]
00f5de9b push eax
00f5de9c call dword ptr [edx + 0xb4]
00f5dea2 push ebx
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
