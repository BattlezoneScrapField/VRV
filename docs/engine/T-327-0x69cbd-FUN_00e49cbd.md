# FUN_00e49cbd (0x69cbd)

- Ticket: T-327
- RVA: `0x69cbd` / VA: `0xe49cbd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 76 bytes, decoded 76 bytes, 26 instructions
- Body SHA256: `30c69fc9f86b5464a05743d5fdaa76ac2c0d983e2834514c437ff05cb675c31f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x69cbd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x69cbd.txt`

<!-- procedure-contracts: 0x69cbd -->

## Observed static contract
- Direct callees observed: 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af)
- Direct callers observed (19 total): 0x69504 (FUN_00e494d9), 0x69a7f (FUN_00e49a39), 0x69d84 (FUN_00e49d4a), 0x70d7f (FUN_00e50c57), 0x72c1b (FUN_00e52bed), 0x9e064 (FUN_00e7df90), 0x9e095 (FUN_00e7df90), 0x1951a3 (FUN_00f75135)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: push:7, mov:5, sub:3, je:2, pop:2, jmp:2, call:2, jne:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe49cdf, 0xe49cda, 0xe49ce4, 0xe49cbd, 0xe49cd4, 0x11ccfe4, 0x1135a5c, 0x110f78a

## Supported behavioral claims
This body a 26-instruction body over 76 retained bytes with 19 observed direct callers. Mnemonic profile: push:7, mov:5, sub:3, je:2, pop:2, jmp:2, call:2, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x32f78a (FUN_0110f78a), 0x32f7af (FUN_0110f7af). Direct callers (sample): 0x69504 (FUN_00e494d9), 0x69a7f (FUN_00e49a39), 0x69d84 (FUN_00e49d4a), 0x70d7f (FUN_00e50c57), 0x72c1b (FUN_00e52bed), 0x9e064 (FUN_00e7df90). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x69cbd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00e49cbd push esi
00e49cbe mov esi ecx
00e49cc0 mov eax dword ptr [esi]
00e49cc2 sub eax 3
00e49cc5 je 0xe49cdf
00e49cc7 sub eax 1
00e49cca je 0xe49cda
00e49ccc sub eax 1
00e49ccf jne 0xe49ce4
00e49cd1 mov ecx dword ptr [esi + 8]
00e49cd4 pop esi
00e49cd5 jmp 0xe49cbd
00e49cda mov ecx dword ptr [esi + 0x10]
00e49cdd jmp 0xe49cd4
00e49cdf mov eax dword ptr [esi + 8]
00e49ce2 pop esi
00e49ce3 ret
00e49ce4 push 7
00e49ce6 push 0x11ccfe4
00e49ceb push 0x15c
00e49cf0 push 0x1135a5c
00e49cf5 call 0x110f78a
00e49cfa add esp 0x10
00e49cfd push dword ptr [esi]
00e49cff push 0x1135acc
00e49d04 call 0x110f7af
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
