# FUN_00eabc50 (0xcbc50)

- Ticket: T-333
- RVA: `0xcbc50` / VA: `0xeabc50`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 17 instructions
- Body SHA256: `1b8aaddb800a0f54fd56c2098941a3273492170e5e8fbde0929381ec033f8ce1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xcbc50.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcbc50.txt`

<!-- procedure-contracts: 0xcbc50 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xca79a (FUN_00eaa79a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:2, pop:2, test:1, jne:1, xor:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeabc64, 0xeabc69, 0xdeb37d, 0xeaa79a

## Supported behavioral claims
This body a 17-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:5, push:3, call:2, pop:2, test:1, jne:1, xor:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xca79a (FUN_00eaa79a). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcbc50; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00eabc50 push ebp
00eabc51 mov ebp esp
00eabc53 push esi
00eabc54 mov esi ecx
00eabc56 mov ecx dword ptr [esi + 0x84]
00eabc5c test ecx ecx
00eabc5e jne 0xeabc64
00eabc60 xor eax eax
00eabc62 jmp 0xeabc69
00eabc64 call 0xdeb37d
00eabc69 push dword ptr [ebp + 8]
00eabc6c mov ecx esi
00eabc6e mov dword ptr [esi + 0x80] eax
00eabc74 call 0xeaa79a
00eabc79 pop esi
00eabc7a pop ebp
00eabc7b ret 4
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
