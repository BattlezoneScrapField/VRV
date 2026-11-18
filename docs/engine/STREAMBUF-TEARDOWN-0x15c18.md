# Owned stream-buffer teardown at `0x15c18`

`FUN_00df5c18`, RVA `0x15c18`, VA `0x00df5c18`: 106 bytes, 42 instructions. `ECX` supplies the object. The body ends in an indirect tail jump rather than a local `ret`.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `fc8b699a7c89588ab22b886d452e9187984c8fa8bb1d490fb159582ad3313a63`.

Evidence: [disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x15c18.txt), [census](../../../../_BZ_REA/evidence/deep/coverage/scout-t120-0x15c18.json), [captured base-destructor import](../../../../_BZ_REA/evidence/deep/coverage/support-t120.json).

<!-- procedure-contracts: 0x15c18 -->

## Observed contract

At `0x15c1f`, set the object's first word to VA `0x01192e58`, consistent with a vtable store. If ownership flag `1` in `object+0x3c` is set, derive the allocation end from the indirect stream-buffer fields:

- If `*[object+0x20]` is nonzero, end is that put-position plus `*[object+0x30]`.
- Otherwise end is `*[object+0x1c] + *[object+0x2c]`.

Read begin from `*[object+0xc]`, then call `0xb26e(begin, end-begin)` at `0x15c4b`. If flag `1` was clear, no storage release occurs. The owned path has no additional null-begin test.

Regardless of ownership, zero the pointees of all six fields at offsets `+0xc`, `+0x1c`, `+0x2c`, `+0x10`, `+0x20`, `+0x30`. The pointers stored in those object fields are not themselves zeroed. Clear only flag bit `1`, preserving the other bits, and zero `object+0x38`.

Finally restore `ECX` to the object and tail-jump through VA `0x01133334`, identified in the capture import table as `MSVCP140.dll!std::basic_streambuf<char>::~basic_streambuf`. This supports a derived stream-buffer destructor interpretation; the body does not directly release the containing object.

## Call evidence

Four incoming direct sites: `0x1576a` (`FUN_00df5749`), `0x15cb0` (`FUN_00df5caa`), `0x30440` (`FUN_00e1041f`), `0x38bdd` (`FUN_00e18bbc`). One outgoing direct call, `0x15c4b` to `0xb26e`, plus the indirect base-destructor tail jump at `0x15c7c`. Counting only direct calls would miss that final effect.

## Acceptance

[T-120 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t120.json) binds this page, body, import evidence and independent review. `python tools/check_t120.py` reproduces structural checks. One full boundary gate covers the twelve procedures.

## Limits and unknowns

The exact derived class/vtable identity and effects inside the imported destructor remain outside this body. The six pointer fields must reference valid writable storage. No runtime destructor invocation, ownership proof for arbitrary objects or GPU semantic evidence is claimed.
