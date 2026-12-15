# FUN_00ebcd89 (0xdcd89)

- Ticket: T-338
- RVA: `0xdcd89` / VA: `0xebcd89`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 30 instructions
- Body SHA256: `bf28db3ab7cebd4a4c80e0e3e8a21b4f824b9bb3d4920d96db65c64195c47656`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdcd89.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdcd89.txt`

<!-- procedure-contracts: 0xdcd89 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, cmp:3, jne:2, pop:2, push:1, jle:1, call:1, test:1, je:1, movss:1, mulss:1, addss:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xebcdf1, 0xebcdf1, 0xf36c88, 0xebcdf9, 0xebcdf9, 0x11fd5e4, 0x11fd1d4, 0xec2826

## Supported behavioral claims
This body a 30-instruction body over 121 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, cmp:3, jne:2, pop:2, push:1, jle:1, call:1, test:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xdcd89; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00ebcd89 push esi
00ebcd8a mov esi ecx
00ebcd8c mov ecx dword ptr [esi + 0x34]
00ebcd8f mov eax dword ptr [ecx + 0x478]
00ebcd95 cmp byte ptr [eax + 0x16df] 0
00ebcd9c jne 0xebcdf1
00ebcd9e mov eax dword ptr [0x12a8e18]
00ebcda3 mov eax dword ptr [eax + 0x60]
00ebcda6 cmp eax dword ptr [esi + 0x5c]
00ebcda9 jle 0xebcdf1
00ebcdab mov ecx dword ptr [ecx + 0x428]
00ebcdb1 call 0xf36c88
00ebcdb6 test eax eax
00ebcdb8 je 0xebcdf9
00ebcdba mov eax dword ptr [eax + 0x478]
00ebcdc0 cmp dword ptr [eax + 0x20] 0x41504300
00ebcdc7 jne 0xebcdf9
00ebcdc9 mov ecx dword ptr [0x12a8e18]
00ebcdcf movss xmm0 dword ptr [ecx + 0xc8]
00ebcdd7 mulss xmm0 dword ptr [0x11fd5e4]
00ebcddf addss xmm0 dword ptr [0x11fd1d4]
00ebcde7 cvttss2si eax xmm0
00ebcdeb add eax dword ptr [ecx + 0x60]
00ebcdee mov dword ptr [esi + 0x5c] eax
00ebcdf1 mov ecx esi
00ebcdf3 pop esi
00ebcdf4 jmp 0xec2826
00ebcdf9 mov dword ptr [esi + 0x24] 0x12
00ebce00 pop esi
00ebce01 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
