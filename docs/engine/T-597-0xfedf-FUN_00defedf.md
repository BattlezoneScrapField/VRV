# FUN_00defedf (0xfedf)

- Ticket: T-597
- RVA: `0xfedf` / VA: `0xdefedf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 27 instructions
- Body SHA256: `417dcedce5c63a12efd8840655206cd39f285ecf0ae8fcb4922fe894e9668644`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-597-0xfedf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfedf.txt`

<!-- procedure-contracts: 0xfedf -->

## Observed static contract
- Direct callees observed: 0xff1f (FUN_00deff1f)
- Direct callers observed (49 total): 0xd04f9 (FUN_00eb042b), 0xd0506 (FUN_00eb042b), 0xd1321 (FUN_00eb1257), 0xd1330 (FUN_00eb1257), 0xe7b36 (FUN_00ec7a4c), 0xe7d3e (FUN_00ec7cbc), 0x24b0c8 (FUN_0102b081), 0x24bd79 (FUN_0102bcb9)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:4, lea:2, sub:1, xor:1, call:1, test:1, je:1, dec:1, and:1, pop:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xdeff1f, 0xdeff0d

## Supported behavioral claims
A 27-instruction body over 64 retained bytes with 49 observed direct callers. Mnemonic profile: mov:11, push:4, lea:2, sub:1, xor:1, call:1, test:1, je:1, dec:1, and:1, pop:1, leave:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xff1f (FUN_00deff1f). Direct callers (sample): 0xd04f9 (FUN_00eb042b), 0xd0506 (FUN_00eb042b), 0xd1321 (FUN_00eb1257), 0xd1330 (FUN_00eb1257), 0xe7b36 (FUN_00ec7a4c), 0xe7d3e (FUN_00ec7cbc). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfedf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00defedf push ebp
00defee0 mov ebp esp
00defee2 sub esp 0x18
00defee5 mov eax dword ptr [ecx + 0xc]
00defee8 push esi
00defee9 push dword ptr [ebp + 8]
00defeec mov dword ptr [ebp - 4] eax
00defeef xor esi esi
00defef1 mov eax dword ptr [ecx]
00defef3 lea ecx [ebp - 0xc]
00defef6 mov dword ptr [ebp - 0xc] eax
00defef9 lea eax [ebp - 0x18]
00defefc push eax
00defefd mov dword ptr [ebp - 8] esi
00deff00 call 0xdeff1f
00deff05 mov ecx dword ptr [eax]
00deff07 test ecx ecx
00deff09 je 0xdeff0d
00deff0b mov esi dword ptr [ecx]
00deff0d mov ecx dword ptr [esi + 8]
00deff10 dec ecx
00deff11 and ecx dword ptr [eax + 8]
00deff14 mov eax dword ptr [esi + 4]
00deff17 pop esi
00deff18 mov eax dword ptr [eax + ecx*4]
00deff1b leave
00deff1c ret 4
```

## Acceptance
The per-RVA result in [acceptance-t597.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t597.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-597` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
