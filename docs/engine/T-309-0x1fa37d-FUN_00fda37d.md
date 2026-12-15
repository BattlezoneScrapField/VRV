# FUN_00fda37d (0x1fa37d)

- Ticket: T-309
- RVA: `0x1fa37d` / VA: `0xfda37d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 291 bytes, decoded 291 bytes, 85 instructions
- Body SHA256: `5b9d746d093ab3c44274799aa64864a842daff7fcced131f1954182ead268699`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1fa37d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa37d.txt`

<!-- procedure-contracts: 0x1fa37d -->

## Observed static contract
- Direct callees observed: 0xf36c4 (FUN_00ed36c4), 0xf3a43 (FUN_00ed3a43), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0x22f302 (FUN_0100f302), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x1fa9a0 (FUN_00fda8a6), 0x1faa85 (FUN_00fda8a6)
- Branch census: `{"calls_direct": 8, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: mov:20, push:13, lea:9, cmp:8, call:8, je:5, pop:4, xor:3, jne:3, test:3, add:2, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xfda3bd, 0xfda48f, 0x123d734, 0xfda3d7, 0x123d730, 0x123d740, 0xfda470

## Supported behavioral claims
This body a 85-instruction body over 291 retained bytes with 2 observed direct callers. Mnemonic profile: mov:20, push:13, lea:9, cmp:8, call:8, je:5, pop:4, xor:3. Branch census: {"calls_direct": 8, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0xf36c4 (FUN_00ed36c4), 0xf3a43 (FUN_00ed3a43), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a). Direct callers (sample): 0x1fa9a0 (FUN_00fda8a6), 0x1faa85 (FUN_00fda8a6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fa37d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 85 instructions)
```asm
00fda37d push ebp
00fda37e mov ebp esp
00fda380 sub esp 0xa0
00fda386 mov eax dword ptr [0x123c034]
00fda38b xor eax ebp
00fda38d mov dword ptr [ebp - 8] eax
00fda390 push ebx
00fda391 push esi
00fda392 push edi
00fda393 mov edi ecx
00fda395 xor ebx ebx
00fda397 mov eax dword ptr [edi + 0x4a0]
00fda39d mov dword ptr [ebp - 0xa0] eax
00fda3a3 mov eax dword ptr [ebp + 8]
00fda3a6 mov byte ptr [edi + 0x4c8] bl
00fda3ac cmp byte ptr [eax + 0x22] bl
00fda3af jne 0xfda3bd
00fda3b1 cmp dword ptr [edi + 0x430] ebx
00fda3b7 jne 0xfda48f
00fda3bd cmp dword ptr [0x123d734] 1
00fda3c4 je 0xfda3d7
00fda3c6 mov eax dword ptr [0x123d730]
00fda3cb cmp eax dword ptr [0x123d740]
00fda3d1 jne 0xfda470
00fda3d7 lea esi [edi + 0x4c4]
00fda3dd cmp dword ptr [esi] ebx
00fda3df je 0xfda3ee
00fda3e1 mov ecx esi
00fda3e3 call 0xed36c4
00fda3e8 test al al
00fda3ea je 0xfda3ee
00fda3ec mov dword ptr [esi] ebx
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
