# SAIHANDOFF XII — VRV 0.5.2 — stored task text

Received 2026-12-15 from the operator (host carrier
queue_01a27ad4-1dbd-7d4e-b45d-5e63161259a3, sha256
e704fbea7b6769b4590c814e999b319be5c6f9542e064f633821210c3c188613).
The operator declared SAIPEN 8.x infrastructure outdated and this text the
direct technical assignment (T-1114, SRC-976). The text below is verbatim.

---

# SAIHANDOFF XII — VRV 0.5.2
## PERFORMANCE, LIVE VALIDATION AND RECURSIVE HARDENING

MODE: 2 — AUTONOMOUS NIGHT SHIFT

PROJECT: VRV

SOURCE: vrv_15.12.26-T17-11-29.zip

TARGET: Maximum measurable performance without gameplay, AI, rendering quality, save/load or multiplayer determinism regressions.

QUALITY > TIME.

Game launches, isolated live tests, stress tests and extended performance campaigns are permitted.

Steam Workshop publication remains unauthorized.

## 0. CURRENT EVIDENCE STATE

- VERSION: 0.5.2.
- Reported tactical suite: 166/166 PASS.
- T-1100 accelerator: median +24.4% FPS across 15 pairs.
- T-1112: nine complete pairs, median -0.8%, focused +4.2%, p=1.0.
- PERFORMANCE_VERIFIED remains OPEN.
- CUSTOMER_INCIDENT_OPEN remains OPEN.
- Two-machine MPI acceptance remains OPEN.
- Long-duration acceptance remains OPEN.
- The archive does not contain the referenced T-1100/T-1112 raw evidence or production DLLs.
- Do not interpret documented historical PASS results as verification of every subsequent build.

## WAVE I — Repair and certify the performance laboratory

### P0-01: Strict mission provenance

Inspect:

- tools/Measure-VrvMission.ps1
- tools/Test-MeasureProvenance.ps1
- src/shared/DllBase.cpp
- Build identity and packaging tools.

Current acceptance may succeed when at least one recognized module is present, without explicitly requiring the actual scenario-specific mission DLL.

Define the expected module set per mission type.

Require evidence of the actual scenario-specific mission DLL and its expected arm hash.

Do not allow an auxiliary module alone to satisfy mission provenance.

Add red-first tests covering:

- Correct auxiliary module but absent mission module.
- Wrong mission module with a correct auxiliary module.
- Stale candidate hash.
- Partial module enumeration.
- Conflicting provenance records.
- Multiple records for one module.
- PID and session mismatch.
- Valid legacy provenance in a genuinely isolated fresh profile.
- Incomplete capture.

Test the complete acceptance decision, not merely the parser.

### P0-02: Final build identity

Reconcile:

- T-1112 measured candidate timestamp 20261215T121948Z.
- Archived GeneratedBuildIdentity timestamp 20261215T143522Z.
- Current live repository HEAD and dirty delta.
- Current packaged DLL hashes.

Identify every intervening change.

Generate an immutable baseline and candidate manifest containing:

- Source identity.
- DLL SHA256.
- Engine SHA256.
- BZN SHA256.
- Dependency identities.
- Settings.
- Scenario definition.
- Benchmark tool identity.

### P0-03: Measurement reproducibility

Promote useful benchmark scripts and summarizers from transient evidence directories into maintained project tooling where appropriate.

Use monotonic timing for elapsed intervals and explicit UTC for persisted timestamps.

Record:

- Inclusive foreground frame times.
- Background and transition frames separately.
- FPS.
- P50/P95/P99/P99.9.
- 1% and 0.1% low, with precise definitions.
- Simulation TPS.
- Unit counts and object counts.
- CPU/GPU utilization.
- Memory usage and virtual address-space pressure.
- Game focus and external system load.
- Build and run provenance.

Do not remove long gameplay stalls from primary metrics.

Do not treat incomplete captures as successful runs.

## WAVE II — Reproduce the customer incident

Investigate White as Snow and Chilli separately from ordinary optimization.

Reconstruct the original customer conditions using all available logs and reports.

Compare, where available:

1. Original incident build.
2. Current Workshop build.
3. Current candidate.
4. Equivalent VSR or stock reference.

Keep map, dependencies, configuration and scenario comparable.

Use controlled feature isolation to identify the subsystem responsible for pathological performance.

Feature switches may be used for diagnostics, but disabling gameplay functionality is not an acceptable production optimization.

Investigate the distinction between rendering stalls and simulation stalls.

If the incident cannot be reproduced, retain CUSTOMER_INCIDENT_OPEN and document the missing evidence and environmental differences.

## WAVE III — Controlled baseline and profiling

Run repeatable ABBA blocks on:

- Quarry.
- White as Snow.
- Chilli.
- STMayhem.
- Wireless.
- VSRPhazon.

Use stable workload definitions.

Avoid concurrent game probes on the same machine.

Avoid competing heavy builds during timed measurements.

Reject contaminated runs under a predefined measurement protocol and preserve their rejection receipts.

Capture both CPU-side attribution and actual presentation timing where available.

Use an adaptive repetition count based on measured variance.

Do not declare a gain from one favorable run.

Prioritize deterministic workload fixtures before noisy randomized live battles.

## WAVE IV — Optimize measured hotspots

Start with fresh profiling, not speculative rewrites.

Investigate:

- Engine object traversal and memory locality.
- Repeated spatial queries.
- Terrain-height lookup frequency.
- Render helper synchronization and wait attribution.
- VRV readable-region query overhead.
- Remaining decal submission overhead.
- TerrainCellCache hit rate and lifetime.
- Repeated per-frame work that can be eliminated without changing results.

Prefer:

- Exact computation reuse.
- Safe snapshot lifetimes.
- Data-oriented iteration.
- Allocation elimination.
- Cache locality.
- Redundant work removal.
- Output-preserving batching.

Avoid invasive engine modifications unless their correctness, compatibility, lifetime and performance benefit are independently demonstrated.

Every optimization requires:

- A reproducible baseline.
- Correctness oracle.
- Negative control where applicable.
- Debug and production Release verification.
- Measured effect.
- Reversible deployment.
- No weakened acceptance gates.

Do not change AI decision order, target ranking, command semantics, pathfinding results or gameplay fidelity for performance.

## WAVE V — Large-battle and endurance acceptance

Run isolated stress scenarios:

- 20v20.
- 40v40.
- 60v60.
- 80v80.
- 120v120.

Exercise sustained combat, reinforcements, Hunt completion, dense bases and model drawing.

Run 30-minute and 60-minute endurance scenarios.

Exercise repeated missions within one game process.

Include:

- Save/load cycles.
- Map changes.
- Satellite RTS.
- Fog of war.
- Defend and Secure Pools.
- AutoBuild.
- Decals and ragdolls.
- Large unit selections.
- Model drawing guard counters.
- Memory growth and address-space fragmentation.

Monitor for crashes, hangs, persistent leaks, simulation degradation, incorrect orders and visual corruption.

Do not silently remove failed runs from the report.

Investigate the recorded iface.dyndata duplicate-hash startup failure. Preserve uncertainty regarding its exact cause until reproduced.

## WAVE VI — Gameplay and MPI parity

Confirm:

- Identical gameplay logic and ordered decisions.
- No reduced combat effectiveness.
- No missing orders.
- No lost selected units.
- Save/load compatibility.
- Host/client agreement.
- No new lockstep divergence.

Use two-machine MPI when the environment is available.

If unavailable, continue all independent work and leave MPI_UNVERIFIED explicitly open.

## WAVE VII — Independent recursive review

Review all changes from the preceding waves.

Find correctness, performance, lifecycle, concurrency, measurement and compatibility defects.

Reopen failed items automatically.

Repair, rebuild and rerun affected tests.

Repeat review until all actionable findings are resolved or an external dependency is precisely documented.

Do not use synthetic test success as a replacement for live acceptance.

## WAVE VIII — Final candidate

Run the complete tactical suite without stale cached results.

Build production DLLs.

Prepare a clean local package.

Verify package contents, dependency identities and checksums.

Run final live acceptance against the exact packaged candidate.

Update:

- docs/PERFORMANCE.md
- docs/CHANGES.md
- CHANGELOG.md
- Release notes
- Performance measurement protocol.

Produce compact machine-readable evidence plus raw logs needed to reproduce conclusions.

Ensure the next audit archive includes the relevant evidence, manifests and benchmark summaries, without uncontrolled repository bloat.

Do not publish to Steam Workshop.

## FINAL REPORT REQUIREMENTS

Report independently:

- OFFLINE_VERIFIED
- LIVE_PROBE_VERIFIED
- PERFORMANCE_VERIFIED
- GAMEPLAY_PARITY
- ENDURANCE_VERIFIED
- MPI_VERIFIED
- CUSTOMER_INCIDENT_STATUS
- RELEASE_CANDIDATE_STATUS

Include before/after FPS, frametime distributions, TPS, CPU attribution, memory, scenario identity, sample counts and uncertainty.

Explicitly distinguish measured improvements from theoretical improvements.

Continue autonomously through all independent actionable work. Do not stop merely because one scenario or external environment is unavailable.

Do not manufacture PASS results.

END SAIHANDOFF XII.
