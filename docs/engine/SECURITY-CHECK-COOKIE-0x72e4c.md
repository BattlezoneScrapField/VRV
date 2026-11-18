# Stack cookie check at `0x72e4c`

`__security_check_cookie`, RVA `0x72e4c`, VA `0xe52e4c`: 17 bytes, 4 instructions.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `e407291c43e3744a01c35b884a7b50838de3ca033f98c451ba7fdb5db281a0c0`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x72e4c.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t140-0x72e4c.json).

<!-- procedure-contracts: 0x72e4c -->

## Observed contract

Compares `ecx` with the global cookie value at `[0x123c034]`. If equal, executes `bnd ret`; if not equal, branches to `0xe52e57` and performs `bnd jmp 0xe53425` (failure handler path). No direct calls or stack frame are present in this body.

Callers observed in census are numerous (examples include `0xb2b1`, `0xbfb0`, `0xc587`, `0xc5fd`, `0xc6f0`, ...), consistent with a shared stack-protector check epilogue.

## Limits and unknowns

- The implementation/behavior of the failure target `0xe53425` (report/fail-fast) is outside this body and not described here beyond the taken branch.
- No runtime observation or GPU candidate supports these claims.
