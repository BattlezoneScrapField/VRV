> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x14bb7`
> Historical page: `RING-BAND-CLOSED-0x14bb7.md`
> Historical page SHA-256: `624232d9bdd33e3f673cf682a51a0a2de625a74f987dead9f451b178f97e0ec2`
> Revision ticket: T-610

# Closed ring band at `0x14bb7`

442 instructions in a 1633-byte body (`FUN_00df4bb7`, VA `0x00df4bb7`), `ret 0x14`:
five dword arguments, a 184-byte frame, six indirect calls and one conditional
backward jump. This is the largest body in the family and the only one that closes
the ring: it emits both band edges per step through slot `+8`, then four cap points,
then one band through slot `+0x38` with a `2π` arc.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `a90861e704501346d339bdcc29bd33eb550b5b9a74be5b0ee21602fb87a76a2a`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x14bb7.txt`
(442 lines), census at `evidence/deep/coverage/scout-t107-0x14bb7.json`.

<!-- procedure-contracts: 0x14bb7 -->

## Contract

**Frame vectors.** The plane basis comes from the sixteen-float block at
`[ebp+0x14]` (`edi`) and its last row is copied to `[esp+0x50]` at `0xdf4bfb`. Four
stack vectors are laid out in the plane: the radius `[ebp+8]` at the swept component
(`0xdf4c0f`, `0xdf4c65`, `0xdf4c91`), and the half width `[ebp+0xc] * 0.5`
(`mulss` with `0.5` at `0x11fd1d4`, `0xdf4c23`) at the perpendicular component in both
signs (`0xdf4c3d`, `0xdf4c43`–`0xdf4c56`).

**Sweep.** `add esi, 0x1e` / `cmp esi, 0x168` / `jl 0xdf4c6e`
(`0xdf4d72`–`0xdf4d7b`): twelve steps of 30°. `0x111727f` (`0xdf4c83`) and
`0x11172a0` (`0xdf4ca0`) are evaluated per step, each scaled by the radius
(`0xdf4c88`, `0xdf4ca5`), after `mulss` by `0.017453` (`0x11fd100`, `0xdf4c75`).

**Two edges per step.** Both sign variants of the half width are transformed by the
basis rows of `edi` and submitted together by one `call dword ptr [eax+8]` at
`0xdf4d6f`: the first point is built at `0xdf4cca`–`0xdf4d30`, the second at
`0xdf4d13`–`0xdf4d6a`, and both pointers are pushed at `0xdf4cde`/`0xdf4ce6`.

**Caps.** After the sweep four further `call dword ptr [eax+8]` follow at `0xdf4e5a`,
`0xdf4f1d`, `0xdf4fde` and `0xdf50a1`. Their points are formed as `addps` and
`subps` combinations of the stored radius vector with the half width, each passed
through the magnitude mask `0x11fdc60` and the sign mask `0x11ff180`
(`0xdf4d86`–`0xdf4dbb`, `0xdf4e5d`–`0xdf4e77`, `0xdf4f20`–`0xdf4f41`). The fourth row
of the basis is added to every point (`0xdf4d25`, `0xdf4d65`, `0xdf4e1e`,
`0xdf4e50`, `0xdf4ed7`, `0xdf4f13`).

**Band.** `call dword ptr [eax+0x38]` at `0xdf51ff` receives the block whose last
dword is `0x40c90fdb` = `6.2831855` (2π) at `0xdf515f`, the radius twice
(`0xdf51dc`–`0xdf51e7`) and a zero (`0xdf5173`); the separated point is the
magnitude-masked `subps` of two transformed rows (`0xdf51d9`–`0xdf5201`).
`0x41200000` = `10.0` is used once in the same post-loop phase (`0xdf4e...`).

**Plane selection.** `lea eax, [esi + 1]` / `idiv` by 3 and `lea eax, [esi + 2]` /
`idiv` by 3 (`0xdf4bdf`–`0xdf4c1c`) rotate the swept component into the plane named by
`[ebp+0x10]`; `[ebp+0x18]` is passed through to every slot call (`0xdf4bd1`,
`0xdf4cbd`).

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0x14`. Only caller in the inventory
is `FUN_00ed63ce` (RVA `0xf642a`).

## What remains unknown

- What slots `+8` and `+0x38` do with the points is outside this body.
- The trig callees are identified by pattern and by the π/180 constant, not by name.
- The four cap points are counted, not named: the body proves they pair the stored
  radius vector with the ±half-width vector, not which corner of the band each one
  becomes on screen.
- `10.0` appears once in the post-loop phase; whether it is a height or a texture
  coordinate is not decided here.
