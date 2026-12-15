# `eh_vector_constructor_iterator' (0x735f8)

- Ticket: T-375
- RVA: `0x735f8` / VA: `0xe535f8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 30 instructions
- Body SHA256: `e715f1b38cf5801a673b519ca986eda77c72d692d31fde11f34c7f8b3930e045`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-375-0x735f8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x735f8.txt`

<!-- procedure-contracts: 0x735f8 -->

## Observed static contract
- Direct callees observed: 0x74370 (__SEH_prolog4), 0x73658 (FUN_00e53658)
- Direct callers observed (101 total): 0x1075 (unnamed), 0x13e5 (unnamed), 0x1b8c (unnamed), 0x2f1f (unnamed), 0x36b6 (unnamed), 0x36da (unnamed), 0x36fe (unnamed), 0x379d (unnamed)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, call:4, pop:4, push:2, xor:1, cmp:1, je:1, add:1, inc:1, jmp:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 13
- Image immediates referenced: 0x12150c0, 0xe54370, 0xe5362f, 0x1133d74, 0xe5360f, 0xe53658

## Instruction-level reading
`__SEH_prolog4` establishes an exception frame, then a loop bounded by
`[ebp+0x10]` calls through the absolute slot `[0x1133d74]` and through
`[ebp+0x14]`, accumulating `[ebp+0xc]` into `[ebp+8]`. The loop-exit path
stores the byte 1 at `[ebp-0x19]`, stores `0xfffffffe` at `[ebp-4]`, calls
`0xe53658`, restores `fs:[0]` and returns `ret 0x14`. `al` holds the last
addition result. The inventory name `eh_vector_constructor_iterator` fits the
observed loop and cleanup shape, but the represented vector type and the two
helper identities are not established. The immediate `0x12150c0` is a push
argument, not a decoded string or table.

## Supported behavioral claims
This body a 30-instruction body over 90 retained bytes with 101 observed direct callers. Mnemonic profile: mov:12, call:4, pop:4, push:2, xor:1, cmp:1, je:1, add:1, inc:1, jmp:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x74370 (__SEH_prolog4), 0x73658 (FUN_00e53658). Direct callers (sample): 0x1075 (unnamed), 0x13e5 (unnamed), 0x1b8c (unnamed), 0x2f1f (unnamed), 0x36b6 (unnamed), 0x36da (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x735f8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00e535f8 push 0x10
00e535fa push 0x12150c0
00e535ff call 0xe54370
00e53604 xor ebx ebx
00e53606 mov dword ptr [ebp - 0x20] ebx
00e53609 mov byte ptr [ebp - 0x19] bl
00e5360c mov dword ptr [ebp - 4] ebx
00e5360f cmp ebx dword ptr [ebp + 0x10]
00e53612 je 0xe5362f
00e53614 mov ecx dword ptr [ebp + 0x14]
00e53617 call dword ptr [0x1133d74]
00e5361d mov ecx dword ptr [ebp + 8]
00e53620 call dword ptr [ebp + 0x14]
00e53623 mov eax dword ptr [ebp + 0xc]
00e53626 add dword ptr [ebp + 8] eax
00e53629 inc ebx
00e5362a mov dword ptr [ebp - 0x20] ebx
00e5362d jmp 0xe5360f
00e5362f mov al 1
00e53631 mov byte ptr [ebp - 0x19] al
00e53634 mov dword ptr [ebp - 4] 0xfffffffe
00e5363b call 0xe53658
00e53640 mov ecx dword ptr [ebp - 0x10]
00e53643 mov dword ptr fs:[0] ecx
00e5364a pop ecx
00e5364b pop edi
00e5364c pop esi
00e5364d pop ebx
00e5364e leave
00e5364f ret 0x14
```

## Acceptance
The per-RVA result in [acceptance-t375.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t375.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-375` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
