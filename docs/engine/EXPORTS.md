# Export surface: public API, embedded libraries, internal code

This reference answers a question that decides where engine research has to
look: **is there any undocumented exported function left?** For public
2.0.185 the answer is no. Every named export belongs either to the installed
SDK surface or to a statically linked third-party library. Capabilities the
engine does not export are internal procedures, and they can only be cited as
an RVA on a named carrier under [binary carrier](BINARY-CARRIERS.md) rules.

Reviewed **2026-10-27**. Observations come from the recorded PE export
directory and a recorded procedure inventory; no game process was started.

## Identity

| Input | Identity |
| --- | --- |
| Exported artifact | `battlezone2.exe`, SHA-256 `2319fb1cbb3a1d35e8d3ffddb501f8b9518db1c9ebab893d34d7024d8535f426` |
| Export record | `ev_44a0b3cbd1500d076ae98073eddd3a47aec23bccadd5053e684ee6fb6fb06218` (`_BZ_REA/evidence/rea/exe-exports.json`) |
| Procedure inventory | `functions.tsv`, SHA-256 `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e`, one recorded Ghidra project's analysis of the capture |
| Machine accounting | `_BZ_REA/evidence/deep/surface/export-surface.json` (generator `_BZ_REA/tools/analyze_export_surface.py`) |

## Every export row has a known owner

| Owner | Export rows |
| --- | ---: |
| Engine API (free functions) | 446 |
| RakNet (third party) | 344 |
| libcat crypto (third party) | 95 |
| DataStructures (third party) | 5 |
| Other C++ symbols | 2 |
| **Total** | **892** |

The 344 RakNet rows are ordinary C++ symbols pulled in with the networking
library — templates, allocators, `cat::` crypto classes and RakNet internals.
They are exported because the linker exported everything, not because the
engine offers them as an interface. Treating them as engine API would
document a dependency, not the game.

## The engine API is fully declared

| Observation | Count |
| --- | ---: |
| Distinct engine free-function names | 412 |
| Export rows carrying those names | 446 |
| Names declared in the installed headers | 412 of 412 |
| Undeclared exported engine names | 0 |
| `DLLEXPORT` declarations in the installed headers | 414 |

Overloads explain the difference between 446 rows and 412 names: one name can
occupy several export rows, and one reported address can serve several names,
so the row count is not a function count.

Two declared names have no matching export:

- `StoppedPlayback` — the installed header annotates it itself:
  "Does not exist in .lib/.exp exports." The SDK documents the gap; it is not
  an undocumented bonus.
- `__declspec` — a declaration-form parse artifact, not a function name.

This is a strong negative result worth stating plainly: **the shipped binary
does not hide a public API.** Anything a mission DLL can call is in the
installed headers. Signatures are documented there; semantics are not, and
signature presence still proves nothing about behaviour, reachability or
runtime success — see [mission ABI](MISSION-ABI.md).

## The undocumented surface is internal

| Observation | Count |
| --- | ---: |
| Procedures in the recorded inventory | 14,122 |
| Named procedures (excluding thunks) | 770 |
| Auto-named `FUN_` procedures | 13,318 |
| Thunks | 34 |
| Code bytes covered | 3,069,651 |

The named rows are predominantly compiler/runtime, STL and RakNet helpers;
the engine's own internal routines are the `FUN_` majority. That is where
undocumented capability lives: ODF parsing, AI dispatch, resource lookup,
simulation and rendering internals that no header declares and no import
table names.

A capability claim about this layer needs, at minimum:

1. the **RVA** and the **carrier** it was read from ([binary carriers](BINARY-CARRIERS.md));
2. the **call path** that reaches it (an export, a vtable slot from the
   [object model](OBJECT-MODEL.md), or another analysed internal);
3. what was actually **observed** — instructions, callees, constants — and
   what remains inference;
4. a bound: one recording's procedure inventory is not proof that a function
   exists everywhere, or that any code calls it at runtime.

## Relation to existing references

- [API reference](API-REFERENCE.md) — the per-function layer: one entry for
  every one of the 412 engine names, with its declared signature, header
  comment and measured span.
- [Mission ABI](MISSION-ABI.md) — the exported mission boundary and its exact
  decorated linkage.
- [Object model](OBJECT-MODEL.md) — the internal class/vtable layer that gives
  unnamed procedures a dispatch context.
- [ODF](ODF.md) — an exported API whose implementation lives in internal,
  previously unnamed routines; the worked example of this boundary.
- [IFACE reference](../IFACE_REFERENCE.md) — a documented internal control
  surface whose behaviour is observed, not exported.

## Limits

- Export-directory completeness covers declared names only; dynamically
  resolved APIs and forwarders are a separate question.
- The procedure inventory is bounded by one analysis session and its function
  recognition; unnamed code can be larger than recognised code.
- A distinct name is not a distinct implementation, and a shared address is
  not shared behaviour.
- Nothing here is a runtime observation: load success, call order and effect
  remain unproven without a scoped experiment.
