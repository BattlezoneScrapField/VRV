# FUN_0110ddbc at `0x32ddbc`

`FUN_0110ddbc`, RVA `0x32ddbc`, VA not separately asserted: 155 bytes, n/a instructions (scout), decoded 155 bytes.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `9da2843137b9f51526b489641cd63f007ae5e04624ba0a9c655ba3f95c82155d`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32ddbc.txt), [scout](../../../../_BZ_REA/evidence/deep/coverage/scout-T-141-0x32ddbc.json).

<!-- procedure-contracts: 0x32ddbc -->

## Observed contract
Static instruction-level observations from retained disassembly/scout:
- direct calls (4): `0x32ddd0` -> `0x33250b` (FUN_0111250b), `0x32ddf2` -> `0x33250b` (FUN_0111250b), `0x32de28` -> `0xb0d9` (_Allocate<8,std::_Default_allocate_traits,0>), `0x32de4e` -> `0x5ac55` (FUN_00e3ac55)
- observed callers (scout): `0x2c9239` (FUN_010a8fa0), `0x32debe` (FUN_0110de81), `0x32df4d` (FUN_0110df28), `0x350a87` (FUN_01130a77), `0x351ad9` (FUN_01131ab0), `0x351b79` (FUN_01131b50), `0x351c19` (FUN_01131bf0), `0x351cb9` (FUN_01131c90), `0x351d59` (FUN_01131d30), `0x351df9` (FUN_01131dd0), `0x351e99` (FUN_01131e70), `0x351f39` (FUN_01131f10)...
- contains conditional branches (see retained disassembly)

Representative control/data flow is preserved in the retained disassembly evidence above; this page records only statically observed instruction behavior and cited evidence.

## Limits and unknowns
- Semantic role, higher-level API intent, and external side effects beyond directly observed instructions/calls are not fully proven statically.
- Indirect call targets, runtime values, and dynamic environment behavior are not established by this static evidence.
- No runtime observation or GPU candidate supports these claims.
