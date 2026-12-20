# FUN_00fc9e6a (0x1e9e6a)

- Ticket: T-607
- RVA: `0x1e9e6a` / VA: `0xfc9e6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1235 bytes, decoded 1235 bytes, 324 instructions
- Body SHA256: `a4cf37dde2da594ca49d4e719519063ad8509b13e8c7c0561bd5ba39f8eff45d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1e9e6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e9e6a.txt`

<!-- procedure-contracts: 0x1e9e6a -->

## Observed static contract
- Direct callees observed: 0x1dea5f (FUN_00fbea5f), 0x1dd4c6 (FUN_00fbd4c6), 0x10844 (FUN_00df0844), 0x1eb9e2 (FUN_00fcb9e2), 0x11c425 (FUN_00efc425), 0x1ea9fc (FUN_00fca9fc), 0x10844 (FUN_00df0844), 0x1eb9e2 (FUN_00fcb9e2)
- Direct callers observed (1 total): 0x1d448b (FUN_00fb4483)
- Branch census: `{"calls_direct": 25, "calls_indirect": 2, "jumps_conditional": 42, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:72, push:36, cmp:34, call:27, lea:18, pop:17, xor:14, jne:13, je:12, test:11, add:11, sub:9
- SSE/FPU mnemonics: none
- Stack memory operands: 29
- Image immediates referenced: 0x123c034, 0xfca32c, 0xfca32c, 0x123da00, 0xfca32c, 0xfbea5f, 0xfc9ebd, 0xfbd4c6

## Supported behavioral claims
A 324-instruction body over 1235 retained bytes with 1 observed direct caller. Mnemonic profile: mov:72, push:36, cmp:34, call:27, lea:18, pop:17, xor:14, jne:13, je:12, test:11, add:11, sub:9. Branch census: {"calls_direct": 25, "calls_indirect": 2, "jumps_conditional": 42, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0x1dea5f (FUN_00fbea5f), 0x1dd4c6 (FUN_00fbd4c6), 0x10844 (FUN_00df0844), 0x1eb9e2 (FUN_00fcb9e2), 0x11c425 (FUN_00efc425), 0x1ea9fc (FUN_00fca9fc). Direct callers (sample): 0x1d448b (FUN_00fb4483). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e9e6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 324 instructions)
```asm
00fc9e6a push ebp
00fc9e6b mov ebp esp
00fc9e6d sub esp 0x414
00fc9e73 mov eax dword ptr [0x123c034]
00fc9e78 xor eax ebp
00fc9e7a mov dword ptr [ebp - 4] eax
00fc9e7d cmp byte ptr [0x129aa0e] 0
00fc9e84 push ebx
00fc9e85 push esi
00fc9e86 push edi
00fc9e87 je 0xfca32c
00fc9e8d cmp byte ptr [0x129aa10] 0
00fc9e94 jne 0xfca32c
00fc9e9a cmp dword ptr [0x123da00] 0
00fc9ea1 jl 0xfca32c
00fc9ea7 call 0xfbea5f
00fc9eac test al al
00fc9eae je 0xfc9ebd
00fc9eb0 call 0xfbd4c6
00fc9eb5 test al al
00fc9eb7 je 0xfca328
00fc9ebd cmp byte ptr [0x129aa0d] 0
00fc9ec4 jne 0xfc9f95
00fc9eca cmp byte ptr [0x12a229a] 0
00fc9ed1 je 0xfc9f95
00fc9ed7 cmp dword ptr [0x12a219c] 3
00fc9ede jne 0xfc9f95
00fc9ee4 cmp byte ptr [0x12a2391] 0
00fc9eeb jne 0xfca32c
00fc9ef1 imul ecx dword ptr [0x123da00] 0xf70
00fc9efb mov eax dword ptr [0x129aa54]
00fc9f00 cmp byte ptr [ecx + eax + 0x45] 0
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
