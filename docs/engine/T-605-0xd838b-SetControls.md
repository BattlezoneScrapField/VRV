# SetControls (0xd838b)

- Ticket: T-605
- RVA: `0xd838b` / VA: `0xeb838b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 210 bytes, decoded 210 bytes, 64 instructions
- Body SHA256: `ec65cde70ed55d58e9d48cb6c1071ba1198b26db6916323f067ae6eb3415d823`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd838b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd838b.txt`

<!-- procedure-contracts: 0xd838b -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 12, "returns": 1}`
- Mnemonic profile: mov:22, test:12, je:10, cmp:5, setne:5, call:3, push:2, pop:2, jne:1, jns:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb845a, 0xeb83c1, 0xeb845a, 0xeb83d4, 0xeb83e2, 0xeb83f0, 0xeb83fe

## Supported behavioral claims
A 64-instruction body over 210 retained bytes with 0 observed direct callers. Mnemonic profile: mov:22, test:12, je:10, cmp:5, setne:5, call:3, push:2, pop:2, jne:1, jns:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 12, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd838b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 64 instructions)
```asm
00eb838b push ebp
00eb838c mov ebp esp
00eb838e mov ecx dword ptr [ebp + 8]
00eb8391 push esi
00eb8392 call 0xdeb37d
00eb8397 mov esi eax
00eb8399 test esi esi
00eb839b je 0xeb845a
00eb83a1 mov edx dword ptr [esi]
00eb83a3 mov ecx esi
00eb83a5 call dword ptr [edx + 0xcc]
00eb83ab test al al
00eb83ad jne 0xeb83c1
00eb83af mov eax dword ptr [esi]
00eb83b1 mov ecx esi
00eb83b3 call dword ptr [eax + 0xd4]
00eb83b9 test al al
00eb83bb je 0xeb845a
00eb83c1 mov ecx dword ptr [ebp + 0x10]
00eb83c4 mov edx dword ptr [ebp + 0xc]
00eb83c7 test cl 1
00eb83ca je 0xeb83d4
00eb83cc mov eax dword ptr [edx]
00eb83ce mov dword ptr [esi + 0x71c] eax
00eb83d4 test cl 2
00eb83d7 je 0xeb83e2
00eb83d9 mov eax dword ptr [edx + 4]
00eb83dc mov dword ptr [esi + 0x710] eax
00eb83e2 test cl 4
00eb83e5 je 0xeb83f0
00eb83e7 mov eax dword ptr [edx + 8]
00eb83ea mov dword ptr [esi + 0x714] eax
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
