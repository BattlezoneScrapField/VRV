# FUN_00e2a7fe (0x4a7fe)

- Ticket: T-333
- RVA: `0x4a7fe` / VA: `0xe2a7fe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 111 bytes, decoded 111 bytes, 49 instructions
- Body SHA256: `df4ea8aa88b24948a26bafd63279d35a1133cf53b91940d5d48e01c8b0063e89`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x4a7fe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4a7fe.txt`

<!-- procedure-contracts: 0x4a7fe -->

## Observed static contract
- Direct callees observed: 0x4a86d (FUN_00e2a86d), 0x4a86d (FUN_00e2a86d), 0x4a8f0 (FUN_00e2a8f0), 0x4a96d (FUN_00e2a96d)
- Direct callers observed (1 total): 0x2ac863 (FUN_0108c81c)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:14, mov:14, lea:4, call:4, cmp:3, jmp:2, pop:2, sub:1, je:1, jne:1, jb:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 11
- Image immediates referenced: 0xe2a86d, 0xe2a829, 0xe2a867, 0xe2a86d, 0xe2a867, 0xe2a85d, 0xe2a8f0, 0xe2a867

## Supported behavioral claims
This body a 49-instruction body over 111 retained bytes with 1 observed direct callers. Mnemonic profile: push:14, mov:14, lea:4, call:4, cmp:3, jmp:2, pop:2, sub:1. Branch census: {"calls_direct": 4, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x4a86d (FUN_00e2a86d), 0x4a86d (FUN_00e2a86d), 0x4a8f0 (FUN_00e2a8f0), 0x4a96d (FUN_00e2a96d). Direct callers (sample): 0x2ac863 (FUN_0108c81c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4a7fe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00e2a7fe push ebp
00e2a7ff mov ebp esp
00e2a801 sub esp 0xc
00e2a804 push esi
00e2a805 push edi
00e2a806 mov edi dword ptr [ebp + 8]
00e2a809 lea eax [ebp - 1]
00e2a80c push ecx
00e2a80d push eax
00e2a80e push edi
00e2a80f mov esi ecx
00e2a811 call 0xe2a86d
00e2a816 cmp byte ptr [ebp - 1] 0
00e2a81a je 0xe2a829
00e2a81c mov ecx dword ptr [ebp + 0xc]
00e2a81f mov edx dword ptr [esi]
00e2a821 mov ecx dword ptr [ecx]
00e2a823 mov dword ptr [edx + eax*8 + 4] ecx
00e2a827 jmp 0xe2a867
00e2a829 mov eax dword ptr [edi]
00e2a82b mov dword ptr [ebp - 0xc] eax
00e2a82e mov eax dword ptr [ebp + 0xc]
00e2a831 push ecx
00e2a832 mov ecx esi
00e2a834 mov eax dword ptr [eax]
00e2a836 mov dword ptr [ebp - 8] eax
00e2a839 lea eax [ebp + 0xf]
00e2a83c push eax
00e2a83d push edi
00e2a83e call 0xe2a86d
00e2a843 cmp byte ptr [ebp + 0xf] 0
00e2a847 jne 0xe2a867
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
