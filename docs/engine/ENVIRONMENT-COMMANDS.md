# Environment command behavior: sun, fog and rain

<!-- procedure-contracts: 0x6c6a2 -->

The public **2.0.185** environment dispatcher at **RVA `0x6c6a2`** handles
commands for sky, sun, fog, rain, splats, sprites, stars and dome lighting.
The [IFace per-function reference](../iface/FUNCTIONS.md)
owns the complete measured command/branch index. This page explains selected
native contracts that a branch inventory alone does not establish.

Evidence is the recorded capture `public-2.0.185-live.exe`, SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`,
base `0xde0000`, with REA dossier
`_BZ_REA/evidence/deep/object-class-185/large-dispatch.json`,
`ev_8656cd653939f4eb624ade49dd3d87634cb268fdca4cfc11c78c7db257ac5fc2`.
Ghidra's contiguous body, VA `0xe4c6a2` through `0xe50c56`, matches the
17,845-byte inventory span. Code locations are capture RVAs; data VAs below
use that base. These are static findings, with no new gameplay observation.

## Dispatch and argument policy

The handler consumes a 32-bit command key, represented misleadingly as a
pointer by the decompiler. The binary compares CRC keys against a decision
tree; the [ODF key routine](ODF.md#keys-case-folded-crc-32) also hashes these
embedded command spellings. Command arguments are fetched through the shared
console argument context. Count checks include the command itself: `count > 1`
means at least one user argument.

The entry returns without dispatch if the byte at VA `0x1263510` is zero
**and** the byte at VA `0x129aa0e` is nonzero. Their symbolic meanings have not
been recovered here. After that gate, a shared setup call occurs before
key dispatch. Registration and script/console plumbing remain in
[IFace dispatch](../iface/DISPATCH.md).

Most numeric branches parse only supplied arguments and retain old values on
parse failure. Querying a command is not universally free of side effects:
some branches always invoke rebuild/update helpers, even with no argument.
The exact cases below distinguish assignment, notification and printing.

## Sun

| Command | Key | Observed contract |
| --- | --- | --- |
| `sun.angle a [scale]` | `23482fba` | Successful first float parse stores `a` at VA `0x629f450`. If a second float parses and is positive, stores **`(a / scale) * current_period`** instead. Calls the sun update helper after a successful first parse; prints the stored angle. No angular wrap/clamp is present in this branch. |
| `sun.period p` | `9f028a30` | Accepts float **`p <= -0.005` or `p >= 0.005`**, stores it at VA `0x629f44c`, writes `0.0017453294f / p` at VA `0x629f458`, and calls the same update helper. Smaller magnitude prints a diagnostic and preserves the previous period. The status text calls the unit **realtime hours**. |
| `sun.ambientcolor` | `002421e0` | Prints that this command was removed. It does not set ambient color. The separate `sky.ambientColor` branch remains present. |

The `sun.angle` branch does not itself multiply an input by a degrees-to-radians
constant. Its optional argument is a normalization scale against the current
period. The update helper's interpretation of the stored angle and its
relationship to editor sliders require separate evidence. Negative periods
are explicitly accepted; zero is rejected. NaN/non-finite argument behavior
has not been exercised.

## Fog and selection

| Command | Key | Observed contract |
| --- | --- | --- |
| `fog.toggle` | `5659e0a9` | Reads the global DWORD at VA `0x126b344` and prints enabled when nonzero. **This handler branch does not toggle it.** Any change by an outer variable layer would require separate evidence. |
| `fog.select i` | `ab098258` | Parses an integer and assigns the selected index at VA `0x12f8e00` only when **unsigned `i <= 15`**. Negative values are rejected by the unsigned comparison. Then prints selection/details. This is a capacity bound, not proof that the selected fog slot was created. |
| `fog.position x y z` | `f9ce30f6` | Requires all three float parses to succeed and the current index to be nonnegative before writing the selected record's XYZ at VA `0x629fc90 + 0x1c*i`. It then calls a helper to obtain/report current position and fog properties, including on a query. |
| `fog.new ...` | `c799d958` | Requires seven supplied arguments, attempts seven float parses, then calls the creation helper. **The helper is called before the `all seven parses succeeded` check.** A success message requires seven successes and a nonnegative helper result. Parse-failure side effects inside creation are not established. |
| `fog.water.enable n` | `abe35b70` | Successful integer parse replaces bit 0 of the DWORD at VA `0x16bbaf0` with `n != 0`, preserving its other bits. Prints that bit. |
| `fog.water.visibility top bottom break` | `2a469345` | Independently parses up to three floats into VAs `0x16bbae4`, `0x16bbae8`, `0x16bbaf4`. Omitted/failed components retain their values. Prints top/bottom fog ends in metres and the break value; no clamp or ordering check here. |
| `sky.fogMode mode` | `d4a61898` | Successful integer parse assigns VA `0x1258208` only for **unsigned 0..3**. Native status names are 0 none, 1 exp, 2 exp2, 3 linear. The branch explicitly tells authors to edit `.trn` to save the change. |
| `sky.fogExponentDensity d` | `dc6d98d9` | Successful float parse assigns VA `0x125820c` only when **`0 <= d <= 1`**. Prints the density and the same `.trn` persistence instruction. |

The upper bounds on `fog.select` and `sky.fogMode` were checked against
assembly (`CMP` plus unsigned `CMOVBE`), because pointer-shaped pseudocode
can conceal the rejection of negative integers. Local fog record liveness
and the behavior of the creation/reporting helpers are still open.

## Rain and rebuilds

| Command | Key | Observed contract |
| --- | --- | --- |
| `rain.enable n` | `9ea3763e` | Successful integer parse stores `n != 0` at VA `0x6355248`. Chooses one of two state-transition helpers according to **enable flag AND bit `0x4000` of VA `0x126b344`**, then always calls the rebuild helper and prints the enable flag. This also happens on a query. |
| `rain.toggle` | `bc92acbb` | XORs **`0x4000`** into the DWORD at VA `0x126b344`. The transition helper still depends on both the resulting bit and the separate enable flag. Prints ON/OFF for the bit and calls the rebuild helper. |
| `rain.modulate` | `94a903b5` | Toggles the byte at VA `0x6355214` on every dispatch and prints MODULATE or ALPHA BLEND. It does not require a user boolean argument. |
| `rain.domeColor r g b a` | `8b4c4fc2` | Independently parses up to four float components, multiplying each successful input by approximately **`1/255`**, into VAs `0x6355238` through `0x6355244`. Calls rebuild when any user argument is present. No component clamp occurs in the branch; alpha greater than zero is printed as enabled. |
| `rain.size width height` | `c301bd32` | Independently parses floats into VAs `0x63551e4/0x63551e8`, then **always** calls rebuild and prints both values. |
| `rain.cutDist d` | `c410e1ba` | Successful float parse writes VA `0x6355228`, then **always** calls rebuild and prints the value. No sign/range check in this branch. |

The enable flag and local `0x4000` bit are distinct controls. Reading
`rain.enable` can invoke transition/rebuild code; `rain.toggle` does not
simply flip the enable byte. Meanwhile `fog.toggle` only reports its shared
DWORD here. These distinctions matter for a UI polling loop or a script that
assumes every bare command is a passive query.

## Evidence and remaining work

The full command index includes branches not interpreted above. No claim is
made that all environment parameters, rendering effects or persistence paths
are recovered. Rebuild helpers are observed calls; their internal allocation,
resource upload and rendering behavior remain untraced.

The REA plan and complete bundle are recorded under
`_BZ_REA/evidence/deep/object-class-185/`. The derived
`large-dispatch.assembly.txt`, `large-dispatch.annotated.txt` and
`key-candidates.json` are reproducible with
`python tools/native_key_annotations.py evidence/deep/object-class-185 class-load large-dispatch class-helper`.
That annotator records candidate hash matches, not a semantic verdict; the
branches described here were read through their assignments, bounds and
shared exits. The original REA records are retained unchanged.
