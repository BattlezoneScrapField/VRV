# AI Jet and coordinated ground tactics

`Esc > Play > Jet >> > AI uses Jet` (`vrv.jet.ai`) defaults to On. Changes
apply during play and persist in preferences. MPI uses the host's synchronized
rule, through the existing native order stream; clients do not sample their
local menu to decide shared physics.

Only combat hover craft qualify: hover/wingman/morph tank classes, excluding
assault flags, slow heavy craft, workers, mortar bikes, Archers and Lancers.
Tracked tanks, walkers, artillery, turrets, service and construction units do
not acquire Jet. Player controls remain unchanged. Hover Aces retain their
existing controller, chance, rhythm and settings; ordinary Jet defers to
selected Aces, including their rest phase.

Computer-controlled Scion Sentries and Warriors remain eligible in their
morphed combat form. The native physics boundary used to reject every
deployed craft before consulting the AI planner, preventing those Scions
from using Jet while morphed. That restriction now applies only to a player's
deployed craft. Morphing keeps the same fuel, active burn and cooldown;
it does not grant a second impulse or refill. Native physics tests exercise
that path in worlds 0, 1 and 2; gameplay acceptance remains separate.

AI considers a burn for an elevated enemy, lateral close combat, or a
screened firing line. Go To, Follow and Formation keep their ground route
and do not trigger automatic Jet. Combat hops also refuse a corridor whose
terrain rises more than five metres above the launch ground: a predicted
landing on top of a wall is not proof of a route beyond it. A shot blocked by
a structure can cause a lateral rising manoeuvre only if the predicted flight
lands where the firing line is clear. Other craft never screen a firing line;
they stay hulls the flight must miss. The native attack run brings a craft
straight back to its firing spot, so a hop past a wingman only repeats
(T-863: scouts stacked on one target hopped out and back in place). An
airborne opponent is considered through the unit's known/visible target.

Every burn uses the configured player thrust, duration and cooldown, along
the craft's own up axis. A bounded angular-velocity controller banks towards
the selected direction while leaving native yaw/aim intact. It does not
teleport, hold altitude or add a separate horizontal boost. Native physics
applies the impulse in the current engine world. The existing snapshot copy
also copies the AI bank and Jet clock. HNTS appends AI fuel/attitude/switch
records without widening any older record; older tags still read their exact
prefix. Native handles are signed and negative handles are valid.

The forward model samples the full burn and ballistic arc against terrain,
hull clearance, intervening objects and the landing footprint, with the map's
gravity. It rejects unreachable targets, roofs, dangerous cliff drops and
uninspected flights. This is an approximation of the native collision/drag
solver, not an exact pathfinding proof. Rendered flights, moving blockers,
unusual collision meshes and two-peer MPI continuity still need gameplay
acceptance. `AI Jet:` log lines record the first 128 launches (tactics:
2 airborne counter, 3 flank, 4 clear shot). Older logs can also contain
1 climb and 5 obstacle; the current rule does not initiate those launches.

Ground recovery checks a downhill leg and its destination before redirecting
a stranded unit. Defend/Secure retains its post; the native CPU dispatcher
uses a ground detour. Old dispatcher/leader recovery no longer grants an
unmetered upward velocity hop. Ordinary airborne movement is left to physics.
Ground formations reserve separated berths using hull size, lateral lanes and
staggered rows; transit/service points retain their precise routes. Identical
Go To orders do not reset the progress timer. Secure admission checks the
same original objective and legs as its subsequent update.

Automatic mine control is separate from ordinary firing. A stationary or
advancing attacker does not dump mines with its guns. A moving retreat with
an enemy in its rear corridor, or an explicit mine-belt order, may place one
on uncovered ground. Live mines and simultaneous allied placements share
the same spacing check; native synchronized sequence breaks exact placement
ties. Ordinary weapon masks and a player's manual firing remain independent.
Mine policy runs each simulation turn, keeping an ammunition reserve.

AutoBuild/AutoPod protect selection at queue and Start Build. In local games
both stages wait while the command panel is open. MPI production does not
depend on local panel state. Both stages restore the current selection after
their native call. This intentionally delays local automatic production while
the player keeps a command page open.

Validation: `Test-AiJet.ps1` executes the planner, host, physics clocks,
prediction copy and bridge geometry in Debug and Release. The integration
suite also covers production automation, ground formations, mine policies,
legacy save tags, native physics/input ABI and unchanged raw save shapes.
Passing fixtures do not establish in-game or two-client acceptance.

Secure Pools follow-up: a nearby opponent now enters the same firing-lane
and flank handling as an existing response. Reacquiring it does not cancel
an active sidestep. A stationary native Attack without a recent confirmed
hit tries another checked firing position after four seconds, including at
point-blank range. Productive stationary fire stays in place. Go To progress
requires closing on its destination; lateral sliding cannot continually reset
the stall clock. Checked slope escapes also work while a craft is sliding,
search longer shallow diagonals and finish their downhill leg before restoring
the objective.

Hunt Chaos now uses checked local contour steering across cliffs for search
and combat approaches, retaining long native routes across open ground.
Empty exploration points exclude a 300 m radius around the team's recycler
and factory (reduced on small maps); actual enemies and resupply remain valid
there. If a whole search circuit lies inside that area, other map lanes are
tried. These changes retain the existing saved cohort and unit record layouts.

Computer fights that stall (T-800, 10.11.2026). The SyncTrace of a Scion
game showed Warriors and Sentries under the plan's Attack standing 15-18 s
on flat ground with the target 380-1200 m away; one pair stood 62-80 m from
the player's scavenger and never fired at it, and some turned in place. The
same game logged no AI Jet launch at all, while ISDF games logged 28-128:
Jet looked at the order's target only, and `Choose` refuses anything beyond
220 m. Changes:

- `AiDispatch::RestartStalledFight` (from `Unstick`): a craft under Attack or
  Hunt that made no 15 m of progress for 8 s, is slower than 2 m/s and has
  its target beyond 160 m takes a visible enemy within 200 m; after 15 s its
  Attack is given again (priority 0). The plan's own start took 7.5-10.5 s in
  that game, so a forming group is not split. Timing uses the saved anchors.
  VRV.log `Stalled fight: ...` (first 96).
- A parked look-at (T-943, 18.11.2026). The engine plan holds some craft on
  `CMD_LOOK_AT` (28) for good; the owner's mortar bike stood under fire that
  way. `IsIdle()` is false under any command, so neither layer claimed it.
  `Unstick` now times a standing look-at by the same anchors and never takes
  the slope detour; after 15 s the craft takes any hostile within 200 m (the
  `ReactIdle` call, seen or not), and a look whose object is gone is let go
  after 8 s. `CpuTactics::FreeUnit` accepts a look-at, so raids, patrols and
  ambushes can use such a craft.
- `aijet::Control`: when the order's target is beyond 220 m, the nearest
  visible enemy within 150 m is the jump goal instead.
- Audit: every 3000 checks of armed, eligible AI craft (world 0) VRV.log
  writes `AI Jet audit: ... launched N; off, order without fight, no visible
  enemy, target over 220 m, not a fight, airborne, terrain wall, no tactic,
  flight refused`. In-game effect is UNVERIFIED until the next play log.
