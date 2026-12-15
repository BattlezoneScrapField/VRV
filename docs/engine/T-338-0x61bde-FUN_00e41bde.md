# FUN_00e41bde (0x61bde)

- Ticket: T-338
- RVA: `0x61bde` / VA: `0xe41bde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 21 instructions
- Body SHA256: `53309890599c73b142286326a6eeb79a644c83836a8514b969b167e4d6c84637`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x61bde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x61bde.txt`

<!-- procedure-contracts: 0x61bde -->

## Observed static contract
- Direct callees observed: 0x6420c (FUN_00e4420c)
- Direct callers observed (1 total): 0x61c98 (FUN_00e41c0e)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:7, mov:5, pop:3, call:2, test:1, je:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe4420c, 0xe41c0a

## Supported behavioral claims
This body a 21-instruction body over 48 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:5, pop:3, call:2, test:1, je:1, add:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x6420c (FUN_00e4420c). Direct callers (sample): 0x61c98 (FUN_00e41c0e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x61bde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00e41bde push ebp
00e41bdf mov ebp esp
00e41be1 push esi
00e41be2 mov esi dword ptr [ebp + 0xc]
00e41be5 push edi
00e41be6 mov edi dword ptr [ebp + 8]
00e41be9 mov edx dword ptr [esi + 4]
00e41bec mov ecx dword ptr [edi + 0x134]
00e41bf2 call 0xe4420c
00e41bf7 test eax eax
00e41bf9 je 0xe41c0a
00e41bfb push dword ptr [esi + 0xc]
00e41bfe push edi
00e41bff push dword ptr [esi + 4]
00e41c02 push dword ptr [esi]
00e41c04 call dword ptr [esi + 8]
00e41c07 add esp 0x10
00e41c0a pop edi
00e41c0b pop esi
00e41c0c pop ebp
00e41c0d ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
