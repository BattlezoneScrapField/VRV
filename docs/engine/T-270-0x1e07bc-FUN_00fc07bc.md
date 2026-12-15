# FUN_00fc07bc (0x1e07bc)

- Ticket: T-270
- RVA: `0x1e07bc` / VA: `0xfc07bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 125 bytes, decoded 125 bytes, 39 instructions
- Body SHA256: `9fed93b0fddf0bb6d458631db6db69def1314467662dbce686089cf759e2047e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-270-0x1e07bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e07bc.txt`

<!-- procedure-contracts: 0x1e07bc -->

## Observed static contract
- Direct callees observed: 0x1e057e (FUN_00fc057e), 0xe692 (FUN_00dee692), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x72e4c (__security_check_cookie)
- Direct callers observed (6 total): 0x1d8deb (FUN_00fb8d1f), 0x1d955f (FUN_00fb93d7), 0x1d9589 (FUN_00fb93d7), 0x1d9ddc (FUN_00fb9cb5), 0x1da8f1 (FUN_00fba6b8), 0x1db92f (FUN_00fbb579)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:5, pop:4, lea:3, xor:2, je:2, cmp:2, sub:1, test:1, jmp:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x123c034, 0xfc057e, 0xfc07e0, 0xfc082b, 0x11b2e34, 0xdee692, 0xf9f1e2, 0xfc082b

## Supported behavioral claims
This body a 39-instruction body over 125 retained bytes with 6 observed direct callers. Mnemonic profile: mov:8, push:5, call:5, pop:4, lea:3, xor:2, je:2, cmp:2. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1e057e (FUN_00fc057e), 0xe692 (FUN_00dee692), 0x1bf1e2 (FUN_00f9f1e2), 0x1bcc5f (FUN_00f9cc5f), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x1d8deb (FUN_00fb8d1f), 0x1d955f (FUN_00fb93d7), 0x1d9589 (FUN_00fb93d7), 0x1d9ddc (FUN_00fb9cb5), 0x1da8f1 (FUN_00fba6b8), 0x1db92f (FUN_00fbb579). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e07bc; no runtime behavior is claimed.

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
00fc07bc push ebp
00fc07bd mov ebp esp
00fc07bf sub esp 0x10c
00fc07c5 mov eax dword ptr [0x123c034]
00fc07ca xor eax ebp
00fc07cc mov dword ptr [ebp - 8] eax
00fc07cf call 0xfc057e
00fc07d4 test al al
00fc07d6 je 0xfc07e0
00fc07d8 mov al byte ptr [ebp + 8]
00fc07db mov byte ptr [ecx + 0x18] al
00fc07de jmp 0xfc082b
00fc07e0 push dword ptr [ecx + 0xc]
00fc07e3 lea eax [ebp - 0x10c]
00fc07e9 push 0x11b2e34
00fc07ee push eax
00fc07ef call 0xdee692
00fc07f4 pop ecx
00fc07f5 pop ecx
00fc07f6 mov eax esp
00fc07f8 lea ecx [ebp - 0x10c]
00fc07fe and dword ptr [eax] 0
00fc0801 call 0xf9f1e2
00fc0806 cmp byte ptr [0x129aa0e] 0
00fc080d pop ecx
00fc080e je 0xfc082b
00fc0810 cmp dword ptr [0x123da00] 0
00fc0817 jl 0xfc082b
00fc0819 lea eax [ebp - 0x10c]
00fc081f or dl 0xff
00fc0822 push eax
00fc0823 mov cl 0xfa
```

## Acceptance
The per-RVA result in [acceptance-t270.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t270.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-270` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
