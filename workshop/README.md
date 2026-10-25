# Publishing VRV on the Steam Workshop

The player path is subscription, **Mods > VRV**, then play. The native package
contains no Setup, CMD, PowerShell or external installer. Dependencies are read
inside the game when a mission starts. Profiles and saves stay in Documents.
The [content inventory](CONTENT.md) maps the package to source and records
exact prepared files and hashes. `setup/VRV-Setup.ps1` is a retired developer
compatibility tool; ordinary invocation returns without changing files.

Build the five DLLs with `build.cmd native`, then run:

```powershell
.\tools\New-WorkshopRelease.ps1 -Source $orderedInstalledRoots
```

Use the VSR directory first, all eight asset-pack roots in `item/Mod.ini`
order, then the game's `bz2r_res`. The command creates:

- `dist/workshop/VRV`: the single current complete item content folder.
- `dist/VRV.zip` and its SHA-256 sidecar.
- `dist/releases/VRV`: update instructions, release notes, item checksums,
  English/Russian page descriptions and change notes.

These paths stay the same for every release; the version is recorded inside
the package. The builder checks the replacement in staging before preserving
previous outputs under `dist/archive`.

Follow [UPDATE.md](UPDATE.md) to update existing item **3820486276**. Keep
`ITEM_ID` unchanged. The item root has only the four numeric metadata/preview
files; content lives under `VRV`, `Catalogue` and `VRV Documents`. Do not reuse
an old staging folder with `VRV Setup` left inside it.

VSR **1325933293** must remain a Required item, together with the eight asset
packs in `item/Mod.ini`. Keep the existing preview and visibility unless an
intentional publication decision changes them. Uploading is a separate final
publisher action; preparation does not claim that Steam received the update.

The English title/description must stay ASCII for the game's uploader.
If it reports Steam error 8 (Invalid Parameter), check those text fields.
Every update also submits visibility: verify it after uploading.

Single-host MPI gameplay is the verified scope of the current release; two-client
sync, late join and full IA command parity remain future work. A fresh Steam
download after upload is the final distribution check. See the newest
[release notes](../docs/releases/) and the
[native implementation evidence](../docs/WORKSHOP_NATIVE_INSTALL.md).

The original `New-Release.ps1` and non-native `New-WorkshopItem.ps1` paths are
legacy developer tools. They do not produce the current player distribution.
`New-WorkshopItem.ps1` now defaults to native output; the old mode requires
the explicit `-LegacySetup` developer switch.
Old 0.3.0 payloads are local historical material and must not be uploaded.
