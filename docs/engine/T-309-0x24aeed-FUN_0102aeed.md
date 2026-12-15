# FUN_0102aeed (0x24aeed)

- Ticket: T-309
- RVA: `0x24aeed` / VA: `0x102aeed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 158 bytes, decoded 158 bytes, 62 instructions
- Body SHA256: `b2c3f8cdf9079f2491060373f5dd90ec47aae18c176e5c37ab69e0ddec3758bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-309-0x24aeed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24aeed.txt`

<!-- procedure-contracts: 0x24aeed -->

## Observed static contract
- Direct callees observed: 0x24afbf (FUN_0102afbf), 0x24af8b (FUN_0102af8b), 0x2511aa (FUN_010311aa), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:22, push:11, call:6, cmp:4, jne:4, pop:3, xor:2, test:2, lea:2, sub:1, add:1, ja:1
- SSE/FPU mnemonics: none
- Stack memory operands: 9
- Image immediates referenced: 0x123c034, 0x102af7c, 0x102af65, 0x102afbf, 0x102af5b, 0x102af41, 0x102af8b, 0x102af5b

## Supported behavioral claims
This body a 62-instruction body over 158 retained bytes with 0 observed direct callers. Mnemonic profile: mov:22, push:11, call:6, cmp:4, jne:4, pop:3, xor:2, test:2. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x24afbf (FUN_0102afbf), 0x24af8b (FUN_0102af8b), 0x2511aa (FUN_010311aa), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x24aeed; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 62 instructions)
```asm
0102aeed push ebp
0102aeee mov ebp esp
0102aef0 sub esp 0xc
0102aef3 mov eax dword ptr [0x123c034]
0102aef8 xor eax ebp
0102aefa mov dword ptr [ebp - 4] eax
0102aefd push edi
0102aefe mov edi dword ptr [ebp + 8]
0102af01 mov eax dword ptr [edi + 8]
0102af04 add eax -2
0102af07 cmp eax 1
0102af0a ja 0x102af7c
0102af0c mov eax dword ptr [0x12f8d48]
0102af11 mov dword ptr [ebp - 0xc] eax
0102af14 push esi
0102af15 mov byte ptr [ebp - 5] 1
0102af19 mov eax dword ptr [eax]
0102af1b mov esi dword ptr [eax]
0102af1d cmp esi eax
0102af1f je 0x102af65
0102af21 push ebx
0102af22 mov ebx dword ptr [esi + 8]
0102af25 mov ecx ebx
0102af27 call 0x102afbf
0102af2c test al al
0102af2e jne 0x102af5b
0102af30 cmp dword ptr [edi + 8] 2
0102af34 jne 0x102af41
0102af36 mov ecx ebx
0102af38 call 0x102af8b
0102af3d test al al
0102af3f jne 0x102af5b
```

## Acceptance
The per-RVA result in [acceptance-t309.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t309.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-309` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
