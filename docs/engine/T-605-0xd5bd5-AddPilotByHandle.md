# AddPilotByHandle (0xd5bd5)

- Ticket: T-605
- RVA: `0xd5bd5` / VA: `0xeb5bd5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 27 instructions
- Body SHA256: `e8e9123f00fac4648fee11368396865a003bebef916b39c456d8c25b353af795`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5bd5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5bd5.txt`

<!-- procedure-contracts: 0xd5bd5 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xa6773 (FUN_00e86773)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, pop:4, call:3, push:2, test:2, je:2, jne:2, cmp:2, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5c1d, 0xeb5c0b, 0xeb5c0b, 0xe86773, 0xeb5c1d, 0xe80621

## Supported behavioral claims
A 27-instruction body over 75 retained bytes with 0 observed direct callers. Mnemonic profile: mov:8, pop:4, call:3, push:2, test:2, je:2, jne:2, cmp:2, jmp:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xa6773 (FUN_00e86773). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5bd5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00eb5bd5 push ebp
00eb5bd6 mov ebp esp
00eb5bd8 mov ecx dword ptr [ebp + 8]
00eb5bdb push esi
00eb5bdc call 0xf36c88
00eb5be1 mov esi eax
00eb5be3 test esi esi
00eb5be5 je 0xeb5c1d
00eb5be7 mov edx dword ptr [esi]
00eb5be9 mov ecx esi
00eb5beb call dword ptr [edx + 0x18c]
00eb5bf1 test eax eax
00eb5bf3 jne 0xeb5c0b
00eb5bf5 mov eax dword ptr [esi + 0x478]
00eb5bfb cmp byte ptr [eax + 0x16d6] 0
00eb5c02 je 0xeb5c0b
00eb5c04 mov ecx esi
00eb5c06 call 0xe86773
00eb5c0b cmp dword ptr [esi + 0x47c] 0
00eb5c12 jne 0xeb5c1d
00eb5c14 mov ecx esi
00eb5c16 pop esi
00eb5c17 pop ebp
00eb5c18 jmp 0xe80621
00eb5c1d pop esi
00eb5c1e pop ebp
00eb5c1f ret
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
