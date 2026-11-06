# VRV — Vacuum Recycler Variant

VRV adds Instant Action skirmishes, computer opponents, hover aces and unit
orders to your installed VSR maps and units.

## Start playing

This candidate targets Steam's **Default Public Version**, game version
**2.0.185**. Select that exact entry under **Game Versions & Betas**. The
separate **community** and **communitypatch** branches have different native layouts.

1. Subscribe to VRV, VSR and all required items. Let Steam finish downloading.
2. Start Battlezone Combat Commander, open **Mods**, select **VRV** and let the
   game restart.
3. Create a pilot in VRV's separate profile. Open **Instant Action** and choose
   a `[VRV]` map, or create a multiplayer game.

No setup program or command is required. On startup VRV prepares compatible
copies of installed maps, then returns to the menu or pilot login. After Steam
updates a map dependency, restart VRV before playing its changed maps.

Multiplayer players need matching VRV and dependency versions. The 0.3.20
candidate sends Hunt/Defend/Secure Pools, role orders, Follow, AutoBuild 0 and
AutoPod 9 through native player command history. Joining players no longer
disable these controls. Each team keeps its own production choices and switches.
Paired gameplay and late-join acceptance still require a live test.

In MPI, **Esc > Game** has **VRV Orders**, **Heal All** and full enemy/ally
**Aces** controls at the upper right. The host controls shared gameplay rules.
Each player controls their own production choices, AutoBuild and AutoPod.
**Restore VRV defaults** resets the controls, including quiet autonomous radio.

## Your files

VRV keeps pilots, saves, settings and `VRV.log` under
`Documents\My Games\Battlezone Combat Commander\VRV`. It creates private
temporary runtime data there and removes its own finished sessions. Your
Workshop files and base-game installation are read only.

For a problem report, include your VRV version, map, settings, `VRV.log` and
the newest `Battlezone*.log` from the parent game-profile folder.

To remove VRV, select another mod in **Mods**, then unsubscribe. Your profile
and saves remain available. Credits and licensing information accompany this
guide.
