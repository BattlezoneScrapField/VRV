> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a754a`
> Historical page: `OBJPROC-RECORD-BUILD-0x1a754a.md`
> Historical page SHA-256: `62e63a6a1378f93d748100cfbac2013d051aea7f5139c74dbf270fa1bda80ef4`
> Revision ticket: T-610

# Fifteen-entry record builder at `0x1a754a`

The largest body of the batch (1,647 bytes, 389 instructions, twelve indirect
calls) and the only one that reads the `0x65edc20` entry array. It walks fifteen
`0x70`-byte entries, converts each entry's byte fields and two optional
descriptors into floats, blends positions through a per-entry alpha, transforms
four vectors by a 4x4 matrix and writes two output streams.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `508c786afb780b438dd6df51830b93a45e7b79161122a20f38c5763d49a7607d`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a754a.txt` (389 lines), census at
`evidence/deep/coverage/scout-t100-0x1a754a.json`.

<!-- procedure-contracts: 0x1a754a -->

## Contract

#### RVA `0x1a754a` (VA `0xf8754a`) — fifteen entries, two descriptors, two outputs

**Calling convention.** The body is a frame-pointer thunk: `ebx` saves the
caller stack, `ECX` is stored at `[ebp-0x44]` and `EDX` at `[ebp-0x48]`
(`0xf8754a`–`0xf87581`). Both are advanced as output cursors (`+0x20` and
`+0x10` per iteration).

**Entry loop.** `esi` steps from `0` by `0x70` while below `0x690`, so the loop
covers fifteen entries based at `0x65edc20` (`0xf87584`, `0xf87b9a`).

**Alpha.** Two bytes of the entry — `[entry+0x2b]` and `[entry+3]` — are
converted to float. The body computes a blend factor
`byte / (byte + other * (255 - byte) / 255 + 1)` and stores it at
`[ebp-0x3c]` (`0xf87584`–`0xf875cd`); the same factor weights the position
differences later.

**Descriptor colours.** `[entry+4]` is a descriptor; when non-null, its bytes
`+0x74`, `+0x75`, `+0x76`, `+0x77` are converted to floats (scaled by `1/255`)
into `[ebp-0x28..-0x1c]`; `[entry+0x2c]` is a second descriptor handled the same
way into `[ebp-0x38..-0x2c]` (`0xf875d7`–`0xf87799`). A missing descriptor keeps
the previous values.

**Matrix.** `[entry+0x218]` is copied as sixteen floats into `[ebp-0xa0]` when
`[0x65edbf8]` is non-null; otherwise the identity block at `0x11fdf40` is used
(`0xf87799`–`0xf877cf`).

**Blend and transform.** Position differences are weighted by the alpha factor
and added back, then four vectors are transformed by the matrix with
`0xf87812`–`0xf879dc`. The two output cursors receive `0x70` bytes per entry:
four 16-byte writes at the first cursor, four at `cursor+0x20`, and four at the
second cursor (`0xf87b5b`–`0xf87b90`).

## What remains unknown

- The entry array at `0x65edc20` and the `0x70` stride are measured; the entry's
  owner and lifetime are not.
- The two output streams are written but not read here; their consumers are
  outside the batch.
- The descriptor bytes `+0x74..+0x77` are treated as colour; the field names are
  not established.
- `0xdee881` and the twelve indirect calls are unnamed; the indirect slots are
  used as conversion helpers, not proven APIs.
- The meaning of the alpha ratio and of the fifteen-entry bound is not settled.
