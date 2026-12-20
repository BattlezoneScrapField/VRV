> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb42d`
> Historical page: `CONTAINER-LIST16-TEARDOWN-0xb42d.md`
> Historical page SHA-256: `6d6cd4f38ee487e2d354a81546d9b8a0d32f3ddeca73fbd5c513b6a8f9091524`
> Revision ticket: T-610

# Sixteen-byte sentinel-list teardown at `0xb42d`

30 instructions in a 58-byte body (`FUN_00deb42d`, RVA `0xb42d`, VA `0xdeb42d`). `ecx` supplies a head/count object. No inbound sites in the direct-call census; the sibling `0xb3a6` has an observed tail jump here. 2 callee sites (1 unique): `0xb26e` at VA `0xdeb44b` and VA `0xdeb45e`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `1e7a9738a58a95809345adc69b29bd5cadbb331302caeeecadc26087cec71055`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb42d.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb42d.json); [shared helper context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb42d -->

## Contract

Read sentinel `head=[object]` and first node `[head]`. Before traversing, set `[head]=head`, `[head+4]=head` and `[object+4]=0`. Walk the saved old forward chain until it reaches the sentinel: save `[node]`, call `0xb26e(node, 0x10)`, then advance to the saved successor. Finally call `0xb26e(head, 0x10)` even when the chain was already empty.

There is no payload destructor call. The two static call sites distinguish repeated ordinary-node deallocation from the final sentinel deallocation; runtime call count depends on list length. The object's head field is not cleared after freeing the sentinel, so this is destruction-like teardown, not a reusable empty-list reset.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb42d`. It independently decodes all 30 instructions, verifies two direct call sites to one target and the observed tail entry, then checks sentinel self-links, zero count, successor preservation, the node loop and final sentinel release. No direct inbound sites does not mean unreachable. The full boundary gate runs once for the family.

## What remains unknown

- Node payload and original source container remain unknown; only sixteen-byte release size and two link offsets are observed.
- Valid nonnull sentinel and a finite chain ending at it are caller preconditions. Null, corrupt or cyclic chains are not defended here.
- Head remains dangling after completion; repeated use is not established safe. No caller-independent exception guarantee is claimed.
- Static capture evidence only. Indirect entry points and live behavior remain unobserved. No GPU candidate is accepted.
