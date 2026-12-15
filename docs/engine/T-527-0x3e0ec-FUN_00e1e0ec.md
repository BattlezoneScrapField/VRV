# FUN_00e1e0ec (0x3e0ec)

- Ticket: T-527
- RVA: `0x3e0ec` / VA: `0xe1e0ec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 146 bytes, decoded 146 bytes, 48 instructions
- Body SHA256: `bb79f3cf450d60b2a7036fc71db2b8107eb3af48daae8e3d2633dfa2cf5052c7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-527-0x3e0ec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3e0ec.txt`

<!-- procedure-contracts: 0x3e0ec -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x2570d9 (FUN_0103705a), 0x25717d (FUN_0103705a), 0x2580db (FUN_010380bb), 0x258139 (FUN_01038119)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:43, movsd:2, push:1, pop:1, ret:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
A 48-instruction body over 146 retained bytes with 4 observed direct callers. Mnemonic profile: mov:43, movsd:2, push:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2570d9 (FUN_0103705a), 0x25717d (FUN_0103705a), 0x2580db (FUN_010380bb), 0x258139 (FUN_01038119). SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0x3e0ec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 48 instructions)
```asm
00e1e0ec push ebp
00e1e0ed mov ebp esp
00e1e0ef mov edx dword ptr [ebp + 8]
00e1e0f2 mov eax dword ptr [edx + 8]
00e1e0f5 mov dword ptr [ecx + 8] eax
00e1e0f8 mov eax dword ptr [edx + 0xc]
00e1e0fb mov dword ptr [ecx + 0xc] eax
00e1e0fe mov eax dword ptr [edx + 0x10]
00e1e101 mov dword ptr [ecx + 0x10] eax
00e1e104 mov eax dword ptr [edx + 0x14]
00e1e107 mov dword ptr [ecx + 0x14] eax
00e1e10a mov ax word ptr [edx + 0x18]
00e1e10e mov word ptr [ecx + 0x18] ax
00e1e112 mov ax word ptr [edx + 0x1a]
00e1e116 mov word ptr [ecx + 0x1a] ax
00e1e11a mov eax dword ptr [edx + 0x1c]
00e1e11d mov dword ptr [ecx + 0x1c] eax
00e1e120 mov eax dword ptr [edx + 0x20]
00e1e123 mov dword ptr [ecx + 0x20] eax
00e1e126 mov eax dword ptr [edx + 0x24]
00e1e129 mov dword ptr [ecx + 0x24] eax
00e1e12c mov al byte ptr [edx + 0x28]
00e1e12f mov byte ptr [ecx + 0x28] al
00e1e132 mov al byte ptr [edx + 0x29]
00e1e135 mov byte ptr [ecx + 0x29] al
00e1e138 mov al byte ptr [edx + 0x2a]
00e1e13b mov byte ptr [ecx + 0x2a] al
00e1e13e mov al byte ptr [edx + 0x2b]
00e1e141 mov byte ptr [ecx + 0x2b] al
00e1e144 mov al byte ptr [edx + 0x2c]
00e1e147 mov byte ptr [ecx + 0x2c] al
00e1e14a mov al byte ptr [edx + 0x2d]
```

## Acceptance
The per-RVA result in [acceptance-t527.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t527.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-527` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
