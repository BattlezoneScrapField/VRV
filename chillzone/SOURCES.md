# Chillzone (T-493)

vacuum34's training and showcase ground, made by the owner for VSR and played
in his addon until VRV took it in (`___vacuum34\_MAPPACK1\Chillzone_general`).
In VRV it is the first map of Instant Action, "[VRV] (Chillzone) Training
Ground", and a friendly free-for-all in MPI.

| What | From | In VRV |
|---|---|---|
| The map: `Chillzone_1.bzn/.TRN/.TER/.SKY/.WAT` | the owner's `addon_vac34\Chillzone` of 14.10.2026, the same as `_MAPPACK1\Chillzone_general\Chillzone` | a local input like the other owned maps: `vac34_maps\Chillzone` (`Get-PackageData.ps1 -OwnedMaps`). `tools\chillzone_bzn.py` changes two things in the package's copy and nothing else: the mission DLL (`Empty.dll`, which nobody has, becomes VRV's `strategy02.dll`) and the 394 spawners' kind (`spawn` becomes `vrvcz_spawn`, the owner's spawner below; 111 other maps use the game's `spawn`). Then 2.0.185's layout (`bzn_compat.py`). |
| The spawner | `Chillzone_Assets\noscrap_Vsr_odf\spawn.odf`: the game's `spawn.odf` with the owner's lines (spawned units come piloted, no scrap, no scorch) | `source\spawn.odf` as it is; `vrvcz_spawn.odf` in the item |
| The units that leave nothing | `Chillzone_Assets\noscrap_Vsr_odf\*_vsr_n.odf`: VSR's `*_vsr.odf` each with the owner's lines (no scrap, no scorch, the pilot stays) | VSR's files are not VRV's to carry. `source\kinds.txt` names each kind, its VSR parent and the owner's lines; the startup makes the kinds from the installed VSR files (`src\shared\Chillzone.h`, `MapPreparation.cpp`). They also leave no VRV wreck and carry the weapons below. |
| The brighter weapons | `Chillzone_Assets\vac_Weapons`: the game's chain gun, minigun and ion gun with the owner's colours, flashes and the ion gun's long-lived shots | `source\weapons` as they are; in the item under VRV names (`vrvcz_gchain_c.odf`...), so only Chillzone's craft fire them: the map's own kinds carry them, and on Chillzone the mission puts them on every other craft and on weapons picked up (`ChillzoneHost.h`). Everywhere else the game's weapons stay. |
| `apgun_500m`, `apiong_500m`, `ivtank_5.odf`, `apmdmg.odf` | `Chillzone_Assets` | not carried: the map has no such object (`apmdmg.odf` is the game's own) |
| `Chillzone_1.inf`, `.des`, `vrvcz_vehicles.odf` | VRV's own | the map's listing and description, its [VRV] settings (start, the map's opponents' teams) and MPI's three craft |

No preview picture yet: the owner has none for Chillzone, and VRV makes no
pictures of its own for the owner's maps.

`tools\New-Chillzone.ps1` builds `mod\Data\Chillzone` from this folder;
`-Import <Chillzone_Assets>` takes the owner's files again.
