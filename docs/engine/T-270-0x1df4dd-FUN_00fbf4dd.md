# FUN_00fbf4dd (0x1df4dd)

- Ticket: T-270
- RVA: `0x1df4dd` / VA: `0xfbf4dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 796 bytes, decoded 796 bytes, 205 instructions
- Body SHA256: `7f95b0e0656cbb32ed86890b3712a638949dfeae45fc7732cf1c7a41a157ee5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-270-0x1df4dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1df4dd.txt`

<!-- procedure-contracts: 0x1df4dd -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x1c6cd8 (FUN_00fa6cd8), 0x1c6cd8 (FUN_00fa6cd8), 0x1bbd88 (FUN_00f9bd88), 0x1de242 (FUN_00fbe242), 0x1e383f (FUN_00fc383f), 0x10844 (FUN_00df0844), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (10 total): 0x1c3511 (FUN_00fa334f), 0x1c4583 (FUN_00fa4269), 0x1c4953 (FUN_00fa4269), 0x1cfdca (FUN_00fafb15), 0x1d1652 (FUN_00fb159d), 0x1d51c3 (FUN_00fb51b7), 0x1dc129 (FUN_00fbbfa1), 0x1df02c (FUN_00fbf00c)
- Branch census: `{"calls_direct": 29, "jumps_conditional": 20, "returns": 1}`
- Mnemonic profile: mov:59, call:29, push:26, lea:20, cmp:16, je:9, add:6, pop:6, xor:4, movsd:4, test:3, jge:3
- SSE/FPU mnemonics: movsd
- Stack memory operands: 30
- Image immediates referenced: 0xe54530, 0x123c034, 0xfbf7ea, 0xfbf7ea, 0xfbf58c, 0xfbf56f, 0xfa6cd8, 0xfa6cd8

## Supported behavioral claims
This body a 205-instruction body over 796 retained bytes with 10 observed direct callers. Mnemonic profile: mov:59, call:29, push:26, lea:20, cmp:16, je:9, add:6, pop:6. Branch census: {"calls_direct": 29, "jumps_conditional": 20, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x1c6cd8 (FUN_00fa6cd8), 0x1c6cd8 (FUN_00fa6cd8), 0x1bbd88 (FUN_00f9bd88), 0x1de242 (FUN_00fbe242), 0x1e383f (FUN_00fc383f). Direct callers (sample): 0x1c3511 (FUN_00fa334f), 0x1c4583 (FUN_00fa4269), 0x1c4953 (FUN_00fa4269), 0x1cfdca (FUN_00fafb15), 0x1d1652 (FUN_00fb159d), 0x1d51c3 (FUN_00fb51b7). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x1df4dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 205 instructions)
```asm
00fbf4dd push ebp
00fbf4de mov ebp esp
00fbf4e0 mov eax 0xa034
00fbf4e5 call 0xe54530
00fbf4ea mov eax dword ptr [0x123c034]
00fbf4ef xor eax ebp
00fbf4f1 mov dword ptr [ebp - 4] eax
00fbf4f4 push ebx
00fbf4f5 mov ebx ecx
00fbf4f7 mov byte ptr [0x129a9fc] 1
00fbf4fe mov dword ptr [ebp - 0xa034] ebx
00fbf504 push esi
00fbf505 push edi
00fbf506 test ebx ebx
00fbf508 js 0xfbf7ea
00fbf50e mov edi dword ptr [0x129aa58]
00fbf514 cmp ebx edi
00fbf516 jge 0xfbf7ea
00fbf51c mov ecx dword ptr [0x129aa54]
00fbf522 imul esi ebx 0xf70
00fbf528 mov dword ptr [ebp - 0xa028] esi
00fbf52e mov al byte ptr [esi + ecx + 0x11]
00fbf532 mov byte ptr [ebp - 0xa02c] al
00fbf538 xor eax eax
00fbf53a mov dword ptr [ebp - 0xa030] eax
00fbf540 test edi edi
00fbf542 jle 0xfbf58c
00fbf544 lea esi [ecx + 0x108]
00fbf54a cmp eax ebx
00fbf54c je 0xfbf56f
00fbf54e push dword ptr [ebp - 0xa02c]
00fbf554 lea ecx [esi - 0x44]
```

## Acceptance
The per-RVA result in [acceptance-t270.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t270.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-270` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
