# FUN_00fbc3e8 (0x1dc3e8)

- Ticket: T-337
- RVA: `0x1dc3e8` / VA: `0xfbc3e8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 218 bytes, decoded 218 bytes, 79 instructions
- Body SHA256: `e333e833f1022ba61cffe6d6cf565765b0b77bcd32c1083aa7613ce087991d53`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1dc3e8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dc3e8.txt`

<!-- procedure-contracts: 0x1dc3e8 -->

## Observed static contract
- Direct callees observed: 0x1dc968 (FUN_00fbc968), 0x1dc968 (FUN_00fbc968), 0x2229d7 (FUN_010029d7)
- Direct callers observed (1 total): 0x11bcb9 (FUN_00efbcae)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:28, push:11, cmp:10, jne:3, inc:3, call:3, pop:3, xor:2, add:2, je:2, jl:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 15
- Image immediates referenced: 0xfbc4a7, 0x123da00, 0xfbc486, 0xfbc486, 0x123d6dc, 0xfbc47c, 0xfbc968, 0xfbc464

## Supported behavioral claims
This body a 79-instruction body over 218 retained bytes with 1 observed direct callers. Mnemonic profile: mov:28, push:11, cmp:10, jne:3, inc:3, call:3, pop:3, xor:2. Branch census: {"calls_direct": 3, "jumps_conditional": 10, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x1dc968 (FUN_00fbc968), 0x1dc968 (FUN_00fbc968), 0x2229d7 (FUN_010029d7). Direct callers (sample): 0x11bcb9 (FUN_00efbcae). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dc3e8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 79 instructions)
```asm
00fbc3e8 push ebp
00fbc3e9 mov ebp esp
00fbc3eb sub esp 0x14
00fbc3ee mov dword ptr [ebp - 4] ecx
00fbc3f1 mov ecx dword ptr [0x12a8e18]
00fbc3f7 push ebx
00fbc3f8 push esi
00fbc3f9 xor ebx ebx
00fbc3fb mov esi 0x7fffffff
00fbc400 mov edx dword ptr [ecx + 0x68]
00fbc403 mov dword ptr [ebp - 0x10] esi
00fbc406 mov dword ptr [ebp - 0xc] edx
00fbc409 cmp dword ptr [0x129aa58] ebx
00fbc40f jle 0xfbc4a7
00fbc415 mov ecx dword ptr [0x129aa54]
00fbc41b add ecx 0xc
00fbc41e mov dword ptr [ebp - 0x14] ecx
00fbc421 push edi
00fbc422 cmp ebx dword ptr [0x123da00]
00fbc428 je 0xfbc486
00fbc42a cmp dword ptr [ecx] 5
00fbc42d jne 0xfbc486
00fbc42f mov edi dword ptr [0x123d6dc]
00fbc435 mov eax edi
00fbc437 inc edi
00fbc438 mov dword ptr [ebp - 8] eax
00fbc43b cmp edi edx
00fbc43d jge 0xfbc47c
00fbc43f mov esi dword ptr [ebp - 0xc]
00fbc442 mov ecx dword ptr [ebp - 4]
00fbc445 push 1
00fbc447 push edi
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
