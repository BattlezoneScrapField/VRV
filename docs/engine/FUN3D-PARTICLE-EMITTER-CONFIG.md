# fun3d particle-emitter parameter loader: `0x236660`

The [coverage ledger](COVERAGE.md) attributes a procedure to a module when one of its instructions
references that module's `__FILE__` string. This page documents a single fun3d gap procedure whose
bytes never name a source file, so module binding does not place it; the contract is recovered
directly from the native body and its callees.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Inventory SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`.
Byte map SHA-256 `d6e8475c546e207458f0dbdf36df7f037be94717225837121b3c3bd7ad919a42`.

## Contract

#### `0x236660` — particle/trail emitter parameter loader (1,832 bytes)

Inventory name `FUN_01016660`; body SHA-256 `8a707f5b3161e54be384c594a09c2b8cd6916bd55708fad52c282674034a1549`;
436 decoded instructions over 1,832 bytes;
19 direct call sites (6 distinct targets) and 7 indirect call sites.

Direct callers: `0x2363ac` (inside `FUN_01016350`) and `0x66a6` (no inventory owner).

This is a constructor for a fun3d particle/trail emitter object. It installs the vtable at
`0x11bfeb4`, then reads a set of named float parameters from an ODF-style text record and
materialises them into an emitter state block. It is the same class family as the
`TwirlRenderClass`/`TrailRenderClass` bodies reached through `FUN_010164a0` (`0x2364a0`,
documented under index-buffer handling), and it installs the shared buffer via that sibling when
a one-time global gate is unset.

Parameter resolution uses two engine primitives. `FUN_0110dd81` (`0x32dd81`) is the CRC-32 folding
step; `FUN_00f4979a` (`0x16979a`) is the three-level CRC-keyed hash lookup that maps an ODF key's
CRC to a 20-byte record or `null`. For each named parameter the body folds the key with
`FUN_0110dd81`, looks it up with `FUN_00f4979a`, and stores the result. On a hit it calls the
function pointer at `0x11336fc` and stores its `ST(0)` float via `fstp`; on a miss it writes the
compiled-in default. The single referenced literal is the format string `%f %f %f` at `0x11a1ed0`.

The CRC-32 constants pushed before each `FUN_00f4979a` call were matched against the published
BZCC particle/emitter ODF keys using the measured msb-first `0x04c11db7` table with uppercase
folding. The field offsets and their compiled defaults line up with the ODF reference values:

| destination offset | CRC-32 key | recovered ODF key | documented default | body default |
|---|---|---|---|---|
| `0x62c` | `0x9ec99935` | `emitDelay` | `1e30` sentinel | `0x7f7fffff` |
| `0x630` | `0x14b35493` | `emitDelayVar` | `0.0` | `0x0` |
| `0x5c4` | `0x9bbfb267` | `emitPosVariance` | `"0.0 0.0 0.0"` | `0,0,0` |
| `0x5d0` | `0xf5a8c7f9` | `emitVelocity` | `"0.0 0.0 0.0"` | `0,0,0` |
| `0x5dc` | `0xacb97245` | `emitVariance` | `"0.0 0.0 0.0"` | `0,0,0` |
| `0x5e8` | `0x8f1e7bcf` | `emitInherit` | `"0.0 0.0 0.0"` | `0,0,0` |
| `0x5c0` | `0x61e5fb` | `emitLife` | `1.0` | `0x3f800000` |
| `0x628` | `0x546057e7` | `zBiaz` | `0.0` | `0x0` |
| `0x634` | `0xb61d193c` | `maxDist` | `400.0` | `0x43c80000` |
| `0x624` | `0x5849e751` | `maxRadii` | `-10.0` | `0xc1200000` |
| `0x638` | `0x51b9ade5` | *uncracked* | — | `0x3dcccccd` (`0.1`) |

The four `%f %f %f` destinations (`emitPosVariance`, `emitVelocity`, `emitVariance`,
`emitInherit`) are read from `edi + 0x5c4/0x5d0/0x5dc/0x5e8` and written back to the emitter's
own offsets at `0x5c4/0x5d0/0x5dc/0x5e8` through `FUN_00ded980` (`0xded980`), which takes the
`%f %f %f` literal and three pointer operands — the three resolved components.

After loading, the body derives a set of scaled per-level fields from the four scalar inputs at
`0x62c` (`emitDelay`), `0x630` (`emitDelayVar`), `0x634` (`maxDist`-ish) and `0x638` (uncracked),
multiplying by the float tables `0x11fd4d0` (`4.0`), `0x11fd1f0` (`0.6`), `0x11fd238` (`0.8`)
and `0x11fd330` (`1.5`), and writes the four triples of derived fields at `0x5f4/0x5fc`,
`0x600/0x608`, `0x60c/0x614`, `0x618/0x620`. It then reads a per-level detail selector byte from
`0x12a2ec0 + 0xcc0` and uses it to pick one of the four triples back into the primary state
(`0x62c`, `0x630`, `0x634`, `0x638`).

If the constructor is called with a `null` source (`edi == 0`), every field takes its compiled
default and the function returns after marking the object initialised (`0x539 = 1`).

Function pointer call sites (all `call dword ptr [0x11336fc]`) follow each successful
`FUN_00f4979a` lookup and convert the returned record's float value into `ST(0)` for the
`fstp` store. `0x11336fc` is an indirect conversion helper, not an emitter routine.

Direct call edges:

| site | target | inventory name | role |
|---|---|---|---|
| `0x1016694` | `0x234016` | `FUN_01014016` | source/name resolution pre-step |
| `0x10166b1` | `0x7458d` | `memset` | zero the 0x5c0+ state block (`0x6c` bytes) |
| `0x10166c7` | `0x32dd81` | `FUN_0110dd81` | CRC-32 fold of the key |
| `0x10166e8` | `0x16979a` | `FUN_00f4979a` | CRC-keyed record lookup |
| `0x10167e1` | `0xded980` | `FUN_00ded980` | `%f %f %f` triple format/write |
| `0x1016d66` | `0x2364a0` | `FUN_010164a0` | shared-buffer init (trail/twirl sibling) |

## Limits

- `0x51b9ade5` (dest `0x638`, default `0.1`) is not present in the published particle ODF key
  vocabulary collected here; it is left uncracked rather than guessed.
- The `%f %f %f` path is inferred from the single literal and the four triple call sites; the
  exact destination buffer lifetime and any surrounding string substitution are not fully traced.
- The three-level lookup (`FUN_00f4979a`) and the CRC fold (`FUN_0110dd81`) are reused engine
  primitives; this page asserts the keys they resolve, not their full internal data layout.
- Nothing was executed; recoveries are static. Recovered C++ names are inferred from the ODF
  reference and the vtable sibling, not from symbols.

<!-- procedure-contracts: 0x236660 -->