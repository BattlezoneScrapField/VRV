# FUN_0110deda at `0x32deda`

`FUN_0110deda`, RVA `0x32deda`, VA not separately asserted: 78 bytes, n/a instructions (scout), decoded 78 bytes.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `32318d117df788eb4cfa55851c4a28af1852c31ebb47fa3741b0130a3dfb7208`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x32deda.txt), [scout](../../../../_BZ_REA/evidence/deep/coverage/scout-T-141-0x32deda.json).

<!-- procedure-contracts: 0x32deda -->

## Observed contract
Static instruction-level observations from retained disassembly/scout:
- installs SEH/EH prolog via `__EH_prolog3` `0xe539f5`
- unwinds via `__EH_epilog3` `0xe539be`
- callee cleans 8 stack bytes on return (`ret 8`)
- direct calls (3): `0x32dee1` -> `0x739f5` (__EH_prolog3), `0x32df19` -> `0x121d8` (FUN_00df21d8), `0x32df20` -> `0x739be` (__EH_epilog3)
- observed callers (scout): `0x5a75` (unnamed)

Representative control/data flow is preserved in the retained disassembly evidence above; this page records only statically observed instruction behavior and cited evidence.

## Limits and unknowns
- Semantic role, higher-level API intent, and external side effects beyond directly observed instructions/calls are not fully proven statically.
- Indirect call targets, runtime values, and dynamic environment behavior are not established by this static evidence.
- No runtime observation or GPU candidate supports these claims.
