# FUN_00faff41 (0x1cff41)

- Ticket: T-606
- RVA: `0x1cff41` / VA: `0xfaff41`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 200 bytes, decoded 200 bytes, 51 instructions
- Body SHA256: `c6539dd5c895a9d018eed46332f0e747444af756ebe5965906cb61aea9fb6aa4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1cff41.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cff41.txt`

<!-- procedure-contracts: 0x1cff41 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x24170 (FUN_00e04170), 0x1d0094 (FUN_00fb0094), 0x1856d (operator=), 0x1d0094 (FUN_00fb0094), 0x1856d (operator=), 0x120ed (FUN_00df20ed), 0x32d6a8 (FUN_0110d6a8)
- Direct callers observed (2 total): 0x20789c (unnamed), 0x20809a (unnamed)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:20, call:9, push:6, lea:4, cmp:3, je:2, xor:1, test:1, jne:1, jmp:1, jb:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0x1124621, 0xe539f5, 0xfaff9d, 0xe04170, 0xfaff88, 0xfaffb5, 0xfb0094, 0xdf856d

## Supported behavioral claims
A 51-instruction body over 200 retained bytes with 2 observed direct callers. Mnemonic profile: mov:20, call:9, push:6, lea:4, cmp:3, je:2, xor:1, test:1, jne:1, jmp:1, jb:1, add:1. Branch census: {"calls_direct": 9, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x24170 (FUN_00e04170), 0x1d0094 (FUN_00fb0094), 0x1856d (operator=), 0x1d0094 (FUN_00fb0094), 0x1856d (operator=). Direct callers (sample): 0x20789c (unnamed), 0x20809a (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cff41; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00faff41 push 0x38
00faff43 mov eax 0x1124621
00faff48 call 0xe539f5
00faff4d mov esi ecx
00faff4f mov dword ptr [ebp - 0x14] esi
00faff52 xor eax eax
00faff54 mov dword ptr [ebp - 0x10] eax
00faff57 mov dword ptr [esi + 0x10] eax
00faff5a mov dword ptr [esi + 0x14] 0xf
00faff61 mov byte ptr [esi] al
00faff63 mov dword ptr [ebp - 4] eax
00faff66 mov dword ptr [ebp - 0x10] 1
00faff6d cmp byte ptr [0x12a229a] al
00faff73 je 0xfaff9d
00faff75 mov ecx 0xa67172f8
00faff7a call 0xe04170
00faff7f test eax eax
00faff81 je 0xfaff88
00faff83 cmp byte ptr [eax] 0
00faff86 jne 0xfaffb5
00faff88 lea ecx [ebp - 0x2c]
00faff8b call 0xfb0094
00faff90 push eax
00faff91 mov ecx esi
00faff93 call 0xdf856d
00faff98 lea ecx [ebp - 0x2c]
00faff9b jmp 0xfaffb0
00faff9d lea ecx [ebp - 0x44]
00faffa0 call 0xfb0094
00faffa5 push eax
00faffa6 mov ecx esi
00faffa8 call 0xdf856d
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
