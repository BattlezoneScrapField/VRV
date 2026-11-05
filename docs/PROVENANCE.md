# Provenance rules

VRV exists so that its code can be published. Every line in this repository
must come from one of the sources below.

## Allowed sources

1. **Battlezone II 1.3 public DLL source** (`BZ2 1.3.7.2-b132L Dll Source Code`).
   Released by the 1.3 team "to give aspiring DLL authors a template to work
   from". It carries no formal license; keep its files recognisable and record
   every change in `docs/CHANGES.md`. A template file that carries the
   original studio's copyright header is never committed as is: VRV writes
   its own replacement (`src/shared/StartKit` replaced the starting-vehicles
   reader this way).
2. **BZCC SDK headers** (`ScriptUtils.h`, `AiCmds.h`) and `battlezone2.lib`
   from the game install. They are referenced from the install at build time
   and are not copied into this repository.
3. **New code written for VRV.** Behavior may follow VSR, but it is written
   from a description of what the player sees and how the feature is
   configured: VSR's published documents (`VSR Documents/`, map `.inf` and
   `.trn` conventions, ODF parameters), observed gameplay, and public forum
   posts. `docs/BEHAVIOR_SPEC.md` collects those descriptions.
4. **Openly licensed projects**, under their license terms, with attribution
   (ExtraUtilities2 by VTrider, LGPL-3.0, was used as a basis and as a
   reference while building VRV: its published Lua/C++ API documentation and
   design approach informed VRV's own code; VRV's code is written anew and no
   EXU2 source file or binary is included).

## Not allowed

- Anything taken from decompiled or disassembled VSR binaries, or from the
  VSR PDB files: no copied, transliterated, "cleaned up" or paraphrased
  functions, no data tables or constants lifted from them.
- Code from the unlicensed Lua port of VSR, or any other source whose license
  does not allow redistribution.
- VSR's own data files (ODFs, maps, configs, models). VRV loads them from the
  user's installed workshop items and only ships its own overrides.

## Never published

`tools/Test-Publishable.ps1` enforces this list; the `pre-commit` and
`pre-push` hooks in `.githooks/` and the GitHub Actions checks run it, and
`tools/New-Release.ps1` runs it on the package before zipping, and
`tools/New-WorkshopItem.ps1` on the Workshop item folder. What each channel
publishes, and the terms of every upstream part, are in
[LICENSING.md](LICENSING.md).

- Copyright notices in `src/`, and the names of the studios or publishers
  behind Battlezone II and BZCC anywhere in the repository or a release.
- Decompiler output of any kind: no pseudo-code anywhere. One exception, made
  by the owner on 05.11.2026 (T-665): the engine research notes in
  `docs/engine/` and `docs/iface/` are published with the source, and they may
  name engine addresses by their Ghidra labels (`FUN_`, `DAT_`, `LAB_`,
  `PTR_` + hex). They describe the 2.0.185 executable in prose, tables and
  measurements; they hold no decompiled bodies. Decompiler type and register
  tokens (`undefinedN`, `unaff_`, `in_stack_`, `extraout_`) stay blocked
  there too. The copied third-party guides in `docs/engine/sources/` are
  ignored by git and are never published.
- SDK and game files (`ScriptUtils.h`, `AiCmds.h`, `*.lib`), binaries, PDBs,
  Ghidra projects, `reference/` and `vsr_study/`.
- Local imported maps and upstream multiplayer shell derivatives. The two
  package builders use the explicit `tools/Get-PackageData.ps1` inventory;
  unlisted local data is not copied. The frozen 0.3.0 baseline contains eight
  upstream shell derivatives and must not be published; see `LICENSING.md`.
  `mod\Data\Maps` also holds the owner's own vacuum34 map pack. Git never
  tracks it. Since 0.3.9 the native Workshop item publishes the ten maps
  named in `Get-PackageData.ps1 -OwnedMaps`, their own files only; anything
  else in `mod\Data\Maps` stays local. The installer still carries the pack
  into a local VRV install, and `tools\Test-LocalMaps.ps1` verifies it.

Enable the hooks once per clone: `git config core.hooksPath .githooks`.

## Working rule for VSR features

Write the behavior down in `docs/BEHAVIOR_SPEC.md` first, in plain words and
with the public source it came from. Implement from that entry, not from any
VSR binary. When observed behavior and the published notes disagree, test in
game and record the result in the spec.
