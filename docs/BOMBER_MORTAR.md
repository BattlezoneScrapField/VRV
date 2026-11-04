# Bomber-Mortar (editor test weapon)

In the VRV editor, place the weapon pickup ODF **`vrv_apbmbmort`** and
collect it with a craft that has a compatible **MORT** hardpoint. Both the
pickup and equipped weapon are named **Bomber-Mortar**. For direct editor
weapon assignment use **`vrv_gbmbmort`**; its ordnance is **`vrv_bmbmort`**.

The weapon inherits the installed native `gmortar`, and its shell inherits
`mortar_c`: standard mortar firing and ballistics, with **`xbmbxpl`** for
ground, vehicle and building impacts. The explosion uses the installed
native bomber/Day Wrecker effect, including its damage and impulse.

No Armory entry, AI equipment, starting loadout or mission spawn was added.
Availability is through explicit editor placement/assignment; a map author
can save that test pickup into their map. Stock effects and models remain
references to the installed game. Actual editor pickup, firing, explosion
rendering and kill attribution still require an in-game check.
