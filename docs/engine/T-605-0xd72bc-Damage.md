# Damage (0xd72bc)

- Ticket: T-605
- RVA: `0xd72bc` / VA: `0xeb72bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 31 instructions
- Body SHA256: `dd9efdb29c8b96ee648295a0f84fa10c4c89379d36f083c446b8e9fdf5aa1b98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd72bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd72bc.txt`

<!-- procedure-contracts: 0xd72bc -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, xor:3, call:3, and:3, push:2, sub:1, test:1, je:1, movd:1, lea:1, cvtdq2ps:1, movss:1
- SSE/FPU mnemonics: cvtdq2ps, movss
- Stack memory operands: 13
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb730d, 0xe52e4c

## Supported behavioral claims
A 31-instruction body over 93 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, xor:3, call:3, and:3, push:2, sub:1, test:1, je:1, movd:1, lea:1, cvtdq2ps:1, movss:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: cvtdq2ps, movss. These are static observations from the retained linear decode of 0xd72bc; no runtime behavior is claimed.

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
00eb72bc push ebp
00eb72bd mov ebp esp
00eb72bf sub esp 0x24
00eb72c2 mov eax dword ptr [0x123c034]
00eb72c7 xor eax ebp
00eb72c9 mov dword ptr [ebp - 4] eax
00eb72cc mov ecx dword ptr [ebp + 8]
00eb72cf call 0xdeb37d
00eb72d4 mov ecx eax
00eb72d6 test ecx ecx
00eb72d8 je 0xeb730d
00eb72da movd xmm0 dword ptr [ebp + 0xc]
00eb72df lea edx [ebp - 0x24]
00eb72e2 and dword ptr [ebp - 0x1c] 0
00eb72e6 xor eax eax
00eb72e8 and dword ptr [ebp - 0x18] 0
00eb72ec and dword ptr [ebp - 0x14] 0
00eb72f0 cvtdq2ps xmm0 xmm0
00eb72f3 mov dword ptr [ebp - 0xc] eax
00eb72f6 mov byte ptr [ebp - 8] al
00eb72f9 mov dword ptr [ebp - 0x24] eax
00eb72fc mov dword ptr [ebp - 0x20] eax
00eb72ff push edx
00eb7300 movss dword ptr [ebp - 0x10] xmm0
00eb7305 mov eax dword ptr [ecx]
00eb7307 call dword ptr [eax + 0xb0]
00eb730d mov ecx dword ptr [ebp - 4]
00eb7310 xor ecx ebp
00eb7312 call 0xe52e4c
00eb7317 leave
00eb7318 ret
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
