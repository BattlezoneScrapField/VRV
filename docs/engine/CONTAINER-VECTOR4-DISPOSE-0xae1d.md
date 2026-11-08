# Four-byte storage disposal at `0xae1d`

18 instructions in a 38-byte body (`FUN_00deae1d`, RVA `0xae1d`, VA `0xdeae1d`). `ecx` supplies the three-field object. 6 inbound sites, including `0x3e001`, `0x65e7d` and `0x25afbf`; full site/owner census below. 1 callee site: `0xb26e`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`. Body SHA-256 `966af0462c34e5fd401bdda5f2e45b7a0f0a410aeba23d6de538811ae41ac76d`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xae1d.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xae1d.json); [shared helper context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xae1d -->

## Contract

Let `p=[ecx]`, `end=[ecx+4]`, `limit=[ecx+8]`. If `p==0`, the body returns without changing any of the three fields. Otherwise it calls `0xb26e(p, (limit-p) & 0xfffffffc)`, then clears all three fields. The logical end does not participate in the deallocation size. The mask discards the low two bits; a four-byte contiguous-storage interpretation is inferred, not a recovered element type.

The only deallocation call is at VA `0xdeae30`. The null branch goes directly to the return sequence at VA `0xdeae41`, bypassing the zero stores. There is no per-element traversal, object deletion or null validation inside the helper call.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xae1d`. It re-hashes the carrier and body, independently decodes all 18 instructions, checks the exact inventory start, caller/callee accounting, page references and the null-branch/deallocate/clear sequence. The family boundary gate runs once for all twelve pages, not once for this helper.

## What remains unknown

- Source container and element types, allocation ownership and original symbol are not established.
- Null storage with nonzero end/limit is left unchanged. Correct ordered, aligned storage is a caller precondition; this procedure does not enforce it.
- Direct inbound sites are a static linear-sweep lower bound; indirect calls and tail branches are not counted as direct calls.
- Static capture only; no installed-executable equivalence or live behavior claimed. No GPU candidate contributed to accepted semantics.
