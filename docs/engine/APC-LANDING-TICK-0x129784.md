# APC landing tick — hover movement, landing clamp and sound emission: `0x129784`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is the second virtual slot of the engine's APC (armoured personnel carrier) class: a per-frame
*hover/landing tick* that damps the craft's vertical velocity toward the sampled ground height,
rebuilds the three-axis velocity from the orientation basis, clamps the pitch/yaw/roll rates against
the terrain record, and then hands the frame to four follow-up passes.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x129784.txt` (361 lines),
census record at `evidence/deep/coverage/scout-t72-0x129784.json`.
Regenerate both with `python evidence/deep/coverage/scout-t72-capture.py`.

<!-- procedure-contracts: 0x129784 -->

## Contract

#### `0x129784` — APC hover/landing tick (1,746 bytes)

Inventory name `FUN_00f09784`; body SHA-256
`807a21f993b7d312f295f635f552ecdc385efe85b666c262c6496a8c176e18cd`;
361 decoded instructions over 1,746 bytes (every byte decodes — no undecoded remainder); 8 `call`
instructions over 6 distinct direct targets and no indirect site; 19 conditional jumps, 9 direct
jumps, one bare `ret 4`. No string operand and 21 data references. **No direct caller anywhere in
the image**: the call graph carries no reference to `0x129784`, so the body is reachable only through its
vtable. That is the same shape as a virtual per-frame update.

**Owning class (pinned).** The vtable head is the `0x11994f0` in `.rdata` (RVA `0x3b94f0`) and this
body is its entry `[2]` — the same slot index the destructor's `0x119fd8c` table uses for the
base-class tick. Three constructor-shaped bodies write the head to `[obj + 0]`:
`0x129f0c` (`FUN_00f09edb`), `0x129fbd` (`FUN_00f09f95`) and `0x1283ab` (`FUN_00f0839b`), each
`mov dword ptr [esi], 0x11994f0` followed by class setup. One dword before the head, at
`0x11994ec`, sits the Complete Object Locator `0x12049a0`; its `TypeDescriptor` is `0x125b8d8`,
whose decorated name is `.?AVAPC@@`, and its Class Hierarchy Descriptor (`0x1204990`) records
**nine** base-class entries. The hierarchy, innermost first, is
`APC → HoverCraft → Craft → GameObject → ENTITY → MeshEnt → MeshObj → FamilyNode → RootObj`.
The string block that ends one dword before the locator (`.rdata` RVA `0x3b93xx`–`0x3b94e8`) carries
the class's own file literal `e:\bigboat\bz2\source\fun3d\apc.cpp`, the build stamp
`Wed May  8 12:04:14 2019`, and the ODF parameter names `IsoldierCount`, `EsoldierCount`,
`SoldierHandles`, `nextSoldierDelay`, `nextSoldierAngle`, `nextReturnTimer`, `DeployOnLanding`,
`undeployTimeout`. The destructor path instead installs `0x119fd8c`, whose own locator resolves to
`.?AVHoverCraft@@` with the eight-entry chain `HoverCraft → Craft → … → RootObj`; the two tables share
slot `[1]` (`0xdee3b5`, a scalar-deleting destructor) and slot `[2]` differs (`0xf09784` here,
`0xf3db65` in the base table), which is exactly an override of the base's per-frame tick. So the class
is `APC`, directly derived from `HoverCraft` in a deep engine hierarchy, the body is its overriding
tick, and `FUN_00f3db65` is the base tick this body falls back to (`0x1297be`).

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the owning APC record, saved to
`ESI` at `0x12978e`. One stack argument at `[ebp + 8]` is the per-frame context; its first dword
`[arg0]` is the float delta time (`movss xmm6, [eax]` at `0x129791`, spilled to `[ebp-8]`), and the
pointer is passed on to all four follow-up passes. The frame is `sub esp, 0x24`; `EDI` carries the
world record `[esi + 0x478]` (`0x12979a`), which every terrain read in the body goes through. No
stack cookie is set up this body (`0x123c034` is not referenced).

**Entry gate (pinned).** `0x1297a0`–`0x1297c3`: `cmp byte ptr [edi + 0x45ca], 0` / `je` and
`cmp dword ptr [esi + 0x590], 0` / `jne` form a two-test early-out. When the world record's
`+0x45ca` byte is non-zero *and* the state word `+0x590` is zero, the body skips the whole movement
chain: it calls `FUN_00f09218(this, arg0)` and then `FUN_00f3db65(this, arg0)` — the base HoverCraft
tick — and jumps straight to the common exit at `0x129e50`. Otherwise the movement path runs.

**Vertical damping (pinned).** `0x1297c8`–`0x1298be`. `xmm6` is the delta time; `xmm5` is
`[esi + 0x710]` (the previous vertical snapshot) and `xmm2`/`xmm4` are `[esi + 0x718]`/`[esi + 0x71c]`.
The body forms `xmm3 = delta * 5.0` (`0x11fd520`) and walks three accumulator triples through a
one-pole filter `acc += (target − acc) * (delta * 5.0)`: `+0x8a4`, `+0x8a8` and `+0x8ac` are updated
against `[esi + 0x8a4]`/`[esi + 0x8a8]`/`[esi + 0x8ac]`. It simultaneously accumulates pitch:
`xmm4 = ([esi + 0x88c] − [esi + 0x888]) * min(xmm4·xmm4, 1.0) + [esi + 0x888]` (`minss` against the
`1.0` at `0x11fd27c`), then `+0x898` is filtered by `xmm5·xmm5·0.5 + xmm2` (`0.5` at `0x11fd1d4`).
`or dword ptr [esi + 0xfc], 5` at `0x1297ea` sets two low flags on every movement frame.

**Landing clamp (pinned).** `0x1298c0`–`0x1298fd`. When the accumulated pitch exceeds `0.0`
(`comiss` against `0x11fd04c`), the body reads `[esi + 0x330]` and scales it down by the accumulated
value (`divss`), subtracting the result from `xmm5`; the difference is clamped to at least the `-1.0`
at `0x11fd824` (`comiss` / `jbe` / `movaps`, reinstating `-1.0`) or to at most `1.0` (`minss` at
`0x1298e5`). The clamped value then multiplies `[esi + 0x890]·delta` and is added into `[esi + 0x330]`,
which is the landing-rate accumulator.

**Velocity from the basis (pinned).** `0x129905`–`0x129975`. The body rebuilds the velocity triple
`+0x32c`/`+0x334` from the orientation basis `[esi + 0x50]`…`[esi + 0x78]` and the yaw/roll
accumulators `+0x858`/`+0x85c`: it rotates `([esi + 0x32c], [esi + 0x334])` by the delta-scaled
`+0x858` (two `mulss`/`subss`/`addss` pairs at `0x129920`–`0x12994b`), then adds the lateral terms
`[esi + 0x74]·k` and `[esi + 0x54]·k` where `k = delta·[esi + 0x85c]`. `xorps xmm2, xmm2` at
`0x129975` zeroes a register for the following sign test.

**Terrain-sample loop (pinned).** `0x129980`–`0x129ae6`. The body reads `[esi + 0x894]`, and when
that is negative (`comiss 0.0, xmm0` / `jbe`) it flips the delta-scaled value by
`xorps xmm1, [0x11ff180]` (`-0.0`) into the `[ebp-0x18]` slot. It then calls `FUN_01051b54` at
`0x1299ca` with `ECX = &[ebp-0xc]` (a point out-parameter), `xmm0/xmm1/xmm2 = [esi + 0x80]`,
`[esi + 0x84]`, `[esi + 0x88]` (the world position), and `push [edi + 0x45c9]` (the world record's
subsampling selector byte) — a world-position → sampled-height query. The sampled height in
`[ebp-0xc]` is stored to `[ebp-4]`. The loop at `0x129a5f`–`0x129ae6` walks `[esi + 0x590]` times
(one to three iterations), each time re-reading `[edi + 0x36f0]`/`[edi + 0x36f4]` (the pair selected
by the sign of the previously sampled height), `[edi + 0x36f8]`, and re-calling `FUN_01051b54`; the
maximum sampled height is kept in `[ebp-4]` by `maxss` at `0x129aba` and the accumulated offset in
`[ebp-0xc]` grows by `0.25` (`0x11fd1a0`) per pass.

**Rate rebuild (pinned).** `0x129aed`–`0x129e4b`. `xmm7 = [esi + 0x84] − [esi + 0x850] − (max height)`,
the corrected ground clearance. With the state word `== 2` (`0x129b02`) the body writes the
two-element velocity `[esi + 0x320]`/`[esi + 0x328]` scaled by delta and zeroes either element when
its magnitude falls below `0.01` (`0x11fd0ec`); with any other state it rebuilds the full triple via
the basis (`0x129b7f`–`0x129d5a`). Then the state-specific rate: state `1` (`0x129d63`) computes
`([edi + 0x4510] − [edi + 0x3714]) · clamp(xmm7·-0.25, -1.0, 1.0) / [edi + 0x4514]`; state `3`
(`0x129d9e`) the same numerator over `[edi + 0x4518]` instead; otherwise `[edi + 0x3828] · xmm7`
negated by `xorps` with `-0.0`. The result clamps `[esi + 0x324]` into
`[[esi+0x324] − |xmm1|, [esi+0x324] + |xmm1|]` (the two-branch `maxss`/`minss` at `0x129dfc`), then
`[edi + 0x382c] · delta · [esi+0x324]` is subtracted from it — a velocity-decay term.

**Exit chain (pinned).** `0x129e1e`–`0x129e53`: the saved `arg0` is reloaded into `EDI`, and four
passes run in order with `ECX = ESI`: `FUN_00f09218(this, arg0)` (`0x129e34`),
`FUN_00f1e46d(this, arg0)` (`0x129e3c`), `FUN_00f402d7(this)` (`0x129e43`), `FUN_00f20282(this, arg0)`
(`0x129e4b`), then `pop edi`/`pop esi`/`leave`/`ret 4`. `FUN_00f402d7` reads `[esi + 0x8a4]`,
`[esi + 0x8a8]` and `[esi + 0x8ac]` itself (`0x1602e3`–`0x160301`), the same three accumulators the
damping stage wrote; `FUN_00f20282` reads `[esi + 0x824]` and `[esi + 0x2e0]` (`0x140292`–`0x1402a3`).

**What the bytes do not settle.** No caller and no symbol pin the names of the four follow-up passes
beyond their argument shapes; `FUN_00f09218`, `FUN_00f1e46d`, `FUN_00f402d7` and `FUN_00f20282` are
named by address and observed convention only. The state word `[esi + 0x590]` is compared against
`0`, `1`, `2` and `3` but no symbol states what those modes are; the reading "state 2 = two-axis,
state 1/3 = rate-limited" is from the branch shape, not from a table. The world-record fields
`+0x45ca` (entry gate) and `+0x45c9` (subsampling selector) are consumed, not defined, here. The
ODF names are this class's registration calls in `FUN_00f085f7`; they name the class's parameters,
not this tick's own state.

## Bound addresses

| VA | role |
|---|---|
| `0xf09784` | entry (`ECX` = APC record, `[ebp+8]` = frame context) |
| `0xf097a0`–`0xf097c3` | entry gate: `[world+0x45ca]` and `[this+0x590]` early-out |
| `0xf097b3` | `FUN_00f09218(this, arg0)` on the early-out |
| `0xf097be` | `FUN_00f3db65(this, arg0)` — base HoverCraft tick |
| `0xf097c8`–`0xf098be` | vertical damping: three `+0x8a4/+0x8a8/+0x8ac` filters, pitch `+0x898` |
| `0xf098c0`–`0xf098fd` | landing clamp of `[this+0x330]` against `-1.0`/`1.0` |
| `0xf09905`–`0xf09975` | velocity triple `+0x32c`/`+0x334` rebuilt from the basis |
| `0xf099ca`, `0xf09aab` | `FUN_01051b54` — world-position → sampled-height query, twice |
| `0xf09a5f`–`0xf09ae6` | sample loop over `[this+0x590]`, `maxss` on the height |
| `0xf09b02`–`0xf09d5a` | rate rebuild by state word (`+0x320`/`+0x324`/`+0x328`) |
| `0xf09dfc`–`0xf09e2c` | velocity clamp and decay subtraction |
| `0xf09e34` | `FUN_00f09218(this, arg0)` |
| `0xf09e3c` | `FUN_00f1e46d(this, arg0)` |
| `0xf09e43` | `FUN_00f402d7(this)` |
| `0xf09e4b` | `FUN_00f20282(this, arg0)` |
| `0x129784` (RVA) | this body; vtable head `0x11994f0` slot `[2]` |
| `0x11994ec` | Complete Object Locator `0x12049a0` → `.?AVAPC@@` (nine-entry hierarchy) |
| `0x119fd8c` | base table (`.?AVHoverCraft@@`), installed by the destructor |
| `0x129f0c`, `0x129fbd`, `0x1283ab` | `mov [esi], 0x11994f0` — the three installers |
| `0x11fd520` / `0x11fd27c` | `5.0` (damping rate) / `1.0` (clamp top) |
| `0x11fd04c` / `0x11fd824` | `0.0` (pitch test) / `-1.0` (clamp bottom) |
| `0x11fd1d4` / `0x11fd0ec` / `0x11fd808` | `0.5` / `0.01` (zero threshold) / `-0.25` (rate scale) |
| `0x11fd1a0` / `0x11ff180` | `0.25` (loop step) / `-0.0` (sign flip) |

## Regenerate

```
python evidence/deep/coverage/scout-t72-capture.py
python tools/coverage_ledger.py
```
