# FUN_010c3fed (0x2e3fed)

- Ticket: T-608
- RVA: `0x2e3fed` / VA: `0x10c3fed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3608 bytes, decoded 3608 bytes, 757 instructions
- Body SHA256: `672bde92da59dd884f364d121b0fb0e2bead0f6a5860bd934f3f41b9c9b8359e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-608-0x2e3fed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2e3fed.txt`

<!-- procedure-contracts: 0x2e3fed -->

## Observed static contract
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x7458d (memset), 0x32d6a8 (FUN_0110d6a8), 0x7458d (memset), 0x52408 (FUN_00e32408), 0x52408 (FUN_00e32408), 0x32d6a8 (FUN_0110d6a8), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x2e3f0e (FUN_010c3e16), 0x2e4de5 (FUN_010c3fed)
- Branch census: `{"calls_direct": 19, "calls_indirect": 49, "jumps_conditional": 31, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:117, push:96, movss:87, call:68, mulss:52, lea:45, movsd:41, movaps:21, addss:19, pop:18, fstp:18, cvtpd2ps:16
- SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 289
- Image immediates referenced: 0x112ca8b, 0x1118d38, 0x1133ba0, 0x1133bac, 0x1133af8, 0x1133bb0, 0x10c4116, 0xe5458d

## Supported behavioral claims
A 757-instruction body over 3608 retained bytes with 2 observed direct callers. Mnemonic profile: mov:117, push:96, movss:87, call:68, mulss:52, lea:45, movsd:41, movaps:21, addss:19, pop:18, fstp:18, cvtpd2ps:16. Branch census: {"calls_direct": 19, "calls_indirect": 49, "jumps_conditional": 31, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x338d38 (__EH_prolog3_GS_align), 0x7458d (memset), 0x32d6a8 (FUN_0110d6a8), 0x7458d (memset), 0x52408 (FUN_00e32408), 0x52408 (FUN_00e32408). Direct callers (sample): 0x2e3f0e (FUN_010c3e16), 0x2e4de5 (FUN_010c3fed). SSE/FPU mnemonics: addss, comiss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x2e3fed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 757 instructions)
```asm
010c3fed push 0x10
010c3fef push 0x4c8
010c3ff4 mov eax 0x112ca8b
010c3ff9 call 0x1118d38
010c3ffe mov edi edx
010c4000 mov dword ptr [ebp - 0x340] edi
010c4006 mov esi ecx
010c4008 mov dword ptr [ebp - 0x36c] esi
010c400e mov eax dword ptr [ebx + 8]
010c4011 push dword ptr [0x1133ba0]
010c4017 mov dword ptr [ebp - 0x380] eax
010c401d mov eax dword ptr [ebx + 0xc]
010c4020 mov dword ptr [ebp - 0x384] eax
010c4026 mov eax dword ptr [ebx + 0x10]
010c4029 mov dword ptr [ebp - 0x388] eax
010c402f mov eax dword ptr [ebx + 0x14]
010c4032 mov dword ptr [ebp - 0x38c] eax
010c4038 mov eax dword ptr [ebx + 0x18]
010c403b mov dword ptr [ebp - 0x390] eax
010c4041 lea eax [ebp - 0x338]
010c4047 push eax
010c4048 call dword ptr [0x1133bac]
010c404e pop ecx
010c404f pop ecx
010c4050 and dword ptr [ebp - 4] 0
010c4054 lea ecx [esi + 0xc]
010c4057 push eax
010c4058 call dword ptr [0x1133af8]
010c405e or dword ptr [ebp - 4] 0xffffffff
010c4062 lea ecx [ebp - 0x338]
010c4068 mov esi eax
010c406a call dword ptr [0x1133bb0]
```

## Acceptance
The per-RVA result in [acceptance-t608.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t608.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-608` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
