# FUN_00fbac45 (0x1dac45)

- Ticket: T-336
- RVA: `0x1dac45` / VA: `0xfbac45`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 308 bytes, decoded 308 bytes, 102 instructions
- Body SHA256: `b9d08b2353b330dcdfb81f6c4b94f34b8ba0f2230b05ad703f074df5a7f2ae4e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1dac45.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dac45.txt`

<!-- procedure-contracts: 0x1dac45 -->

## Observed static contract
- Direct callees observed: 0x1bc660 (FUN_00f9c660), 0x1bc660 (FUN_00f9c660), 0x1bc529 (FUN_00f9c529), 0x1dad79 (FUN_00fbad79)
- Direct callers observed (2 total): 0x1c2e45 (FUN_00fa2cd0), 0x1dd2b3 (FUN_00fbd2a6)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:30, push:18, lea:8, test:6, add:5, jne:5, pop:4, call:4, sub:3, cmp:3, ja:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 29
- Image immediates referenced: 0xfbad72, 0xfbad6a, 0xfbad64, 0xf9c660, 0xfbad4b, 0xf9c660, 0xfbad45, 0xf9c529

## Supported behavioral claims
This body a 102-instruction body over 308 retained bytes with 2 observed direct callers. Mnemonic profile: mov:30, push:18, lea:8, test:6, add:5, jne:5, pop:4, call:4. Branch census: {"calls_direct": 4, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1bc660 (FUN_00f9c660), 0x1bc660 (FUN_00f9c660), 0x1bc529 (FUN_00f9c529), 0x1dad79 (FUN_00fbad79). Direct callers (sample): 0x1c2e45 (FUN_00fa2cd0), 0x1dd2b3 (FUN_00fbd2a6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dac45; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 102 instructions)
```asm
00fbac45 push ebp
00fbac46 mov ebp esp
00fbac48 sub esp 0x24
00fbac4b push ebx
00fbac4c mov ebx dword ptr [ebp + 0xc]
00fbac4f mov dword ptr [ebp - 4] ecx
00fbac52 push esi
00fbac53 push edi
00fbac54 cmp ebx 0x10
00fbac57 ja 0xfbad72
00fbac5d mov edi dword ptr [ebp + 8]
00fbac60 push 6
00fbac62 pop esi
00fbac63 mov eax dword ptr [edi]
00fbac65 lea edx [edi + 6]
00fbac68 mov cl byte ptr [edi + 7]
00fbac6b mov dword ptr [ebp - 0x14] eax
00fbac6e mov eax dword ptr [0x12a8e18]
00fbac73 mov eax dword ptr [eax + 0x78]
00fbac76 mov dword ptr [ebp - 0x18] eax
00fbac79 jmp 0xfbad6a
00fbac7e movzx eax cl
00fbac81 mov dword ptr [ebp - 0x10] eax
00fbac84 lea esi [esi + eax*2]
00fbac87 mov al byte ptr [edx]
00fbac89 add esi 2
00fbac8c mov byte ptr [ebp + 0xc] al
00fbac8f mov dword ptr [ebp - 0x24] esi
00fbac92 test cl cl
00fbac94 je 0xfbad64
00fbac9a imul edi ebx 0xa010
00fbaca0 lea eax [edx + 2]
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
