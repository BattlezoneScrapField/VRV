# FUN_0108cc8b (0x2acc8b)

- Ticket: T-336
- RVA: `0x2acc8b` / VA: `0x108cc8b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 119 bytes, decoded 119 bytes, 52 instructions
- Body SHA256: `93f039c7736c18403ab284b94527ac880320f341df456eed3a588a6f88e23fb7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2acc8b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2acc8b.txt`

<!-- procedure-contracts: 0x2acc8b -->

## Observed static contract
- Direct callees observed: 0x2acc71 (FUN_0108cc71), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy)
- Direct callers observed (1 total): 0x298a63 (FUN_0107856a)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:16, mov:7, call:5, add:4, pop:4, cmp:3, jmp:3, sub:2, cmovb:1, test:1, jne:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x108cc71, 0x108cca5, 0x108ccfd, 0x108ccc1, 0xe54575, 0x108ccfb, 0x108ccdb, 0xe54575

## Supported behavioral claims
This body a 52-instruction body over 119 retained bytes with 1 observed direct callers. Mnemonic profile: push:16, mov:7, call:5, add:4, pop:4, cmp:3, jmp:3, sub:2. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x2acc71 (FUN_0108cc71), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy), 0x74575 (memcpy). Direct callers (sample): 0x298a63 (FUN_0107856a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2acc8b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
0108cc8b push ebx
0108cc8c push edi
0108cc8d mov ebx ecx
0108cc8f call 0x108cc71
0108cc94 mov edi dword ptr [esp + 0x10]
0108cc98 cmp eax edi
0108cc9a cmovb edi eax
0108cc9d test edi edi
0108cc9f jne 0x108cca5
0108cca1 xor al al
0108cca3 jmp 0x108ccfd
0108cca5 mov ecx dword ptr [ebx + 4]
0108cca8 mov eax dword ptr [ebx]
0108ccaa add eax ecx
0108ccac cmp dword ptr [ebx + 8] ecx
0108ccaf jb 0x108ccc1
0108ccb1 push edi
0108ccb2 push eax
0108ccb3 push dword ptr [esp + 0x14]
0108ccb7 call 0xe54575
0108ccbc add esp 0xc
0108ccbf jmp 0x108ccfb
0108ccc1 push ebp
0108ccc2 mov ebp dword ptr [ebx + 0xc]
0108ccc5 sub ebp ecx
0108ccc7 cmp edi ebp
0108ccc9 ja 0x108ccdb
0108cccb push edi
0108cccc push eax
0108cccd push dword ptr [esp + 0x18]
0108ccd1 call 0xe54575
0108ccd6 add esp 0xc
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
