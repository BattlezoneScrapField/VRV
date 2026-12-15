# FUN_00edec85 (0xfec85)

- Ticket: T-336
- RVA: `0xfec85` / VA: `0xedec85`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 86 bytes, decoded 86 bytes, 26 instructions
- Body SHA256: `595216953ba989b60ee79b74dfd08715fcde292b97ddc41f735a21fdb705fb60`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xfec85.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfec85.txt`

<!-- procedure-contracts: 0xfec85 -->

## Observed static contract
- Direct callees observed: 0xfea00 (FUN_00edea00), 0x15516d (FUN_00f3516d)
- Direct callers observed (4 total): 0xfea73 (FUN_00edea38), 0xff655 (FUN_00edf1b3), 0x10052a (unnamed), 0x101306 (FUN_00ee129b)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:8, sub:3, je:3, or:2, call:2, push:1, test:1, jne:1, and:1, dec:1, jmp:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedec9b, 0xedecc7, 0xedeccf, 0xedeccf, 0xedecca, 0xedea00, 0xf3516d

## Supported behavioral claims
This body a 26-instruction body over 86 retained bytes with 4 observed direct callers. Mnemonic profile: mov:8, sub:3, je:3, or:2, call:2, push:1, test:1, jne:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xfea00 (FUN_00edea00), 0x15516d (FUN_00f3516d). Direct callers (sample): 0xfea73 (FUN_00edea38), 0xff655 (FUN_00edf1b3), 0x10052a (unnamed), 0x101306 (FUN_00ee129b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfec85; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00edec85 push ecx
00edec86 mov eax dword ptr [0x12a2ec0]
00edec8b test dl dl
00edec8d mov dl cl
00edec8f jne 0xedec9b
00edec91 mov byte ptr [eax + 0xe] 1
00edec95 mov byte ptr [eax + 0xcbc] cl
00edec9b mov byte ptr [eax + 0x20bb] dl
00edeca1 mov eax dword ptr [0x126b344]
00edeca6 and eax 0xfff7fffe
00edecab mov dword ptr [0x126b344] eax
00edecb0 sub ecx 0
00edecb3 je 0xedecc7
00edecb5 dec ecx
00edecb6 sub ecx 1
00edecb9 je 0xedeccf
00edecbb sub ecx 1
00edecbe je 0xedeccf
00edecc0 or eax 0x80000
00edecc5 jmp 0xedecca
00edecc7 or eax 1
00edecca mov dword ptr [0x126b344] eax
00edeccf call 0xedea00
00edecd4 call 0xf3516d
00edecd9 pop ecx
00edecda ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
