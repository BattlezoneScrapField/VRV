# T-968 results (SRC-848)

## User request
Build mortar ladder into current build; fix pilot landing held-WASD movement loss.

## Mortar ladder
The ladder implementation was already present in source, build/native, dist/VRV.zip and the
Workshop staging folder. The owner's local dev tree, however, loaded mission DLLs from
`<BZCC>\VRV\Core\Missions` dated 2026-10-31 that had no ladder, because `VRV.cfg` uses that path
rather than the Workshop copy. Fixed by installing the freshly built native DLLs plus
`vrv_mortar_mount.cfg` into `VRV\Core\Missions` and `VRV\Core\Config\Escape`.

## Landing held-WASD fix
Native `Person::Sim` (public 2.0.185 RVA 0x16b338) is observed by the pilot input adapter.
The human branch previously returned early. It now calls `pilotlanding::RepairHeldMovement`,
which re-applies a physically held W/S/A/D byte into a zero walk control float at +0x71c/+0x718
immediately before Sim consumes it. A non-idle analog control is never overwritten and a key
that is not down never creates motion. Opposing keys cancel.

Files:
- `src/shared/PilotLandingInput.h` (new, pure helper)
- `src/shared/EnginePilotRetreat.h` (human branch wiring)
- `tools/tests/PilotLandingTests.cpp`, `tools/Test-PilotLanding.ps1` (new fixture, 12 checks x2 configs + 9 wiring/signature checks)
- `tools/Test-TacticalOrders.ps1` (suite registration)

## Verification
- `tools/Test-PilotLanding.ps1`: PASS, 12 held-WASD checks in Debug+Release, 9 wiring/signature checks.
- `tools/Test-TacticalOrders.ps1`: PASS, 128/128 scripts.
- `build.cmd native`: PASS, six DLLs rebuilt into build/native; all five gameplay DLLs carry 5 mortar-ladder strings.
- `Build-Latest.ps1 -SkipArt -ForceDll`: PASS; 7443 files, ZIP sha256 dc17865c4396649831598b9a8f8be8d8486ac5627f6443980d8cc87dbb31f27c.
- Live isolated `mortarladder` scenario on fresh test DLL 099f86f0: reached done marker, 12 rungs
  around the reticle, 3342 rendered frames across 204 turns, including the mask-3 gun+mortar case
  and 5 s / 7 s screenshots. Evidence: `.saipen/evidence/T-960/live-t968-mortar-20261121T230443-2e777167`.
- Fresh test DLL built and installed into the dev tree; owner must restart the game to load it.

## Not verified
The landing fix itself has no live in-game reproduction yet: no owner log or scenario for a jetpack
descent with a key held. The fix is constrained by the pure fixture and the native signature check,
but physical gameplay confirmation is still owed.
