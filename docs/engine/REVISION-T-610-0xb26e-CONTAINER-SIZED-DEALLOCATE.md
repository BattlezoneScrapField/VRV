> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb26e`
> Historical page: `CONTAINER-SIZED-DEALLOCATE-0xb26e.md`
> Historical page SHA-256: `5e9a60df3fbfc98615fa4573d99f6851eda961c472a00a8b6f0074e181acc7a7`
> Revision ticket: T-610

# Sized deallocation wrapper at `0xb26e`

31 instructions in a 74-byte body (`FUN_00deb26e`, RVA `0xb26e`, VA `0xdeb26e`). Two stack arguments are the pointer and byte count; plain `ret` leaves caller cleanup. 406 inbound sites across 335 known caller names, plus 17 sites outside retained inventory rows; the complete site/owner list is in the own census. Examples: `0xae30`, `0xaf09`, `0xb187`. 3 callee sites (3 unique): `0xb249`, `0x72e8d`, `0x72e4c`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `bebe3cec0ad28ad18f6ce82efa6a103d71c6d6b242e94f2f8265bcd643fb4408`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb26e.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb26e.json); [capture-bound helpers and imports](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb26e -->

## Contract

Save the pointer into a local. If the unsigned byte count is below `0x1000`, pass the pointer and count directly to `0x72e8d`. Counts at least `0x1000` first call `0xb249(&pointer_local, &size_argument)`, then reload both adjusted values and forward them. There is no pointer-null test in this wrapper.

The retained `0xb249` body adds `0x23` to the byte count, reads an allocation-base candidate from `[pointer-4]`, and requires unsigned `(pointer-allocation_base-4) <= 0x1f`. Failure tail-jumps through the capture's `_invalid_parameter_noinfo_noreturn` import; success replaces the pointer with the allocation base. This supports manually aligned large-block cleanup, not a generic validation of arbitrary input pointers.

`0x72e8d` forwards only its first argument to inventory symbol `free`; the second argument affects the alignment wrapper but is not used by that forwarding body. The prologue stores the global cookie XOR `ebp`; the epilogue calls `0x72e4c` (`__security_check_cookie`) with the reversed XOR. This is stack-cookie instrumentation, not an installed structured-exception frame.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb26e`. It re-hashes and independently decodes this exact body, verifies all 406 measured call sites and three direct callees, checks the unsigned large-block threshold and two address arguments, then re-binds the retained alignment/free/cookie helpers to the same capture bytes. The batch boundary supplies the full gate.

## What remains unknown

- Original allocator traits and linkage are inferred; symbol names are inventory observations, not recovered source declarations.
- Incorrect size can select the wrong allocation representation; a null pointer with a large count reaches `[pointer-4]` inside the adjustment helper. Valid pointer/size pairing is a caller precondition.
- Runtime allocator identity, loaded import destinations and installed-binary equivalence are unobserved. Static import names do not certify the live destination.
- Direct-call census is a lower bound. No GPU candidate contributed to accepted semantics.
