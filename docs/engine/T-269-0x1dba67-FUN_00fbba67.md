# FUN_00fbba67 (0x1dba67)

- Ticket: T-269
- RVA: `0x1dba67` / VA: `0xfbba67`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 996 bytes, decoded 996 bytes, 257 instructions
- Body SHA256: `ba8d3b52975e1400ca80e96e281c33d267d92ff5b254da9b62ed2571305930b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1dba67.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dba67.txt`

<!-- procedure-contracts: 0x1dba67 -->

## Observed static contract
- Direct callees observed: 0x1ead2a (FUN_00fcad2a), 0x32d6a8 (FUN_0110d6a8), 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0x1ead2a (FUN_00fcad2a)
- Direct callers observed (1 total): 0x1d0b65 (FUN_00fb096a)
- Branch census: `{"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 19, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:66, push:62, call:24, cmp:23, add:12, pop:11, jl:7, sub:6, xor:6, imul:6, cmovg:5, je:4
- SSE/FPU mnemonics: none
- Stack memory operands: 28
- Image immediates referenced: 0x123c034, 0xfbbe3a, 0x123d9fc, 0xfbbe3a, 0x123da00, 0xfbbe3a, 0xfbbe3a, 0x123dc38

## Supported behavioral claims
This body a 257-instruction body over 996 retained bytes with 1 observed direct callers. Mnemonic profile: mov:66, push:62, call:24, cmp:23, add:12, pop:11, jl:7, sub:6. Branch census: {"calls_direct": 21, "calls_indirect": 3, "jumps_conditional": 19, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1ead2a (FUN_00fcad2a), 0x32d6a8 (FUN_0110d6a8), 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c), 0xda9c (FUN_00deda9c). Direct callers (sample): 0x1d0b65 (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dba67; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 257 instructions)
```asm
00fbba67 push ebp
00fbba68 mov ebp esp
00fbba6a sub esp 0x70
00fbba6d mov eax dword ptr [0x123c034]
00fbba72 xor eax ebp
00fbba74 mov dword ptr [ebp - 8] eax
00fbba77 push ebx
00fbba78 push esi
00fbba79 push edi
00fbba7a mov edi dword ptr [ebp + 8]
00fbba7d mov ebx ecx
00fbba7f mov eax edi
00fbba81 mov dword ptr [ebp - 0x58] ebx
00fbba84 sub eax dword ptr [0xb6d8e98]
00fbba8a cmp eax 0x3e8
00fbba8f jb 0xfbbe3a
00fbba95 cmp dword ptr [0x123d9fc] 0
00fbba9c jl 0xfbbe3a
00fbbaa2 cmp dword ptr [0x123da00] 0
00fbbaa9 jl 0xfbbe3a
00fbbaaf cmp dword ptr [0x12a219c] 5
00fbbab6 jne 0xfbbe3a
00fbbabc imul eax dword ptr [0x123dc38] 0x3e8
00fbbac6 mov ecx edi
00fbbac8 sub ecx dword ptr [0xb6d8e94]
00fbbace mov dword ptr [0xb6d8e98] edi
00fbbad4 cmp ecx eax
00fbbad6 jb 0xfbbe3a
00fbbadc mov esi dword ptr [0x12a8e18]
00fbbae2 mov esi dword ptr [esi + 0x68]
00fbbae5 call 0xfcad2a
00fbbaea test eax eax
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
