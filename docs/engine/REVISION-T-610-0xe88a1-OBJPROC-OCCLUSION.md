> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe88a1`
> Historical page: `OBJPROC-OCCLUSION-0xe88a1.md`
> Historical page SHA-256: `36b84b84d606cd145b07f3437354d52efb8049aeb293828066fce60c895cd4ae`
> Revision ticket: T-610

# Clamped direction, table scale and occlusion call at `0xe88a1`

A `thiscall` that shares its normalisation with
[OBJPROC-AIM-NORMALISE-0xe5a37.md](OBJPROC-AIM-NORMALISE-0xe5a37.md) and its
radius clear with [OBJPROC-MATRIX-TEST-0xe3ab0.md](OBJPROC-MATRIX-TEST-0xe3ab0.md),
then adds two checks the earlier bodies do not have: a four-entry float table
indexed by a two-bit world field, and a guarded call at `0xf14560`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `7c4118de160ee7b9daa9f9abbd758e262f91b98a70f1621a2a4d1f2b004a209a`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe88a1.txt` (162 lines), census at
`evidence/deep/coverage/scout-t98-0xe88a1.json`.

<!-- procedure-contracts: 0xe88a1 -->

## Contract

#### RVA `0xe88a1` (VA `0xec88a1`) — normalise, scale, test, occlude

**Delta and reciprocal square root.** `0xec88ac` and `0xec88bd` fetch the
`[this + 0xb4]` object's position and the world position. `0xec88ca`..`0xec8905`
form `target - source` and its squared length, clamped by `maxss [0x11fd0a0]`.
`0xec88e2` loads the magic `0x5f375a86`; `0xec8919` multiplies by
`0x11fd1d4`, `0xec8924` halves the integer form and subtracts, and two Newton
steps (`0xec8930`..`0xec8957`) refine the estimate using `0x11fd330`. The result
is scaled by `0x11fd5f8` at `0xec895b`..`0xec8990`.

**Table gate.** `0xec89b2` re-fetches the world position and adds the scaled
components into `[ebp - 0x28]`. `0xec89c4` extracts
`index = ([world + 0x46c] >> 8) & 3` and `0xec89e9` loads
`[[world + 0x478] + index * 4 + 0x2e2c]`. When that float is above
`0x11fd04c`, `0xec8a0e` calls `0xec40aa` with the vector at `[ebp - 0x1c]`.

**Tests.** `0xec8a19` calls `0xec5476(this, &[ebp - 0x1c])`;
`0xec8a33` calls `0xe8344a(world, [this + 0xb8], &[ebp - 0x28], &[ebp - 0x1c], 0)`;
`0xec8a47` calls `0xe82a06`; `0xec8a62` calls `0xec5634(this, …)`.

**Failure constants.** When the accumulated flag is clear, `0xec8a6e` reads the
same two-bit field and stores `0x3f400000` (0.75) for index `1` and
`0x3f000000` (0.5) for index `0` into `[world + 0x71c]`.

**Occlusion.** `0xec8a9a` compares `0x11fd6b8` with the *original* squared
length kept at `[ebp - 0x10]`. Below the threshold, with `[this + 0xb4]`
non-zero, the body calls the virtual slots `+0xd0` and `+0xcc`. Only when
`+0xd0` is false, `+0xcc` is true, `[… + 0x590] != 2`,
`[[world] + 0x36c] > 0x11fd4d0` and `[world + 0x4b8]` is non-zero does
`0xec8af5` call `0xf14560` with `ecx = [world + 0x4b8]`.

## What remains unknown

- The float table at `[[world + 0x478] + 0x2e2c]` has four entries by
  construction; what its values select is not established.
- `0xec40aa` modifies a vector in place; the modification is not recovered.
- The virtual slots `+0xd0` and `+0xcc` are used as two predicates here, but the
  interface they belong to is outside the batch.
- The pair `[world + 0x36c]` and `[world + 0x4b8]` guards the final call; both
  fields are measured, neither is named.
- No gameplay effect is claimed.
