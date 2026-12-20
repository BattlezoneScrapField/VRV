# FUN_00fa36ea (0x1c36ea)

- Ticket: T-606
- RVA: `0x1c36ea` / VA: `0xfa36ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 145 bytes, decoded 145 bytes, 37 instructions
- Body SHA256: `d23ce63733ecffc6f0b75e26cf7c83bc0d8d2924314e69efccb8d3647abc0310`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x1c36ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c36ea.txt`

<!-- procedure-contracts: 0x1c36ea -->

## Observed static contract
- Direct callees observed: 0x1c4269 (FUN_00fa4269)
- Direct callers observed (1 total): 0x1c2f37 (FUN_00fa2cd0)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:14, push:4, cmp:4, je:2, jl:2, sub:1, test:1, jne:1, movzx:1, and:1, imul:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x123d9f4, 0xfa36ff, 0xfa3779, 0xfa371a, 0xfa3724, 0xfa3779, 0x123da00, 0x11ae590

## Supported behavioral claims
A 37-instruction body over 145 retained bytes with 1 observed direct caller. Mnemonic profile: mov:14, push:4, cmp:4, je:2, jl:2, sub:1, test:1, jne:1, movzx:1, and:1, imul:1, lea:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x1c4269 (FUN_00fa4269). Direct callers (sample): 0x1c2f37 (FUN_00fa2cd0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c36ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00fa36ea push ebp
00fa36eb mov ebp esp
00fa36ed mov eax dword ptr [ecx + 4]
00fa36f0 sub esp 0x10
00fa36f3 cmp eax dword ptr [0x123d9f4]
00fa36f9 je 0xfa36ff
00fa36fb test eax eax
00fa36fd jne 0xfa3779
00fa36ff movzx eax byte ptr [ecx + 8]
00fa3703 mov dword ptr [0x129a57c] eax
00fa3708 cmp dword ptr [0x129a57c] 0
00fa370f jl 0xfa371a
00fa3711 cmp dword ptr [0x129a57c] 9
00fa3718 jl 0xfa3724
00fa371a mov dword ptr [0x129a57c] 8
00fa3724 cmp byte ptr [0x129a9fe] 0
00fa372b mov byte ptr [0x129a173] 1
00fa3732 je 0xfa3779
00fa3734 mov edx dword ptr [0x123da00]
00fa373a mov eax dword ptr [0x129aa54]
00fa373f and dword ptr [ebp - 0x10] 0
00fa3743 imul ecx edx 0xf70
00fa3749 push edx
00fa374a push 0x11ae590
00fa374f push 0x6b2
00fa3754 mov edx 0x11ae104
00fa3759 mov byte ptr [ebp - 4] 0
00fa375d mov eax dword ptr [ecx + eax]
00fa3760 lea ecx [ebp - 0x10]
00fa3763 mov dword ptr [ebp - 0xc] eax
00fa3766 mov eax dword ptr [0x12a8e18]
00fa376b mov eax dword ptr [eax + 0x64]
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
