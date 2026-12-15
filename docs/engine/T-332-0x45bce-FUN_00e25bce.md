# FUN_00e25bce (0x45bce)

- Ticket: T-332
- RVA: `0x45bce` / VA: `0xe25bce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 88 bytes, decoded 88 bytes, 31 instructions
- Body SHA256: `c33e59f5ea6cf08f429d1df388d21460641f7ae886e5afe703cfd70795ac2211`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x45bce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x45bce.txt`

<!-- procedure-contracts: 0x45bce -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, pop:6, test:2, je:2, call:2, sub:1, and:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe25c06, 0xdeb26e, 0x11c63e8, 0xe25c1f, 0xe52e8d

## Supported behavioral claims
This body a 31-instruction body over 88 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:6, pop:6, test:2, je:2, call:2, sub:1, and:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x45bce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00e25bce push ebp
00e25bcf mov ebp esp
00e25bd1 push esi
00e25bd2 mov esi ecx
00e25bd4 mov ecx dword ptr [esi + 0x170]
00e25bda test ecx ecx
00e25bdc je 0xe25c06
00e25bde mov eax dword ptr [esi + 0x178]
00e25be4 sub eax ecx
00e25be6 and eax 0xfffffff0
00e25be9 push eax
00e25bea push ecx
00e25beb call 0xdeb26e
00e25bf0 xor eax eax
00e25bf2 mov dword ptr [esi + 0x170] eax
00e25bf8 pop ecx
00e25bf9 mov dword ptr [esi + 0x174] eax
00e25bff pop ecx
00e25c00 mov dword ptr [esi + 0x178] eax
00e25c06 test byte ptr [ebp + 8] 1
00e25c0a mov dword ptr [esi] 0x11c63e8
00e25c10 je 0xe25c1f
00e25c12 push 0x180
00e25c17 push esi
00e25c18 call 0xe52e8d
00e25c1d pop ecx
00e25c1e pop ecx
00e25c1f mov eax esi
00e25c21 pop esi
00e25c22 pop ebp
00e25c23 ret 4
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
