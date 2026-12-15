# FUN_00fbc22b (0x1dc22b)

- Ticket: T-269
- RVA: `0x1dc22b` / VA: `0xfbc22b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 445 bytes, decoded 445 bytes, 149 instructions
- Body SHA256: `789fe502b6525c62286f2aec3c06c10dd5e39c7d88b9aaa59e8817215736be58`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-269-0x1dc22b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc22b.txt`

<!-- procedure-contracts: 0x1dc22b -->

## Observed static contract
- Direct callees observed: 0x1ead2a (FUN_00fcad2a), 0x1dd416 (FUN_00fbd416), 0x1dd416 (FUN_00fbd416), 0x1e0839 (FUN_00fc0839), 0x1e0236 (FUN_00fc0236), 0x1d6d91 (FUN_00fb6d91), 0x1dd3ea (FUN_00fbd3ea), 0x1dd416 (FUN_00fbd416)
- Direct callers observed (1 total): 0x1d454a (FUN_00fb451e)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 18, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:51, push:18, cmp:16, call:9, add:8, test:6, jl:5, cmovg:4, jne:4, inc:4, jle:3, lea:3
- SSE/FPU mnemonics: none
- Stack memory operands: 35
- Image immediates referenced: 0x123d734, 0xfbc267, 0xfbc267, 0xfbc267, 0xfcad2a, 0xfbc27a, 0xfbc37c, 0xfbc2ab

## Supported behavioral claims
This body a 149-instruction body over 445 retained bytes with 1 observed direct callers. Mnemonic profile: mov:51, push:18, cmp:16, call:9, add:8, test:6, jl:5, cmovg:4. Branch census: {"calls_direct": 9, "jumps_conditional": 18, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1ead2a (FUN_00fcad2a), 0x1dd416 (FUN_00fbd416), 0x1dd416 (FUN_00fbd416), 0x1e0839 (FUN_00fc0839), 0x1e0236 (FUN_00fc0236), 0x1d6d91 (FUN_00fb6d91). Direct callers (sample): 0x1d454a (FUN_00fb451e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc22b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 149 instructions)
```asm
00fbc22b push ebp
00fbc22c mov ebp esp
00fbc22e sub esp 0x2c
00fbc231 cmp dword ptr [0x123d734] 1
00fbc238 mov eax dword ptr [0x12a8e18]
00fbc23d push ebx
00fbc23e push esi
00fbc23f push edi
00fbc240 mov esi dword ptr [eax + 0x60]
00fbc243 mov dword ptr [ebp - 0x14] ecx
00fbc246 jle 0xfbc267
00fbc248 cmp esi dword ptr [eax + 0x64]
00fbc24b cmovg esi dword ptr [eax + 0x64]
00fbc24f mov eax dword ptr [eax + 0x70]
00fbc252 lea ecx [eax + 0x32]
00fbc255 cmp ecx esi
00fbc257 jl 0xfbc267
00fbc259 cmp esi eax
00fbc25b cmovg esi eax
00fbc25e cmp ecx esi
00fbc260 jl 0xfbc267
00fbc262 cmp esi eax
00fbc264 cmovg esi eax
00fbc267 call 0xfcad2a
00fbc26c mov edi eax
00fbc26e mov dword ptr [ebp - 0x28] edi
00fbc271 test edi edi
00fbc273 js 0xfbc27a
00fbc275 cmp esi edi
00fbc277 cmovg esi edi
00fbc27a xor ebx ebx
00fbc27c sub esi 0xa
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
