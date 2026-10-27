# Native object model: public 2.0.185

This reference records which native classes, inheritance edges and virtual
tables are provable from **RTTI metadata in the recorded public 2.0.185
capture**, and what that does and does not say about an object's memory
layout. It replaces name-only inference about the engine's class tree with
measured type descriptors, complete-object locators and vftable runs. It does
not describe object sizes, data members, serialization or behaviour; the ODF
class labels used by content authors are **not** mapped here.

Reviewed **2026-10-27**. **Observed** means read from the named capture bytes
by the parser below; **inference** marks a reconstruction such as a direct-base
name derived from a preorder count. The carrier and address rules are in
[Binary carriers](BINARY-CARRIERS.md). Read this page together with the
existing [ODF](ODF.md) and [mission ABI](MISSION-ABI.md) references; it does
not duplicate them.

## Input and method

| Input | Identity |
| --- | --- |
| Capture image | `public-2.0.185-live.exe`, SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`, image base `0xde0000` |
| Method | Independent file-backed x86 MSVC RTTI metadata parser — not an REA Evidence record |
| Parser | `_BZ_REA/tools/analyze_object_model.py`, SHA-256 `66fdcda3f173b34e426ff806eb5cefa76fa6f61de37ec36d1b56992c4835fc50`, `pefile` 2024.8.26 |
| ABI reading | LLVM Microsoft C++ ABI sources for RTTI/hierarchy/complete-object-locator shapes |
| Machine-readable result | [`object-model.json`](object-model.json), 811 classes with addresses, bases and vftable runs |
| Full analysis record | `_BZ_REA/evidence/deep/object-model/rtti-analysis.json` |

The parser walks `.rdata` only, validates each candidate's type descriptor,
hierarchy descriptor and complete-object locator, and bounds every read
(256 base descriptors per hierarchy, 2,048 consecutive vftable pointers, 512
type-name bytes). A known-good locator (`0x41f2c0`) is re-parsed as a control;
two deliberate negatives — a bad locator type pointer and an unbounded
hierarchy count — are rejected. 926 locator signatures and 1 hierarchy
descriptor outside `.rdata` were rejected rather than repaired.

## Inventory

| Observation | Count |
| --- | ---: |
| Validated type descriptor candidates | 857 |
| Types with a located vftable (class inventory) | 811 |
| Validated complete-object locators | 830 |
| Located vftables | 830 |
| Vftables with more than one consecutive code slot | 743 |
| Largest consecutive code-slot run | 160 |
| Vftables with indexed function slots | 801 |
| Secondary vftables at non-zero complete-object offset | 25 |
| Hierarchies flagged multiple inheritance | 14 |
| Hierarchies flagged virtual inheritance | 5 |
| Historical tables revalidated exactly | 651 of 651 |
| Historical tables that failed revalidation | 0 |
| Additional types beyond the historical inventory | 160 |

The 651/651 agreement is a **revalidation** of an earlier inventory of this
build, not independent corroboration: this parser reproduced every earlier
table identity with no recorded mismatch. The comparison record does not bind
the earlier inventory to a carrier hash, so the shared-input caveat stands.

## Families by transitive RTTI ancestry

Grouping every class under the roots its hierarchy actually reaches:

| Transitive family root | Classes |
| --- | ---: |
| `RootObj` | 170 |
| `EntityClass` | 134 |
| `GameObject` | 82 |
| `AiTask` | 79 |
| `AiProcess` | 71 |
| `WorldPart` | 42 |
| `Weapon` | 27 |
| `IControl` | 20 |

A class appears in more than one family when its hierarchy reaches more than
one root, so the column does not sum to 811.

## Core hierarchy, as observed

Type descriptors and vftable runs are capture RVAs; slot counts bound the
consecutive pointer run and are **not** virtual-method signatures.

| Class | Direct base(s) | Type descriptor | Vftable | Consecutive slots |
| --- | --- | --- | --- | ---: |
| `GameObject` | `ENTITY` | `0x47a0f4` | `0x3bf6fc` | 126 |
| `Craft` | `GameObject` | `0x47a0e0` | `0x3bcbe0` | 141 |
| `AirCraft` | `Craft` | `0x47b864` | `0x3b9158` | 145 |
| `Building` | `GameObject` | `0x47b924` | `0x3bb210` | 127 |
| `Weapon` | `ENTITY` | `0x47c350` | `0x3da4c8` | 87 |
| `AiTask` | `SObject` | `0x479c80` | `0x3a5f58` | 16 |
| `AiProcess` | `SObject` | `0x479c48` | `0x3a5edc` | 15 |
| `WorldPart` | none recorded | `0x479c0c` | `0x3a5dd4` | 11 |
| `EntityClass` | none recorded | `0x47a1c0` | `0x3d6f94` | 11 |
| `IControl` | none recorded | `0x4804a8` | `0x41ad24` | 16 |
| `RootObj` | none recorded | `0x47a090` | `0x3ec254` | 1 |

Two observations matter for reconstruction and neither is a layout claim:
`GameObject` and `Weapon` both name `ENTITY` as their direct base, so gameplay
objects and weapons share a common RTTI root; `Craft → GameObject → ENTITY`
and `AirCraft → Craft` are the deepest widely used chains in the recorded
inventory. The concrete unit classes (`APC`, `Armory`, `Artillery`,
`AssaultTank`, …) sit under `GameObject`, while their `*Class` counterpairs
sit under `EntityClass` — the engine's familiar class/instance split, observed
rather than assumed.

## Reading the artifact

`object-model.json` is the public, address-bearing form. Per class it carries
`name`, `decorated_name`, `type_descriptor_rva`, `hierarchy_rva`,
`hierarchy_attributes`, `direct_bases_from_preorder`,
`flattened_base_names_including_self`, `base_adjustments` and `vftables`
(`rva`, `locator_rva`, `complete_object_offset`, `consecutive_code_slots`,
`indexed_function_slots`, `termination`). Lookup example:

```sh
jq -r '.classes[] | select(.name=="Craft") | {type_descriptor_rva, direct_bases_from_preorder, vftables}' \
  docs/engine/object-model.json
```

## Limits

- RTTI describes inheritance and subobject metadata only. It gives no
  `sizeof(class)`, data-member offsets, serialization order or virtual-method
  semantics.
- Direct base names are **inferred** from validated preorder subtree counts;
  flattened descriptor names and adjustment values are observations.
- A consecutive executable-pointer run bounds a candidate vftable; it does not
  establish any slot's signature or calling convention.
- Types without a located vftable are excluded from the class inventory even
  when a descriptor-like name exists; an absent type does not prove absence
  from the engine or from runtime state.
- No RTTI-to-ODF `classLabel` association is inferred from matching names.
- Addresses are capture-specific RVAs. They are not disk addresses or live
  absolute addresses, and they do not carry to another build.
- Nothing here was observed executing. RTTI presence says a class exists in
  the image; it says nothing about which instances a mission creates or how
  the engine dispatches them.
