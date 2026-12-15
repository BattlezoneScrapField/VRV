# FUN_0110fedb (0x32fedb)

- Ticket: T-310
- RVA: `0x32fedb` / VA: `0x110fedb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 342 bytes, decoded 342 bytes, 135 instructions
- Body SHA256: `83a0dfdeb1dadd58da63892910a3fa4ddbff5356f43f0a80118517bad366d2cb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-310-0x32fedb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32fedb.txt`

<!-- procedure-contracts: 0x32fedb -->

## Observed static contract
- Direct callees observed: 0x33212a (FUN_0111212a), 0x33201f (FUN_0111201f), 0x330a50 (FUN_01110a50), 0x330a50 (FUN_01110a50)
- Direct callers observed (24 total): 0x408d3 (FUN_00e20890), 0x5429b (FUN_00e34260), 0x57c7e (FUN_00e37c30), 0x58245 (FUN_00e381f0), 0x583a5 (FUN_00e38350), 0x5853b (FUN_00e38500), 0x585bb (FUN_00e38580), 0x5861e (FUN_00e385e0)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 13, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:31, or:10, lea:9, test:9, push:8, pop:8, je:8, cmp:7, and:7, xor:6, sub:6, add:5
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x110ff02, 0x110ff00, 0x110fefa, 0x111002a, 0x111212a, 0x111002a, 0x110ff58, 0x110ff56

## Supported behavioral claims
This body a 135-instruction body over 342 retained bytes with 24 observed direct callers. Mnemonic profile: mov:31, or:10, lea:9, test:9, push:8, pop:8, je:8, cmp:7. Branch census: {"calls_direct": 4, "jumps_conditional": 13, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x33212a (FUN_0111212a), 0x33201f (FUN_0111201f), 0x330a50 (FUN_01110a50), 0x330a50 (FUN_01110a50). Direct callers (sample): 0x408d3 (FUN_00e20890), 0x5429b (FUN_00e34260), 0x57c7e (FUN_00e37c30), 0x58245 (FUN_00e381f0), 0x583a5 (FUN_00e38350), 0x5853b (FUN_00e38500). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x32fedb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 135 instructions)
```asm
0110fedb push ebp
0110fedc mov ebp esp
0110fede push ebx
0110fedf push esi
0110fee0 push edi
0110fee1 push 0x10
0110fee3 pop edi
0110fee4 xor ebx ebx
0110fee6 mov esi edi
0110fee8 cmp edx edi
0110feea cmovae esi edx
0110feed lea eax [esi - 1]
0110fef0 test esi eax
0110fef2 je 0x110ff02
0110fef4 mov eax edi
0110fef6 cmp esi edi
0110fef8 jbe 0x110ff00
0110fefa add eax eax
0110fefc cmp eax esi
0110fefe jb 0x110fefa
0110ff00 mov esi eax
0110ff02 mov ecx dword ptr [ebp + 8]
0110ff05 push -0x40
0110ff07 pop eax
0110ff08 sub eax esi
0110ff0a cmp ecx eax
0110ff0c jae 0x111002a
0110ff12 lea eax [ecx + 0xb]
0110ff15 and eax 0xfffffff8
0110ff18 cmp ecx 0xb
0110ff1b cmovb eax edi
0110ff1e mov dword ptr [ebp + 8] eax
```

## Acceptance
The per-RVA result in [acceptance-t310.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t310.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-310` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
