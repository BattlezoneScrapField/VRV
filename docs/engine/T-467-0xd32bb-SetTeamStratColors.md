# SetTeamStratColors (0xd32bb)

- Ticket: T-467
- RVA: `0xd32bb` / VA: `0xeb32bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 166 bytes, decoded 166 bytes, 53 instructions
- Body SHA256: `e1fc1af14a1b0f94f8d98e202514f2dd259319694c104e30ae2bff3a358cb5e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-467-0xd32bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd32bb.txt`

<!-- procedure-contracts: 0xd32bb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, sub:6, cmp:6, jg:3, lea:3, inc:3, rep stosd:3, add:3, jl:3, push:2, je:2, jmp:2
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb3334, 0xeb3308, 0xeb335e, 0xeb32fe, 0xeb32dc, 0xeb335e, 0xeb332a, 0xeb3308

## Supported behavioral claims
This body a 53-instruction body over 166 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, sub:6, cmp:6, jg:3, lea:3, inc:3, rep stosd:3, add:3, jl:3, push:2, je:2, jmp:2. Branch census: {"jumps_conditional": 9, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd32bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 53 instructions)
```asm
00eb32bb push ebp
00eb32bc mov ebp esp
00eb32be mov eax dword ptr [ebp + 8]
00eb32c1 xor edx edx
00eb32c3 mov byte ptr [0x188fe1e] dl
00eb32c9 push edi
00eb32ca sub eax edx
00eb32cc je 0xeb3334
00eb32ce sub eax 1
00eb32d1 je 0xeb3308
00eb32d3 sub eax 1
00eb32d6 jne 0xeb335e
00eb32dc mov ecx dword ptr [edx + 0x117a050]
00eb32e2 mov eax dword ptr [edx + 0x117a060]
00eb32e8 cmp eax ecx
00eb32ea jg 0xeb32fe
00eb32ec sub ecx eax
00eb32ee lea edi [eax*4 + 0x16ae4e0]
00eb32f5 mov eax dword ptr [edx + 0x14b8294]
00eb32fb inc ecx
00eb32fc rep stosd dword ptr es:[edi] eax
00eb32fe add edx 4
00eb3301 cmp edx 8
00eb3304 jl 0xeb32dc
00eb3306 jmp 0xeb335e
00eb3308 mov ecx dword ptr [edx + 0x117a050]
00eb330e mov eax dword ptr [edx + 0x117a060]
00eb3314 cmp eax ecx
00eb3316 jg 0xeb332a
00eb3318 sub ecx eax
00eb331a lea edi [eax*4 + 0x16ae4e0]
00eb3321 mov eax dword ptr [edx + 0x1247a48]
```

## Acceptance
The per-RVA result in [acceptance-t467.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t467.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-467` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
