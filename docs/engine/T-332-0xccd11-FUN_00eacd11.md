# FUN_00eacd11 (0xccd11)

- Ticket: T-332
- RVA: `0xccd11` / VA: `0xeacd11`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 159 bytes, decoded 159 bytes, 47 instructions
- Body SHA256: `a0f07197252d40757f8350e1c3447c0512be51433dbec258a18f07273235d247`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xccd11.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xccd11.txt`

<!-- procedure-contracts: 0xccd11 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0xa4fe7 (FUN_00e84fe7), 0x739be (__EH_epilog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xccad8 (FUN_00eacad8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:18, push:7, call:6, test:3, je:3, cmp:2, xor:2, jge:1, and:1, jne:1, ret:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e5a6, 0xe539f5, 0xeacd57, 0xeacd57, 0xe84fe7, 0xeacd64, 0xeacd57, 0xe539be

## Supported behavioral claims
This body a 47-instruction body over 159 retained bytes with 0 observed direct callers. Mnemonic profile: mov:18, push:7, call:6, test:3, je:3, cmp:2, xor:2, jge:1. Branch census: {"calls_direct": 6, "jumps_conditional": 5, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0xa4fe7 (FUN_00e84fe7), 0x739be (__EH_epilog3), 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xccad8 (FUN_00eacad8). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xccd11; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 47 instructions)
```asm
00eacd11 push 4
00eacd13 mov eax 0x111e5a6
00eacd18 call 0xe539f5
00eacd1d mov esi ecx
00eacd1f mov ecx dword ptr [esi + 0x14]
00eacd22 mov edx dword ptr [ecx + 0x49c]
00eacd28 test edx edx
00eacd2a je 0xeacd57
00eacd2c mov eax dword ptr [edx]
00eacd2e cmp eax dword ptr [edx + 4]
00eacd31 jge 0xeacd57
00eacd33 mov edi dword ptr [ecx + 0x2e8]
00eacd39 xor edx edx
00eacd3b and edi 0xf
00eacd3e call 0xe84fe7
00eacd43 mov ebx eax
00eacd45 test ebx ebx
00eacd47 jne 0xeacd64
00eacd49 cmp byte ptr [edi + 0x126ab60] al
00eacd4f je 0xeacd57
00eacd51 mov byte ptr [edi + 0x126ab60] al
00eacd57 mov dword ptr [esi + 0x34] 6
00eacd5e call 0xe539be
00eacd63 ret
00eacd64 mov byte ptr [edi + 0x126ab60] 1
00eacd6b mov ecx 0x14ae858
00eacd70 mov eax dword ptr [ebx + 0x2e0]
00eacd76 push 0x180
00eacd7b mov dword ptr [esi + 0x2c] eax
00eacd7e call 0x110c613
00eacd83 mov edi eax
00eacd85 mov dword ptr [ebp - 0x10] edi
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
