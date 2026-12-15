# FUN_00fb6e9e (0x1d6e9e)

- Ticket: T-269
- RVA: `0x1d6e9e` / VA: `0xfb6e9e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 159 bytes, decoded 159 bytes, 73 instructions
- Body SHA256: `5bcc7413b06b1689a5103b1cf6bba0c3503b4ef4495548b00a0598cde9486c2c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d6e9e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d6e9e.txt`

<!-- procedure-contracts: 0x1d6e9e -->

## Observed static contract
- Direct callees observed: 0x7458d (memset), 0x7458d (memset)
- Direct callers observed (1 total): 0x1d98f8 (FUN_00fb93d7)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 9, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:13, push:12, cmp:5, pop:5, inc:4, test:4, sub:3, xor:3, lea:3, jne:3, jmp:3, call:2
- SSE/FPU mnemonics: none
- Stack memory operands: 7
- Image immediates referenced: 0xfb6f36, 0xfb6f0e, 0xfb6eee, 0xfb6f24, 0xe5458d, 0xfb6f1f, 0xfb6f1f, 0xe5458d

## Supported behavioral claims
This body a 73-instruction body over 159 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:12, cmp:5, pop:5, inc:4, test:4, sub:3, xor:3. Branch census: {"calls_direct": 2, "jumps_conditional": 9, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x7458d (memset), 0x7458d (memset). Direct callers (sample): 0x1d98f8 (FUN_00fb93d7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d6e9e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00fb6e9e push ebp
00fb6e9f mov ebp esp
00fb6ea1 sub esp 0xc
00fb6ea4 push ebx
00fb6ea5 push esi
00fb6ea6 push edi
00fb6ea7 xor edi edi
00fb6ea9 mov dword ptr [ebp - 4] edx
00fb6eac mov ebx ecx
00fb6eae xor esi esi
00fb6eb0 mov al byte ptr [edi + ebx]
00fb6eb3 inc edi
00fb6eb4 movzx ecx al
00fb6eb7 and ecx 0x7f
00fb6eba lea edx [ecx + esi]
00fb6ebd mov dword ptr [ebp - 0xc] edx
00fb6ec0 cmp edx 0xa
00fb6ec3 mov edx dword ptr [ebp - 4]
00fb6ec6 ja 0xfb6f36
00fb6ec8 test al al
00fb6eca js 0xfb6f0e
00fb6ecc test ecx ecx
00fb6ece jne 0xfb6eee
00fb6ed0 cmp esi 0xa
00fb6ed3 jae 0xfb6f24
00fb6ed5 push 0xa
00fb6ed7 pop eax
00fb6ed8 sub eax esi
00fb6eda lea ecx [esi + edx]
00fb6edd push eax
00fb6ede push 0
00fb6ee0 push ecx
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
