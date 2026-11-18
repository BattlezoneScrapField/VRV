# List clear followed by sentinel release at `0xf052`

`FUN_00def052`, RVA `0xf052`, VA `0x00def052`: 21 bytes, 10 instructions. `ECX` supplies the object; plain `ret` consumes no stack arguments.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `562c5ddb011dfbac02abe514fe79ec97d2ea3354bd51b14a38110dc0e17fb718`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xf052.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0xf052.json), [shared helper evidence](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0xf052 -->

## Observed contract

At `0xf055`, the routine calls [the clear helper `0xefde`](LIST-RELEASE-0xefde.md) with the original object. That helper releases non-sentinel nodes, self-links the sentinel and clears `object+4`. The wrapper then calls `0xb26e([object], 0xc)` at `0xf05e`.

Combining the two bodies establishes that the final block is the retained sentinel, not an unidentified descriptor. The wrapper performs no direct field stores, but its callee does; in particular, saying that no field is cleared would be incorrect. `object+0` remains the released sentinel address. The containing object is not directly released, and there is no deletion-flag argument.

## Call evidence

No inbound direct call site appears in the retained census. This does not identify a vtable or prove the routine is unused. Two direct outgoing sites: `0xf055` to `0xefde`, `0xf05e` to `0xb26e`.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) records this exact RVA, binary/body identity, page hash and independent review of both the wrapper and its clear callee. `python tools/check_t120.py` reproduces structural checks. The common boundary gate is separate from semantic acceptance and runs once for all twelve procedures.

## Limits and unknowns

Concrete class identity, ownership convention after destruction and indirect callers remain unknown. A valid sentinel/list is required; no null check is added by this wrapper. The allocator implementation is not reconstructed. No runtime execution or GPU candidate supports these claims.
