# FUN_00ecaedb (0xeaedb)

- Ticket: T-332
- RVA: `0xeaedb` / VA: `0xecaedb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 53 bytes, decoded 53 bytes, 23 instructions
- Body SHA256: `e5dbab41e697dcd414036d277c67f706558f5c36599bfb8834d79c4021f13bef`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xeaedb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeaedb.txt`

<!-- procedure-contracts: 0xeaedb -->

## Observed static contract
- Direct callees observed: 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeaec7 (FUN_00ecaec7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x110c613, 0xecaf0b, 0xe5458d, 0xecaec7, 0xecaf0d

## Supported behavioral claims
This body a 23-instruction body over 53 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, mov:5, call:3, test:1, je:1, add:1, jmp:1, xor:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32c613 (FUN_0110c613), 0x7458d (memset), 0xeaec7 (FUN_00ecaec7). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeaedb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00ecaedb push ebp
00ecaedc mov ebp esp
00ecaede push ecx
00ecaedf push esi
00ecaee0 push 0x7c
00ecaee2 mov ecx 0x14b42f8
00ecaee7 call 0x110c613
00ecaeec mov esi eax
00ecaeee mov dword ptr [ebp - 4] esi
00ecaef1 test esi esi
00ecaef3 je 0xecaf0b
00ecaef5 push 0x7c
00ecaef7 push 0
00ecaef9 push esi
00ecaefa call 0xe5458d
00ecaeff add esp 0xc
00ecaf02 mov ecx esi
00ecaf04 call 0xecaec7
00ecaf09 jmp 0xecaf0d
00ecaf0b xor eax eax
00ecaf0d pop esi
00ecaf0e leave
00ecaf0f ret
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
