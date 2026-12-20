# TeamplayAllies (0xd8752)

- Ticket: T-605
- RVA: `0xd8752` / VA: `0xeb8752`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 120 bytes, decoded 120 bytes, 48 instructions
- Body SHA256: `01a39a0727124f2eb99c6b8dc736eee3234c176f19e93e68dd62cdde1b3341eb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd8752.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8752.txt`

<!-- procedure-contracts: 0xd8752 -->

## Observed static contract
- Direct callees observed: 0x155377 (FUN_00f35377)
- Direct callers observed (1 total): 0x11925e (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, cmp:6, push:5, xor:4, inc:3, pop:3, ja:2, test:2, jle:2, jg:1, jmp:1, shl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xeb87b4, 0xeb877b, 0xeb877d, 0xeb8796, 0xeb8794, 0xeb8783, 0xeb876d, 0xeb875d

## Supported behavioral claims
A 48-instruction body over 120 retained bytes with 1 observed direct caller. Mnemonic profile: mov:10, cmp:6, push:5, xor:4, inc:3, pop:3, ja:2, test:2, jle:2, jg:1, jmp:1, shl:1. Branch census: {"calls_direct": 1, "jumps_conditional": 8, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x155377 (FUN_00f35377). Direct callers (sample): 0x11925e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8752; no runtime behavior is claimed.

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
00eb8752 push ebp
00eb8753 mov ebp esp
00eb8755 push ecx
00eb8756 push ebx
00eb8757 push esi
00eb8758 xor bl bl
00eb875a xor edx edx
00eb875c push edi
00eb875d mov ecx dword ptr [edx + 0x117a060]
00eb8763 mov esi ecx
00eb8765 cmp ecx dword ptr [edx + 0x117a050]
00eb876b jg 0xeb87b4
00eb876d cmp esi 0xf
00eb8770 ja 0xeb877b
00eb8772 mov eax dword ptr [esi*4 + 0x126d940]
00eb8779 jmp 0xeb877d
00eb877b xor eax eax
00eb877d mov edi dword ptr [eax + 0x14]
00eb8780 mov dword ptr [ebp - 4] eax
00eb8783 xor eax eax
00eb8785 inc eax
00eb8786 shl eax cl
00eb8788 test edi eax
00eb878a jne 0xeb8796
00eb878c cmp ecx 0xf
00eb878f ja 0xeb8794
00eb8791 bts edi ecx
00eb8794 mov bl 1
00eb8796 inc ecx
00eb8797 cmp ecx dword ptr [edx + 0x117a050]
00eb879d jle 0xeb8783
00eb879f mov eax dword ptr [ebp - 4]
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
