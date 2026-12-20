# GetODFChar (0xd406b)

- Ticket: T-604
- RVA: `0xd406b` / VA: `0xeb406b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 66 bytes, decoded 66 bytes, 27 instructions
- Body SHA256: `aee54455eac5d20528ce22d728bb0f1541b9e81c7cf81acbbffe09dfb600b403`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd406b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd406b.txt`

<!-- procedure-contracts: 0xd406b -->

## Observed static contract
- Direct callees observed: 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a810 (FUN_00f4a810)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:11, mov:4, call:4, pop:4, add:2, movzx:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x110dd81, 0x110dd81, 0x110dd81, 0xf4a810

## Supported behavioral claims
A 27-instruction body over 66 retained bytes with 0 observed direct callers. Mnemonic profile: push:11, mov:4, call:4, pop:4, add:2, movzx:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x32dd81 (FUN_0110dd81), 0x16a810 (FUN_00f4a810). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd406b; no runtime behavior is claimed.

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
00eb406b push ebp
00eb406c mov ebp esp
00eb406e push esi
00eb406f push dword ptr [ebp + 0x18]
00eb4072 push dword ptr [ebp + 0x14]
00eb4075 push 0
00eb4077 push dword ptr [ebp + 0x10]
00eb407a call 0x110dd81
00eb407f pop ecx
00eb4080 pop ecx
00eb4081 push eax
00eb4082 push 0
00eb4084 push dword ptr [ebp + 0xc]
00eb4087 call 0x110dd81
00eb408c push 0
00eb408e push dword ptr [ebp + 8]
00eb4091 mov esi eax
00eb4093 call 0x110dd81
00eb4098 add esp 0x10
00eb409b mov edx esi
00eb409d mov ecx eax
00eb409f call 0xf4a810
00eb40a4 add esp 0xc
00eb40a7 movzx eax al
00eb40aa pop esi
00eb40ab pop ebp
00eb40ac ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
