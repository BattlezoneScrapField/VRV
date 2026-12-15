# FUN_00edd74d (0xfd74d)

- Ticket: T-305
- RVA: `0xfd74d` / VA: `0xedd74d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 149 bytes, decoded 149 bytes, 48 instructions
- Body SHA256: `f4613377ab6508f1f349ff7c8712f93409d25aaf9a694295bfa331db5e0a471a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfd74d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd74d.txt`

<!-- procedure-contracts: 0xfd74d -->

## Observed static contract
- Direct callees observed: 0xfd4be (FUN_00edd4be), 0xfccfb (FUN_00edccfb), 0xfd6ae (FUN_00edd6ae), 0xfd6ae (FUN_00edd6ae), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0xfc1ea (FUN_00edc0d4), 0x1208f1 (unnamed), 0x120961 (unnamed)
- Branch census: `{"calls_direct": 5, "calls_indirect": 4, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: push:10, call:9, mov:8, xor:3, jmp:3, je:3, lea:3, test:2, cmp:2, sub:1, jne:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0x11334ac, 0xedd7c0, 0xedd4be, 0xedd7c8, 0xedccfb, 0xedd79f, 0xedd7b4

## Supported behavioral claims
This body a 48-instruction body over 149 retained bytes with 3 observed direct callers. Mnemonic profile: push:10, call:9, mov:8, xor:3, jmp:3, je:3, lea:3, test:2. Branch census: {"calls_direct": 5, "calls_indirect": 4, "jumps_conditional": 4, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xfd4be (FUN_00edd4be), 0xfccfb (FUN_00edccfb), 0xfd6ae (FUN_00edd6ae), 0xfd6ae (FUN_00edd6ae), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc1ea (FUN_00edc0d4), 0x1208f1 (unnamed), 0x120961 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd74d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00edd74d push ebp
00edd74e mov ebp esp
00edd750 sub esp 0x24
00edd753 mov eax dword ptr [0x123c034]
00edd758 xor eax ebp
00edd75a mov dword ptr [ebp - 4] eax
00edd75d push ebx
00edd75e push dword ptr [0x13dc264]
00edd764 call dword ptr [0x11334ac]
00edd76a mov byte ptr [0x126b32d] 1
00edd771 xor ebx ebx
00edd773 jmp 0xedd7c0
00edd775 call 0xedd4be
00edd77a test eax eax
00edd77c je 0xedd7c8
00edd77e call 0xedccfb
00edd783 jmp 0xedd79f
00edd785 cmp dword ptr [ebp - 0x1c] 0x12
00edd789 je 0xedd7b4
00edd78b lea eax [ebp - 0x20]
00edd78e push eax
00edd78f call dword ptr [0x11334a4]
00edd795 lea eax [ebp - 0x20]
00edd798 push eax
00edd799 call dword ptr [0x11334a0]
00edd79f push 1
00edd7a1 push ebx
00edd7a2 push ebx
00edd7a3 push ebx
00edd7a4 lea eax [ebp - 0x20]
00edd7a7 push eax
00edd7a8 call dword ptr [0x11334a8]
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
