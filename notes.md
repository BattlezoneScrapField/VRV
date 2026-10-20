# VRV breakthrough: Battlezone units that think for themselves

*Field notes, 15 October 2026. vacuum34, with Claude (Anthropic's Opus) as
pair programmer.*

> Historical prototype report, preserved from 15 October. The Shift+4 binding,
> panel restrictions, role split and save limitations below describe that
> prototype, not the current build. Current local controls are Hunt 6, Defend 7,
> Secure Pools 8 and Recycler Auto Pod 9. Tactical assignments now survive
> saves. See [current controls](docs/CONTROLS.md) for supported behavior and MPI
> limits; the prepared 0.3.0 package and later development changes are distinct.

I've wanted this since I was a kid playing Battlezone: you give your army
one order, and they look after your base on their own. They don't run off
hunting and they don't sit idle while a scavenger gets shot to pieces. As of
today it works in **Battlezone Combat Commander**, inside VRV, my open
replacement for the closed VSR mission DLLs.

Here's what we built, how it plays, and what the engine made us work around.

---

## What's new in the game

### Defend: Shift+4

Select your combat units and press **Shift+4**. From then on they look after
your scrap economy on their own:

- **They split into guards and escorts.** About half guard your deployed
  scavengers and patrol around them. The other half escort the scavengers
  that are still driving around looking for scrap. Every unit gets a post,
  and the posts are kept even.
- **Each unit gets the job that suits it.** Heavy, slow units (assault
  tanks, walkers, artillery like the Hadean Hedoux and the Scion Archer)
  take the fixed posts. Fast hover craft take the escort jobs.
- **They respond the way a commander would.** When a deployed scavenger is
  attacked, its own guards fight back, and the nearest other guards come to
  help, up to a third of the force. Everyone else stays where they are, so
  a single raid can't pull your whole army out of position.
- **They hit back, then go home.** A unit that gets shot answers the
  shooter, then returns to its post once the attacker is dead or gone.
- **They take free kills.** If an enemy extractor, scavenger, service truck
  or constructor is close and unguarded (no enemy fighters, turrets or gun
  towers near it), two idle units go and destroy it, then come back.
  Deployed enemy scavengers get hit first.

With no scavengers out, they patrol around your recycler. Give any of them
another order and that unit is yours again.

### Defend Pools: turret command 6

Turrets get a new command on slot 6: **Defend Pools**.

- Turrets go to your deployed scrap pools and skip the one next to your
  recycler, since the base already covers that one.
- **Protection is balanced.** Each turret counts the friendly turrets and
  gun towers already at every pool (plus turrets on their way there) and
  goes where protection is weakest. Every pool gets one before any gets two.
  Order turrets one at a time and each one fills the next gap.
- **They face the threat.** Each turret deploys on the side of the pool
  that faces the nearest enemy base, and turrets at the same pool fan out
  instead of stacking.

### Go To that fights back

A unit on a plain Go To that gets shot turns and kills the attacker, then
carries on to where you sent it, fighting anyone else who attacks on the
way. **Ctrl+Space** still gives the old "drive on no matter what" Go To.
(The "carries on afterwards" part is still being playtested.)

### Also new

- **Find Pool** for scavengers and **Heal All** for service trucks (from
  VRV 0.0.1).
- A launcher that starts the game straight into a test save (`VRVtest1.bat`
  passes `/edit VRVtest1.sav`), so testing a unit change takes seconds
  instead of building a base every time.

---

## The engine fought back (and what we learned)

Most of the work was finding out what Battlezone Combat Commander really
lets a mission DLL do. Things we learned, so you don't have to:

1. **The command panel is fixed.** Every command has a set slot (combat
   craft: 1 Follow Me, 2 Go To Nav, 3 Attack, 4 Hold, 5 Pick Me Up, 6 Hunt,
   9 Bailout, 0 Recycle; Scion morph commands on 7 and 8). A DLL can't add
   a line or a sub-menu. All it can do is rename an existing command (ODF
   `modeTextN`) and give that order a new meaning. Defend Pools is the
   turret's Hunt command, renamed and handled by the DLL.
2. **You can read the panel.** The text of each line is the interface
   variable `control.command.item<N>.text`. VRV writes every layout to
   `VRV.log`, which is how we got real slot numbers instead of guessing.
3. **You can't write the panel.** The engine redraws each line every frame,
   so a label written there never shows up. That's why Defend ended up on a
   hotkey.
4. **Hotkeys and panel keys are separate systems.** Number keys go through
   `BindDiscrete("mode_select_N")` in the input config. A `Bind()` in
   `bzgame_keys.cfg` runs next to it. So Shift+4 gives the normal Hold
   *and* sets a variable the DLL reads. The DLL starts Defend and replaces
   the Hold that arrives a moment later.
5. **Loaded games are different.** The game doesn't call `AddObject` for
   objects in a loaded save, so VRV scans the world once a second instead
   of relying on it.
6. **Turrets have their own rules.** An undeploy order leaves a turret
   standing deployed; a Go To makes it pack up by itself. Turrets deploy on
   their own when they stop, and it takes 8 seconds. `Deploy()` acts like a
   key press, so calling it too early cancels a deploy already under way.

Every one of these was found by playing, reading the log, and fixing it,
usually within minutes of each other.

---

## Limits right now

- Shift+4 Defend works in local games (Instant Action, local MPI). The key
  press is local, and a network game needs every machine to give the same
  orders.
- Defend and Defend Pools assignments aren't saved. After loading a game,
  give the order again. This also keeps older saves loading.
- Numbers like ranges and the one-third response are first guesses and will
  be tuned from play.

## Thanks

- The VSR team (General BlackDragon, Feared_1 and others). VRV runs on the
  VSR game data you already have installed.
- AI_Unit for the BZCC Stock Expansion ideas.
- GBD's BZCC documentation (ODF, UI, Lua), which made most of this
  possible to find.
- Claude (Anthropic) for writing and debugging the code with me in real
  time.

Battlezone II came out in 1999, and its units are still learning new tricks. More soon.
