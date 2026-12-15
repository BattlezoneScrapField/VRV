# FUN_00ff5fff (0x215fff)

- Ticket: T-332
- RVA: `0x215fff` / VA: `0xff5fff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 24 instructions
- Body SHA256: `757e9f1e855628bf5462fdae94abde7fa4f49e612a2f2e6ced6d397e44ccef98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x215fff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x215fff.txt`

<!-- procedure-contracts: 0x215fff -->

## Observed static contract
- Direct callees observed: 0x74575 (memcpy)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:6, pop:3, add:2, lea:1, cmp:1, jb:1, xor:1, jmp:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xff601c, 0xff602e, 0xe54575

## Supported behavioral claims
This body a 24-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:6, pop:3, add:2, lea:1, cmp:1, jb:1, xor:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74575 (memcpy). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x215fff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00ff5fff push ebp
00ff6000 mov ebp esp
00ff6002 push esi
00ff6003 mov esi ecx
00ff6005 push edi
00ff6006 mov edi dword ptr [ebp + 0xc]
00ff6009 mov ecx dword ptr [esi + 0x10]
00ff600c lea eax [ecx + edi]
00ff600f cmp eax dword ptr [esi + 0x18]
00ff6012 jb 0xff601c
00ff6014 mov byte ptr [esi + 0x56] 0
00ff6018 xor al al
00ff601a jmp 0xff602e
00ff601c push edi
00ff601d push dword ptr [ebp + 8]
00ff6020 push ecx
00ff6021 call 0xe54575
00ff6026 add esp 0xc
00ff6029 mov al 1
00ff602b add dword ptr [esi + 0x10] edi
00ff602e pop edi
00ff602f pop esi
00ff6030 pop ebp
00ff6031 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
