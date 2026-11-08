# Composite vector/list teardown at `0xb3a6`

20 instructions in a 47-byte body (`FUN_00deb3a6`, RVA `0xb3a6`, VA `0xdeb3a6`). `ecx` supplies the composite object. 3 inbound sites across 2 recorded caller names; the complete list is in the own census. 1 direct callee site: `0xb26e`. A separate tail jump reaches `0xb42d`; that edge is not counted as a direct call.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb3a6.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb3a6.json); [shared helper context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb3a6 -->

## Contract

The first subobject uses base/end/limit fields at `+0xc`, `+0x10`, `+0x14`. If base is nonzero, call `0xb26e(base, (limit-base) & 0xfffffffc)`, then clear all three fields. If base is zero, those fields remain unchanged.

After either branch, set `ecx=object+4`, restore the saved register and tail-jump to `0xb42d` at VA `0xdeb3d0`. That sibling tears down a sentinel-linked list-like object. Thus a null vector base does not skip the second subobject's cleanup, and the caller's return is performed by the tail target rather than a `ret` in this body.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb3a6`. It re-binds exact row and body bytes, verifies three direct inbound sites and one direct cleanup call, then checks the conditional three-field reset and unconditional `object+4` tail jump. The sibling page documents the tail target separately. Full validation runs once at the family boundary.

## What remains unknown

- Source class, field names, vector element type and list payload type are inferred from layout and operations only.
- The second subobject must be valid even when vector base is null. No list-head null guard exists in the tail target.
- Static call census excludes the tail edge and indirect calls; it does not establish full reachability.
- Capture-only analysis; no installed-runtime behavior or GPU candidate is accepted as semantics.
