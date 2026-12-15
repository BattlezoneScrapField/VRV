# FUN_00fa19ab (0x1c19ab)

- Ticket: T-336
- RVA: `0x1c19ab` / VA: `0xfa19ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 43 instructions
- Body SHA256: `ee38aaffd0164cd0f2c5ceaf45467af6e03a0cca3e04281da35577a1da8fe35e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1c19ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c19ab.txt`

<!-- procedure-contracts: 0x1c19ab -->

## Observed static contract
- Direct callees observed: 0x121d8 (FUN_00df21d8), 0x16338 (FUN_00df6338)
- Direct callers observed (3 total): 0x1c0ed9 (unnamed), 0x1c0f88 (unnamed), 0x1c1148 (unnamed)
- Branch census: `{"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:13, mov:9, pop:7, call:5, cmp:3, jne:2, and:1, jb:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfa19c3, 0x11338f4, 0xfa19e2, 0x11adeb4, 0x11adeb4, 0xfa19f6, 0xfa19fd, 0x11a8e64

## Supported behavioral claims
This body a 43-instruction body over 100 retained bytes with 3 observed direct callers. Mnemonic profile: push:13, mov:9, pop:7, call:5, cmp:3, jne:2, and:1, jb:1. Branch census: {"calls_direct": 2, "calls_indirect": 3, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x121d8 (FUN_00df21d8), 0x16338 (FUN_00df6338). Direct callers (sample): 0x1c0ed9 (unnamed), 0x1c0f88 (unnamed), 0x1c1148 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c19ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00fa19ab push ebp
00fa19ac mov ebp esp
00fa19ae push ebx
00fa19af push esi
00fa19b0 mov esi ecx
00fa19b2 mov ebx edx
00fa19b4 push edi
00fa19b5 mov eax esi
00fa19b7 and dword ptr [esi + 0x10] 0
00fa19bb cmp dword ptr [esi + 0x14] 0x10
00fa19bf jb 0xfa19c3
00fa19c1 mov eax dword ptr [esi]
00fa19c3 cmp dword ptr [ebp + 8] 2
00fa19c7 mov edi dword ptr [0x11338f4]
00fa19cd mov byte ptr [eax] 0
00fa19d0 jne 0xfa19e2
00fa19d2 push 0x11adeb4
00fa19d7 call edi
00fa19d9 pop ecx
00fa19da push eax
00fa19db push 0x11adeb4
00fa19e0 jmp 0xfa19f6
00fa19e2 cmp dword ptr [ebp + 8] 1
00fa19e6 jne 0xfa19fd
00fa19e8 push 0x11a8e64
00fa19ed call edi
00fa19ef pop ecx
00fa19f0 push eax
00fa19f1 push 0x11a8e64
00fa19f6 mov ecx esi
00fa19f8 call 0xdf21d8
00fa19fd push ebx
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
