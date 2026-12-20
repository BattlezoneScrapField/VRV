# GetIndependence (0xd290f)

- Ticket: T-602
- RVA: `0xd290f` / VA: `0xeb290f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 21 instructions
- Body SHA256: `a3ec6ed0bc00c34428c4b44a288de233fe0ccbdc8551636d436ae6415547d0a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd290f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd290f.txt`

<!-- procedure-contracts: 0xd290f -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, test:3, je:3, push:2, call:2, pop:2, jmp:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb2939, 0xeb2939, 0xeb2939, 0xeb293c

## Supported behavioral claims
A 21-instruction body over 48 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, test:3, je:3, push:2, call:2, pop:2, jmp:1, or:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd290f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00eb290f push ebp
00eb2910 mov ebp esp
00eb2912 mov ecx dword ptr [ebp + 8]
00eb2915 push esi
00eb2916 call 0xdeb37d
00eb291b test eax eax
00eb291d je 0xeb2939
00eb291f mov esi dword ptr [eax + 0x47c]
00eb2925 test esi esi
00eb2927 je 0xeb2939
00eb2929 mov edx dword ptr [esi]
00eb292b mov ecx esi
00eb292d call dword ptr [edx + 0x24]
00eb2930 test al al
00eb2932 je 0xeb2939
00eb2934 mov eax dword ptr [esi + 0x1c]
00eb2937 jmp 0xeb293c
00eb2939 or eax 0xffffffff
00eb293c pop esi
00eb293d pop ebp
00eb293e ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
