# FUN_00edec4c (0xfec4c)

- Ticket: T-545
- RVA: `0xfec4c` / VA: `0xedec4c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 15 instructions
- Body SHA256: `649eb0c456c079ac8e25a12d3c0c872a127b5378a854aa6a552a33ee96b6a8f1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-545-0xfec4c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfec4c.txt`

<!-- procedure-contracts: 0xfec4c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xfea87 (FUN_00edea38), 0xff663 (FUN_00edf1b3), 0x100f2c (unnamed), 0x10131a (FUN_00ee129b)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:8, test:2, jne:1, and:1, je:1, or:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedec61, 0xedec80, 0xedea00

## Supported behavioral claims
A 15-instruction body over 57 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, test:2, jne:1, and:1, je:1, or:1, jmp:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfea87 (FUN_00edea38), 0xff663 (FUN_00edf1b3), 0x100f2c (unnamed), 0x10131a (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfec4c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00edec4c mov eax dword ptr [0x12a2ec0]
00edec51 test dl dl
00edec53 mov dl cl
00edec55 jne 0xedec61
00edec57 mov byte ptr [eax + 0xe] 1
00edec5b mov byte ptr [eax + 0xcbd] cl
00edec61 mov byte ptr [eax + 0x20bc] dl
00edec67 mov eax dword ptr [0x126b344]
00edec6c and eax 0xfffffffb
00edec6f mov dword ptr [0x126b344] eax
00edec74 test ecx ecx
00edec76 je 0xedec80
00edec78 or eax 4
00edec7b mov dword ptr [0x126b344] eax
00edec80 jmp 0xedea00
```

## Acceptance
The per-RVA result in [acceptance-t545.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t545.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-545` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
