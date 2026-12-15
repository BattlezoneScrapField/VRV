# FUN_00dfeba4 (0x1eba4)

- Ticket: T-332
- RVA: `0x1eba4` / VA: `0xdfeba4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 16 instructions
- Body SHA256: `978010dd47032cb108368847ef2cf021b151db5b267ae6946b6925a51150ec13`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x1eba4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eba4.txt`

<!-- procedure-contracts: 0x1eba4 -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (6 total): 0x1eb2d (FUN_00dfeaf4), 0x1f359 (FUN_00dff34e), 0x1f3f0 (FUN_00dff3c8), 0x1f466 (FUN_00dff45b), 0x16a3d9 (FUN_00f4a3a7), 0x1e36c1 (FUN_00fc3631)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, pop:2, call:1, test:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb0d9, 0xdfebbc, 0xdfebbf

## Supported behavioral claims
This body a 16-instruction body over 36 retained bytes with 6 observed direct callers. Mnemonic profile: mov:7, push:2, pop:2, call:1, test:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x1eb2d (FUN_00dfeaf4), 0x1f359 (FUN_00dff34e), 0x1f3f0 (FUN_00dff3c8), 0x1f466 (FUN_00dff45b), 0x16a3d9 (FUN_00f4a3a7), 0x1e36c1 (FUN_00fc3631). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eba4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00dfeba4 push ebp
00dfeba5 mov ebp esp
00dfeba7 push 0x20
00dfeba9 call 0xdeb0d9
00dfebae pop ecx
00dfebaf mov ecx dword ptr [ebp + 8]
00dfebb2 test ecx ecx
00dfebb4 jne 0xdfebbc
00dfebb6 mov ecx eax
00dfebb8 mov edx eax
00dfebba jmp 0xdfebbf
00dfebbc mov edx dword ptr [ebp + 0xc]
00dfebbf mov dword ptr [eax] ecx
00dfebc1 mov dword ptr [eax + 4] edx
00dfebc4 pop ebp
00dfebc5 ret 8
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
