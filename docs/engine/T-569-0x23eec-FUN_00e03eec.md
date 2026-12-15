# FUN_00e03eec (0x23eec)

- Ticket: T-569
- RVA: `0x23eec` / VA: `0xe03eec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 20 instructions
- Body SHA256: `c563933a775dbc9bd5be3560d71597c388249f627ecec3c1a662b46201556b18`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-569-0x23eec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23eec.txt`

<!-- procedure-contracts: 0x23eec -->

## Observed static contract
- Direct callees observed: 0x24028 (FUN_00e04028)
- Direct callers observed (2 total): 0x1bf4e9 (FUN_00f9f4ad), 0x1bf5ce (FUN_00f9f56e)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:3, cmp:1, je:1, rep movsd:1, add:1, jmp:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe03f18, 0xe03f21, 0xe04028

## Supported behavioral claims
A 20-instruction body over 57 retained bytes with 2 observed direct callers. Mnemonic profile: push:5, mov:5, pop:3, cmp:1, je:1, rep movsd:1, add:1, jmp:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x24028 (FUN_00e04028). Direct callers (sample): 0x1bf4e9 (FUN_00f9f4ad), 0x1bf5ce (FUN_00f9f56e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23eec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00e03eec push ebp
00e03eed mov ebp esp
00e03eef mov eax dword ptr [0x1608f9c]
00e03ef4 cmp dword ptr [0x1608fa0] eax
00e03efa je 0xe03f18
00e03efc push esi
00e03efd mov esi dword ptr [ebp + 8]
00e03f00 mov ecx 0x111
00e03f05 push edi
00e03f06 mov edi eax
00e03f08 rep movsd dword ptr es:[edi] dword ptr [esi]
00e03f0a add dword ptr [0x1608f9c] 0x444
00e03f14 pop edi
00e03f15 pop esi
00e03f16 jmp 0xe03f21
00e03f18 push dword ptr [ebp + 8]
00e03f1b push eax
00e03f1c call 0xe04028
00e03f21 pop ebp
00e03f22 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t569.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t569.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-569` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
