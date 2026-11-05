# Mesh spatial data construction and world-cell insertion

<!-- procedure-contracts: 0x20f1d1 0x20e85c 0x20e89e 0x20ebb8 0x32e3ea 0x26a881 -->

Six functions now have a bounded account of how model geometry becomes packed
spatial data. The resulting blob contains vertex/triangle arrays, group bounds,
binary split nodes and small triangle-range leaves. Its shape supports a
collision/visibility acceleration interpretation, but the query algorithms
that consume it are not established here.

All code locations are **RVAs in the recorded public 2.0.185 capture**,
`public-2.0.185-live.exe`, SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`,
base `0xde0000`. Data addresses explicitly called VA use that base. No game
process was launched. See [binary carriers](BINARY-CARRIERS.md),
[GameObjectClass construction](OBJECT-CLASS-LOAD.md) and the
[object model](OBJECT-MODEL.md).

## Function contracts

| Function, authored name | RVA | Bytes | Input and normal-completion result |
| --- | --- | ---: | --- |
| Packed mesh builder | `0x20f1d1` | 4,933 | Incoming `ECX` is a model/mesh record. Counts eligible geometry, allocates one packed blob, copies/reindexes vertices and triangles, computes group bounds, builds split nodes/leaves and returns the blob pointer in `EAX`. Temporary containers are destroyed before return. The recovered no-argument `void` prototype omits both register input and result. |
| Split-storage counter | `0x20e85c` | 66 | `ECX` points to a leaf counter, `EDX` to a node counter, stack argument is an unsigned triangle count. Adds the storage counts for recursively halving a range into leaves of at most 32 triangles. Callers use it only for counts above 32. It does not allocate. |
| Split-node builder | `0x20e89e` | 794 | `ECX` is the output header, `EDX` the current 64-byte group; stack arguments are first-triangle index and triangle count. Orders the range along a selected axis, emits a 16-byte internal node, recursively emits its children and returns the original node index in **AX**. Other return bits are not the contract. |
| Range-leaf writer | `0x20ebb8` | 44 | Same register context, two stack DWORDs: first triangle and count. Appends those DWORDs to an 8-byte leaf, increments global/group leaf counters and returns the old global leaf index in `EAX`. No count/range/capacity checks. |
| Allocation adapter | `0x32e3ea` | 26 | Incoming `ECX` is requested size. Calls its allocator with `ECX = 16`, `EDX = size`; returns the result. If nonnull and size nonzero, writes **only the first byte** to zero. It does not zero the full allocation. The callee's complete alignment/failure semantics remain open. |
| World-cell insertion | `0x26a881` | 232 | Uses incoming `ECX/EDX` as two starting coordinates and three stack arguments as two exclusive limits and an object pointer. Lazily builds the object's cached mesh blob, then appends the object pointer to each covered current-world cell in steps of 16. Full stack/register ABI is retained in the assembly; no ordinary three-argument C prototype captures the register starts. |

Ghidra's complete body ranges agree with all six inventory spans. The main
builder and split-node builder have stack/prototype recovery limitations;
their results above were checked at assembly returns and call sites, not
inferred from the decompiler's `void` spelling.

## Connection to class metadata and the world

The [GameObjectClass constructor](OBJECT-CLASS-LOAD.md) passes its model
pointer field `+0x1c34` in `ECX` and stores the builder result in `+0x198`.
That model field can fall back to the class's existing `+0x19c` model when
the relevant option byte is enabled. The full resource-selection policy
leading to it remains open.

World-cell insertion is a second, separate caller: if object `+0x288` is
null, it passes **object `+0x150`** to the builder and caches the returned
pointer in `+0x288`. It does not pass the object itself as the model. An
earlier helper is called before insertion; its geometry/transform effect
has not been decoded.

For each sampled coordinate pair `(x,z)`, insertion computes:

```text
ix = ((x - 0x800) >> 4) & 0xff
iz = ((z - 0x800) >> 4) & 0xff
cell = ((current_world * 0x100 + iz) * 0x100 + ix)
entry = VA 0x63ad8a0 + cell * 0xc
```

The loops advance coordinates by 16 and test signed exclusive limits. Each
entry has an end pointer at `+4` and capacity-end pointer at `+8`. Spare
capacity: store the object at end and advance end by 4. Full capacity: call
the vector-growth/insertion helper. There is no duplicate search in this
body and no local validation of the current-world index. Byte masking wraps
the coordinate-derived cell indices; it is not a clamp to world edges.

## Input geometry and packed output

The main builder reads the source part count at model `+0x29c` and a part
array pointer at `+0x2a4`; part entries advance by `0x30` and their model
pointer is read at entry `+0x28`. A part is eligible when its index count
at `+0x1f4` is nonzero and either:

- its flags at `+0x150` include `0x100`; or
- root flags at `+0x328` include `4`, and part flags do **not** include `0x400`.

The two predicates populate separate group lists. If one list ends empty,
the final header aliases it to the nonempty list, copying its count and
pointer. This is observable aliasing, not a second allocation or a second
copy of the groups.

Source batches use a `0x10`-byte stride. The builder copies XYZ positions
from `0x20`-byte source vertices into packed **12-byte** vertices. Triangle
index triples are unsigned 16-bit values, **6 bytes per triangle**. Copies
add the batch's vertex offset to the indices using 16-bit stores. There is
no overflow rejection at those stores; input mesh size assumptions remain
part of the format investigation.

The output starts with a zeroed **`0x38`-byte header** and uses pointers into
the same allocation:

| Header offset | Observed use |
| --- | --- |
| `+0/+2`, u16 | Group counts for the two eligibility lists. |
| `+4/+8`, pointer | Group arrays; each group is `0x40` bytes. They may alias when one list was empty. |
| `+0xc`, u16 | Emitted split-node count. |
| `+0xe`, u16 | Emitted leaf count. |
| `+0x10`, pointer | Split nodes, `0x10` bytes each. |
| `+0x14`, pointer | Leaves, 8 bytes each. |
| `+0x18`, DWORD | Packed vertex count. |
| `+0x1c`, pointer | Packed XYZ vertex array, 12-byte stride. |
| `+0x20`, DWORD | Packed triangle count. |
| `+0x24`, pointer | Packed index triples, 6-byte stride. |
| `+0x2c`, pointer | Supplemental `0x1c`-byte records; their complete schema is not recovered. |
| `+0x30`, DWORD | Count for a copied trailing source block. |
| `+0x34`, pointer | Trailing block copied from model `+0x2b4`, count from `+0x2ac`, `0x40` bytes per element. Its storage start is aligned by padding the preceding allocation extent to 16 bytes. Element meaning is not established here. |

The builder does not check the allocation result before the first header
`memset`. The adapter's nonnull test is only for its first-byte write; it is
not a recovery path for the builder. This is a static failure-path observation,
without a forced allocation failure experiment.

## Group bounds

Each `0x40`-byte group starts with a source part index and flag information.
Its spatial fields, derived directly from copied positions, are:

| Group offset | Meaning in this builder |
| --- | --- |
| `+4/+8/+0xc` | Bounding-box centre `(minimum + maximum) * 0.5`. |
| `+0x10/+0x14/+0x18` | Half extents `(maximum - minimum) * 0.5`; the source-part path adds **`0.0001f`** to each. The later synthesized-root path does not show that inflation. |
| `+0x1c` | Radius: square root of the largest squared vertex distance from that centre. This is a bound around the box centre, not a fitted minimum sphere. |
| `+0x20/+0x24` | Vertex start/count for the group. |
| `+0x28/+0x2c` | Triangle start/count for the group. |
| `+0x30/+0x32`, u16 | First node index / number of emitted nodes for this group. |
| `+0x34/+0x36`, u16 | First leaf index / number of emitted leaves for this group. |

When root option bit 4 is clear, additional geometry is synthesized from
the root model's own triangles, grouping references by common part identity
or by a face flag. The intermediate containers and the supplemental record
schema remain partially decoded. This page does not claim a complete parser
for every source-model representation.

## Split tree and storage count

For a range above 32 triangles, the split builder measures per-axis bounds
over the three referenced vertices of every triangle. For finite coordinates
it selects the largest extent, preferring Z over Y over X on ties, and passes
the selected axis/context to an ordering helper. The comparison metric inside
that helper is not established here; "sort by centroid" would be a guess.

The range is split by **count** into `ceil(n/2)` and `floor(n/2)`. A child of
at most 32 triangles becomes a range leaf; larger children recurse. The
16-byte node stores:

| Node offset | Meaning |
| --- | --- |
| `+0`, byte | Axis, 0/1/2. |
| `+1/+2`, byte | Left/right child is a leaf (1) or internal node (0). |
| `+4/+6`, u16 | Child indices into the leaf or node arrays, according to those flags. |
| `+8`, float | Maximum selected-axis coordinate over the left child's triangles. |
| `+0xc`, float | Minimum selected-axis coordinate over the right child's triangles. |

These are two child bounds, which can overlap, not one separating plane.
The leaf writer records first-triangle index and count as DWORDs and increments
both the header leaf count and group leaf count. The node builder similarly
increments both node counts. Both sets of counters/child indices use 16-bit
storage without capacity/overflow checks in these helpers.

For valid counts and no unsigned `n+1` overflow, the storage calculation is:

```text
Leaves(n) = 1                                  if n <= 32
Leaves(n) = Leaves(ceil(n/2)) + Leaves(floor(n/2)) otherwise
Nodes(n)  = Leaves(n) - 1
```

The **caller** supplies the `n <= 32` base case. The counter helper itself
always begins a split; calling that helper directly with a small count still
increments one node and two leaves. Examples in the intended call path:
33 and 64 triangles need 2 leaves/1 node; 65 needs 3/2; **96 needs 4/3**.
Using `ceil(n/32)` as the allocation count would be wrong for 96 triangles.

## Evidence and remaining work

The main builder's complete dossier is
`_BZ_REA/evidence/deep/object-class-185/class-helper.json`, Evidence ID
`ev_9ae1a706f9414867a3ab6fc95d8716ec1b2a5ccf279a8616e4c795a6d18b13b8`.
The five additional dossiers and their exact IDs are retained with the
read-only `geometry-185` plan, journal and evidence bundle:

| Dossier | Evidence ID |
| --- | --- |
| `tree-count.json` | `ev_4a6ae5bf7fa0ab1218a11d2069ffc5b89d6329955a5b26e601613f3f7cd86690` |
| `tree-build.json` | `ev_28f6ad2d07f27be3194672960c2c72c14257a0538139fc3b4189f4f8a1b60106` |
| `leaf-build.json` | `ev_44a11cafb37ea3907c99bebb397e08929807c487de48a42dd3cf506163785cee` |
| `allocation.json` | `ev_4138d341c576cfc6f2b3bbffc51bf75ad3e16699e94bcfe5b7ea6a4b894e4725` |
| `second-caller.json` | `ev_79cfff6b58a575790e3a1f6794772287ff0dff47afe3294655602da57295b858` |

All five are under `_BZ_REA/evidence/deep/geometry-185/`. The original JSON
records bind to the capture and retain complete assembly, callers, callees,
body ranges and decompiler limitations. Temporary `.pseudo.txt` files are
derived reading aids, not separate evidence identities.

Remaining work includes the sorting comparator, full source-mesh schema,
supplemental records, transform block semantics, blob ownership/destruction,
spatial query consumers, model flag names, degenerate/non-finite geometry and
actual runtime validation. The allocation/counter/index contracts above do
not make this an untrusted-input-safe parser or a recovered collision engine.
