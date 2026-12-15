# FUN_00edebe7 (0xfebe7)

- Ticket: T-532
- RVA: `0xfebe7` / VA: `0xedebe7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 101 bytes, decoded 101 bytes, 41 instructions
- Body SHA256: `88da9988a2f6e958a8ef19161c9759265a16a1d77a4da040bba9fdae60ace8a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-532-0xfebe7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfebe7.txt`

<!-- procedure-contracts: 0xfebe7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xfea95 (FUN_00edea38), 0xff6d0 (FUN_00edf1b3), 0x100b8a (unnamed), 0x1023bd (FUN_00ee129b)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:5, cmp:5, pop:4, je:3, test:2, jne:2, jns:1, xor:1, jmp:1, cmovg:1, movzx:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedebf2, 0xedebfa, 0xedec15, 0xedec4a, 0xedec48, 0xedec41, 0xedec33

## Supported behavioral claims
A 41-instruction body over 101 retained bytes with 4 observed direct callers. Mnemonic profile: mov:13, push:5, cmp:5, pop:4, je:3, test:2, jne:2, jns:1, xor:1, jmp:1, cmovg:1, movzx:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfea95 (FUN_00edea38), 0xff6d0 (FUN_00edf1b3), 0x100b8a (unnamed), 0x1023bd (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfebe7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00edebe7 push ebx
00edebe8 mov ebx ecx
00edebea test ebx ebx
00edebec jns 0xedebf2
00edebee xor ebx ebx
00edebf0 jmp 0xedebfa
00edebf2 push 2
00edebf4 pop eax
00edebf5 cmp ebx eax
00edebf7 cmovg ebx eax
00edebfa mov eax dword ptr [0x12a2ec0]
00edebff mov cl bl
00edec01 mov ch byte ptr [eax + 0x20bf]
00edec07 test dl dl
00edec09 jne 0xedec15
00edec0b mov byte ptr [eax + 0xe] 1
00edec0f mov byte ptr [eax + 0xcc0] bl
00edec15 mov byte ptr [eax + 0x20bf] cl
00edec1b movzx eax ch
00edec1e cmp eax ebx
00edec20 je 0xedec4a
00edec22 push esi
00edec23 push edi
00edec24 mov edi dword ptr [0x12f8c84]
00edec2a mov eax dword ptr [edi + 4]
00edec2d mov esi dword ptr [eax]
00edec2f cmp esi eax
00edec31 je 0xedec48
00edec33 mov ecx dword ptr [esi + 0xc]
00edec36 cmp ecx dword ptr [ecx + 4]
00edec39 je 0xedec41
00edec3b mov eax dword ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t532.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t532.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-532` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
