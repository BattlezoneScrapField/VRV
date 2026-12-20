# FUN_00fb4b0d (0x1d4b0d)

- Ticket: T-607
- RVA: `0x1d4b0d` / VA: `0xfb4b0d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 863 bytes, decoded 863 bytes, 234 instructions
- Body SHA256: `ba994112643af690e63cdfe3764728d33144297ee3e259ea5d123bf119ca7d4c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d4b0d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d4b0d.txt`

<!-- procedure-contracts: 0x1d4b0d -->

## Observed static contract
- Direct callees observed: 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d36d7 (FUN_00fb36d7), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e)
- Direct callers observed (1 total): 0x11b569 (FUN_00efb373)
- Branch census: `{"calls_direct": 12, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:59, push:50, cmp:21, add:12, call:12, and:12, je:9, jne:9, shr:9, pop:6, xor:5, jmp:5
- SSE/FPU mnemonics: none
- Stack memory operands: 30
- Image immediates referenced: 0x123c034, 0xfb4e5d, 0x123d730, 0xfb4e5d, 0xfb4e5d, 0xfb4b60, 0xfb4c2d, 0xfb4c5c

## Supported behavioral claims
A 234-instruction body over 863 retained bytes with 1 observed direct caller. Mnemonic profile: mov:59, push:50, cmp:21, add:12, call:12, and:12, je:9, jne:9, shr:9, pop:6, xor:5, jmp:5. Branch census: {"calls_direct": 12, "jumps_conditional": 24, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d36d7 (FUN_00fb36d7), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e), 0x1d043e (FUN_00fb043e). Direct callers (sample): 0x11b569 (FUN_00efb373). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d4b0d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 234 instructions)
```asm
00fb4b0d push ebp
00fb4b0e mov ebp esp
00fb4b10 sub esp 0xdc
00fb4b16 mov eax dword ptr [0x123c034]
00fb4b1b xor eax ebp
00fb4b1d mov dword ptr [ebp - 4] eax
00fb4b20 cmp byte ptr [0x129aa0e] 0
00fb4b27 push ebx
00fb4b28 push esi
00fb4b29 push edi
00fb4b2a je 0xfb4e5d
00fb4b30 cmp dword ptr [0x123d730] 0
00fb4b37 jne 0xfb4e5d
00fb4b3d mov eax dword ptr [0x12a8e18]
00fb4b42 mov edi dword ptr [eax + 0x78]
00fb4b45 mov eax dword ptr [0xb6d8e4c]
00fb4b4a add eax 0x3a98
00fb4b4f cmp eax edi
00fb4b51 ja 0xfb4e5d
00fb4b57 push 0x10
00fb4b59 pop ecx
00fb4b5a lea eax [ebp - 0xc0]
00fb4b60 or dword ptr [eax - 4] 0xffffffff
00fb4b64 mov dword ptr [eax - 8] 0xa5a5a5a5
00fb4b6b mov byte ptr [eax] 0
00fb4b6e lea eax [eax + 0xc]
00fb4b71 sub ecx 1
00fb4b74 jne 0xfb4b60
00fb4b76 xor esi esi
00fb4b78 cmp dword ptr [0x129aa58] esi
00fb4b7e jle 0xfb4c2d
00fb4b84 mov dword ptr [ebp - 0xcc] ecx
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
