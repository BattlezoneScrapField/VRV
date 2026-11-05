# Object transforms, motion and interpolation caches

<!-- procedure-contracts: 0xd2565 0xd45ec 0xd66de 0xda5a7 0xd1fec 0xd6634 0xd67d8 0xd2740 0xd270b 0xd29d2 0xd2535 0xd657e 0xd852e 0xd8498 0xd845d 0xabb1 0x10aca 0xf8bd6 0x2b6bc0 0x2b7890 0x2b7900 0x2b79b0 0x2b7a40 0xa0d22 0xcc6b -->

This page describes **15 export rows, including every overload of the ten
selected API names, and ten internal helpers**. It establishes field accesses,
copy sizes, invalid-handle branches, mobility gates, interpolation-cache
updates and dirty propagation from the instructions. Author signatures remain
in the [API reference](API-REFERENCE.md); handle-gate and object-state details
are in [object state](OBJECT-STATE.md).

Code addresses are **RVAs** in the recorded public **2.0.185** capture, base
`0xde0000`, SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Data addresses marked **VA** use that base; [carrier rules](BINARY-CARRIERS.md)
apply. These are static Capstone observations, **not REA Evidence and not a
gameplay observation**. No new game process or two-client test was run.

The retained record `_BZ_REA/evidence/deep/surface/object-motion.json` stores
exact body bytes, disassembly and hashes, source identities, PE export
names/ordinals resolved from this same capture, numeric data and the `sqrt`
import. It explicitly records three globals whose values are **not file-backed**.

## Matrix position differs from vector position

The **active filter** is the existing object filter plus rejection of object
flag `0x400`; the **first filter** omits that final flag test. These gates are
described in [the handle-gate reference](OBJECT-STATE.md#two-different-handle-gates).
None of the wrappers below adds an independent world-zero guard. Their callees
can still enforce conditions outside these bodies.

| Export overload | RVA | Native contract |
| --- | --- | --- |
| `GetPosition(Handle,Matrix&)` | `0xd66de` | Active-filter the handle. Success copies **64 bytes** from `object+0x50` to the output matrix. Failure copies 64 bytes from VA `0x1257260`. |
| `GetPosition2(Handle,Matrix&)` | `0xd6634` | Same copy and failure block, using the **first filter** instead. This is the measured implementation difference from the normal matrix getter. |
| `GetPosition(Handle,Vector&)` | `0xda5a7` | Active-filter the handle. Success obtains the lazy derived matrix through `0xabb1`, then copies three DWORDs at matrix `+0x30/+0x34/+0x38`. Failure copies three floats from VA `0xb6d9080`. |
| `GetPosition2(Handle,Vector&)` | `0xd67d8` | Same derived-matrix read using the **first filter**. Failure copies three floats from a different global, VA `0xb6d908c`. |
| `GetPosition(Name,int,Vector&)` | `0xd1fec` | Look up a named path using `0xa0d22`. Missing path copies the three globals at VA `0xb6d9b98`. Success selects an index, reads an `(x,z)` pair with stride 8, obtains the middle coordinate through `0xcc6b`, and writes `(x,height,z)`. Index details follow below. |

The captured 64-byte block at VA `0x1257260` contains the binary32 **4x4
identity matrix**, including homogeneous fourth components. The wrappers copy
that memory; immutability of the global after initialization is not established.
The vector fallback addresses, by contrast, lie in the virtual tail of `.data`
**outside its raw file bytes**. Their runtime values are absent from this file.
The SDK promises a zero vector on failure; this capture proves the copy sites
and source addresses, not that the globals still hold zero after initialization.

The derived-matrix helper `0xabb1` (25 bytes) receives the object in `ECX`. If
byte `object+0xfc` has bit **4** set, it calls object virtual slot **`+4`** first.
It then returns `object+0x1d0`. The vector getter's successful result therefore
comes from object **`+0x200/+0x204/+0x208`**, while matrix output comes directly
from object `+0x50..+0x8f`, with translation at **`+0x80/+0x84/+0x88`**.
The vector read can trigger lazy recalculation through the virtual call. It is
not merely a smaller copy of the matrix getter's translation.

## Teleport and placement operations

| Export overload | RVA | Native contract |
| --- | --- | --- |
| `SetPosition(Handle,Matrix&)` | `0xd657e` | Active-filter; failure does nothing. Copy all **64 bytes** of the caller's matrix to a local, OR object flags at `+0xfc` with **5**, then copy it into `object+0x50`. Pass its three translation floats to virtual slot **`+0x1c4`**. If object flags `+0x2e8` have either bit **`0xc0`**, invoke a separate notification with `CL=1`. |
| `SetVectorPosition(Handle,Vector)` | `0xd8498` | Active-filter; failure does nothing. Refresh/access the derived matrix, then compute each argument component as **desired + modelTranslation - derivedTranslation**. Pass that adjusted vector to virtual slot `+0x1c4`. If object flag **`0x40`** is set, issue the same notification with `CL=1`. |
| `SetPosition(Handle,ConstName)` | `0xd852e` | Active-filter, then look up the path. Either failure does nothing. Read the path's **first `(x,z)` pair**, run a height query, then call virtual slot `+0x1c4` with the resulting vector. Notification occurs for flag **`0x40`**, not the matrix overload's `0xc0` test. |

The adjustment in `SetVectorPosition` explains the SDK's bounding-box-center
versus model-center distinction without assigning an invented type name to the
derived matrix. In particular it preserves the offset between the two stored
translations instead of blindly using the desired vector as model position.

The notification target is outside this extraction. The wrappers establish its
condition, argument and ordering after the placement operation, not its network
semantics. Virtual slot `+0x1c4` may update more state: the preceding direct
matrix write is not evidence of every final postcondition. No collision,
terrain-validity or coordinate-range guard is added in the matrix/vector wrappers.

## Path lookup, index clamping and height queries

The path-name helper `0xa0d22` (93 bytes) reads the list rooted through VA
`0x1263dc0`. It traverses next links at node `+0`, with payload pointer at node
`+0xc`. A nonnull payload name at payload **`+4`** is compared byte-for-byte
against the input, **case-sensitively**. It returns the first exact match's
payload or zero at the sentinel. It does not check the input string pointer
before comparing against an existing name; a null input is not a supported
"missing path" test proven by this code.

The path getter uses payload **`+8`** as signed point count and **`+0xc`** as
the coordinate-array pointer. A negative input point is forced to **0**.
Otherwise the selected index is **`min(point,count-1)` using signed comparison**.
The code then reads the two binary32 coordinates at `array + 8*index`.
There is no positive-count or array-null guard. With count zero and a
nonnegative point, this arithmetic can select **-1**; "all indexes are safely
clamped" would be stronger than the observed code. The setter's path overload
likewise reads the first pair without checking count.

The height wrapper `0xcc6b` (36 bytes) receives x/z through XMM registers. It
passes x in `XMM0`, z in `XMM2`, binary32 **1000.0** from VA `0x11fd6d0` in
`XMM1`, a local output pointer in `ECX`, zero in `EDX`, and a zero stack argument
to a shared query. It returns the written float in `XMM0`. The path setter
performs the same argument construction inline. The SDK calls this terrain
height; the shared query, its 1000.0 parameter's meaning, units, failure policy
and valid coordinate domain remain unresolved.

## Linear velocity and angular velocity

Vector return-by-value uses a hidden destination pointer in this x86 ABI. The
getters return that destination in `EAX`; their object handle is the following
stack argument. This differs from the public-looking source signature and
matters for an ABI-level replacement.

| Export | RVA | Native contract |
| --- | --- | --- |
| `GetVelocity(Handle)` | `0xd45ec` | Active-filter and require **bit 26** (`0x04000000`) in DWORD `object+0x2e8`. Failure of either gate writes **three zero DWORDs** to the return vector. Success copies object **`+0x320/+0x324/+0x328`**. |
| `SetVelocity(Handle,const Vector&)` | `0xd845d` | Same active/mobility gates; failure does nothing. Success calls velocity writer `0x10aca`, then object virtual slot **`+0x124` with two zero DWORD arguments**. The virtual method's name/effects remain unresolved. |
| `GetOmega(Handle)` | `0xd2565` | Active-filter only, with **no bit-26 mobility test**. Failure writes a zero vector. Success copies object **`+0x32c/+0x330/+0x334`**. |
| `SetOmega(Handle,const Vector&)` | `0xd2535` | Active-filter only; success copies three DWORDs directly into **`+0x32c/+0x330/+0x334`**. There is no speed-cache refresh, virtual call or range clamp in this wrapper. |

The velocity writer `0x10aca` (47 bytes) copies input x/y/z into object
`+0x320/+0x324/+0x328`, then calls speed-cache refresh with
`ECX=object+0x310`. It has no separate filter and returns with `RET 4`.

The speed-cache helper `0xf8bd6` (116 bytes) squares and adds binary32 fields
`ECX+0x10/+0x14/+0x18`, widens their binary32 sum and calls the capture's named
PE import **`sqrt`** at IAT VA **`0x11337d8`**, DLL
`api-ms-win-crt-math-l1-1-0.dll`. It narrows the x87 result back to binary32,
stores the length at `ECX+0x5c`, and stores an inverse at `ECX+0x60`:
for nonzero ordinary length use `1.0/length`; for zero use the captured binary32
constant **`0x7149f2ca`**, approximately **1e30**, rather than division by zero.
The call from the writer therefore updates object **`+0x36c`** (length) and
**`+0x370`** (inverse). The comparison uses `UCOMISS/LAHF/TEST AH,0x44`; its
unordered path reaches the division. No claim of NaN sanitization is made.

## Independent last/true interpolation updates

The SDK names two interpolation endpoints "last" and "true". The following
native field associations follow which helper each named argument reaches.
That correspondence does not establish when the engine advances either endpoint.

| Export overload | RVA | Native contract |
| --- | --- | --- |
| `SetInterpolablePosition(Handle,const Vector*,const Vector*)` | `0xd270b` | Active-filter the object. Independently skip a null **last** pointer and a null **true** pointer. Nonnull last goes to `0x2b7900`; nonnull true goes to `0x2b7a40`, in that order. No other vector copying occurs in the wrapper. |
| `SetInterpolablePosition(Handle,const Matrix*,const Matrix*,bool)` | `0xd2740` | Same active gate and independent null checks. Each nonnull matrix first goes through a 3x3-to-four-float rotation conversion and then to its orientation writer. If the bool byte is nonzero, also pass matrix **`+0x30`** to that endpoint's translation writer. False suppresses translation updates, not orientation updates. |
| `SetLastCurrentPosition(Handle,const Matrix&,const Matrix&)` | `0xd29d2` | Active-filter; failure does nothing. Copy **64 bytes from each nonnull-by-contract reference** to locals. Convert the two rotations, invoke separate paired-orientation and paired-translation operations, OR object flags `+0xfc` with **5**, then copy the full **current** matrix into object `+0x50`. If object flag `0xc0` is set, issue the notification with `CL=1`. |

For the matrix overload, the rotation converter is outside this reviewed helper
set. Its call consumes the matrix and yields four floats; source-axis convention,
orthogonality validation, normalization and exceptional inputs remain open. The
paired operations used by `SetLastCurrentPosition` are distinct from the four
single-endpoint writers below; their full side effects are not substituted from
those writers. The direct current-matrix copy and notification are independently
visible in the exported body.

The four single-endpoint writers operate on these fields and DWORD flags at
**object `+0xfc`**. All receive the object in `ECX` and one data pointer on the
stack. They do not validate that pointer themselves.

| Helper | RVA | Native contract |
| --- | --- | --- |
| Last orientation | `0x2b7890` | Compare four input float lanes with **`+0xd0`** using `CMPNEQPS`. Any unequal/unordered lane clears flag **`0x20`**. Store all 16 bytes at `+0xd0`. If these lanes differ from **`+0xe0`**, OR flag **`0x10`** and call dirty propagation with zero. |
| True orientation | `0x2b79b0` | Corresponding compare/store at **`+0xe0`**, compare against `+0xd0`, and OR `0x10`/propagate on a difference. Afterward, if flag `0x10` is clear, clear flag `0x20` too. |
| Last translation | `0x2b7900` | Compare three input floats with **`+0x130/+0x134/+0x138`**; any unequal/unordered coordinate clears flag **`0x80`**. Store the three values there. If they differ from **`+0x13c/+0x140/+0x144`**, OR flag **`0x40`** and tail-dispatch dirty propagation with zero. |
| True translation | `0x2b7a40` | Corresponding compare/store at **`+0x13c/+0x140/+0x144`**, compare against `+0x130/+0x134/+0x138`, and OR `0x40`/propagate on a difference. |

Equality does not clear flags `0x10` or `0x40` in these writers. They can remain
set from prior operations until another path clears them. The translation
comparisons use `UCOMISS/LAHF/TEST AH,0x44`, so unordered NaN values take the
difference path; this is not integer bitwise vector equality. No epsilon-based
near-equality test appears in these helpers.

## Dirty propagation helper

`0x2b6bc0` (86 bytes) receives an object/node in `ECX` and a stack DWORD whose
low byte selects forced behavior. It reads flags `+0xfc`, a related pointer at
**`+0xf4`**, and a next pointer at **`+0xf8`**:

1. With force zero, a node already carrying flag **`0x100`** exits the current
   traversal. A nonzero force bypasses that early exit.
2. Clear flags **`0x20` and `0x80`** with mask `0xffffff5f`, set **`0x100`**,
   and write the flags back.
3. If `+0xf4` is nonnull, recursively process it with the same force DWORD.
4. Continue through `+0xf8` while nonnull. Return with `RET 4`.

Those links suggest a hierarchy/sibling representation, but their semantic
roles are not recovered type names. There is no null-root check, visited set,
cycle detection or depth bound in this body. The early exit can stop the
current next-chain, rather than merely skipping one node and always continuing.
The interpolation writers call this helper with **force zero**.

## Field map and reproduction

| Object location | Measured use |
| --- | --- |
| `+0x50..+0x8f` | Direct 64-byte model matrix, translation at `+0x80/+0x84/+0x88`. |
| `+0xd0`, `+0xe0` | Four-float last/true orientation caches. |
| `+0xf4`, `+0xf8` | Recursive/next links traversed by dirty propagation. |
| `+0xfc` | Dirty and endpoint-difference flags used in the reviewed operations. |
| `+0x130..+0x138`, `+0x13c..+0x144` | Three-float last/true translation caches. |
| `+0x1d0` | Lazy derived matrix; vector position is its translation at `+0x30`. |
| `+0x320..+0x328`, `+0x32c..+0x334` | Linear velocity and omega vectors. |
| `+0x36c`, `+0x370` | Derived speed and inverse-speed cache. |

Run from `_BZ_REA`:

```powershell
python tools/object_motion_surface.py
python tools/verify_object_motion.py
python -m unittest discover -s tests -p test_object_motion.py -v
```

Every reviewed recorded body decodes fully, ends at a return or explicit tail
jump and has no escaping conditional branch. Verification covers byte/source
identity, complete selected overload membership, page scope, critical guards,
the captured constants/import and unknown-valued virtual globals. It does not
prove complete control-flow recovery beyond these spans.

Remaining work: concrete virtual placement/refresh effects; the height-query
implementation; rotation-converter details and paired interpolation operations;
global fallback initialization; world/turn scheduling; parent/child link types;
physics overriding of writes; multiplayer authority and cross-machine float
determinism. Static field writes do not prove lasting position or multiplayer
behavior in a running game.
