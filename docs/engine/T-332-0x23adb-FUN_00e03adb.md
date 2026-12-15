# FUN_00e03adb (0x23adb)

- Ticket: T-332
- RVA: `0x23adb` / VA: `0xe03adb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 16 instructions
- Body SHA256: `1be02e4b250cdbb2f4c066a134ab37de801b5c4c53bd1721fa6b5c81055ea966`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x23adb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23adb.txt`

<!-- procedure-contracts: 0x23adb -->

## Observed static contract
- Direct callees observed: 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>)
- Direct callers observed (2 total): 0x23d3e (FUN_00e03d2c), 0x1bc244 (FUN_00f9c20d)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, pop:2, call:1, test:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb0d9, 0xe03af3, 0xe03af6

## Supported behavioral claims
This body a 16-instruction body over 36 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:2, pop:2, call:1, test:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb0d9 (_Allocate<8,std::_Default_allocate_traits,0>). Direct callers (sample): 0x23d3e (FUN_00e03d2c), 0x1bc244 (FUN_00f9c20d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23adb; no runtime behavior is claimed.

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
00e03adb push ebp
00e03adc mov ebp esp
00e03ade push 0x2c
00e03ae0 call 0xdeb0d9
00e03ae5 pop ecx
00e03ae6 mov ecx dword ptr [ebp + 8]
00e03ae9 test ecx ecx
00e03aeb jne 0xe03af3
00e03aed mov ecx eax
00e03aef mov edx eax
00e03af1 jmp 0xe03af6
00e03af3 mov edx dword ptr [ebp + 0xc]
00e03af6 mov dword ptr [eax] ecx
00e03af8 mov dword ptr [eax + 4] edx
00e03afb pop ebp
00e03afc ret 8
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
