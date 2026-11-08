# Update the existing Workshop item

Target: **3820486276**. This is an update of VRV, so keep the existing item ID.

1. Use the single current upload folder `dist/workshop/VRV`, or extract
   `dist/VRV.zip` and choose its `VRV` folder. The folder containing
   `3820486276.cfg`, `.ini`, `.des`, `.dds`, `VRV`, `Catalogue` and
   `VRV Documents` is the item content folder.
2. Open the game's BZ2 Uploader and choose the existing VRV item **3820486276**.
   Select that extracted folder as its complete replacement content. The item
   has no `VRV Setup` folder; use the newly extracted folder directly.
3. Use `title.txt`, `description.en.bbcode` and `changenotes.en.bbcode` from
   this handoff. The Russian texts are also included. Keep the existing preview
   and visibility unless you intentionally change them.
4. Keep VSR **1325933293** and the eight asset packs in `3820486276.ini` as
   required items. Submit **Update** for the existing item.
5. Let Steam download the update. Start the game, select VRV in **Mods**,
   create/select a VRV pilot and launch a `[VRV]` Instant Action map. Play a
   second mission in the same process, then test an MPI lobby with one client.

Players only subscribe, wait for Steam and select VRV in Mods. They never run
CMD, PowerShell, Setup or an external installer. A dependency update takes
effect when a new mission starts. Profiles and saves stay in Documents.

The prepared ZIP has not itself been uploaded by this handoff. A fresh download
from Steam after the update remains the publisher's final distribution check.
Two-client synchronization and late join are outside 0.3.7 acceptance.

For later versions, change `VERSION`, release notes and Steam texts, then run
`vrv_build_latest.bat` (add `full` to force the native DLLs). It rebuilds the art,
the DLLs only when a source changed, and the upload folder. Keep `workshop/ITEM_ID` unchanged. The upload folder stays `dist/workshop/VRV`,
the ZIP `dist/VRV.zip`, and the publisher handoff `dist/releases/VRV`.
The builder prepares and checks the replacement in staging before archiving
previous outputs under `dist/archive`. Versions belong inside the package;
do not create versioned or suffixed siblings in the upload folder.
