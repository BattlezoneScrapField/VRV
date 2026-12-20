# FUN_00fa9ebd (0x1c9ebd)

- Ticket: T-606
- RVA: `0x1c9ebd` / VA: `0xfa9ebd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 253 bytes, decoded 253 bytes, 75 instructions
- Body SHA256: `5ce016933beb42a9476500e54b2899a8579dd6d01bfe20ba2e86873fd58fe813`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c9ebd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c9ebd.txt`

<!-- procedure-contracts: 0x1c9ebd -->

## Observed static contract
- Direct callees observed: 0x1ca27e (FUN_00faa27e), 0x1c81a4 (FUN_00fa81a4), 0x21db72 (FUN_00ffdb72), 0x1df166 (FUN_00fbf166), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225)
- Direct callers observed (1 total): 0x1c7f43 (unnamed)
- Branch census: `{"calls_direct": 15, "jumps_conditional": 4, "jumps_direct": 5}`
- Mnemonic profile: mov:20, call:15, push:14, pop:10, jmp:5, cmp:4, jne:3, test:1, cmove:1, je:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfaa27e, 0xfa81a4, 0xfa9f07, 0xfa9ee3, 0xfb29ed, 0xfa9eff, 0x11b0588, 0x119758c

## Supported behavioral claims
A 75-instruction body over 253 retained bytes with 1 observed direct caller. Mnemonic profile: mov:20, call:15, push:14, pop:10, jmp:5, cmp:4, jne:3, test:1, cmove:1, je:1, xor:1. Branch census: {"calls_direct": 15, "jumps_conditional": 4, "jumps_direct": 5}. Resolved callees (sample): 0x1ca27e (FUN_00faa27e), 0x1c81a4 (FUN_00fa81a4), 0x21db72 (FUN_00ffdb72), 0x1df166 (FUN_00fbf166), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225). Direct callers (sample): 0x1c7f43 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c9ebd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 75 instructions)
```asm
00fa9ebd push ebx
00fa9ebe call 0xfaa27e
00fa9ec3 mov bl al
00fa9ec5 call 0xfa81a4
00fa9eca test bl bl
00fa9ecc jne 0xfa9f07
00fa9ece cmp dword ptr [0x129a9e4] 0
00fa9ed5 jne 0xfa9ee3
00fa9ed7 mov ecx dword ptr [0xb65cdf8]
00fa9edd pop ebx
00fa9ede jmp 0xfb29ed
00fa9ee3 cmp byte ptr [0xb673d30] 1
00fa9eea jne 0xfa9eff
00fa9eec mov edx 0x11b0588
00fa9ef1 mov ecx 0x119758c
00fa9ef6 call 0xffdb72
00fa9efb mov ecx eax
00fa9efd jmp 0xfa9edd
00fa9eff mov ecx dword ptr [0xb65cd98]
00fa9f05 jmp 0xfa9edd
00fa9f07 mov eax dword ptr [0x12a2ec0]
00fa9f0c mov ecx dword ptr [0x123d734]
00fa9f12 push 3
00fa9f14 pop edx
00fa9f15 cmp byte ptr [eax + 0xda] 0
00fa9f1c mov byte ptr [0x129a614] 1
00fa9f23 cmove ecx edx
00fa9f26 cmp byte ptr [0x129aa0d] 0
00fa9f2d mov dword ptr [0x123d734] ecx
00fa9f33 je 0xfa9f3e
00fa9f35 push 5
00fa9f37 mov eax 0x136a
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
