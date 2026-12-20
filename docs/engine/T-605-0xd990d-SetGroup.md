# SetGroup (0xd990d)

- Ticket: T-605
- RVA: `0xd990d` / VA: `0xeb990d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 19 instructions
- Body SHA256: `11cc82ab1d127c03c77dcc2fae22b4d27876d789093ee6243e58db1487b9fd6d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd990d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd990d.txt`

<!-- procedure-contracts: 0xd990d -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x156c0e (FUN_00f36c0e), 0x1a4dac (FUN_00f84dac)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, call:3, cmp:1, jne:1, jmp:1, xorps:1, movss:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 6
- Image immediates referenced: 0xdeb37d, 0xeb9924, 0xeb993e, 0xf36c0e, 0xf84dac

## Supported behavioral claims
A 19-instruction body over 51 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, call:3, cmp:1, jne:1, jmp:1, xorps:1, movss:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x156c0e (FUN_00f36c0e), 0x1a4dac (FUN_00f84dac). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd990d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00eb990d push ebp
00eb990e mov ebp esp
00eb9910 push ecx
00eb9911 mov ecx dword ptr [ebp + 8]
00eb9914 call 0xdeb37d
00eb9919 mov dword ptr [ebp - 4] eax
00eb991c cmp dword ptr [ebp - 4] 0
00eb9920 jne 0xeb9924
00eb9922 jmp 0xeb993e
00eb9924 push dword ptr [ebp + 0xc]
00eb9927 mov ecx dword ptr [ebp - 4]
00eb992a call 0xf36c0e
00eb992f push ecx
00eb9930 xorps xmm0 xmm0
00eb9933 movss dword ptr [esp] xmm0
00eb9938 call 0xf84dac
00eb993d pop ecx
00eb993e leave
00eb993f ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
