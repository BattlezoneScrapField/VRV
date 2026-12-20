> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb2b8`
> Historical page: `CONTAINER-STRING16-TIDY-0xb2b8.md`
> Historical page SHA-256: `3ac7195a50cd2207d2dd60823832f686e9b251252fbb3c2b055d5f32e3da7107`
> Revision ticket: T-610

# Two-byte inline-buffer tidy at `0xb2b8`

17 instructions in a 46-byte body (inventory name `FID_conflict:_Tidy_deallocate`, RVA `0xb2b8`, VA `0xdeb2b8`). `ecx` supplies the object. 70 inbound sites across 45 known caller names, plus 6 sites outside retained inventory rows; the complete site list is in the own census. 1 callee site: `0xb26e`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `32e5edf3b2c009c9fdd12a914272113938dbb010496326ce1be3b6b3670fef27`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb2b8.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb2b8.json); [deallocation helper context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb2b8 -->

## Contract

Read capacity from `+0x14`. If its unsigned value is at least 8, call `0xb26e([object], 2*capacity+2)`. Regardless of that branch, clear the dword at `+0x10`, set the dword at `+0x14` to 7, and write a zero word at the start of the object.

The small-capacity branch skips only heap cleanup. Reset to seven two-byte units and a zero word supports a small-buffer string-like representation. It does not identify a source character type or prove an encoding. Only the first word of the inline area is cleared; the full pointer-sized storage is not zeroed.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb2b8`. It binds the conflict-bearing inventory identity, independently decodes the body, checks seventy inbound sites and the direct cleanup target, then verifies `capacity >= 8`, the scaled cleanup size and unconditional mixed-width reset. The full family gate is shared.

## What remains unknown

- The `FID_conflict:` prefix explicitly prevents treating the tentative `_Tidy_deallocate` name as an unambiguous original symbol.
- Valid capacity/pointer pairing and object lifetime are caller obligations. The heap branch has no local pointer-null check.
- Source string specialization and encoding remain inferred or unknown; stale bytes after the leading zero word remain.
- Static capture only; caller count covers direct calls. No GPU-generated claim is accepted as semantics.
