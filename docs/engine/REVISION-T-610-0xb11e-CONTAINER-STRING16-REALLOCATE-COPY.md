> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xb11e`
> Historical page: `CONTAINER-STRING16-REALLOCATE-COPY-0xb11e.md`
> Historical page SHA-256: `5cb165b565eb2db20ce518703c22e2d129636c7be2b94a5f16c65bcf81bdcbb0`
> Revision ticket: T-610

# Two-byte string-like reallocation and copy at `0xb11e`

52 instructions in a 128-byte body (`FUN_00deb11e`, RVA `0xb11e`, VA `0xdeb11e`). `ecx` is the object; stack argument 1 is the new count, argument 3 the source pointer; argument 2 is unused in this retained body. `ret 0xc` removes all three. 1 inbound site: `0xb1e4`. 4 callee sites (4 unique): `0xb073`, `0xb0ff`, `0xb26e`, `0xb067`. One additional indirect call uses import slot `0x11335f8`.

Capture `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000`.
Body SHA-256: `bf5cfd716f7ffa9890e6fabcfa738a36b964b32653dc38ae7d3b7637ccd8330c`.
[Retained instructions](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0xb11e.txt); [own census](../../../../_BZ_REA/evidence/deep/coverage/scout-T-114-0xb11e.json); [capture-bound helper/import context](../../../../_BZ_REA/evidence/deep/coverage/t114-helper-context.json).

<!-- procedure-contracts: 0xb11e -->

## Contract

Unsigned counts above `0x7ffffffe` call `0xb067`, whose retained body supplies `string too long` to the capture's `std::_Xlength_error` import. The accepted-count path saves old capacity `[ecx+0x14]`, asks `0xb073` for new capacity, then asks `0xb0ff` to allocate capacity plus one two-byte unit. The helper context shows `0xb073` rounds the requested count with `or 7`, chooses at least the old capacity plus its half when safe, and caps at `0x7ffffffe`; `0xb0ff` scales the allocation count by two.

After allocation, publish new capacity at `+0x14` and requested count at `+0x10`. Call the capture's `memcpy` import at `0x11335f8` with `(new_buffer, source_argument_3, 2*count)`. Write a zero word at `new_buffer+2*count`. If saved old capacity is at least 8, release the old pointer from `[object]` through `0xb26e(old_pointer, 2*old_capacity+2)`. Finally store `new_buffer` at `[object]` and return the object pointer.

The old allocation is released only after the source bytes are copied. Capacity below 8 selects the no-deallocation path, consistent with a seven-unit inline buffer; the exact C++ string specialization is not established by that layout alone.

## Acceptance

Independent page check: `python tools/_t114_review.py --rva 0xb11e`. It binds the exact row, independently re-decodes all 52 instructions, checks the four direct targets and one indirect import slot, then verifies the unsigned length guard, third-argument provenance, two-byte copy/terminator and old-capacity threshold. Whole-corpus validation runs once at the family boundary.

## What remains unknown

- Source type, character encoding, unused argument role and original symbol remain unknown. Two-byte units do not by themselves prove `wchar_t` or UTF-16.
- Valid readable source and valid object storage are required. There is no local source-null check or allocation-null recovery.
- Published count/capacity precede `memcpy`; exception safety and actual allocator behavior are not established by this static body.
- Capture-only evidence; direct-caller census is a lower bound. No GPU candidate or installed-runtime claim is accepted.
