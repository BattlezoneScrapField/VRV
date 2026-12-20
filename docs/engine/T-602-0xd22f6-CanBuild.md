# CanBuild (0xd22f6)

- Ticket: T-602
- RVA: `0xd22f6` / VA: `0xeb22f6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 29 instructions
- Body SHA256: `6f5bd6f3fe47112018015e30af6b98b369c32022fa68ece45cf3d1a76949b0e0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd22f6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd22f6.txt`

<!-- procedure-contracts: 0xd22f6 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "returns": 3}`
- Mnemonic profile: mov:6, cmp:6, je:4, pop:3, ret:3, jne:2, push:1, call:1, test:1, xor:1, sete:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb37d, 0xeb230b, 0xeb2337, 0xeb233b, 0xeb233b, 0xeb2337, 0xeb2307

## Supported behavioral claims
A 29-instruction body over 81 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, cmp:6, je:4, pop:3, ret:3, jne:2, push:1, call:1, test:1, xor:1, sete:1. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "returns": 3}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd22f6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00eb22f6 push ebp
00eb22f7 mov ebp esp
00eb22f9 mov ecx dword ptr [ebp + 8]
00eb22fc call 0xdeb37d
00eb2301 mov ecx eax
00eb2303 test ecx ecx
00eb2305 jne 0xeb230b
00eb2307 xor al al
00eb2309 pop ebp
00eb230a ret
00eb230b mov eax dword ptr [ecx + 0x478]
00eb2311 mov eax dword ptr [eax + 0x20]
00eb2314 cmp eax 0x41524d52
00eb2319 je 0xeb2337
00eb231b cmp eax 0x434e5354
00eb2320 je 0xeb233b
00eb2322 cmp eax 0x434e5454
00eb2327 je 0xeb233b
00eb2329 cmp eax 0x46414354
00eb232e je 0xeb2337
00eb2330 cmp eax 0x52435943
00eb2335 jne 0xeb2307
00eb2337 mov al 1
00eb2339 pop ebp
00eb233a ret
00eb233b cmp dword ptr [ecx + 0x590] 2
00eb2342 sete al
00eb2345 pop ebp
00eb2346 ret
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
