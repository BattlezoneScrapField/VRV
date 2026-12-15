# AddressOrGUID (0x10278)

- Ticket: T-335
- RVA: `0x10278` / VA: `0xdf0278`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 24 instructions
- Body SHA256: `097e18b4234feed3bcdae80834161821394430fdba43ecb0c232d388120e76a4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x10278.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10278.txt`

<!-- procedure-contracts: 0x10278 -->

## Observed static contract
- Direct callees observed: 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572)
- Direct callers observed (11 total): 0x2a2e58 (unnamed), 0x2a2eb2 (unnamed), 0x2a2f89 (unnamed), 0x2a972e (unnamed), 0x2a9767 (unnamed), 0x2a9798 (unnamed), 0x2a97ec (unnamed), 0x2aa1bb (FUN_0108a17a)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:10, push:4, call:3, lea:3, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1072597, 0x1072501, 0x1072572

## Supported behavioral claims
This body a 24-instruction body over 61 retained bytes with 11 observed direct callers. Mnemonic profile: mov:10, push:4, call:3, lea:3, pop:3, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x292597 (FUN_01072597), 0x292501 (FUN_01072501), 0x292572 (FUN_01072572). Direct callers (sample): 0x2a2e58 (unnamed), 0x2a2eb2 (unnamed), 0x2a2f89 (unnamed), 0x2a972e (unnamed), 0x2a9767 (unnamed), 0x2a9798 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10278; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00df0278 push ebp
00df0279 mov ebp esp
00df027b push esi
00df027c push edi
00df027d mov edi ecx
00df027f call 0x1072597
00df0284 lea ecx [edi + 0x10]
00df0287 call 0x1072501
00df028c mov edx dword ptr [ebp + 8]
00df028f lea ecx [edi + 0x10]
00df0292 mov eax dword ptr [edx]
00df0294 mov dword ptr [edi] eax
00df0296 mov eax dword ptr [edx + 4]
00df0299 mov dword ptr [edi + 4] eax
00df029c mov ax word ptr [edx + 8]
00df02a0 mov word ptr [edi + 8] ax
00df02a4 lea eax [edx + 0x10]
00df02a7 push eax
00df02a8 call 0x1072572
00df02ad mov eax edi
00df02af pop edi
00df02b0 pop esi
00df02b1 pop ebp
00df02b2 ret 4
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
