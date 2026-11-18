# SetPlan at `0x2907cf`

`SetPlan`, RVA `0x2907cf`: 667 bytes, 219 instructions, decoded 667 bytes (VA `0x10707cf`).

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `636dcf77bbed5cbda5ff980233b0db669f9bf95871c6564f0b84ae0b90af1973`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x2907cf.txt), [scout](../../../../_BZ_REA/evidence/deep/coverage/scout-T-142-0x2907cf.json).

<!-- procedure-contracts: 0x2907cf -->

## Observed contract
Static instruction-level observations from retained disassembly/scout:
- frame/entry instructions observed in retained disassembly (219 instructions, 667 decoded bytes)
- contains conditional/control-flow branches (branch count scout: {'calls_direct': 15, 'calls_indirect': 6, 'jumps_conditional': 19, 'jumps_direct': 5, 'returns': 1})
- direct call/callee references from scout: 15
-   - site 0x2907ef -> 0x338053 (FUN_01118053)
-   - site 0x29081a -> 0x338053 (FUN_01118053)
-   - site 0x290890 -> 0x28d54a (FUN_0106d54a)
-   - site 0x2908b0 -> 0x28d54a (FUN_0106d54a)
-   - site 0x2908b7 -> 0x29071c (FUN_0107071c)
-   - site 0x2908e9 -> 0x217b9b (FUN_00ff7b9b)
-   - site 0x29092b -> 0x32d6a8 (FUN_0110d6a8)
-   - site 0x29093d -> 0x32d53a (FUN_0110d53a)
-   - site 0x290944 -> 0x28fc20 (FUN_0106fc20)
-   - site 0x2909f4 -> 0x28d836 (FUN_0106d836)
-   - site 0x290a17 -> 0x2d922 (FUN_00e0d922)
-   - site 0x290a38 -> 0x28d54a (FUN_0106d54a)
-   - ... (3 more)
- observed callers (scout): 4
-   - 0x45d4e (FUN_00e25cfc)
-   - 0x461a4 (FUN_00e260a6)
-   - 0xa1dee (FUN_00e81d33)
-   - 0x192d61 (FUN_00f72be8)

Representative retained disassembly excerpt:
```asm
010707cf push ebp
010707d0 mov ebp esp
010707d2 and esp 0xfffffff8
010707d5 sub esp 0xc
010707d8 cmp byte ptr [0x13bb0b6] 0
010707df push ebx
010707e0 push esi
010707e1 mov esi dword ptr [ebp + 0xc]
010707e4 push edi
010707e5 mov edi dword ptr [ebp + 8]
010707e8 je 0x10707fa
010707ea push 0x11c98e0
010707ef call 0x1118053
010707f4 pop ecx
010707f5 jmp 0x1070a63
010707fa cmp dword ptr [0x123d730] 0
01070801 je 0x107080a
01070803 push 0x11c9940
01070808 jmp 0x10707ef
0107080a cmp esi 0xf
0107080d ja 0x1070a63
01070813 push esi
01070814 push edi
01070815 push 0x11c9930
0107081a call 0x1118053
0107081f add esp 0xc
01070822 test edi edi
01070824 je 0x1070a26
0107082a cmp byte ptr [edi] 0
0107082d je 0x1070a26
01070833 mov eax esi
01070835 mov edx edi
01070837 shl eax 6
0107083a push 2
0107083c lea eax [eax + 0x13dbc20]
01070842 mov dword ptr [esp + 0x18] eax
01070846 mov ecx eax
01070848 pop eax
01070849 mov bl byte ptr [ecx]
0107084b mov byte ptr [esp + 0x13] bl
```

## Limits and unknowns
- Semantic role, higher-level API intent, and external side effects beyond directly observed instructions/calls are not fully proven statically.
- Indirect call targets, runtime values, and dynamic environment behavior are not established by this static evidence.
- No runtime observation or GPU candidate supports these claims.
