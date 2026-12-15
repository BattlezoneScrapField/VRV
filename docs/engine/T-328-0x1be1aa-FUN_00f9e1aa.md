# FUN_00f9e1aa (0x1be1aa)

- Ticket: T-328
- RVA: `0x1be1aa` / VA: `0xf9e1aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 69 bytes, decoded 69 bytes, 23 instructions
- Body SHA256: `d8db5ad046aaac5ea956c9d31efe5e655664defe10a025f825cf2e7ecddb0513`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x1be1aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1be1aa.txt`

<!-- procedure-contracts: 0x1be1aa -->

## Observed static contract
- Direct callees observed: 0x1bef36 (FUN_00f9ef36), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:4, call:4, pop:4, cmp:1, jae:1, jmp:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf9ef36, 0xf9e1db, 0x123d9e5, 0x111344a, 0x1114225, 0xfafa31, 0xf9f1e2

## Supported behavioral claims
This body a 23-instruction body over 69 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, push:4, call:4, pop:4, cmp:1, jae:1, jmp:1, and:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1bef36 (FUN_00f9ef36), 0x33344a (FUN_0111344a), 0x334225 (FUN_01114225), 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1be1aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 23 instructions)
```asm
00f9e1aa push ebp
00f9e1ab mov ebp esp
00f9e1ad mov ecx dword ptr [ebp + 8]
00f9e1b0 call 0xf9ef36
00f9e1b5 cmp eax 0xf0
00f9e1ba jae 0xf9e1db
00f9e1bc push 2
00f9e1be push 0x7dca4afd
00f9e1c3 mov byte ptr [0x123d9e5] al
00f9e1c8 call 0x111344a
00f9e1cd pop ecx
00f9e1ce mov ecx eax
00f9e1d0 call 0x1114225
00f9e1d5 pop ebp
00f9e1d6 jmp 0xfafa31
00f9e1db push ecx
00f9e1dc mov ecx dword ptr [0xb65cc38]
00f9e1e2 mov eax esp
00f9e1e4 and dword ptr [eax] 0
00f9e1e7 call 0xf9f1e2
00f9e1ec pop ecx
00f9e1ed pop ebp
00f9e1ee ret
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
