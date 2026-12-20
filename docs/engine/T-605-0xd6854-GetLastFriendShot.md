# GetLastFriendShot (0xd6854)

- Ticket: T-605
- RVA: `0xd6854` / VA: `0xeb6854`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 18 instructions
- Body SHA256: `38acecc21ecf1cc464c281fe88fdda6f4176d30063b14acab06ecafd1bef4002`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6854.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6854.txt`

<!-- procedure-contracts: 0xd6854 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, push:2, leave:2, ret:2, call:1, test:1, jne:1, fldz:1, movd:1, cvtdq2ps:1, mulss:1, movss:1
- SSE/FPU mnemonics: cvtdq2ps, movss, mulss
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb6868

## Supported behavioral claims
A 18-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, leave:2, ret:2, call:1, test:1, jne:1, fldz:1, movd:1, cvtdq2ps:1, mulss:1, movss:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xd6854; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00eb6854 push ebp
00eb6855 mov ebp esp
00eb6857 push ecx
00eb6858 mov ecx dword ptr [ebp + 8]
00eb685b call 0xdeb37d
00eb6860 test eax eax
00eb6862 jne 0xeb6868
00eb6864 fldz
00eb6866 leave
00eb6867 ret
00eb6868 movd xmm0 dword ptr [eax + 0x534]
00eb6870 mov eax dword ptr [0x12a8e18]
00eb6875 cvtdq2ps xmm0 xmm0
00eb6878 mulss xmm0 dword ptr [eax + 0xcc]
00eb6880 movss dword ptr [ebp - 4] xmm0
00eb6885 fld dword ptr [ebp - 4]
00eb6888 leave
00eb6889 ret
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
