# FUN_00f13beb (0x133beb)

- Ticket: T-335
- RVA: `0x133beb` / VA: `0xf13beb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 29 instructions
- Body SHA256: `2d71189ba5126c34646f1f7084169734b98abdd9b3cdd0c1946d0b4cdf8d6169`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x133beb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x133beb.txt`

<!-- procedure-contracts: 0x133beb -->

## Observed static contract
- Direct callees observed: 0x15cd81 (FUN_00f3cd81)
- Direct callers observed (6 total): 0x134000 (FUN_00f13f3c), 0x152a78 (FUN_00f3270f), 0x191669 (FUN_00f7142c), 0x1916fb (FUN_00f7142c), 0x191891 (FUN_00f717da), 0x19190d (FUN_00f717da)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:4, pop:4, test:2, je:2, or:2, bts:1, jmp:1, btr:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf13c06, 0xf13c28, 0xf13c31, 0xf3cd81

## Supported behavioral claims
This body a 29-instruction body over 86 retained bytes with 6 observed direct callers. Mnemonic profile: mov:10, push:4, pop:4, test:2, je:2, or:2, bts:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15cd81 (FUN_00f3cd81). Direct callers (sample): 0x134000 (FUN_00f13f3c), 0x152a78 (FUN_00f3270f), 0x191669 (FUN_00f7142c), 0x1916fb (FUN_00f7142c), 0x191891 (FUN_00f717da), 0x19190d (FUN_00f717da). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x133beb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00f13beb push ebp
00f13bec mov ebp esp
00f13bee mov edx dword ptr [ebp + 8]
00f13bf1 push esi
00f13bf2 push edi
00f13bf3 mov edi 0x40000000
00f13bf8 mov eax dword ptr [ecx + edx*4 + 0x70]
00f13bfc test eax eax
00f13bfe je 0xf13c06
00f13c00 or dword ptr [eax + 0x2e8] edi
00f13c06 mov esi dword ptr [ebp + 0xc]
00f13c09 mov dword ptr [ecx + edx*4 + 0x70] esi
00f13c0d mov eax dword ptr [ecx + 0x98]
00f13c13 test esi esi
00f13c15 je 0xf13c28
00f13c17 bts eax edx
00f13c1a mov dword ptr [ecx + 0x98] eax
00f13c20 or dword ptr [esi + 0x2e8] edi
00f13c26 jmp 0xf13c31
00f13c28 btr eax edx
00f13c2b mov dword ptr [ecx + 0x98] eax
00f13c31 mov edx dword ptr [ecx]
00f13c33 push 0x12
00f13c35 pop ecx
00f13c36 call 0xf3cd81
00f13c3b pop edi
00f13c3c pop esi
00f13c3d pop ebp
00f13c3e ret 8
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
