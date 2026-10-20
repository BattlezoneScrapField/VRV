# Historical blocker audit — 2026-10-18

This reviews the 39 blocked records captured before the latest Chaos report.
An old blocker label is not proof of an unfixed defect. A passing component
fixture does not establish unobserved live or multiplayer behavior.

## Conditions that have changed

| Work | Current evidence | Remaining action |
|---|---|---|
| T-75, T-78 | The operator explicitly confirms local 0.3.0 Defend 7 / Secure Pools 8 dispatch, absent extra service-truck rows, and Recycler Auto Pod 9. Current UI/key fixtures pass. T-78's wait for T-79/T-80 is stale: both dependencies are done. | Close the local dispatch/panel verification using the operator report and the same-oracle regression; retain network limitations. |
| T-3 | `Strategy02` reads `network.session.ivar55`; `PreGetIn` implements the allied-pilot option. “ivar55 not done” is stale. | Verify the other hosted gameplay settings and boarding behavior in game. |
| T-45 | Preview DDS exists in both local Workshop media and the prepared payload. The original request asks for a release kit and audit. It does not require uploading or sending permission requests. | Refresh the content/provenance inventory described below. Publication remains a separate action requiring an explicit instruction. |
| T-44 | `FUTURE_GATE_BZ.MD` and its English companion exist at the workspace root. | Review the requested document itself. A newly invented operator-approval gate is unnecessary for delivering a local note. |
| T-35 | The requested English community write-up exists as `notes.md`; it still uses historical keys. | Correct or explicitly date its controls before delivery. Preparing the note does not authorize posting it. |

The operator's Chaos report was a separate, current defect. The old controller
used terrain extents much larger than Dunes' authored playable rectangle.
The development correction uses the authored rectangle, bounds movement and
recovery goals, and changes Chaos to continuous circulation and interception
without an enemy-base assault phase. The unchanged 40-case final fixture fails
on the old controller and passes on the new one. This is automated evidence;
the operator has not yet reported playing the correction.

## Conditions still requiring evidence or implementation

| Work | Current boundary |
|---|---|
| T-88, T-64, T-63 | Full MPI input/settings/automation parity is unfinished. The operator has one client. The diagnostic observer and component checks do not prove common-turn delivery, two-client Huge play, or late join. T-63 duplicates T-64. |
| T-65 | Launcher/preset components exist, but the broader IA/MPI correspondence and linked local-panel/documentation obligations must be tracked separately. |
| T-62 | The original modifier binding is superseded by direct 8. Keep the underlying Secure Pools and loose-scrap obligations; a broad MPI dependency does not prove their local behavior. |
| T-60, T-61 | T-61 duplicates T-60. AutoBuild scavenger and turret pool behavior have component coverage; the older full live-play criterion has not been explicitly reported as passed. |
| T-51 | Radio silence by ear, a complete repair trip, and truck-to-truck healing are not covered by the new local panel confirmation. |
| T-36, T-37, T-38, T-39, T-40, T-41, T-42 | Hover aces settings/preset generation is covered by configuration checks. These do not establish the requested airborne behavior, live menu changes, or in-game appearance. T-38 is a duplicate candidate after T-37's actual acceptance is satisfied. |
| T-29, T-30, T-31, T-32, T-33, T-34, T-43 | Older Shift+4 / turret-6 steps need current bindings. Keep their distinct escort, raid/response, turret travel, distribution/deployment and reactive-navigation observations. Local 7/8 dispatch confirmation does not prove all those behaviors. |
| T-28 | The older combined gameplay checklist remains broader than the newly confirmed controls. |
| T-27 | Read-only `git ls-remote` still returns HTTP 403 / account suspended. No push, retag or remote history change was attempted. |
| T-11 | Local Hunt/panel evidence is partial; it does not establish the entire scavenger and CPU dodge/strafe criterion. |
| T-9 | The implementation distinguishes mission-script behavior from the engine-controlled satellite view. Full ODF/live acceptance is not established by source review. |
| T-4, T-5, T-6, T-7 | Alliances/thug economy, capture victory, portals/mines and the broader CPU/AIP round still have distinct gameplay acceptance obligations. |
| T-1, T-2, T-8 | Prepared builds and real save-load smokes exist. They do not establish every menu, multi-CPU round and hosted MPI criterion in these older umbrella requests. |

## Additional concrete findings

- `CONTROLS.md` still names Shift+P for Auto Service Pod, while the current
  local command is Recycler 9. `notes.md` still presents Shift+4 as current.
  `BEHAVIOR_SPEC.md` still calls retired ivar121 morph behavior work in
  progress. Correct these under the existing documentation work, T-71.
- `LICENSING.md` is dated 2026-10-15 / 0.0.1 and says no maps are present.
  The current working tree has **98 untracked map files, 219,219,253 bytes**,
  under `mod/Data/Maps`. **Correction from T-45's full manifest inspection:**
  all 98 files are already in both frozen payloads and the standalone ZIP;
  the 307-entry manifest includes 196 map entries across the two folders.
  Eight upstream-derived VSR shell pages are also in both payloads.
  The earlier absence claim was wrong. Frozen hashes remain unchanged, which
  proves preservation only. The corrected builders now use an explicit owned
  data inventory; T-45 also adds imported-path rejection to the checker.
  Preserve the local inputs and frozen baseline; do not publish the frozen
  payloads. Prepare a corrected successor with a new version. See
  [the current content audit](LICENSING.md).
- T-74's source is only an image reference and “this is also some problem”.
  Its original image has not been recovered. The two newly supplied images
  describe the button layout and Chaos escape; neither identifies T-74's
  older defect. Recover the original carrier or clarify that specific issue.

## Prepared artifacts and limits

The frozen 0.3.0 ZIP and 307 standalone/Workshop payload files remain
byte-identical. The current correction is a separate optimized x86 development
overlay, `dist/VRV-chaos-hotfix-20261018.zip`, with two DLLs and four Escape
configurations. Installation was skipped when the running game was detected.
No game process was interrupted. See the overlay README for its contents and
save compatibility; an in-engine playtest of the new Chaos behavior remains
unreported.

Audit evidence and snapshots are in `.saipen/evidence/T-97-*` at the workspace
root. The exact local operator report is SRC-088; one-client context is
SRC-086. These have deliberately narrower scope than full MPI acceptance.

Follow-up, 18 October: local role/dispatch tickets T-78 and T-75 are now closed
using the operator report and the current same-oracle regression. T-71 corrects
the current controls and dates the prototype article. T-45's content inventory
and payload scan supersede the original package-content finding above.
