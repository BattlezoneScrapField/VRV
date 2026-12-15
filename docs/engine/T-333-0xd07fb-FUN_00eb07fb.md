# FUN_00eb07fb (0xd07fb)

- Ticket: T-333
- RVA: `0xd07fb` / VA: `0xeb07fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 39 instructions
- Body SHA256: `8412e7ee66578b6d36bb8f48bce255ccd81ead2691cda7e31c4ac244c0994305`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0xd07fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd07fb.txt`

<!-- procedure-contracts: 0xd07fb -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xd06b1 (FUN_00eb06b1), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0xfead (FUN_00defea7)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:17, push:6, call:3, je:2, pop:2, xor:1, lea:1, cmp:1, test:1, movzx:1, and:1, btr:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e8ab, 0x123c034, 0x118c6e0, 0xeb0868, 0xf36c88, 0xeb0861, 0xeb06b1, 0xec6af8

## Supported behavioral claims
This body a 39-instruction body over 147 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, push:6, call:3, je:2, pop:2, xor:1, lea:1, cmp:1. Branch census: {"calls_direct": 3, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xd06b1 (FUN_00eb06b1), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0xfead (FUN_00defea7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd07fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00eb07fb push ebp
00eb07fc mov ebp esp
00eb07fe push -1
00eb0800 push 0x111e8ab
00eb0805 mov eax dword ptr fs:[0]
00eb080b push eax
00eb080c push esi
00eb080d mov eax dword ptr [0x123c034]
00eb0812 xor eax ebp
00eb0814 push eax
00eb0815 lea eax [ebp - 0xc]
00eb0818 mov dword ptr fs:[0] eax
00eb081e mov esi ecx
00eb0820 cmp byte ptr [esi + 0x158] 0
00eb0827 mov dword ptr [esi] 0x118c6e0
00eb082d je 0xeb0868
00eb082f mov ecx dword ptr [esi + 0x124]
00eb0835 call 0xf36c88
00eb083a mov dword ptr [esi + 0xb4] eax
00eb0840 test eax eax
00eb0842 je 0xeb0861
00eb0844 mov ecx dword ptr [esi + 0x14]
00eb0847 movzx edx word ptr [eax + 0x4a6]
00eb084e mov ecx dword ptr [ecx + 0x2e8]
00eb0854 and ecx 0xf
00eb0857 btr edx ecx
00eb085a mov word ptr [eax + 0x4a6] dx
00eb0861 mov byte ptr [esi + 0x158] 0
00eb0868 mov ecx esi
00eb086a call 0xeb06b1
00eb086f mov ecx esi
00eb0871 mov dword ptr [esi + 0x11c] 0x13
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
