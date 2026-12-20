# GetOwner (0xd342d)

- Ticket: T-604
- RVA: `0xd342d` / VA: `0xeb342d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 16 instructions
- Body SHA256: `ff64dcb0234e3c57020fbf483f3d132d8103038a31adb9cce0ce36187ef22b5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd342d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd342d.txt`

<!-- procedure-contracts: 0xd342d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: mov:4, call:2, test:2, pop:2, ret:2, push:1, jne:1, xor:1, je:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb3440, 0xf36c88, 0xeb343c

## Supported behavioral claims
A 16-instruction body over 42 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, call:2, test:2, pop:2, ret:2, push:1, jne:1, xor:1, je:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd342d; no runtime behavior is claimed.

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
00eb342d push ebp
00eb342e mov ebp esp
00eb3430 mov ecx dword ptr [ebp + 8]
00eb3433 call 0xdeb37d
00eb3438 test eax eax
00eb343a jne 0xeb3440
00eb343c xor eax eax
00eb343e pop ebp
00eb343f ret
00eb3440 mov ecx dword ptr [eax + 0x2e4]
00eb3446 call 0xf36c88
00eb344b test eax eax
00eb344d je 0xeb343c
00eb344f mov eax dword ptr [eax + 0x2e0]
00eb3455 pop ebp
00eb3456 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
