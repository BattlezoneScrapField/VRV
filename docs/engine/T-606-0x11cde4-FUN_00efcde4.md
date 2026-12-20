# FUN_00efcde4 (0x11cde4)

- Ticket: T-606
- RVA: `0x11cde4` / VA: `0xefcde4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 274 bytes, decoded 274 bytes, 75 instructions
- Body SHA256: `20b24ce54d18117cad208dd22eb6edbbb90dceb5f74e4c2c276ecd8453d3860b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x11cde4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11cde4.txt`

<!-- procedure-contracts: 0x11cde4 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x333a35 (FUN_01113a35), 0xaf2c (FUN_00deaf2c), 0x32f453 (FUN_0110f453), 0x11c556 (FUN_00efc556), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72), 0x21db72 (FUN_00ffdb72)
- Direct callers observed (1 total): 0x11c273 (unnamed)
- Branch census: `{"calls_direct": 14, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:21, mov:19, call:15, lea:5, add:4, je:3, test:2, cmp:1, jmp:1, pop:1, and:1, or:1
- SSE/FPU mnemonics: none
- Stack memory operands: 10
- Image immediates referenced: 0x111fdc9, 0xe53a29, 0x1248420, 0x1113a35, 0xefce63, 0xefce63, 0x11336f4, 0x1185ba4

## Supported behavioral claims
A 75-instruction body over 274 retained bytes with 1 observed direct caller. Mnemonic profile: push:21, mov:19, call:15, lea:5, add:4, je:3, test:2, cmp:1, jmp:1, pop:1, and:1, or:1. Branch census: {"calls_direct": 14, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x333a35 (FUN_01113a35), 0xaf2c (FUN_00deaf2c), 0x32f453 (FUN_0110f453), 0x11c556 (FUN_00efc556), 0x21db72 (FUN_00ffdb72). Direct callers (sample): 0x11c273 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11cde4; no runtime behavior is claimed.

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
00efcde4 push 0x424
00efcde9 mov eax 0x111fdc9
00efcdee call 0xe53a29
00efcdf3 mov ecx 0x1248420
00efcdf8 call 0x1113a35
00efcdfd test eax eax
00efcdff je 0xefce63
00efce01 cmp byte ptr [eax] 0
00efce04 je 0xefce63
00efce06 push -1
00efce08 push eax
00efce09 push 0x104
00efce0e lea eax [ebp - 0x21c]
00efce14 push eax
00efce15 lea eax [ebp - 0x428]
00efce1b push eax
00efce1c call dword ptr [0x11336f4]
00efce22 add esp 0x14
00efce25 lea eax [ebp - 0x21c]
00efce2b push eax
00efce2c push 0x12629e0
00efce31 lea eax [ebp - 0x424]
00efce37 push 0x1185ba4
00efce3c push eax
00efce3d call 0xdeaf2c
00efce42 lea eax [ebp - 0x424]
00efce48 push eax
00efce49 call 0x110f453
00efce4e add esp 0x14
00efce51 test al al
00efce53 je 0xefcef0
00efce59 call 0xefc556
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
