# Native Workshop installation work

## 0.3.1 acceptance update

The selected subscribed-item context has loaded the native DLL, IA route and
UI without player Setup. The repeated-mission, runtime source-refresh and saved
route checks are recorded below. A local one-host MPI test now also accepts
real keyboard input for combat Hunt/Defend/Secure Pools, turret Defend Pools/
Secure Pools, medic Heal All and scavenger Find Pool. Production logs record
complete captured selections and successful world-zero application. Role-mixed
requests are rejected as a whole; compatible combat/turret Secure remains valid.

Earlier direct console and virtual-key input probes were insufficient input
evidence. Scan-code injection into the owned game window established actual
group/key delivery. Recreating an initialized native command panel was rejected;
the accepted route keeps native controls and adds independent VRV rows.

The transport-independent foundation and remaining IA-to-MPI 1:1 work are in
[MPI_PARITY_PLAN.md](MPI_PARITY_PLAN.md). The installed Workshop reference study
is [WORKSHOP_REFERENCE_FINDINGS.md](WORKSHOP_REFERENCE_FINDINGS.md). Real
two-client synchronization, late join and a fresh Steam download after the
publisher uploads remain outside the completed local checks.

The player-facing goal is subscription, in-game mod selection and play, with
no external setup command or generator after dependency updates (T-101).
The current player instructions use subscription and the game's Mods menu.
The retired Setup entrypoint and its legacy item templates were deleted, so
the repository has no installer to confuse a player. Workshop builds produce
the native item only and reject external setup executables/scripts. See [the content inventory](../workshop/CONTENT.md)
for the exact prepared package. A local build does not prove that Steam has
delivered it; a fresh subscription after upload remains a separate check.

`build.cmd native` builds the five DLLs into `build/native` with the direct-map
factory enabled. `tools/New-WorkshopItem.ps1 -Native -Source <ordered installed
roots including stock>` produces `dist/staging/VRV-native-preview`. It contains the
native policy/UI bundle, original map-listing markers, combined map metadata,
the DLLs and player guides. It contains no setup scripts or generators. The
builder refuses ordinary Strategy binaries and missing source roots before
replacing an existing output. The in-game description and both player guides
use subscription and mod selection as their installation path. The preview's
`BUILD_MODE` file retains the outstanding Steam acceptance boundary.

The native config explicitly mounts the dependencies listed in `Mod.ini`,
followed by stock resources and then the separate `Catalogue` directory. It
does not call `AddGlobalConfigMod`, which could recursively expose its own
markers above the actual maps. Old `Generated` output is not mounted.

`VRV_DIRECT_SOURCE_MAPS=1` builds Strategy02 with VRV's Instant Action mission
factory for offline original strategy maps. The existing `-ReuseSourceMap`
catalogue mode writes IA metadata without copying or rewriting BZN geometry.
Native runtime projection is manifest-gated in both Instant and Strategy02
entry points. An installation without the native bundle retains its legacy
path. The experimental factory uses `NativeMissionRouter` for original maps.
New local missions use the current IA map description's flag; networking and
direct strategy launches retain Strategy. Native IA saves carry a versioned
typed prefix, selecting Instant independently of the current menu state.
Legacy Strategy saves retain their complete original record layout: the router
passes the already-read starting-list count to the actual StartKit reader.
Existing Instant.dll saves keep their ordinary entry point. Unknown/truncated
prefixes and native IA state received through networking are refused.

`tools/New-RuntimeData.ps1 -Source <ordered installed roots> -OutDir <new path>`
builds developer inputs: a source-independent AI policy, silence audio, VRV key
bindings, original command controls, filesystem configuration and dependency
root identifiers. The policy is exported from the same profiles as the legacy
installer; it contains no frozen unit list, upstream UI or unit data. At each
preparation, `RuntimeSources.h` discovers current ODF basenames in the installed
dependency roots and profile addon directory. SDK `LoadFile` then supplies their
bytes in the clean engine VFS priority order. `RuntimeAi.h` resolves current
inheritance, patches current units, remembers nonempty original radio reports,
and synthesizes missing Commander definitions from current scouts. New or
removed units, changed classes and dependency-supplied Commander definitions
are handled without rebuilding the policy. Required missing dependency roots
refuse preparation; installed names containing spaces/parentheses are supported.

At mission construction, `WorkshopBootstrap.cpp` selects the clean `base`
stream and loads every required original through SDK `LoadFile`. The runtime
helpers apply the edits in memory. Unsupported UI shapes or invalid policy fail
before any projected files are mounted. Output uses a new private profile
directory under `Runtime`, never the Workshop, game installation, old generated
data, or an earlier session. Native output uses wide Windows paths and
`CREATE_NEW`; a preexisting Runtime junction is refused. No child process is
started. A loader stream exposes a unique generated config by resource name,
then selects only that session's projection above `base`. An ODF sentinel
confirms that the resource stream resolves the new directory. Absolute filenames
cannot be passed directly to `IFace_Exec`: the engine rejects them.

`RuntimeSession.h` records the intended output names before writing data and
holds an exclusive Windows file lease on that session's ownership manifest.
After switching back to the source stream, the next preparation releases its
previous projection. Failed writes release their pending session after the
source stream is restored. A new preparation also collects unlocked sessions
left by terminated processes, including incomplete output. Collection removes
only direct files listed by a valid manifest and its matching mount config;
unknown files, nested folders, links and active leases refuse the entire
cleanup. Earlier experimental folders without an ownership manifest remain
untouched. Instant and Strategy `PostRun` hooks explicitly select the source
stream and remove the projected stream before releasing session files. This
order matters: the next mission loads UI and map objects before constructing
its DLL. An unexpected unload or missing unmount config retains the files for
later recovery, so the engine never indexes deleted output merely because a
DLL was released.

The next gameplay update loads the projected UI once. HUD controls use
`IFace_ExecScaled(..., false)` and the escape screen uses
`IFace_ExecScaled(..., true)`; key bindings contain no controls and use the
ordinary execution API. Reexecuting the full native command CFG aborts on
duplicate control-class definitions, so the loader executes only VRV's own
command-control fragment. Reexecuting the projected escape CFG preserves its
native events and attaches VRV's enter/leave callbacks. All required top-level
resources are checked before the UI changes, and subsequent updates do nothing.

`Test-RuntimeData.ps1` runs the production text transformations in MSVC and
compares every ODF section/key and every UI token against the current installer
generators. It reuses the same policy bundle across four source generations,
including additions/removals, changed inheritance, empty/new radio reports and
an upstream Commander. It also checks that private source sentinels do
not enter the bundle, preserves native recycle dispatch and rejects malformed
inputs. CI runs the test in Windows PowerShell and PowerShell 7.
`Test-RuntimeUi.ps1` executes the production UI loader with local/network engine
boundaries: scale domains, one-time application, missing-resource preflight and
native-control preservation. Its scale assertion rejects the unscaled loader
that produced the reported clipped-menu regression.
`Test-RuntimeSession.ps1` exercises actual Windows file leases, junctions,
Unicode profile paths, repeated preparation, missing output files and an owner
process killed before cleanup. It checks that live/foreign/linked data remains
unchanged and abandoned owned data is removed. CI runs this in both shells.
`Test-NativeMissionRouter.ps1` executes the production router and actual
StartKit reader against typed save records, including stale shell selections,
legacy counts and callback/world forwarding. `Test-PackageData.ps1` exercises
both old builders and the native preview, including source-data exclusion,
marker priority, missing-source and wrong-binary refusals.

Remaining acceptance work:

- Exercise actual command-row clicks and hotkeys after native construction,
  and additional resolutions/menu scales. An actual 1918x1080 escape-menu
  capture verifies the scale correction, with both columns and bottom controls
  inside the window. New-unit ODF refresh and escape callbacks have also passed
  isolated engine probes; complete interaction coverage remains open.
- Verify an actual Steam dependency update and the selected-mod context. A
  controlled addon-source change across two native missions already passes in
  one process, including observed object properties, UI reload and absence of
  stale VFS references. This does not claim a live Steam download was exercised.
- Complete original-name multiplayer catalogue and lobby option acceptance.
  IA/native save replay and direct strategy routing have passed isolated engine
  runs; existing Instant saves and legacy Strategy records remain distinct.
- Verify complete command-row/hotkey interactions in the native package and
  confirm the required mission-entry coverage before making it the default.
- Verify a fresh Steam Workshop subscription and in-game mod selection, and
  retain the separate two-client MPI acceptance requirements.

The session-cache oracle executes 127 checks in PowerShell 5.1 and 7. A
deliberately leaking copy fails the unchanged oracle. A real engine probe
prepared twice in one process, collected a partial abandoned session, loaded
native UI, exited normally and left no session directories or mount configs.
The first two-mission reset probe exposed five missing indexed UI/ODF files:
DLL destruction removed output while its VFS stream was still active. The
corrected PostRun release unmounts first. The same final engine oracle rejects
that original result and accepts two mission loads/two native generations in
one process, second-mission UI active, zero missing indexed files, normal exit
and zero session/config residue. `Test-RuntimeUi.ps1` now executes 29 checks,
including release order and recovery retention when the source config is
missing. A copied subject deleting before unmounting fails that oracle.
The earlier `mission.restart` probe remains an incomplete request-state
observation; the successful two-mission probe uses `mission.reset`.

The saved-route oracle executes 124 checks in both shells, including PostRun
forwarding to each delegate. A copy selecting
Strategy for native IA state fails the same oracle. A real native IA save
replayed in a fresh profile with its IA menu flag zero; a separately opened
original strategy map followed the Strategy branch, both exiting normally.
The router does not migrate earlier private experimental saves that placed
untagged Instant state under Strategy02.dll.

The 404-file native package passed the content scan and an actual IA menu
launch using its optimized DLL and generated configuration. That local probe
substituted only the two local-Workshop directory aliases with absolute paths
to the unpublished package. Dependency aliases and mount priority remained
unchanged. The DLL, UI and original Dunes geometry loaded; the game exited
normally, no Generated folder existed, all package hashes stayed unchanged and
no runtime session remained. This is not a fresh Steam subscription or actual
Mods activation result. Both-shell package fixtures execute 162 checks.

A separate disposable item-directory test established that a different numeric
config filename does not activate that item. `AddLocalWorkshopDirRecurse`
continued to resolve the currently selected subscribed item (3820486276),
even though `AddWorkshopConfigs` saw the new local folder. The test therefore
loaded the existing Strategy DLL and correctly failed native-module acceptance.
The disposable item was removed and every original installed-item file stayed
unchanged. Actual Steam activation must be tested through the selected mod
context; an arbitrary local item directory is not a subscription substitute.

A native command probe used the stock group-selection command to select one
tank. The original command panel, Go To Nav row and both VRV 7/8 roots became
active in the real engine. Executing the exact command statements extracted
from the packaged 7/8 Button::Press handlers accepted Defend and Secure Pools
for that tank. The engine clears selection after the first order, so the
probe reselects the tank before the second. This verifies resource-to-controller
dispatch; posted Win32 key/mouse messages did not establish physical input
delivery and are not claimed as a successful click/hotkey test.

In another isolated engine process, a test-only tank was built from a private
addon ODF during each of two native missions. After observing maximum health
111 in the first mission, the test controller changed that source file to 222
before the mission reset. The second mission built the tank with maximum
health 222. Both generations exposed the native canHunt=1 projection although
the source explicitly specified canHunt=0. Two loads shared one process,
reported no missing indexed files, exited normally and left no runtime session
or Generated directory. Only the private test profile's source file changed;
no Workshop dependency was edited and no Steam update is implied.

An isolated original Dunes map has loaded the native candidate with no
`Generated` folder or sampled setup child process: 92 ODF recipes and four UI
files were projected in-process, with a successful resource sentinel and normal
game exit. That demonstrates the component, not the remaining acceptance items.

A disposable real-engine probe prepared the data twice before constructing the
mission. Its two session directories had identical file hashes. An additional
test-only recipe set an inherited tank variant's maximum health to 314159;
`BuildObject` followed by `GetMaxHealth` observed 314159. This establishes that
newly created units can consume the projection in that lifecycle.

Before the UI hook, at the first `Execute`, activation/query of VRV command and escape roots
returned inactive. Executing the original VRV UI fragments explicitly before
the same queries returned active for both command rows and the Orders page,
with normal exit. Calling `mission.escape` at that early tick did not establish
the same result. These are bounded timing observations: they do not prove the
controls remain absent after normal UI initialization. A later delayed probe
established inactive roots at tick 10; the production hook now loads them once.
The reported clipped-menu regression came from executing the escape CFG at the
HUD scale. The corrected menu-scale call was checked against an actual game
capture, rather than inferring visual acceptance from control activity alone.
Diagnostic health changes and probe-only menu commands remain in copied sources
under project evidence.

The current native policy was also exercised against the actual installed
engine resources: 3031 discovered ODF names, 106 generated ODFs, and 10827
section/key values matching the existing installer. The four-generation
fixture executes 57 native checks and 1010 semantic/bundle checks in both
PowerShell versions. This establishes current AI projection and update
classification, not an arbitrary live Steam update while the game is open.

An INF by itself is not enumerated in the ordinary IA map list. Native
catalogues therefore use `New-SkirmishMaps.ps1 -ReuseSourceMap
-CatalogueOutDir <separate root>`. The higher-priority metadata mount contains
one combined IA/NetVars INF per map. The separate catalogue contains tiny
original BZN listing markers and must follow **every** original map dependency
in mount order. The original subscribed BZN then supplies actual geometry at
launch. A real menu login/select/launch probe has demonstrated that route for
the original Dunes map; marker contents contained only an original comment.
Full catalogue and multiplayer acceptance remain required. In particular, a
recursive mount of an entire item through `AddGlobalConfigMod` must not expose
these markers ahead of map assets; native Workshop packaging must use an order
that preserves this invariant.
