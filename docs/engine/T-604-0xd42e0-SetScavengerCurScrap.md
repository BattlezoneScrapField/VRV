# SetScavengerCurScrap (0xd42e0)

- Ticket: T-604
- RVA: `0xd42e0` / VA: `0xeb42e0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 100 bytes, decoded 100 bytes, 35 instructions
- Body SHA256: `365a1daf2f1c464ebdc539bdcb8e81cc8f8cdfa08cc6e3df1f6edd88be4a38e4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd42e0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd42e0.txt`

<!-- procedure-contracts: 0xd42e0 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 2}`
- Mnemonic profile: mov:11, cmp:4, test:3, jne:2, jns:2, xor:2, jmp:2, cmovg:2, pop:2, ret:2, push:1, call:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb37d, 0xeb4342, 0xeb431f, 0xeb430c, 0xeb4317, 0xeb4342, 0xeb4331, 0xeb433c

## Supported behavioral claims
A 35-instruction body over 100 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, cmp:4, test:3, jne:2, jns:2, xor:2, jmp:2, cmovg:2, pop:2, ret:2, push:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 2, "returns": 2}. Resolved callees (sample): 0xb37d (FUN_00deb37d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd42e0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 35 instructions)
```asm
00eb42e0 push ebp
00eb42e1 mov ebp esp
00eb42e3 mov ecx dword ptr [ebp + 8]
00eb42e6 call 0xdeb37d
00eb42eb mov edx eax
00eb42ed test edx edx
00eb42ef je 0xeb4342
00eb42f1 mov ecx dword ptr [edx + 0x478]
00eb42f7 mov eax dword ptr [ecx + 0x20]
00eb42fa cmp eax 0x53434156
00eb42ff jne 0xeb431f
00eb4301 mov ecx dword ptr [ebp + 0xc]
00eb4304 test ecx ecx
00eb4306 jns 0xeb430c
00eb4308 xor ecx ecx
00eb430a jmp 0xeb4317
00eb430c mov eax dword ptr [edx + 0xa04]
00eb4312 cmp ecx eax
00eb4314 cmovg ecx eax
00eb4317 mov dword ptr [edx + 0xa00] ecx
00eb431d pop ebp
00eb431e ret
00eb431f cmp eax 0x53435648
00eb4324 jne 0xeb4342
00eb4326 mov ecx dword ptr [ebp + 0xc]
00eb4329 test ecx ecx
00eb432b jns 0xeb4331
00eb432d xor ecx ecx
00eb432f jmp 0xeb433c
00eb4331 mov eax dword ptr [edx + 0x934]
00eb4337 cmp ecx eax
00eb4339 cmovg ecx eax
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
