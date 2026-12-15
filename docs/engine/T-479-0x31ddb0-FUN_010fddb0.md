# FUN_010fddb0 (0x31ddb0)

- Ticket: T-479
- RVA: `0x31ddb0` / VA: `0x10fddb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 83 bytes, decoded 83 bytes, 40 instructions
- Body SHA256: `15f2d02a54b83633011897377df0d2d13d1529144020dcc58d94de5563bb556a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-479-0x31ddb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31ddb0.txt`

<!-- procedure-contracts: 0x31ddb0 -->

## Observed static contract
- Direct callees observed: 0x32da04 (FUN_0110da04)
- Direct callers observed (19 total): 0x31837b (FUN_010f8298), 0x318398 (FUN_010f8298), 0x3183b2 (FUN_010f8298), 0x3183ca (FUN_010f8298), 0x31d2b0 (FUN_010fd212), 0x31dd6f (FUN_010fdc8d), 0x31f21a (FUN_010fea33), 0x31f241 (FUN_010fea33)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:14, push:5, pop:5, inc:4, test:3, jne:2, sub:1, lea:1, call:1, add:1, je:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1181cc4, 0x10fddc5, 0x110da04, 0x10fddf8, 0x10fddf2, 0x10fddee

## Supported behavioral claims
A 40-instruction body over 83 retained bytes with 19 observed direct callers. Mnemonic profile: mov:14, push:5, pop:5, inc:4, test:3, jne:2, sub:1, lea:1, call:1, add:1, je:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x32da04 (FUN_0110da04). Direct callers (sample): 0x31837b (FUN_010f8298), 0x318398 (FUN_010f8298), 0x3183b2 (FUN_010f8298), 0x3183ca (FUN_010f8298), 0x31d2b0 (FUN_010fd212), 0x31dd6f (FUN_010fdc8d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x31ddb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
010fddb0 push ebp
010fddb1 mov ebp esp
010fddb3 push esi
010fddb4 push edi
010fddb5 mov edi 0xb6dec90
010fddba mov eax 0x1181cc4
010fddbf mov esi edi
010fddc1 mov dl 0x69
010fddc3 sub eax edi
010fddc5 mov byte ptr [esi] dl
010fddc7 inc esi
010fddc8 mov dl byte ptr [eax + esi]
010fddcb test dl dl
010fddcd jne 0x10fddc5
010fddcf push ecx
010fddd0 push ecx
010fddd1 lea ecx [esi + 1]
010fddd4 mov byte ptr [esi] 0x2e
010fddd7 call 0x110da04
010fdddc pop ecx
010fdddd pop ecx
010fddde mov ecx dword ptr [ebp + 8]
010fdde1 add esi 9
010fdde4 test ecx ecx
010fdde6 je 0x10fddf8
010fdde8 mov byte ptr [esi] 0x2e
010fddeb inc esi
010fddec jmp 0x10fddf2
010fddee mov byte ptr [esi] al
010fddf0 inc esi
010fddf1 inc ecx
010fddf2 mov al byte ptr [ecx]
```

## Acceptance
The per-RVA result in [acceptance-t479.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t479.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-479` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
