# FUN_00fe6fdb (0x206fdb)

- Ticket: T-396
- RVA: `0x206fdb` / VA: `0xfe6fdb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 201 bytes, decoded 201 bytes, 80 instructions
- Body SHA256: `eb389f898bb1301cb45ef9a6ca9f8ebba4a05980e5067f241144cef6aff5efc0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-396-0x206fdb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x206fdb.txt`

<!-- procedure-contracts: 0x206fdb -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x207236 (FUN_00fe71ed)
- Branch census: `{"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:30, push:9, je:6, sub:5, call:5, jmp:5, xor:3, test:3, pop:3, lea:2, jne:2, add:2
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x123c034, 0x113329c, 0xfe7091, 0xfe704a, 0xfe7046, 0xfe7042, 0xfe703e, 0x11332bc

## Supported behavioral claims
This body a 80-instruction body over 201 retained bytes with 1 observed direct callers. Mnemonic profile: mov:30, push:9, je:6, sub:5, call:5, jmp:5, xor:3, test:3, pop:3, lea:2, jne:2, add:2. Branch census: {"calls_direct": 1, "calls_indirect": 4, "jumps_conditional": 8, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x207236 (FUN_00fe71ed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x206fdb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 80 instructions)
```asm
00fe6fdb push ebp
00fe6fdc mov ebp esp
00fe6fde sub esp 0x14
00fe6fe1 mov eax dword ptr [0x123c034]
00fe6fe6 xor eax ebp
00fe6fe8 mov dword ptr [ebp - 4] eax
00fe6feb push ebx
00fe6fec push esi
00fe6fed mov esi dword ptr [ebp + 8]
00fe6ff0 lea eax [ebp - 8]
00fe6ff3 push edi
00fe6ff4 mov edi ecx
00fe6ff6 mov ecx esi
00fe6ff8 push eax
00fe6ff9 call dword ptr [0x113329c]
00fe6fff mov edx eax
00fe7001 mov eax dword ptr [edx]
00fe7003 mov eax dword ptr [eax + 4]
00fe7006 test byte ptr [eax + edx + 0xc] 6
00fe700b jne 0xfe7091
00fe7011 mov ecx dword ptr [ebp - 8]
00fe7014 movsx eax cl
00fe7017 sub eax 0x42
00fe701a je 0xfe704a
00fe701c sub eax 5
00fe701f je 0xfe7046
00fe7021 dec eax
00fe7022 sub eax 1
00fe7025 je 0xfe7042
00fe7027 sub eax 0xa
00fe702a je 0xfe703e
00fe702c push ecx
```

## Acceptance
The per-RVA result in [acceptance-t396.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t396.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-396` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
