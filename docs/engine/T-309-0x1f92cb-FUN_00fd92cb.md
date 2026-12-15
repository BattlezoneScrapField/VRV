# FUN_00fd92cb (0x1f92cb)

- Ticket: T-309
- RVA: `0x1f92cb` / VA: `0xfd92cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 258 bytes, decoded 258 bytes, 65 instructions
- Body SHA256: `59a723bef18f3e5289bc3a14dbec47dcd7a550260f001530993c44ca3c70ec61`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x1f92cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f92cb.txt`

<!-- procedure-contracts: 0x1f92cb -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x16ace9 (FUN_00f4ace9), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16aad6 (FUN_00f4aad6), 0x205285 (FUN_00fe5285), 0x739be (__EH_epilog3)
- Direct callers observed (1 total): 0x1f92b3 (unnamed)
- Branch census: `{"calls_direct": 8, "returns": 1}`
- Mnemonic profile: mov:22, push:14, call:8, movss:6, add:3, stosd:3, lea:3, pop:2, and:1, xor:1, maxss:1, ret:1
- SSE/FPU mnemonics: maxss, movss
- Stack memory operands: 10
- Image immediates referenced: 0x11256bc, 0xe539f5, 0xfe4d32, 0x11b7ca0, 0xf4ace9, 0xf4b0a5, 0xf4b0a5, 0x11fd04c

## Supported behavioral claims
This body a 65-instruction body over 258 retained bytes with 1 observed direct callers. Mnemonic profile: mov:22, push:14, call:8, movss:6, add:3, stosd:3, lea:3, pop:2. Branch census: {"calls_direct": 8, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x204d32 (FUN_00fe4d32), 0x16ace9 (FUN_00f4ace9), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16aad6 (FUN_00f4aad6). Direct callers (sample): 0x1f92b3 (unnamed). SSE/FPU mnemonics: maxss, movss. These are static observations from the retained linear decode of 0x1f92cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 65 instructions)
```asm
00fd92cb push 4
00fd92cd mov eax 0x11256bc
00fd92d2 call 0xe539f5
00fd92d7 mov esi ecx
00fd92d9 mov dword ptr [ebp - 0x10] esi
00fd92dc push dword ptr [ebp + 0xc]
00fd92df mov ebx dword ptr [ebp + 8]
00fd92e2 push ebx
00fd92e3 call 0xfe4d32
00fd92e8 and dword ptr [ebp - 4] 0
00fd92ec xor eax eax
00fd92ee mov ecx dword ptr [ebp - 0x10]
00fd92f1 mov edx 0x6e6721b9
00fd92f6 mov dword ptr [esi] 0x11b7ca0
00fd92fc add esi 0x730
00fd9302 mov edi esi
00fd9304 stosd dword ptr es:[edi] eax
00fd9305 stosd dword ptr es:[edi] eax
00fd9306 stosd dword ptr es:[edi] eax
00fd9307 mov eax dword ptr [ebx + 0x738]
00fd930d lea edi [ecx + 0x738]
00fd9313 mov dword ptr [edi] eax
00fd9315 lea eax [ecx + 0x724]
00fd931b push dword ptr [ebx + 0x724]
00fd9321 mov ecx dword ptr [ecx + 0xac]
00fd9327 push eax
00fd9328 push 0xe6dd3a98
00fd932d call 0xf4ace9
00fd9332 movss xmm0 dword ptr [ebx + 0x730]
00fd933a mov edx 0x6e6721b9
00fd933f pop ecx
00fd9340 pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
