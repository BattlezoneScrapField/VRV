# Binary carriers: shipped image and recorded capture

This reference fixes which bytes back a native claim about public **2.0.185**.
Two carriers are in use: the executable as shipped to disk, and a recorded
live image of the same build. They agree on build identity and exported
symbols but not on instruction bytes, so an address or a decompiled body is
only meaningful together with the carrier that produced it. The short
identity list stays in [engine capture identity](../iface/SOURCES.md#engine-capture-identity);
this page owns the comparison, the address convention and the usability
boundary.

Reviewed **2026-10-27**. **Observed** means measured from the named bytes in
this workspace; **inference** means a comparison or label that no run has
confirmed. No game process was started, attached to, dumped or written during
this comparison.

## Carrier identities

| Role | Local path | SHA-256 | Bytes | Image base | PE timestamp | Image size |
| --- | --- | --- | ---: | --- | --- | --- |
| Shipped executable | `V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\battlezone2.exe` | `2319fb1cbb3a1d35e8d3ffddb501f8b9518db1c9ebab893d34d7024d8535f426` | 5,316,976 | `0x400000` | `0x5cd3ca32` | `0xa997000` |
| Recorded capture | `_BZDECOMP\.freebuff\public-port-185\public-2.0.185-live.exe` | `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7` | 5,316,976 | `0xde0000` | `0x5cd3ca32` | `0xa997000` |

The capture's own metadata file is
`.freebuff/public-port-185/capture.json`
(`ac3d025b1b4442dbe26ace8b12b62387a88c99dc47d5e0811e63bf06073ab7d4`).
It records a historical process (`Process: 35724`, window
`Battlezone Combat Commander 2.0.185`, `ReadOnly: true`), its section table and
the rebuilt image hash. Section payload copies `text.bin`, `rdata.bin` and
`data.bin` hash to the capture's own section hashes; their digests are listed
in [engine capture identity](../iface/SOURCES.md#engine-capture-identity).

Equal PE timestamp, equal image size and equal export RVAs identify the same
**build**. They are not byte equality, and the two files are not
interchangeable.

## What the carriers agree on

Observed with ordinary `pefile` inspection, not an REA Evidence record:

- **Exports.** 892 named exports in each image; every name maps to the same
  RVA in both. Export-directory evidence remains usable from the shipped file.
- **Section layout.** Same six sections, same RVAs, virtual sizes, raw sizes
  and raw offsets (`.text` `0x1000`, `.rdata` `0x353000`, `.data` `0x45c000`,
  `.rsrc` `0xa902000`, `.reloc` `0xa926000`, `.bind` `0xa973000`).
- **Resource, relocation and bind sections.** Byte-identical: 0 differing
  bytes in `.rsrc` (143,872), `.reloc` (311,808) and `.bind` (147,312).
- **Relocation entries.** 151,185 `HIGHLOW` entries; applying the image-base
  delta `0x9e0000` to the capture leaves **no unadjusted** entry.

## What differs, and why the difference matters

| Section | Bytes | Differing, raw | Differing, after relocation neutralized |
| --- | ---: | ---: | ---: |
| `.text` | 3,480,064 | 3,466,442 | 3,466,513 |
| `.rdata` | 1,082,880 | 65,961 | 3,233 |
| `.data` | 150,016 | 12,201 | 8,187 |

Relocation adjustment removes most `.rdata` noise and leaves `.text`
essentially unchanged: **99.6% of the code section still differs**. The
difference is therefore not explained by image rebasing.

The capture metadata and the existing port session record describe
`public-2.0.185-live.exe` as the **decrypted** live image; the shipped
executable's code section is described as protected. This page records the
measurement and that documented provenance. It does not establish the
protection mechanism, a decryption procedure, or that hooking changed any
byte — the residual differences remain **unattributed**.

Consequences, observed:

- A decompiler pointed at the shipped executable yields instruction bytes
  that cannot be read as the build's code. The earlier disk-image
  `GetODFBool` body (see `_BZ_REA/docs/NATIVE-EVIDENCE.md`) returned
  overlapping, bad-instruction output for exactly this reason; the same
  functions are clean on the capture ([ODF](ODF.md)).
- Export-name/RVA linkage checks, resources and relocation metadata are still
  valid on the shipped file, because those directories are not the protected
  payload.

## Address convention

Report a native address as **RVA + named carrier**, never as a bare absolute
address.

- Both images share one RVA space, because section RVAs are identical. An
  RVA computed from the capture (`absolute - 0xde0000`) is the same RVA in
  the shipped file.
- The capture's absolute operands (`0xde0000`-based) are **not** disk
  addresses. Example: capture `0xeb3f96` is RVA `0xd3f96`; the shipped image
  would place that byte at `0x4d3f96`, where the bytes are protected.
- A different build, image base or capture invalidates every RVA derived
  here. `object-model.json` and the ODF records carry their own `0xde0000`
  assumption explicitly.

## Which carrier answers which question

| Question | Shipped file | Recorded capture |
| --- | --- | --- |
| Build identity, timestamp, image size | Yes | Yes |
| Export names, ordinals, RVAs, forwarders | Yes | Yes |
| Resources, relocations, bind section | Yes | Yes |
| Instruction bytes, function bodies, RTTI-to-vtable runs | No — protected code | Yes — measured |
| Absolute addresses as they were in a running process | No | Only as captured, base `0xde0000` |
| Runtime behaviour, load success, gameplay | No | No — a recorded image is not an execution observation |

## Reproduction

`_BZ_REA/tools/compare_engine_carriers.py` performs the comparison without
executing either file: it verifies the capture hash against its metadata,
computes the base delta, neutralizes `HIGHLOW` entries, and compares each
section. Its output is `_BZ_REA/evidence/deep/carrier-comparison.json`
(`d1842d25ac042f2b1517059ebff395997e4ca0724a545b25413bae607aa6e081`).

## Limits

- The capture metadata records a **historical** process, not one observed in
  this pass; no original-executable hash is bound inside that metadata.
- Equal timestamp/size/export RVAs is build identity, not byte equality.
- Residual section differences have no single proven cause; capture state,
  loader changes and possible hooks stay candidates.
- No launch, attachment, decryption or process-memory write was performed.
- A static carrier answers what bytes exist. It does not answer what the
  engine does at runtime, which file it loads, or whether any documented
  interface is exercised in play.
