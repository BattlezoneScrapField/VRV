# FUN_00f2fbd9 (0x14fbd9)

- Ticket: T-606
- RVA: `0x14fbd9` / VA: `0xf2fbd9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 471 bytes, decoded 471 bytes, 119 instructions
- Body SHA256: `156e7ec997386a2b24630bfcf4703970c68134b55661373b4e9b26c23c773de6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x14fbd9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14fbd9.txt`

<!-- procedure-contracts: 0x14fbd9 -->

## Observed static contract
- Direct callees observed: 0x22f302 (FUN_0100f302), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1d36d7 (FUN_00fb36d7), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (2 total): 0x14fdca (FUN_00f2fdb0), 0x14fe47 (FUN_00f2fdb0)
- Branch census: `{"calls_direct": 6, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:53, push:12, cmp:8, pop:6, call:6, test:6, je:5, add:4, jne:4, and:2, sub:2, js:2
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123d734, 0xf2fc59, 0xf2fc59, 0xf2fc59, 0xf2fc4b, 0xf2fc39, 0x100f302, 0xf2fc29

## Supported behavioral claims
A 119-instruction body over 471 retained bytes with 2 observed direct callers. Mnemonic profile: mov:53, push:12, cmp:8, pop:6, call:6, test:6, je:5, add:4, jne:4, and:2, sub:2, js:2. Branch census: {"calls_direct": 6, "jumps_conditional": 14, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x22f302 (FUN_0100f302), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x1d36d7 (FUN_00fb36d7), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0x14fdca (FUN_00f2fdb0), 0x14fe47 (FUN_00f2fdb0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14fbd9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 119 instructions)
```asm
00f2fbd9 push ebp
00f2fbda mov ebp esp
00f2fbdc and esp 0xfffffff8
00f2fbdf sub esp 0xc
00f2fbe2 mov eax dword ptr [0x123d734]
00f2fbe7 push ebx
00f2fbe8 mov ebx ecx
00f2fbea push esi
00f2fbeb push edi
00f2fbec mov edi dword ptr [ebp + 8]
00f2fbef mov dword ptr [esp + 0x14] edi
00f2fbf3 cmp dword ptr [ebx + 8] eax
00f2fbf6 je 0xf2fc59
00f2fbf8 mov dword ptr [ebx + 8] eax
00f2fbfb cmp eax 1
00f2fbfe jle 0xf2fc59
00f2fc00 mov esi dword ptr [0x1573e40]
00f2fc06 mov ecx dword ptr [0x1573e48]
00f2fc0c mov eax dword ptr [esi + 0xc]
00f2fc0f cmp eax ecx
00f2fc11 je 0xf2fc59
00f2fc13 cmp dword ptr [eax + 0x4b0] 0
00f2fc1a je 0xf2fc4b
00f2fc1c push 0x10
00f2fc1e lea edi [eax + 0x4dc]
00f2fc24 pop eax
00f2fc25 mov dword ptr [esp + 0x10] eax
00f2fc29 cmp dword ptr [edi] 0
00f2fc2c je 0xf2fc39
00f2fc2e mov ecx edi
00f2fc30 call 0x100f302
00f2fc35 mov eax dword ptr [esp + 0x10]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
