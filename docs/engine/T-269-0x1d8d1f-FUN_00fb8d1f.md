# FUN_00fb8d1f (0x1d8d1f)

- Ticket: T-269
- RVA: `0x1d8d1f` / VA: `0xfb8d1f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 314 bytes, decoded 314 bytes, 96 instructions
- Body SHA256: `83a26e2f24a29140e43df1c2d078f0422ddf1a37a30678fdbee37c14d4c82440`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1d8d1f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8d1f.txt`

<!-- procedure-contracts: 0x1d8d1f -->

## Observed static contract
- Direct callees observed: 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0x1e0236 (FUN_00fc0236), 0x1e06f4 (FUN_00fc06f4), 0x1e07bc (FUN_00fc07bc), 0x1bc504 (FUN_00f9c504), 0x1bc5ae (FUN_00f9c5ae)
- Direct callers observed (2 total): 0x1ed2db (FUN_00fcc91e), 0x1ed53b (FUN_00fcd2f9)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 8, "returns": 1}`
- Mnemonic profile: mov:34, push:14, add:12, call:7, cmp:7, je:3, pop:3, test:2, jl:2, sub:1, xor:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 19
- Image immediates referenced: 0xfb6d91, 0xfb8d51, 0xfb8d51, 0x11b27a8, 0xdeda9c, 0xfb8e1e, 0xfb8df9, 0xfc0236

## Supported behavioral claims
This body a 96-instruction body over 314 retained bytes with 2 observed direct callers. Mnemonic profile: mov:34, push:14, add:12, call:7, cmp:7, je:3, pop:3, test:2. Branch census: {"calls_direct": 7, "jumps_conditional": 8, "returns": 1}. Resolved callees (sample): 0x1d6d91 (FUN_00fb6d91), 0xda9c (FUN_00deda9c), 0x1e0236 (FUN_00fc0236), 0x1e06f4 (FUN_00fc06f4), 0x1e07bc (FUN_00fc07bc), 0x1bc504 (FUN_00f9c504). Direct callers (sample): 0x1ed2db (FUN_00fcc91e), 0x1ed53b (FUN_00fcd2f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8d1f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 96 instructions)
```asm
00fb8d1f push ebp
00fb8d20 mov ebp esp
00fb8d22 sub esp 0x10
00fb8d25 push ebx
00fb8d26 push esi
00fb8d27 mov esi ecx
00fb8d29 push edi
00fb8d2a mov dword ptr [ebp - 4] esi
00fb8d2d call 0xfb6d91
00fb8d32 cmp byte ptr [0x129aa2b] 0
00fb8d39 mov ebx dword ptr [ebp + 8]
00fb8d3c je 0xfb8d51
00fb8d3e test eax eax
00fb8d40 je 0xfb8d51
00fb8d42 push ebx
00fb8d43 push 0x11b27a8
00fb8d48 push eax
00fb8d49 call 0xdeda9c
00fb8d4e add esp 0xc
00fb8d51 xor edi edi
00fb8d53 mov eax ebx
00fb8d55 mov ecx edi
00fb8d57 and eax 0x1ff
00fb8d5c mov dword ptr [ebp - 0x10] eax
00fb8d5f mov dword ptr [ebp - 8] ecx
00fb8d62 cmp dword ptr [0x129aa58] ecx
00fb8d68 jle 0xfb8e1e
00fb8d6e mov esi edi
00fb8d70 mov dword ptr [ebp - 0xc] edi
00fb8d73 mov dword ptr [ebp + 8] esi
00fb8d76 mov edx edi
00fb8d78 mov eax dword ptr [0x129aa54]
```

## Acceptance
The per-RVA result in [acceptance-t269.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t269.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-269` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
