"""Red-first tests for the VRV performance summarizer (SAIHANDOFF XIII Wave I-III).

The tests use synthetic probe directories with every evidence file the map probe
writes. They exercise the actual qualification function and full directory
summarisation: missing/truncated/malformed evidence must never qualify, and
controlled performance must stay separate from inclusive reliability.
"""
import hashlib
import importlib.util
import json
import math
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


SUMMARY = Path(__file__).resolve().parents[1] / "Summarize-Perf.py"


def load_summary_module():
    spec = importlib.util.spec_from_file_location("vrv_summarize_perf", SUMMARY)
    module = importlib.util.module_from_spec(spec)
    saved = list(sys.argv)
    sys.argv = ["Summarize-Perf.py", "--help-disabled"]
    try:
        spec.loader.exec_module(module)
    finally:
        sys.argv = saved
    return module


MOD = load_summary_module()


def arm_hashes(tag):
    return {
        "Instant.dll": (tag + "1" * 64)[:64].upper(),
        "Strategy02.dll": (tag + "2" * 64)[:64].upper(),
        "VrvPrepare.dll": (tag + "3" * 64)[:64].upper(),
        "mpinstant.dll": (tag + "4" * 64)[:64].upper(),
        "StratCTF.dll": (tag + "5" * 64)[:64].upper(),
        "deathmatch01.dll": (tag + "6" * 64)[:64].upper(),
    }


BASE_ARM = arm_hashes("a")
CAND_ARM = arm_hashes("c")
MAP_SHA = "0123456789abcdef" * 4
MISSION_DLL = "strategy02.dll"
MAP_NAME = "quarry.bzn"
CAMPAIGN = "camp-20261216-001"
TOOL_SHA = "9" * 64
TOOL_VERSION = "vrv-map-probe-2.0+" + TOOL_SHA[:16].lower()


def manifest_object(label, arm):
    return {
        "label": label,
        "arm": dict(arm),
        "buildManifestSha256": ("b" if label == "BASE" else "d") * 64,
    }


BASE_MANIFEST = manifest_object("BASE", BASE_ARM)
CAND_MANIFEST = manifest_object("CAND", CAND_ARM)


def manifest_hash(obj):
    if hasattr(MOD, "manifest_identity_sha256"):
        return MOD.manifest_identity_sha256(obj)
    lines = ["label=" + str(obj.get("label", "")),
             "buildManifestSha256=" + str(obj.get("buildManifestSha256", ""))]
    for key in sorted(obj.get("arm", {}), key=str.lower):
        lines.append(f"{key.lower()}={str(obj['arm'][key]).upper()}")
    return hashlib.sha256("\n".join(lines).encode("utf-8")).hexdigest().upper()


def valid_row(**overrides):
    row = {
        "benchmark_type": "map",
        "status": "COMPLETE",
        "prov_ok": "OK",
        "prov_decision": {"ok": True, "code": "OK", "detail": "mission DLL evidenced"},
        "expected_map": MAP_NAME,
        "observed_map": MAP_NAME,
        "expected_mission_dll": MISSION_DLL,
        "observed_mission_dll": MISSION_DLL,
        "expected_map_sha": MAP_SHA,
        "map_sha": MAP_SHA,
        "dependency_hashes": dict(BASE_ARM),
        "observed_dependency_hashes": {MISSION_DLL: BASE_ARM["Strategy02.dll"],
                                       "vrvprepare.dll": BASE_ARM["VrvPrepare.dll"]},
        "package_sha256": "e" * 64,
        "session": "VRVProbe-test",
        "expected_session": "VRVProbe-test",
        "mission_pid": 4242,
        "evidence_records": [
            {"leaf": MISSION_DLL, "sha256": BASE_ARM["Strategy02.dll"],
             "source": "provenance-pid", "pid": 4242, "session": "VRVProbe-test"},
            {"leaf": "vrvprepare.dll", "sha256": BASE_ARM["VrvPrepare.dll"],
             "source": "toolhelp32", "pid": 4242, "session": "VRVProbe-test"},
        ],
        "focus_samples": 120,
        "system_samples": 120,
        "system_bad_rows": 0,
        "focus_pct": 99.0,
        "system_cpu_pct": 42.0,
        "game_cpu_pct": 7.0,
        "external_cpu_pct": 35.0,
        "process_cpu_pct_of_core": 110.0,
        "peak_ws_mb": 800.0,
        "peak_private_mb": 850.0,
        "peak_virtual_mb": 1700.0,
        "native_logs": 1,
        "native_log_bytes": 20000,
        "catchups": 0,
        "capture_files": 1,
        "capture_rows": 2000,
        "frame_samples": 2000,
        "capture_duration_s": 20.0,
        "expected_capture_s": 20.0,
        "capture_bad_rows": 0,
        "frames": 500,
        "seconds": 5.0,
        "mean_fps": 100.0,
        "median_ms": 10.0,
        "p95_ms": 10.5,
        "p99_ms": 11.0,
        "p999_ms": 12.0,
        "max_ms": 15.0,
        "low1_fps": 90.0,
        "low01_fps": 80.0,
        "over50ms": 0,
        "over100ms": 0,
        "perf_windows": 2,
        "pw_turns": 400,
        "dll_turns": 200,
        "dll_turn_ms_per_turn": 1.5,
        "pw_wall_s": 20.0,
        "pw_fg_s": 20.0,
        "pw_fg_fps": 100.0,
        "pw_tps_fg": 20.0,
        "pw_tps_wall": 20.0,
        "pw_trans_frames": 0,
        "pw_esc_frames": 0,
        "pw_bg_frames": 0,
        "pw_fg_frames": 2000,
        "pw_long": 0,
        "campaignId": CAMPAIGN,
        "blockId": "block-1",
        "blockOrdinal": 1,
        "runId": "run-1",
        "pairId": "pair-1",
        "pairPosition": 1,
        "armRole": "A",
        "baselineManifestSha256": manifest_hash(BASE_MANIFEST),
        "candidateManifestSha256": manifest_hash(CAND_MANIFEST),
        "configIdentity": "f" * 64,
        "scenarioIdentity": "a1" * 32,
        "seed": "0",
        "workload": "playnow-default",
        "measurementToolVersion": TOOL_VERSION,
        "measurementToolSha256": TOOL_SHA,
        "control": False,
        "exit_code": 0,
        "exit_receipt_state": "valid",
        "termination_kind": "NORMAL_COMPLETION",
        "completed_marker": True,
    }
    row.update(overrides)
    return row


def perf_window_line(fps=100.0, turns=200, world=0, map_name=MAP_NAME,
                     esc=0, trans=0, bg=0, load=0, unknown=0):
    dur = 10.0
    frame_ms = 1000.0 / fps
    presents_fg = int(round(fps * dur))
    p50 = round(frame_ms, 2)
    p95 = round(frame_ms * 1.05, 2)
    p99 = round(frame_ms * 1.10, 2)
    p999 = round(frame_ms * 1.20, 2)
    fmin = round(frame_ms * 0.90, 2)
    fmax = round(frame_ms * 1.50, 2)
    tps = turns / dur
    return (
        f"Perf window: wall {dur:.2f}s (fg {dur:.2f}s esc 0.00s bg 0.00s trans 0.00s load 0.00s unknown 0.00s), "
        f"presents fg {presents_fg} esc 0 bg 0 trans 0 load 0 unknown 0, "
        f"fg fps {fps:.1f}, p50 {p50:.1f}, p95 {p95:.1f}, p99 {p99:.1f}, p99.9 {p999:.1f} ms, "
        f"1% low {1000.0/p95:.1f} fps, 0.1% low {1000.0/p999:.1f} fps, "
        f"slowest 1% mean {p99:.1f} ms ({1000.0/p99:.1f} fps), "
        f"slowest 0.1% mean {p999:.1f} ms ({1000.0/p999:.1f} fps), fg min {fmin:.1f} max {fmax:.1f} ms, "
        f"long 0 (>=500ms included), trimmed fg {presents_fg} (<500ms only), "
        f"turns {turns} ({tps:.1f} tps of fg time, {tps:.1f} tps of wall), attr samples 100, "
        f"focus 1 esc 0, world {world}, map {map_name}, build 0.5.2+candidate"
    )


def write_run(root, name, *, label="BASE", arm_role="A", campaign=CAMPAIGN,
              block="block-1", pair="pair-1", position=1, map_name=MAP_NAME,
              mission=MISSION_DLL, seconds=20, base_fps=100.0, catchups=0,
              focus_pct=99.0, system_cpu=42.0, duration=None, frame_us=None,
              omit=(), mutate_manifest=None, mutate_loaded=None,
              corrupt_manifest=False, corrupt_loaded=False,
              truncate_capture=False, complete=True, exit_code=0,
              session="VRVProbe-test", pid=4242, build_extra_manifest=None,
              toolhelp_extra=None, provenance_extra=None, vrV_log=None,
              native_crash=False, control=False):
    run = root / name
    run.mkdir(parents=True, exist_ok=True)
    arm = BASE_ARM if arm_role == "A" else CAND_ARM
    hashes = dict(arm)
    manifest = {
        "benchmarkType": "map",
        "label": label,
        "map": map_name,
        "mode": "Default",
        "seconds": seconds,
        "myrace": 1,
        "cpurace": 1,
        "profile": session,
        "directMap": False,
        "package": "e" * 64,
        "arm": dict(arm),
        "mapIdentity": {"sha256": MAP_SHA, "matchingPaths": ["X:/maps/" + map_name]},
        "mapMissionDll": mission,
        "campaignId": campaign,
        "blockId": block,
        "blockOrdinal": 1,
        "runId": "run-" + name,
        "pairId": pair,
        "pairPosition": position,
        "armRole": arm_role,
        "baselineManifest": BASE_MANIFEST,
        "baselineManifestSha256": manifest_hash(BASE_MANIFEST),
        "candidateManifest": CAND_MANIFEST,
        "candidateManifestSha256": manifest_hash(CAND_MANIFEST),
        "configIdentity": "f" * 64,
        "scenarioIdentity": "a1" * 32,
        "seed": "0",
        "workload": "playnow-default",
        "measurementToolVersion": TOOL_VERSION,
        "measurementToolSha256": TOOL_SHA,
        "control": control,
    }
    if build_extra_manifest:
        manifest.update(build_extra_manifest)
    if mutate_manifest:
        mutate_manifest(manifest)
    for field in omit:
        if field == "manifest":
            continue
        manifest.pop(field, None)
    if corrupt_manifest:
        (run / "manifest.json").write_text("{not valid json", encoding="utf-8")
    else:
        (run / "manifest.json").write_text(json.dumps(manifest, indent=1), encoding="utf-8")

    if "loaded" not in omit:
        loaded = {
            "decision": {"ok": True, "code": "OK", "detail": "mission DLL evidenced"},
            "mapMissionDll": mission,
            "mapIdentity": {"sha256": MAP_SHA, "matchingPaths": ["X:/maps/" + map_name]},
            "loadedMap": map_name,
            "session": session,
            "missionPid": pid,
            "toolhelp": [
                {"path": "X:/VRV/missions/" + mission, "sha256": arm["Strategy02.dll"],
                 "pid": pid, "session": session},
                {"path": "X:/VRV/missions/vrvprepare.dll", "sha256": arm["VrvPrepare.dll"],
                 "pid": pid, "session": session},
            ],
            "provenance": [
                {"path": "X:/VRV/missions/" + mission, "leaf": mission,
                 "sha256": arm["Strategy02.dll"], "source": "provenance-pid",
                 "pid": pid, "session": session},
            ],
        }
        if toolhelp_extra:
            loaded["toolhelp"].extend(toolhelp_extra)
        if provenance_extra:
            loaded["provenance"].extend(provenance_extra)
        if mutate_loaded:
            mutate_loaded(loaded)
        if corrupt_loaded:
            (run / "loaded.json").write_text("[{broken", encoding="utf-8")
        else:
            (run / "loaded.json").write_text(json.dumps(loaded, indent=1), encoding="utf-8")

    if complete and "completed" not in omit:
        (run / "completed.txt").write_text("2026-12-16T00:00:00Z\n", encoding="utf-8")
    if "exit" not in omit:
        (run / "exit.txt").write_text(f"exit={exit_code}\n", encoding="utf-8")

    if "system" not in omit:
        start = 639330000000000000  # 2026-ish .NET UTC ticks
        lines = []
        n = 120
        for i in range(n):
            stamp = start + i * 10_000_000
            focused = 0 if (i / n * 100.0) >= focus_pct else 1
            # 1s = 10,000,000 ticks of system time (100 ns ticks).
            total = i * 10_000_000
            idle = int(i * 10_000_000 * (1.0 - system_cpu / 100.0))
            used = int(i * 10_000_000 * 0.5)
            lines.append(f"{stamp},{focused},{idle},{total},{used},"
                         f"{800 * 1048576 + i * 1024},{850 * 1048576 + i * 1024},"
                         f"{1700 * 1048576 + i * 1024}")
        (run / "system.csv").write_text("\n".join(lines) + "\n", encoding="utf-8")

    if "capture" not in omit:
        dur = seconds if duration is None else duration
        if frame_us is None:
            frame_us = int(round(1_000_000.0 / base_fps))
        rows = ["elapsed_us,frame_us,present_us"]
        t = 0
        n = max(1, int(dur * 1_000_000 // frame_us))
        for i in range(n):
            rows.append(f"{t},{frame_us},{200}")
            t += frame_us
        if truncate_capture:
            # A capture cut off in the middle of the last row.
            rows[-1] = rows[-1].rsplit(",", 1)[0]
        (run / f"VRV-performance-{pid}-123456.csv").write_text(
            "\n".join(rows) + "\n", encoding="utf-8")

    if "native_log" not in omit:
        native_lines = ["DIAG| maininit | Battlezone Combat Commander 2.0.185",
                        "DIAG| maininit | Session started"]
        for i in range(catchups):
            native_lines.append(f"DIAG| mission | Updated 10 turns at once ({i})")
        if native_crash:
            native_lines.append("Unhandled exception 0xc0000005")
        name_native = ("Battlezone-Crashed 2026-12-16 00.00.00.log"
                       if native_crash else "Battlezone 2026-12-16 00.00.00.log")
        (run / name_native).write_text("\n".join(native_lines) + "\n", encoding="utf-8")

    if "VRV.log" not in omit:
        if vrV_log is None:
            log = [
                "VRV provenance: version=0.5.2 build=0.5.2 module=X:/VRV/missions/"
                f"{mission} sha256={arm['Strategy02.dll'].lower()} status=LOADED_BUILD_MATCH pid={pid}",
                perf_window_line(fps=base_fps),
                perf_window_line(fps=base_fps),
                "Perf UI-watch: 10 UI tick(s) (not Present frames), avg excl(ms): dll 1.0; "
                f"turn max 2.0 ms in 200 call(s), total 300.0 ms",
            ]
            vrV_log = "\n".join(log) + "\n"
        (run / "VRV.log").write_text(vrV_log, encoding="utf-8")
    return run


class QualificationEvidence(unittest.TestCase):
    def test_missing_evidence_never_qualifies(self):
        self.assertNotEqual(MOD.qualification({"status": "COMPLETE"}), [])
        self.assertNotEqual(MOD.qualification({}), [])
        self.assertNotEqual(MOD.qualification(None), [])
        self.assertNotEqual(MOD.qualification("COMPLETE"), [])

    def test_complete_valid_row_qualifies(self):
        reasons = MOD.qualification(valid_row())
        self.assertEqual(reasons, [], reasons)

    def test_every_required_schema_field_is_enforced(self):
        required = list(MOD.BENCHMARK_SCHEMAS["map"]["required"])
        self.assertGreaterEqual(len(required), 30)
        for field in required:
            with self.subTest(field=field):
                row = valid_row()
                row.pop(field, None)
                reasons = MOD.qualification(row)
                self.assertTrue(reasons, f"removing {field} still qualified")
                self.assertTrue(any(field in r for r in reasons),
                                f"removal of {field} gave {reasons}")

    def test_none_empty_and_non_finite_values_are_rejected(self):
        for field in ("prov_ok", "expected_map", "observed_map", "expected_mission_dll",
                      "observed_mission_dll", "map_sha", "expected_map_sha", "package_sha256",
                      "session", "expected_session", "workload", "seed"):
            for bad in (None, "", "   "):
                with self.subTest(field=field, bad=bad):
                    row = valid_row()
                    row[field] = bad
                    self.assertNotEqual(MOD.qualification(row), [])
        for field in ("focus_pct", "system_cpu_pct", "process_cpu_pct_of_core",
                      "capture_duration_s", "expected_capture_s", "mean_fps", "p99_ms",
                      "pw_tps_fg", "pw_tps_wall", "dll_turns", "frames", "focus_samples"):
            for bad in (None, "", float("nan"), float("inf"), float("-inf"), True, "nan"):
                with self.subTest(field=field, bad=bad):
                    row = valid_row()
                    row[field] = bad
                    self.assertNotEqual(MOD.qualification(row), [])

    def test_plausible_ranges_and_metrics(self):
        cases = [
            ("focus_pct", 101.0), ("focus_pct", -1.0), ("focus_pct", 94.0),
            ("system_cpu_pct", 101.0), ("system_cpu_pct", -0.1),
            ("external_cpu_pct", 90.0), ("external_cpu_pct", 101.0),
            ("game_cpu_pct", -0.1), ("game_cpu_pct", 101.0),
            ("process_cpu_pct_of_core", -1.0),
            ("process_cpu_pct_of_core", 99999.0), ("capture_duration_s", 0.0),
            ("expected_capture_s", 0.0), ("mean_fps", 0.0), ("mean_fps", 1000000.0),
            ("p99_ms", 0.0), ("pw_tps_fg", 0.0), ("pw_tps_wall", 0.0),
            ("dll_turns", 0), ("dll_turns", -5), ("frames", 0),
            ("focus_samples", 0), ("system_samples", 0), ("native_logs", 0),
            ("native_log_bytes", 0), ("capture_rows", 0), ("frame_samples", 0),
            ("perf_windows", 0), ("pw_wall_s", 0.0), ("pw_fg_s", 0.0),
            ("pw_fg_fps", 0.0), ("pw_turns", 0), ("capture_files", 0),
            ("capture_files", 2), ("system_bad_rows", 1), ("capture_bad_rows", 1),
            ("over50ms", -1), ("pw_trans_frames", -1),
        ]
        for field, bad in cases:
            with self.subTest(field=field, bad=bad):
                row = valid_row()
                row[field] = bad
                self.assertNotEqual(MOD.qualification(row), [])
        # Truncated capture (duration below expected).
        row = valid_row(capture_duration_s=10.0, expected_capture_s=20.0)
        self.assertTrue(any("TRUNCATED" in r for r in MOD.qualification(row)),
                        MOD.qualification(row))
        # Window cannot contain more frames than the capture.
        row = valid_row(frames=2001, frame_samples=2000, capture_rows=2000)
        self.assertNotEqual(MOD.qualification(row), [])
        # Percentiles must be ordered and inside max.
        row = valid_row(median_ms=12.0, p95_ms=10.0)
        self.assertNotEqual(MOD.qualification(row), [])
        row = valid_row(max_ms=11.0, p999_ms=12.0)
        self.assertNotEqual(MOD.qualification(row), [])

    def test_contradictory_identities_and_provenance(self):
        cases = [
            ("observed map differs", {"observed_map": "st_dunes.bzn"}),
            ("observed mission differs", {"observed_mission_dll": "instant.dll"}),
            ("map sha differs", {"map_sha": "f" * 64}),
            ("expected mission not in arm", {"expected_mission_dll": "StratCTF.dll"}),
            ("provenance code rejects", {"prov_ok": "WRONG_MISSION_HASH"}),
            ("decision bool false", {"prov_decision": {"ok": False, "code": "OK"}}),
            ("decision code rejects", {"prov_decision": {"ok": True, "code": "MISSING"}}),
            ("decision missing detail", {"prov_decision": None}),
            ("session mismatch", {"session": "other", "expected_session": "VRVProbe-test"}),
            ("pid invalid", {"mission_pid": 0}),
        ]
        for name, overrides in cases:
            with self.subTest(name=name):
                self.assertNotEqual(MOD.qualification(valid_row(**overrides)), [])

        # Dependency evidence must include the mission DLL at the arm hash.
        row = valid_row()
        row["observed_dependency_hashes"] = {"vrvprepare.dll": BASE_ARM["VrvPrepare.dll"]}
        self.assertNotEqual(MOD.qualification(row), [])
        row = valid_row()
        row["observed_dependency_hashes"] = dict(row["observed_dependency_hashes"])
        row["observed_dependency_hashes"][MISSION_DLL] = "0" * 64
        self.assertNotEqual(MOD.qualification(row), [])
        row = valid_row()
        row["dependency_hashes"] = {k: v for k, v in BASE_ARM.items() if k != "StratCTF.dll"}
        self.assertNotEqual(MOD.qualification(row), [])

        # Provenance records: conflicting hashes reject, identical duplicates pass.
        row = valid_row()
        row["evidence_records"] = row["evidence_records"] + [
            {"leaf": MISSION_DLL, "sha256": "1" * 64, "source": "toolhelp32",
             "pid": 4242, "session": "VRVProbe-test"}]
        self.assertTrue(any("CONFLICT" in r for r in MOD.qualification(row)))
        row = valid_row()
        row["evidence_records"] = row["evidence_records"] + [dict(row["evidence_records"][0])]
        self.assertEqual(MOD.qualification(row), [])
        # Missing session/PID or unexpected PID in provenance evidence rejects.
        for record_change in (
                {"pid": 0}, {"pid": None}, {"pid": 9999}, {"session": ""},
                {"session": "other-profile"}, {"sha256": "1234"}, {"leaf": ""}):
            with self.subTest(record_change=record_change):
                row = valid_row()
                rec = dict(row["evidence_records"][0])
                rec.update(record_change)
                row["evidence_records"] = [rec]
                self.assertNotEqual(MOD.qualification(row), [])
        # A legacy unbound fresh-profile record is accepted when its session is
        # present; a positive foreign PID on it is not.
        row = valid_row()
        fresh = {"leaf": MISSION_DLL, "sha256": BASE_ARM["Strategy02.dll"],
                 "source": "provenance-fresh-profile", "pid": None,
                 "session": "VRVProbe-test"}
        row["evidence_records"] = [fresh]
        self.assertEqual(MOD.qualification(row), [])
        foreign = dict(fresh)
        foreign["pid"] = 9999
        row["evidence_records"] = [foreign]
        self.assertNotEqual(MOD.qualification(row), [])

    def test_sign_test_ignores_ties_and_t_quantile_matches_student_t(self):
        self.assertEqual(MOD._sign_test_p(0, 0, True), 1.0)
        self.assertAlmostEqual(MOD._sign_test_p(6, 6, True), 0.03125, places=6)
        self.assertAlmostEqual(MOD._t_critical(5), 2.571, places=3)
        self.assertAlmostEqual(MOD._t_critical(31), 2.0395, places=2)
        self.assertAlmostEqual(MOD._t_critical(40), 2.0211, places=2)
        self.assertGreater(MOD._t_critical(31), 1.96)
        # All-zero deltas must not look significant.
        pairs = [0.0, 0.0, 0.0, 0.0, 0.0, 0.0]
        report = MOD._metric_summary(pairs, pairs, True, 6)
        self.assertEqual(report["sign_test_p"], 1.0)
        self.assertEqual(report["status"], "NO_SIGNIFICANT_EFFECT")

    def test_catchups_are_reliability_not_environmental_rejection(self):
        row = valid_row(catchups=7)
        self.assertEqual(MOD.qualification(row), [])
        findings = MOD.reliability_findings(row)
        self.assertTrue(any("SIM_CATCHUP" in f for f in findings), findings)
        # Long stalls and TPS degradation stay visible as negative outcomes.
        self.assertTrue(any("LONG_STALL" in f for f in
                            MOD.reliability_findings(valid_row(max_ms=900.0))))
        self.assertTrue(any("SIM_DEGRADATION" in f for f in
                            MOD.reliability_findings(valid_row(pw_tps_fg=5.0))))


class DirectorySummaries(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="vrv-summary-test-")
        self.root = Path(self.temp.name)

    def tearDown(self):
        self.temp.cleanup()

    def summarize(self, root=None, **kwargs):
        root = root or self.root
        return MOD.summarize_directory(root, **kwargs)

    def test_valid_capture_and_full_directory_summary(self):
        write_run(self.root, "map-quarry-BASE-Default-20261216T000001-aaaaaaaa",
                  label="BASE", arm_role="A")
        result = self.summarize()
        self.assertEqual(len(result["rows"]), 1)
        row = result["rows"][0]
        self.assertEqual(row["status"], "COMPLETE")
        self.assertEqual(row["qual"], "OK", row.get("qual_reasons"))
        self.assertEqual(row["qual_reasons"], [])
        self.assertTrue(row["accepted_environment"])
        self.assertEqual(result["rejections"], [])
        # The detailed reports are written next to the runs.
        for name in ("protocol-rejections.json", "controlled-comparison.json",
                     "reliability-report.json"):
            self.assertTrue((self.root / name).exists(), name)

    def test_truncated_capture_absent_files_missing_fields_and_conflicts(self):
        # Truncated capture: rows stop well before the requested duration.
        write_run(self.root, "map-quarry-BASE-Default-20261216T000002-trunc",
                  label="BASE", arm_role="A", duration=8.0)
        # Truncated mid-line CSV.
        write_run(self.root, "map-quarry-BASE-Default-20261216T000003-cutline",
                  label="BASE", arm_role="A", truncate_capture=True)
        # Absent files.
        write_run(self.root, "map-quarry-BASE-Default-20261216T000004-nosys",
                  label="BASE", arm_role="A", omit=("system",))
        write_run(self.root, "map-quarry-BASE-Default-20261216T000005-nolog",
                  label="BASE", arm_role="A", omit=("VRV.log",))
        write_run(self.root, "map-quarry-BASE-Default-20261216T000006-noloaded",
                  label="BASE", arm_role="A", omit=("loaded",))
        write_run(self.root, "map-quarry-BASE-Default-20261216T000007-nocap",
                  label="BASE", arm_role="A", omit=("capture",))
        write_run(self.root, "map-quarry-BASE-Default-20261216T000008-nonative",
                  label="BASE", arm_role="A", omit=("native_log",))
        # Missing fields.
        write_run(self.root, "map-quarry-BASE-Default-20261216T000009-missingfield",
                  label="BASE", arm_role="A",
                  mutate_loaded=lambda d: d.pop("mapMissionDll", None))
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000a-badmanifest",
                  label="BASE", arm_role="A", corrupt_manifest=True)
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000b-badloaded",
                  label="BASE", arm_role="A", corrupt_loaded=True)
        # Inconsistent identities.
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000c-wrongmap",
                  label="BASE", arm_role="A",
                  mutate_loaded=lambda d: d.update(loadedMap="st_dunes.bzn"))
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000d-wrongdll",
                  label="BASE", arm_role="A",
                  mutate_loaded=lambda d: d.update(mapMissionDll="instant.dll"))
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000e-wrongsha",
                  label="BASE", arm_role="A",
                  mutate_loaded=lambda d: d["mapIdentity"].update(sha256="f" * 64))
        # A good run after all the bad ones must still be summarized.
        write_run(self.root, "map-quarry-BASE-Default-20261216T00000f-good",
                  label="BASE", arm_role="A")
        # A partial capture killed with a non-zero exit stays PARTIAL_CAPTURE.
        write_run(self.root, "map-quarry-BASE-Default-20261216T000010-partialkill",
                  label="BASE", arm_role="A", complete=False, exit_code=1,
                  vrV_log="Performance capture: partial CSV\n")

        result = self.summarize()
        self.assertEqual(len(result["rows"]), 15)
        by_name = {r["run"]: r for r in result["rows"]}
        self.assertEqual(by_name["map-quarry-BASE-Default-20261216T00000f-good"]["qual"], "OK")
        for name, row in by_name.items():
            if name.endswith("-good"):
                continue
            self.assertNotEqual(row["qual"], "OK", f"{name} unexpectedly qualified")
            self.assertFalse(row["accepted_environment"])
        self.assertIn("CAPTURE_TRUNCATED",
                      by_name["map-quarry-BASE-Default-20261216T000002-trunc"]["qual"])
        self.assertIn("MALFORMED",
                      by_name["map-quarry-BASE-Default-20261216T000003-cutline"]["qual"])
        self.assertIn("MISSING",
                      by_name["map-quarry-BASE-Default-20261216T000004-nosys"]["qual"])
        self.assertIn("SCENARIO_MAP_MISMATCH",
                      by_name["map-quarry-BASE-Default-20261216T00000c-wrongmap"]["qual"])
        self.assertIn("MISSION_IDENTITY_MISMATCH",
                      by_name["map-quarry-BASE-Default-20261216T00000d-wrongdll"]["qual"])
        self.assertIn("MAP_IDENTITY_MISMATCH",
                      by_name["map-quarry-BASE-Default-20261216T00000e-wrongsha"]["qual"])
        self.assertTrue(any("PROVENANCE" in r["qual"] or "MALFORMED" in r["qual"]
                            for r in result["rejections"]))
        self.assertEqual(len(result["rejections"]), 14)
        partial = by_name["map-quarry-BASE-Default-20261216T000010-partialkill"]
        self.assertEqual(partial.get("failure_class"), "PARTIAL_CAPTURE")
        self.assertIn("PARTIAL_CAPTURE", partial["product_findings"])

    def test_outcome_dependent_rejection_bias_regression(self):
        """BASE succeeds; CAND causes catch-ups. Bad CAND runs must stay visible."""
        # 3 blocks x 2 pairs = 6 pairs, the minimum controlled count.
        for block in range(3):
            for pair in (1, 2):
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    write_run(
                        self.root,
                        f"map-quarry-{label}-Default-20261216T0000{block}{pair}{pos}-x",
                        label=label, arm_role=role,
                        block=f"block-{block+1}", pair=f"pair-{block+1}-{pair}",
                        position=pos,
                        base_fps=120.0 if role == "A" else 180.0,
                        catchups=0 if role == "A" else 4)
        result = self.summarize()
        rows = result["rows"]
        self.assertEqual(len(rows), 12)
        # Catch-ups do not remove the candidate from the controlled comparison.
        self.assertEqual(sum(1 for r in rows if r["qual"] == "OK"), 12)
        self.assertEqual(len(result["rejections"]), 0)
        controlled = result["controlled"]
        cand = controlled["scenarios"][0]
        self.assertGreaterEqual(cand["qualified_pairs"], 6)
        # All candidate runs remain in the inclusive reliability report.
        reliability = result["reliability"]
        self.assertFalse(reliability["candidate_acceptable"],
                         "candidate with catch-ups must not be acceptable")
        labels = reliability["by_label"]
        self.assertEqual(labels["CAND"]["attempted"], 6)
        self.assertEqual(labels["CAND"]["product_failure_runs"], 6)
        self.assertIn("SIM_CATCHUP", json.dumps(reliability))
        # Even though controlled FPS looks favorable, the negative outcome stands.
        self.assertIn("mean_fps", cand["metrics"])
        self.assertGreater(cand["metrics"]["mean_fps"]["relative_mean_pct"], 0)

    def test_external_contamination_is_not_product_failure(self):
        # 6 clean controlled pairs; a separate candidate run loses focus.
        for block in range(3):
            for pair in (1, 2):
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    write_run(self.root, f"map-quarry-{label}-Default-20261216T0100{block}{pair}{pos}-x",
                              label=label, arm_role=role,
                              block=f"block-{block+1}", pair=f"pair-{block+1}-{pair}",
                              position=pos)
        write_run(self.root, "map-quarry-CAND-Default-20261216T0199-contaminated",
                  label="CAND", arm_role="B", block="block-99", pair="pair-99",
                  position=2, focus_pct=80.0)
        result = self.summarize()
        reliability = result["reliability"]
        # The contaminated run is excluded from controlled qualification, but
        # counted as external contamination, not as a product failure.
        self.assertTrue(reliability["candidate_acceptable"],
                        reliability.get("candidate_reasons"))
        cand = reliability["by_label"]["CAND"]
        self.assertEqual(cand["attempted"], 7)
        self.assertEqual(cand["environment_valid"], 6)
        self.assertEqual(cand["external_contaminated"], 1)
        self.assertEqual(cand["product_failure_runs"], 0)
        contaminated = [r for r in result["rows"] if r["run"].endswith("-contaminated")][0]
        self.assertIn("FOCUS_LOSS", contaminated["qual"])

    def test_pairs_never_cross_block_or_campaign_or_shift_after_failure(self):
        # A failed second run must leave pair-1 incomplete; the next pair must
        # not be formed from the remaining adjacent runs of another identity.
        write_run(self.root, "map-quarry-BASE-Default-20261216T020001-a",
                  label="BASE", arm_role="A", block="block-1", pair="pair-1", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T020002-b",
                  label="CAND", arm_role="B", block="block-1", pair="pair-1", position=2,
                  complete=False)
        write_run(self.root, "map-quarry-CAND-Default-20261216T020003-c",
                  label="CAND", arm_role="B", block="block-1", pair="pair-2", position=1)
        write_run(self.root, "map-quarry-BASE-Default-20261216T020004-d",
                  label="BASE", arm_role="A", block="block-1", pair="pair-2", position=2)
        # Same pairId but a different block/campaign: never paired together.
        write_run(self.root, "map-quarry-BASE-Default-20261216T030001-e",
                  label="BASE", arm_role="A", campaign="camp-other", block="block-1",
                  pair="pair-x", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T030002-f",
                  label="CAND", arm_role="B", campaign="camp-other", block="block-2",
                  pair="pair-x", position=2)
        result = self.summarize()
        controlled = result["controlled"]
        qualifies = [p for p in controlled["pairs"] if p.get("qualified")]
        self.assertEqual(len(qualifies), 1, controlled)
        self.assertEqual(qualifies[0]["pair_id"], "pair-2")
        self.assertEqual(len(controlled["unformed"]), 2, controlled["unformed"])

    def test_pair_binding_mismatch_and_insufficient_pairs(self):
        # One pair with a config identity mismatch rejects the pair.
        write_run(self.root, "map-quarry-BASE-Default-20261216T040001-a",
                  label="BASE", arm_role="A", pair="pair-1", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T040002-b",
                  label="CAND", arm_role="B", pair="pair-1", position=2,
                  mutate_manifest=lambda m: m.update(configIdentity="0" * 64))
        # One pair with a different map SHA between arms rejects binding.
        write_run(self.root, "map-quarry-BASE-Default-20261216T040003-c",
                  label="BASE", arm_role="A", pair="pair-2", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T040004-d",
                  label="CAND", arm_role="B", pair="pair-2", position=2,
                  mutate_manifest=lambda m: m["mapIdentity"].update(sha256="f" * 64))
        # Package identity, mission identity and role labels are pair bindings too.
        write_run(self.root, "map-quarry-BASE-Default-20261216T040011-g",
                  label="BASE", arm_role="A", pair="pair-4", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T040012-h",
                  label="CAND", arm_role="B", pair="pair-4", position=2,
                  mutate_manifest=lambda m: m.update(package="1" * 64))
        write_run(self.root, "map-quarry-BASE-Default-20261216T040013-i",
                  label="CAND", arm_role="A", pair="pair-5", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T040014-j",
                  label="BASE", arm_role="B", pair="pair-5", position=2)
        # A valid single pair is insufficient for a six-pair claim.
        write_run(self.root, "map-quarry-BASE-Default-20261216T040005-e",
                  label="BASE", arm_role="A", pair="pair-3", position=1)
        write_run(self.root, "map-quarry-CAND-Default-20261216T040006-f",
                  label="CAND", arm_role="B", pair="pair-3", position=2)
        result = self.summarize()
        pairs = {p["pair_id"]: p for p in result["controlled"]["pairs"]}
        self.assertFalse(pairs["pair-1"]["qualified"])
        self.assertTrue(any("BINDING" in r for r in pairs["pair-1"]["reasons"]))
        self.assertFalse(pairs["pair-2"]["qualified"])
        self.assertTrue(pairs["pair-3"]["qualified"])
        self.assertFalse(pairs["pair-4"]["qualified"])
        self.assertTrue(any("package_sha256" in r for r in pairs["pair-4"]["reasons"]), pairs["pair-4"]["reasons"])
        self.assertFalse(pairs["pair-5"]["qualified"])
        self.assertTrue(any("label" in r for r in pairs["pair-5"]["reasons"]), pairs["pair-5"]["reasons"])
        scenario = result["controlled"]["scenarios"][0]
        self.assertEqual(scenario["qualified_pairs"], 1)
        self.assertLess(scenario["qualified_pairs"], 6)
        self.assertEqual(scenario["metrics"]["mean_fps"]["status"], "INSUFFICIENT_PAIRS")

    def test_duplicate_evidence_vs_conflict_in_loaded_file(self):
        write_run(self.root, "map-quarry-BASE-Default-20261216T050001-a",
                  label="BASE", arm_role="A",
                  provenance_extra=[{
                      "path": "X:/VRV/missions/strategy02.dll", "leaf": MISSION_DLL,
                      "sha256": BASE_ARM["Strategy02.dll"], "source": "provenance-pid",
                      "pid": 4242, "session": "VRVProbe-test"}])
        write_run(self.root, "map-quarry-BASE-Default-20261216T050002-conflict",
                  label="BASE", arm_role="A",
                  provenance_extra=[{
                      "path": "X:/VRV/missions/strategy02.dll", "leaf": MISSION_DLL,
                      "sha256": "0" * 64, "source": "provenance-pid",
                      "pid": 4242, "session": "VRVProbe-test"}])
        result = self.summarize()
        by = {r["run"]: r for r in result["rows"]}
        self.assertEqual(by["map-quarry-BASE-Default-20261216T050001-a"]["qual"], "OK")
        self.assertNotEqual(by["map-quarry-BASE-Default-20261216T050002-conflict"]["qual"], "OK")

    def test_cli_handles_malformed_run_without_terminating(self):
        write_run(self.root, "map-quarry-BASE-Default-20261216T060001-a",
                  label="BASE", arm_role="A")
        write_run(self.root, "map-quarry-BASE-Default-20261216T060002-bad",
                  label="BASE", arm_role="A", corrupt_manifest=True)
        proc = subprocess.run(
            [sys.executable, "-I", str(SUMMARY), str(self.root), "--pairs"],
            capture_output=True, text=True, timeout=60)
        self.assertEqual(proc.returncode, 0, proc.stderr)
        self.assertIn("map-quarry-BASE-Default-20261216T060001-a", proc.stdout)
        self.assertIn("map-quarry-BASE-Default-20261216T060002-bad", proc.stdout)


if __name__ == "__main__":
    unittest.main()
