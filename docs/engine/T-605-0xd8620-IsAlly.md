# IsAlly (0xd8620)

- Ticket: T-605
- RVA: `0xd8620` / VA: `0xeb8620`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 22 instructions
- Body SHA256: `b2c076a41644dd2809e8f58dd330623ec841730f756b46a3dad285ea2e74c400`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8620.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8620.txt`

<!-- procedure-contracts: 0xd8620 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0xca1e (FUN_00deca1e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, call:3, test:2, je:2, pop:2, and:1, jmp:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf36c88, 0xf36c88, 0xeb8651, 0xeb8651, 0xdeca1e, 0xeb8653

## Supported behavioral claims
A 22-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:3, call:3, test:2, je:2, pop:2, and:1, jmp:1, xor:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x156c88 (FUN_00f36c88), 0xca1e (FUN_00deca1e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8620; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00eb8620 push ebp
00eb8621 mov ebp esp
00eb8623 mov ecx dword ptr [ebp + 8]
00eb8626 push esi
00eb8627 call 0xf36c88
00eb862c mov ecx dword ptr [ebp + 0xc]
00eb862f mov esi eax
00eb8631 call 0xf36c88
00eb8636 test esi esi
00eb8638 je 0xeb8651
00eb863a test eax eax
00eb863c je 0xeb8651
00eb863e mov ecx dword ptr [esi + 0x2e8]
00eb8644 and ecx 0xf
00eb8647 push ecx
00eb8648 mov ecx eax
00eb864a call 0xdeca1e
00eb864f jmp 0xeb8653
00eb8651 xor al al
00eb8653 pop esi
00eb8654 pop ebp
00eb8655 ret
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
