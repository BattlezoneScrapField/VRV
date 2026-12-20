> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe678e`
> Historical page: `OBJPROC-BLEND-TEST-0xe678e.md`
> Historical page SHA-256: `b5030542734703027526fc84d08deabfc75d55f834ddbf8b42dd98fd854bce6e`
> Revision ticket: T-610

# Blended offset with a scaled basis at `0xe678e`

A `thiscall` with no arguments and no return value. The body takes a time-like
value from `[this + 0xc0]`, clamps it against `[this + 0xd8]`, blends a
world × local product by the difference between `[this + 0x6c]` and that value,
adds the world `+0x80` triple, and runs the family's four-call test sequence
with an extra byte gate at `[[world + 0x478] + 0x33c9]`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1ca33a62400b4b8fe6297011b11951a69ed0a1566cd56349741027625e265d26`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe678e.txt` (129 lines), census at
`evidence/deep/coverage/scout-t98-0xe678e.json`.

<!-- procedure-contracts: 0xe678e -->

## Contract

#### RVA `0xe678e` (VA `0xec678e`) — blend, scale, test

**Blend term.** `0xec6799` loads `[this + 0xc0]`; when it is non-zero,
`0xec67a6` calls `0xfe4b7d` and subtracts `0x11fd478` from the returned float,
then clamps with `minss [this + 0xd8]`. When the dword is zero the body uses
`[this + 0xd8]` directly (`0xec67c0`). The result is held in `xmm4`.

**Product and scale.** `0xec67c8`..`0xec6846` composes the world rows
`[world + 0x50]`..`[world + 0x78]` with the local rows `[this + 0x70]`..
`[this + 0x78]` into three floats at `[ebp - 0x28]`..`[ebp - 0x20]`, exactly as
[OBJPROC-MATRIX-TEST-0xe3ab0.md](OBJPROC-MATRIX-TEST-0xe3ab0.md) does.
`0xec684a` computes `scale = [this + 0x6c] - xmm4` and multiplies the three
components by it; `0xec6864`..`0xec689d` then adds the world `+0x80`, `+0x84`,
`+0x88` triple, producing the point spread across `[ebp - 0x1c]`,
`[ebp - 0x18]`, `[ebp - 0x10]`, `[ebp - 0xc]`, `[ebp - 8]`, `[ebp - 0x14]`.

**First test.** `0xec68a2` calls `0xec5476(this, &[ebp - 0x10])` and keeps the
byte in `bl`.

**Byte gate.** `0xec68af` loads `[world + 0x478]` and tests
`[[…] + 0x33c9]`. Only when that byte is non-zero are `0xe8344a`
(`0xec68ce`, with `[this + 0xb8]`) and `0xe82a06` (`0xec68e2`) called and their
results OR-ed into `bl`.

**Second test.** `0xec68ff` calls `0xec5634(this, &[ebp - 0x28], &[ebp - 0x1c],
&[ebp - 0x10], bl)`.

**Radius clear.** `0xec6904`..`0xec6925` squares `[this + 0x4c]`..`+0x54`, takes
the square root through `[0x11337d8]` and compares it with `0x11fd520`. When the
radius is below that threshold *and* `[0x11fd478]` is above
`[[this + 0x14] + 0x36c]`, `0xec695e` and `0xec6965` clear `[world + 0x71c]`
and `[world + 0x718]`.

**Tail.** `0xec696e` calls `0xec3c32(this)`.

## What remains unknown

- `0xfe4b7d` is called with `[this + 0xc0]` and returns a float; its meaning is
  not established, so "time-like" is an inference from the subtraction and the
  clamp, not a recovered fact.
- `[this + 0x6c]` and `[this + 0xd8]` are only measured as the two ends of the
  blend.
- The byte `[[world + 0x478] + 0x33c9]` gates two of the four tests; what it
  switches is not known.
- The second condition of the radius clear (`0x11fd478` versus `[world + 0x36c]`)
  is measured exactly but not interpreted.
- No gameplay effect is claimed.
