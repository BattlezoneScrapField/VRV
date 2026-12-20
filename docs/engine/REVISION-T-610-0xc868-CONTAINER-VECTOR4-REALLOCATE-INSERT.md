> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xc868`
> Historical page: `CONTAINER-VECTOR4-REALLOCATE-INSERT-0xc868.md`
> Historical page SHA-256: `e90cf51e1d664f26c63556c08546a5181fda03eabd6080f8745873b1800c5366`
> Revision ticket: T-610

# Four-byte vector-like reallocate insertion at `0xc868`

101 instructions in a 249-byte body (`FUN_00dec868`, RVA `0xc868`, VA `0xdec868`). `ecx` supplies base/end/limit; two stack arguments are insertion position and a pointer to one dword; `ret 8` removes them. 14 inbound sites across 11 known caller names, plus 2 sites outside retained inventory rows; examples `0xc9a4`, `0x16725`, `0x20bbf`. 3 callee sites (3 unique): `0xb0d9`, `0xb26e`, `0xae90`. Three indirect call instructions use the capture's `memmove` slot `0x11335fc`; an execution chooses one append call or two interior-insertion calls.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `aefc8effc1cb5cd761eaa56cd34acb1b1ad6f7106b5d9655fd51024ffb850fa5`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xc868.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xc868.json); [import/allocation and caller context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xc868 -->

## Contract

Compute old size `(end-base)>>2` and raw position offset `position-base`. If size equals `0x3fffffff`, call `0xae90` with the captured vector length-error diagnostic. Required size is old size plus one. Choose `max(required, capacity+capacity/2)` when addition stays under the same maximum; otherwise choose required. Allocation byte count is four times chosen capacity, with `0xffffffff` substituted for an out-of-range count before `0xb0d9`.

After allocation, mask the insertion offset with `0xfffffffc`, load the supplied dword and store it at `new_buffer+masked_offset` before moving old data. If position equals old end, `memmove(new_buffer, old_base, old_end-old_base)`. Otherwise move the prefix of raw length `position-old_base`, then move the suffix from position to `new_buffer+masked_offset+4` with length `old_end-position`. The import table binds the slot to `memmove`; the two interior calls are scheduled through the loaded register `esi`.

Only after the moves, deallocate nonnull old storage via `0xb26e(old_base, (old_limit-old_base) & 0xfffffffc)`. Publish new base, end for required size and limit for chosen allocation. Return `new_base+masked_offset`, the inserted slot for a valid aligned position. Retained append callers invoke this path when end equals limit. Interior insertion is supported; retained caller windows demonstrate append only.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xc868`. It independently decodes all 101 instructions, binds direct sites and indirect import, verifies the four-byte limits, inserted-value-before-moves ordering, one-versus-two move branches, release-after-copy and returned offset. Caller windows and import declarations retain separate capture bindings. Full validation runs once at the twelve-page boundary.

## What remains unknown

- Actual element/source-container type and allocator exception behavior remain unknown. Four-byte raw copying does not prove object lifetime semantics.
- Position must be aligned and lie in `[base,end]`. Masking only the inserted slot does not validate raw prefix/suffix lengths; a malformed position can produce invalid moves.
- No local source-null check or allocation-null recovery exists. Loading the inserted value before releasing old storage supports a source alias, but runtime behavior is not observed.
- Direct-call census is a lower bound; static captured imports do not establish loaded targets. No GPU claim is accepted.
