"""Run summary, strict qualification and paired (ABBA) comparison for VRV probes.

SAIHANDOFF XIII (Wave I P0-01/P0-02, Wave III): every qualification decision
requires a complete evidence schema. Missing, malformed, contradictory or
insufficient evidence is rejected; no field defaults to success. The
qualification separates environmental validity from product reliability:
simulation catch-ups, long stalls, crashes, timeouts and simulation
degradation stay visible as negative outcomes instead of silently rejecting an
unfavourable candidate run.

Definitions (fixed, used everywhere below):
- Inclusive foreground frame time: every frame in the capture from 15 s in,
  long stalls included - no trimming.
- P50/P95/P99/P99.9: nearest-rank percentile of frame_ms (ceil(N*p)-1).
- 1 % low / 0.1 % low FPS: 1000 / mean(slowest 1 % / 0.1 % frame durations).
- Focused metrics leave out frames within 0.5 s of an unfocused probe sample.
- TPS: DLL turns per second of foreground/wall time from "Perf window" lines.
- Memory: peak working set, private bytes and virtual bytes from system.csv.

Usage: python -I Summarize-Perf.py <dir-with-map-runs> [--pairs]
       [--min-pairs N]
"""
from __future__ import annotations

import csv
import hashlib
import json
import math
import re
import statistics
import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOL_VERSION = "vrv-perf-summary-2026-12-17"

FOCUS_MIN_PCT = 95.0
SYS_CPU_MAX_PCT = 85.0
MIN_QUALIFIED_PAIRS = 6
CAPTURE_WINDOW_START_US = 15_000_000
MIN_CAPTURE_SECONDS = 15.0
CAPTURE_DURATION_TOLERANCE_S = 2.0
CAPTURE_DURATION_MAX_OVER_S = 120.0
MAX_PROCESS_CPU_PCT_OF_CORE = 6400.0
MAX_PLAUSIBLE_FPS = 100_000.0
# The installed BZCC API reference (docs/engine/API-REFERENCE.md,
# EnableHighTPS) documents the simulation rates 10, 15, 20, 30 and 60 turns
# per second; BZCC_DEFAULT_TPS is 20 (docs/engine/MISSION-ABI.md). A logged
# window TPS above the engine maximum is impossible telemetry, not a fast
# simulation, and the per-window consistency checks below reject it.
ENGINE_TPS_RATES = (10.0, 15.0, 20.0, 30.0, 60.0)
ENGINE_DEFAULT_TPS = 20.0
ENGINE_MAX_TPS = max(ENGINE_TPS_RATES)
TPS_WINDOW_TOLERANCE = 0.15          # relative tolerance around an allowed rate
TPS_LOGGED_ABS_TOLERANCE = 0.15      # %.1f printed TPS vs turns/duration
TPS_LOGGED_REL_TOLERANCE = 0.005
PERF_WINDOW_MIN_S = 8.0              # producer reports every 10 s of wall time
PERF_WINDOW_MAX_S = 12.5
PERF_WINDOW_CLASS_SUM_TOLERANCE_S = 0.25
PERF_WINDOW_FG_LE_WALL_TOLERANCE_S = 0.25
PERF_COVERAGE_MIN_FRACTION = 0.75
PERF_PRESENTS_MIN_FRACTION = 0.50
PERF_WINDOW_FG_FPS_RATIO_LOW = 0.50
PERF_WINDOW_FG_FPS_RATIO_HIGH = 2.0
MAX_PLAUSIBLE_TPS = ENGINE_MAX_TPS * (1.0 + TPS_WINDOW_TOLERANCE)
MAX_PLAUSIBLE_MS = 600_000.0
SIM_TPS_DEGRADED_BELOW = 9.0
LONG_STALL_MS = 500.0

# Regression tolerances for the separate release status (Wave III P0-06).
# Fixed and documented before measurement: a 95 % confidence interval must
# clear the material-regression line to count as ACCEPTABLE. A CI that spans
# the line stays INCONCLUSIVE (never "equivalent because p > 0.05"); a CI
# wholly beyond the line is REGRESSION. Product failures have zero tolerance.
REGRESSION_TOLERANCES_PCT = {
    "mean_fps": 2.0,       # timer/selection noise is well below 2 %
    "low1_fps": 5.0,       # percentile tail is noisier than the mean
    "low01_fps": 8.0,      # 0.1 % tail is the noisiest frame metric
    "p99_ms": 5.0,         # lower is better: frame-time increase
    "p999_ms": 8.0,
    "pw_tps_fg": 2.0,      # engine simulation turns/s must not fall
    "pw_tps_wall": 2.0,
    "peak_ws_mb": 10.0,    # lower is better: peak memory increase
    "peak_private_mb": 10.0,
    "peak_virtual_mb": 10.0,
}
REQUIRED_PERFORMANCE_METRICS = tuple(REGRESSION_TOLERANCES_PCT)
# Product failures (crashes, timeouts, partial captures, non-zero/unexplained
# exits, simulation catch-up/degradation, long stalls) are allowed zero times
# for reliability acceptance.
PRODUCT_FAILURE_TOLERANCE = 0
ALLOWED_DISPOSITIONS = ("EXCLUDED_ENVIRONMENTAL", "EXCLUDED_PROTOCOL")

EXTERNAL_REASON_PREFIXES = (
    "FOCUS_LOSS", "EXTERNAL_LOAD", "TRANSITION_FRAMES", "ESCAPE_FRAMES",
)

REQUIRED_DEPENDENCY_DLLS = (
    "strategy02.dll",
    "instant.dll",
    "deathmatch01.dll",
    "mpinstant.dll",
    "stratctf.dll",
    "vrvprepare.dll",
)

_HEX64 = re.compile(r"^[0-9a-fA-F]{64}$")


def _is_int(v):
    return isinstance(v, int) and not isinstance(v, bool)


def _is_num(v):
    return isinstance(v, (int, float)) and not isinstance(v, bool) and math.isfinite(v)


def _nonempty_str(v):
    return isinstance(v, str) and bool(v.strip())


def _hex64(v):
    return isinstance(v, str) and bool(_HEX64.match(v))


def _leaf(value):
    if not isinstance(value, str) or not value.strip():
        return ""
    return re.split(r"[\\/]", value.strip())[-1].lower()


# Explicit required evidence schema for each benchmark type. A run that lacks
# ANY field on the required list is rejected; missing evidence never defaults
# to success.
MAP_REQUIRED_FIELDS = (
    "benchmark_type",
    "status",
    "prov_ok",
    "prov_decision",
    "expected_map",
    "observed_map",
    "expected_mission_dll",
    "observed_mission_dll",
    "expected_map_sha",
    "map_sha",
    "dependency_hashes",
    "observed_dependency_hashes",
    "package_sha256",
    "session",
    "expected_session",
    "mission_pid",
    "evidence_records",
    "focus_samples",
    "system_samples",
    "system_bad_rows",
    "focus_pct",
    "system_cpu_pct",
    "process_cpu_pct_of_core",
    "game_cpu_pct",
    "external_cpu_pct",
    "peak_ws_mb",
    "peak_private_mb",
    "peak_virtual_mb",
    "native_logs",
    "native_log_bytes",
    "catchups",
    "capture_files",
    "capture_rows",
    "frame_samples",
    "capture_duration_s",
    "expected_capture_s",
    "capture_bad_rows",
    "frames",
    "seconds",
    "mean_fps",
    "median_ms",
    "p95_ms",
    "p99_ms",
    "p999_ms",
    "max_ms",
    "low1_fps",
    "low01_fps",
    "over50ms",
    "over100ms",
    "perf_windows",
    "pw_turns",
    "dll_turns",
    "dll_turn_ms_per_turn",
    "pw_wall_s",
    "pw_fg_s",
    "pw_fg_fps",
    "pw_tps_fg",
    "pw_tps_wall",
    "pw_trans_frames",
    "pw_esc_frames",
    "pw_bg_frames",
    "pw_fg_frames",
    "pw_long",
    "campaignId",
    "blockId",
    "blockOrdinal",
    "runId",
    "pairId",
    "pairPosition",
    "armRole",
    "baselineManifestSha256",
    "candidateManifestSha256",
    "configIdentity",
    "scenarioIdentity",
    "seed",
    "workload",
    "measurementToolVersion",
    "measurementToolSha256",
    "control",
    "exit_code",
    "exit_receipt_state",
    "termination_kind",
    "completed_marker",
)

BENCHMARK_SCHEMAS = {
    "map": {
        "required": MAP_REQUIRED_FIELDS,
        "description": "map probe: manifest + loaded provenance + system.csv + "
                       "VRV-performance CSV + native log + VRV.log",
        "non_empty_strings": (
            "benchmark_type", "expected_map", "observed_map", "expected_mission_dll",
            "observed_mission_dll", "package_sha256", "session", "expected_session",
            "campaignId", "blockId", "runId", "pairId", "armRole",
            "baselineManifestSha256", "candidateManifestSha256", "configIdentity",
            "scenarioIdentity", "seed", "workload", "measurementToolVersion",
            "exit_receipt_state", "termination_kind",
        ),
        "hex64": (
            "expected_map_sha", "map_sha", "package_sha256",
            "baselineManifestSha256", "candidateManifestSha256",
            "configIdentity", "scenarioIdentity", "measurementToolSha256",
        ),
        "positive_ints": (
            "mission_pid", "focus_samples", "system_samples", "native_logs",
            "native_log_bytes", "capture_rows", "frame_samples", "frames",
            "perf_windows", "pw_turns", "dll_turns", "pw_fg_frames",
        ),
        "nonnegative_ints": (
            "system_bad_rows", "capture_bad_rows", "catchups", "over50ms",
            "over100ms", "pw_trans_frames", "pw_esc_frames", "pw_bg_frames",
            "pw_long",
        ),
        "positive_numbers": (
            "peak_ws_mb", "peak_private_mb", "peak_virtual_mb",
            "capture_duration_s", "expected_capture_s", "seconds",
            "mean_fps", "median_ms", "p95_ms", "p99_ms", "p999_ms", "max_ms",
            "low1_fps", "low01_fps", "pw_wall_s", "pw_fg_s", "pw_fg_fps",
            "pw_tps_fg", "pw_tps_wall",
        ),
    },
}


def manifest_identity_sha256(obj):
    """Canonical hash of one arm manifest (label, build manifest, arm DLLs)."""
    if not isinstance(obj, dict):
        return None
    lines = [
        "label=" + str(obj.get("label", "")),
        "buildManifestSha256=" + str(obj.get("buildManifestSha256", "")),
    ]
    arm = obj.get("arm")
    if isinstance(arm, dict):
        for key in sorted(arm, key=str.lower):
            lines.append(f"{key.lower()}={str(arm[key]).upper()}")
    return hashlib.sha256("\n".join(lines).encode("utf-8")).hexdigest().upper()


def _norm_arm_hashes(arm):
    if not isinstance(arm, dict):
        return None
    out = {}
    for key, value in arm.items():
        leaf = _leaf(str(key))
        if not leaf:
            return None
        if not _hex64(value):
            return None
        out[leaf] = value.upper()
    return out


def _add(why, code):
    if code not in why:
        why.append(code)


def qualification(row):
    """Return [] only when the row carries complete, consistent evidence.

    Environmental contamination is reported here (focus loss, external load,
    transition/escape frames) so the controlled comparison can exclude it with
    a receipt. Product outcomes (catch-ups, long stalls, TPS degradation,
    crashes, timeouts) are reported separately by reliability_findings() and
    never silently remove an unfavourable candidate run.
    """
    if not isinstance(row, dict):
        return ["MISSING_EVIDENCE:row"]
    why = []
    schema = BENCHMARK_SCHEMAS.get(row.get("benchmark_type"))
    if schema is None:
        if row.get("benchmark_type") is None:
            _add(why, "MISSING_EVIDENCE:benchmark_type")
        else:
            _add(why, "BENCHMARK_TYPE_UNKNOWN")
        # Still evaluate completeness against the map schema so a missing
        # benchmark type cannot hide other missing evidence.
        schema = BENCHMARK_SCHEMAS["map"]
    for field in schema["required"]:
        if field not in row or row[field] is None:
            _add(why, f"MISSING_EVIDENCE:{field}")
    if row.get("manifest_error"):
        _add(why, "MALFORMED_EVIDENCE:manifest")
    if row.get("loaded_error"):
        _add(why, "MALFORMED_EVIDENCE:loaded")
    if row.get("observed_dependency_conflicts"):
        _add(why, "PROVENANCE_CONFLICT:observed")
    if row.get("crash_log"):
        pass  # a crash is a reliability outcome, not an evidence schema error

    # Basic shape/type validation.
    for field in schema["non_empty_strings"]:
        if field in row and row[field] is not None and not _nonempty_str(row[field]):
            _add(why, f"MALFORMED_EVIDENCE:{field}")
    for field in schema["hex64"]:
        if field in row and row[field] is not None and not _hex64(row[field]):
            _add(why, f"MALFORMED_EVIDENCE:{field}")

    def need_int(field, minimum=None):
        value = row.get(field)
        if value is None:
            return None
        if not _is_int(value):
            _add(why, f"MALFORMED_EVIDENCE:{field}")
            return None
        if minimum is not None and value < minimum:
            _add(why, f"OUT_OF_RANGE:{field}")
            return None
        return value

    def need_num(field, minimum=None, maximum=None, strictly_positive=False):
        value = row.get(field)
        if value is None:
            return None
        if not _is_num(value):
            _add(why, f"MALFORMED_EVIDENCE:{field}")
            return None
        if strictly_positive and value <= 0:
            _add(why, f"OUT_OF_RANGE:{field}")
            return None
        if minimum is not None and value < minimum:
            _add(why, f"OUT_OF_RANGE:{field}")
            return None
        if maximum is not None and value > maximum:
            _add(why, f"OUT_OF_RANGE:{field}")
            return None
        return float(value)

    # Status, completion and terminal evidence. A completed marker never
    # overrides missing, malformed, contradictory or non-zero terminal
    # evidence: a normal completion needs a valid exit=0, and an intentional
    # harness stop needs a documented authorized termination receipt.
    status = row.get("status")
    if status is not None and status != "COMPLETE":
        _add(why, "INCOMPLETE")
    completed_marker = row.get("completed_marker")
    if completed_marker is not None and not isinstance(completed_marker, bool):
        _add(why, "MALFORMED_EVIDENCE:completed_marker")
    elif completed_marker is True and status == "COMPLETE":
        exit_state = row.get("exit_receipt_state")
        exit_code = row.get("exit_code")
        termination = row.get("termination_kind")
        if exit_state not in ("valid", "authorized"):
            _add(why, "MISSING_EXIT_EVIDENCE" if exit_state == "missing"
                 else "MALFORMED_EXIT_EVIDENCE")
        if not _is_int(exit_code):
            _add(why, "MISSING_EXIT_EVIDENCE" if exit_code is None
                 else "MALFORMED_EXIT_EVIDENCE")
        elif exit_code != 0 and termination != "INTENTIONAL_HARNESS_STOP":
            _add(why, f"EXIT_CONTRADICTION({exit_code})")
            _add(why, f"NONZERO_EXIT({exit_code})")
        if termination not in ("NORMAL_COMPLETION", "INTENTIONAL_HARNESS_STOP"):
            _add(why, "INVALID_TERMINATION_KIND")
        if termination == "NORMAL_COMPLETION" and _is_int(exit_code) and exit_code != 0:
            _add(why, "COMPLETION_CONTRADICTION")
        if (termination == "INTENTIONAL_HARNESS_STOP"
                or exit_state == "authorized") and row.get("authorized_termination") is not True:
            _add(why, "AUTHORIZED_TERMINATION_RECEIPT_MISSING")
    if row.get("exit_contradiction"):
        _add(why, "EXIT_CONTRADICTION")
    if row.get("exit_error"):
        _add(why, f"{str(row['exit_error']).upper()}_EXIT_RECEIPT")
    control = row.get("control")
    if control is not None and not isinstance(control, bool):
        _add(why, "MALFORMED_EVIDENCE:control")
    for finding in row.get("pw_window_findings") or []:
        _add(why, str(finding))
    for finding in row.get("plan_identity_errors") or []:
        _add(why, "PLAN_IDENTITY:" + str(finding))
    for finding in row.get("disposition_errors") or []:
        _add(why, "DISPOSITION_" + str(finding))
    if row.get("termination_receipt_error"):
        _add(why, "MALFORMED_EVIDENCE:termination_receipt")
    prov_ok = row.get("prov_ok")
    if prov_ok is not None and prov_ok != "OK":
        _add(why, "PROVENANCE_" + str(prov_ok))
    decision = row.get("prov_decision")
    if decision is not None:
        if (not isinstance(decision, dict) or decision.get("ok") is not True
                or decision.get("code") != "OK"):
            _add(why, "PROVENANCE_CONTRADICTION")
        if prov_ok is not None and prov_ok != "OK":
            _add(why, "PROVENANCE_CONTRADICTION")
    if _nonempty_str(row.get("expected_map")) and _nonempty_str(row.get("observed_map")):
        if row["expected_map"].strip().casefold() != row["observed_map"].strip().casefold():
            _add(why, "SCENARIO_MAP_MISMATCH")
    if _nonempty_str(row.get("pw_map")) and _nonempty_str(row.get("observed_map")):
        if row["pw_map"].strip().casefold() != row["observed_map"].strip().casefold():
            _add(why, "SCENARIO_MAP_CONFLICT")
    if _nonempty_str(row.get("expected_mission_dll")) and _nonempty_str(row.get("observed_mission_dll")):
        if _leaf(row["expected_mission_dll"]) != _leaf(row["observed_mission_dll"]):
            _add(why, "MISSION_IDENTITY_MISMATCH")
    if _hex64(row.get("expected_map_sha")) and _hex64(row.get("map_sha")):
        if row["expected_map_sha"].upper() != row["map_sha"].upper():
            _add(why, "MAP_IDENTITY_MISMATCH")
    if (row.get("session") is not None and row.get("expected_session") is not None
            and _nonempty_str(row["session"]) and _nonempty_str(row["expected_session"])
            and row["session"] != row["expected_session"]):
        _add(why, "SESSION_MISMATCH")

    # Campaign / pair identity shapes.
    if "armRole" in row and row["armRole"] is not None and row["armRole"] not in ("A", "B"):
        _add(why, "MALFORMED_EVIDENCE:armRole")
    if row.get("pairPosition") is not None and (not _is_int(row.get("pairPosition"))
                                                 or row["pairPosition"] not in (1, 2)):
        _add(why, "MALFORMED_EVIDENCE:pairPosition")
    if row.get("blockOrdinal") is not None and (not _is_int(row.get("blockOrdinal"))
                                                 or row["blockOrdinal"] < 1):
        _add(why, "MALFORMED_EVIDENCE:blockOrdinal")
    for field in schema["positive_ints"]:
        need_int(field, 1)
    for field in schema["nonnegative_ints"]:
        need_int(field, 0)
    if row.get("exit_code") is not None and not _is_int(row.get("exit_code")):
        _add(why, "MALFORMED_EVIDENCE:exit_code")
    for field in schema["positive_numbers"]:
        need_num(field, strictly_positive=True)
    for field in ("focus_pct", "system_cpu_pct", "game_cpu_pct", "external_cpu_pct"):
        need_num(field, minimum=0.0, maximum=100.0)
    proc_cpu = need_num("process_cpu_pct_of_core", minimum=0.0,
                        maximum=MAX_PROCESS_CPU_PCT_OF_CORE)
    if _is_num(proc_cpu) and proc_cpu <= 0:
        _add(why, "OUT_OF_RANGE:process_cpu_pct_of_core")
    need_num("dll_turn_ms_per_turn", minimum=0.0, maximum=MAX_PLAUSIBLE_MS)
    for field in ("mean_fps", "low1_fps", "low01_fps", "pw_fg_fps"):
        need_num(field, strictly_positive=True, maximum=MAX_PLAUSIBLE_FPS)
    for field in ("median_ms", "p95_ms", "p99_ms", "p999_ms", "max_ms"):
        need_num(field, strictly_positive=True, maximum=MAX_PLAUSIBLE_MS)
    for field in ("pw_tps_fg", "pw_tps_wall"):
        need_num(field, strictly_positive=True, maximum=MAX_PLAUSIBLE_TPS)

    # Dependency identities: the expected arm must be complete, and the
    # observed records must identify the scenario mission DLL at that hash.
    expected_dep = _norm_arm_hashes(row.get("dependency_hashes"))
    if row.get("dependency_hashes") is not None:
        if expected_dep is None:
            _add(why, "MALFORMED_EVIDENCE:dependency_hashes")
        else:
            for name in REQUIRED_DEPENDENCY_DLLS:
                if name not in expected_dep:
                    _add(why, f"MISSING_DEPENDENCY_IDENTITY:{name}")
    observed_dep = _norm_arm_hashes(row.get("observed_dependency_hashes"))
    if row.get("observed_dependency_hashes") is not None:
        if observed_dep is None or not observed_dep:
            _add(why, "MALFORMED_EVIDENCE:observed_dependency_hashes")
    mission = _leaf(row.get("expected_mission_dll") or row.get("observed_mission_dll") or "")
    if expected_dep is not None and mission:
        if mission not in expected_dep:
            _add(why, "ARM_HASH_MISSING:" + mission)
    if observed_dep is not None and expected_dep is not None:
        if mission and mission not in observed_dep:
            _add(why, "DEPENDENCY_IDENTITY_MISMATCH:" + mission)
        for leaf, value in observed_dep.items():
            if leaf not in expected_dep:
                _add(why, "UNEXPECTED_DEPENDENCY:" + leaf)
            elif expected_dep[leaf] != value:
                _add(why, "DEPENDENCY_IDENTITY_MISMATCH:" + leaf)

    # Provenance evidence records: every record must be complete for its
    # source; identical duplicates are allowed, conflicting hashes reject.
    records = row.get("evidence_records")
    if records is not None:
        if not isinstance(records, list) or not records:
            _add(why, "MALFORMED_EVIDENCE:evidence_records")
        else:
            seen = {}
            saw_mission = False
            mission_pid = row.get("mission_pid")
            for index, record in enumerate(records):
                if not isinstance(record, dict):
                    _add(why, f"PROVENANCE_RECORD_MALFORMED:{index}")
                    continue
                leaf = _leaf(record.get("leaf") or record.get("name") or record.get("path"))
                sha = record.get("sha256")
                source = record.get("source")
                pid = record.get("pid")
                session = record.get("session")
                if not leaf or not _hex64(sha) or source not in (
                        "toolhelp32", "provenance-pid", "provenance-fresh-profile"):
                    _add(why, f"PROVENANCE_RECORD_MALFORMED:{index}")
                    continue
                unbound_fresh = (source == "provenance-fresh-profile"
                                 and (pid is None or (_is_int(pid) and pid == 0)))
                if not unbound_fresh and (not _is_int(pid) or pid <= 0):
                    _add(why, f"PROVENANCE_PID_MISSING:{leaf}")
                elif not unbound_fresh and _is_int(mission_pid) and mission_pid > 0 and pid != mission_pid:
                    _add(why, f"PROVENANCE_PID_MISMATCH:{leaf}")
                elif unbound_fresh and _is_int(pid) and pid > 0:
                    pass
                if not _nonempty_str(session):
                    _add(why, f"PROVENANCE_SESSION_MISSING:{leaf}")
                elif _nonempty_str(row.get("session")) and session != row["session"]:
                    _add(why, f"PROVENANCE_SESSION_MISMATCH:{leaf}")
                sha_upper = sha.upper()
                if leaf in seen and seen[leaf] != sha_upper:
                    _add(why, f"PROVENANCE_CONFLICT:{leaf}")
                seen[leaf] = sha_upper
                if expected_dep is not None and leaf in expected_dep and expected_dep[leaf] != sha_upper:
                    _add(why, f"DEPENDENCY_IDENTITY_MISMATCH:{leaf}")
                if mission and leaf == mission:
                    saw_mission = True
            if mission and not saw_mission:
                _add(why, "PROVENANCE_MISSION_MISSING:" + mission)

    # CPU telemetry plausibility.
    focus_pct = row.get("focus_pct")
    if _is_num(focus_pct) and focus_pct < FOCUS_MIN_PCT:
        _add(why, f"FOCUS_LOSS({focus_pct})")
    # External load excludes the measured game process: a high total system
    # CPU caused by the product's own work is not environmental contamination.
    external_cpu = row.get("external_cpu_pct")
    if _is_num(external_cpu) and external_cpu > SYS_CPU_MAX_PCT:
        _add(why, f"EXTERNAL_LOAD({external_cpu})")
    if row.get("system_bad_rows"):
        _add(why, "MALFORMED_CPU_TELEMETRY(system_bad_rows)")
    if _is_int(row.get("focus_samples")) and _is_int(row.get("system_samples")):
        if row["focus_samples"] != row["system_samples"]:
            _add(why, "FOCUS_SAMPLE_COUNT_MISMATCH")

    # Frame capture and duration.
    if row.get("capture_bad_rows"):
        _add(why, "MALFORMED_CAPTURE(capture_bad_rows)")
    capture_files = row.get("capture_files")
    if _is_int(capture_files):
        if capture_files == 0:
            _add(why, "MISSING_EVIDENCE:capture_files")
        elif capture_files != 1:
            _add(why, f"CAPTURE_AMBIGUOUS(capture_files={capture_files})")
    if _is_int(row.get("frame_samples")) and _is_int(row.get("capture_rows")):
        if row["frame_samples"] != row["capture_rows"]:
            _add(why, "FRAME_COUNT_MISMATCH(frame_samples!=capture_rows)")
    if _is_int(row.get("frames")) and _is_int(row.get("frame_samples")):
        if row["frames"] > row["frame_samples"]:
            _add(why, "FRAME_COUNT_MISMATCH(frames>frame_samples)")
    duration = row.get("capture_duration_s")
    expected = row.get("expected_capture_s")
    if _is_num(duration) and _is_num(expected):
        minimum = max(MIN_CAPTURE_SECONDS, expected - CAPTURE_DURATION_TOLERANCE_S)
        if duration < minimum:
            _add(why, f"CAPTURE_TRUNCATED({duration}<{minimum})")
        if duration > expected + CAPTURE_DURATION_MAX_OVER_S:
            _add(why, "CAPTURE_DURATION_IMPLAUSIBLE")

    # Metric ordering and bounds.
    if all(_is_num(row.get(k)) for k in ("median_ms", "p95_ms", "p99_ms", "p999_ms", "max_ms")):
        tolerance = 0.06  # rounding of displayed milliseconds
        if not (row["median_ms"] <= row["p95_ms"] + tolerance
                <= row["p99_ms"] + 2 * tolerance
                <= row["p999_ms"] + 3 * tolerance
                <= row["max_ms"] + 4 * tolerance):
            _add(why, "METRIC_INCONSISTENT:percentiles")
    if _is_int(row.get("over50ms")) and _is_int(row.get("frames")):
        if row["over50ms"] > row["frames"]:
            _add(why, "METRIC_INCONSISTENT:over50ms")
    if _is_int(row.get("over100ms")) and _is_int(row.get("over50ms")):
        if row["over100ms"] > row["over50ms"]:
            _add(why, "METRIC_INCONSISTENT:over100ms")
    if _is_num(row.get("pw_fg_s")) and _is_num(row.get("pw_wall_s")):
        allowance = row.get("pw_first_frame_allowance_s")
        if not _is_num(allowance):
            allowance = 1.0 + 0.05 * (row.get("perf_windows") or 0)
        if row["pw_fg_s"] > row["pw_wall_s"] + allowance:
            _add(why, "METRIC_INCONSISTENT:pw_fg_s>pw_wall_s")

    # Environmental lifecycle contamination. Catch-ups are intentionally NOT
    # here: they are a product reliability outcome.
    if _is_int(row.get("pw_trans_frames")) and row["pw_trans_frames"] > 0:
        _add(why, "TRANSITION_FRAMES")
    if _is_int(row.get("pw_esc_frames")) and row["pw_esc_frames"] > 0:
        _add(why, "ESCAPE_FRAMES")
    return why


def reliability_findings(row):
    """Product-side negative outcomes kept visible regardless of qualification."""
    if not isinstance(row, dict):
        return ["EVIDENCE_INVALID"]
    out = []
    status = row.get("status")
    if status != "COMPLETE":
        failure = row.get("failure_class")
        if failure in ("CRASH", "TIMEOUT", "PARTIAL_CAPTURE"):
            out.append(failure)
        elif failure == "NONZERO_EXIT":
            out.append(f"NONZERO_EXIT({row.get('exit_code')})")
        elif failure == "MISSING_EXIT":
            out.append("MISSING_EXIT_EVIDENCE")
        elif failure == "MALFORMED_EXIT":
            out.append("MALFORMED_EXIT_EVIDENCE")
        else:
            out.append("INCOMPLETE")
        if row.get("exit_contradiction"):
            out.append(f"EXIT_CONTRADICTION({row.get('exit_code')})")
    if row.get("crash_log"):
        out.append("CRASH")
    catchups = row.get("catchups")
    if _is_int(catchups) and catchups > 0:
        out.append(f"SIM_CATCHUP({catchups})")
    # Long stalls use the same fixed primary definition as the frame metrics:
    # inclusive foreground frames from 15 s in (max_ms). Perf windows include
    # the first 15 s warm-up (e.g. the 1 s first-present hitch); pw_long stays
    # diagnostic and never turns a warm-up frame into a product failure.
    max_ms = row.get("max_ms")
    if _is_num(max_ms) and max_ms >= LONG_STALL_MS:
        out.append(f"LONG_STALL({max_ms})")
    tps_fg = row.get("pw_tps_fg")
    tps_wall = row.get("pw_tps_wall")
    if _is_num(tps_fg) and tps_fg < SIM_TPS_DEGRADED_BELOW:
        out.append(f"SIM_DEGRADATION(tps_fg={tps_fg})")
    if _is_num(tps_wall) and tps_wall < SIM_TPS_DEGRADED_BELOW:
        out.append(f"SIM_DEGRADATION(tps_wall={tps_wall})")
    if row.get("native_timeout"):
        out.append("TIMEOUT")
    return out


def external_findings(row):
    reasons = row.get("qual_reasons") if isinstance(row, dict) else None
    if reasons is None and isinstance(row, dict):
        reasons = qualification(row)
    if not isinstance(reasons, list):
        return []
    prefixes = ("FOCUS_LOSS", "EXTERNAL_LOAD", "TRANSITION_FRAMES", "ESCAPE_FRAMES")
    return [r for r in reasons if isinstance(r, str) and r.startswith(prefixes)]


def ticks_to_s(t):
    return t / 1e7


def _load_json(path):
    if not path.exists():
        return None, "missing"
    try:
        data = path.read_text(encoding="utf-8-sig")
        obj = json.loads(data)
    except Exception:
        return None, "malformed"
    if not isinstance(obj, dict):
        return None, "malformed"
    return obj, None


def metrics(times):
    if not times:
        return {}

    def finite(values):
        return [float(v) for v in values if _is_num(v) and v > 0]

    times = finite(times)
    if not times:
        return {}
    s = sorted(times)
    n = len(s)
    total = sum(s)

    def pct(p):
        i = min(n - 1, max(0, int(math.ceil(n * p)) - 1))
        return s[i]

    def low(p):
        k = max(1, int(n * p))
        return 1000.0 / (sum(s[-k:]) / k)

    return {
        "frames": n, "seconds": round(total / 1000.0, 1),
        "mean_fps": round(n * 1000.0 / total, 1),
        "median_ms": round(statistics.median(s), 3),
        "p95_ms": round(pct(0.95), 3), "p99_ms": round(pct(0.99), 3),
        "p999_ms": round(pct(0.999), 3),
        "max_ms": round(s[-1], 1),
        "low1_fps": round(low(0.01), 1), "low01_fps": round(low(0.001), 1),
        "over50ms": sum(1 for t in s if t >= 50.0),
        "over100ms": sum(1 for t in s if t >= 100.0),
    }


def load_system(run):
    """Parse system.csv; malformed lines are counted, never treated as success."""
    out = {
        "focus_samples": None, "system_samples": None, "system_bad_rows": None,
        "focus_pct": None, "system_cpu_pct": None,
        "game_cpu_pct": None, "external_cpu_pct": None,
        "process_cpu_pct_of_core": None, "peak_ws_mb": None,
        "peak_private_mb": None, "peak_virtual_mb": None, "unfocused": [],
    }
    path = run / "system.csv"
    if not path.exists():
        return out
    try:
        raw = path.read_text(errors="ignore").splitlines()
    except OSError:
        out.update(focus_samples=0, system_samples=0, system_bad_rows=1)
        return out
    valid = []
    bad = 0
    for line in raw:
        if not line.strip():
            continue
        parts = line.split(",")
        if len(parts) < 8:
            bad += 1
            continue
        try:
            values = [int(x.strip()) for x in parts[:8]]
        except ValueError:
            bad += 1
            continue
        stamp, focus, idle, total, used, ws, priv, virt = values
        if (stamp <= 0 or focus not in (0, 1) or idle < 0 or total < 0
                or used < 0 or ws < 0 or priv < 0 or virt < 0):
            bad += 1
            continue
        valid.append(values)
    out["system_samples"] = len(valid)
    out["system_bad_rows"] = bad
    if not valid:
        out["focus_samples"] = 0
        return out
    out["focus_samples"] = len(valid)
    focused_count = sum(1 for v in valid if v[1] == 1)
    out["focus_pct"] = 100.0 * focused_count / len(valid)
    cpu = []
    game_cpu = []
    external_cpu = []
    for a, b in zip(valid, valid[1:]):
        idle_delta = b[2] - a[2]
        total_delta = b[3] - a[3]
        used_delta = max(0, b[4] - a[4])
        if total_delta > 0 and 0 <= idle_delta <= total_delta:
            cpu.append(100.0 * (1.0 - idle_delta / total_delta))
            game_cpu.append(min(100.0, 100.0 * used_delta / total_delta))
            external_cpu.append(max(
                0.0, min(100.0, 100.0 * (total_delta - idle_delta - used_delta) / total_delta)))
    if cpu:
        value = statistics.mean(cpu)
        if math.isfinite(value):
            out["system_cpu_pct"] = value
        out["game_cpu_pct"] = statistics.mean(game_cpu)
        out["external_cpu_pct"] = statistics.mean(external_cpu)
    span = valid[-1][0] - valid[0][0]
    used = valid[-1][4] - valid[0][4]
    if span > 0 and used >= 0:
        value = 100.0 * used / span
        if math.isfinite(value):
            out["process_cpu_pct_of_core"] = value
    try:
        out["peak_ws_mb"] = max(v[5] for v in valid) / 1048576.0
        out["peak_private_mb"] = max(v[6] for v in valid) / 1048576.0
        out["peak_virtual_mb"] = max(v[7] for v in valid) / 1048576.0
    except ValueError:
        pass
    stamps = [v[0] / 1e7 - 62135596800.0 for v in valid]
    for i, values in enumerate(valid):
        if values[1] != 0:
            continue
        a = stamps[i - 1] if i > 0 else stamps[i] - 2.0
        j = i + 1
        while j < len(valid) and valid[j][1] == 0:
            j += 1
        b = stamps[j] if j < len(valid) else stamps[i] + 2.0
        out["unfocused"].append((a - 0.5, b + 0.5))
    return out


def _read_capture(path):
    """Return (data, bad_rows, header_error). data = [(elapsed_us, frame_us)]."""
    try:
        text = path.read_text(errors="ignore")
    except OSError:
        return [], 1, True
    reader = csv.reader(text.splitlines())
    try:
        header = next(reader)
    except StopIteration:
        return [], 1, True
    names = [c.strip() for c in header]
    required = ("elapsed_us", "frame_us", "present_us")
    if any(name not in names for name in required):
        return [], 1, True
    ie, i_f, i_p = (names.index(name) for name in required)
    data = []
    bad = 0
    previous = None
    for cells in reader:
        if not cells or all(not cell.strip() for cell in cells):
            continue
        if len(cells) < len(names):
            bad += 1
            continue
        try:
            elapsed = int(cells[ie].strip())
            frame = int(cells[i_f].strip())
            present = int(cells[i_p].strip())
        except (ValueError, IndexError):
            bad += 1
            continue
        if elapsed < 0 or frame <= 0 or present < 0:
            bad += 1
            continue
        if previous is not None and elapsed <= previous:
            bad += 1
            continue
        previous = elapsed
        data.append((elapsed, frame))
    return data, bad, False


def load_capture(run):
    out = {
        "capture_files": None, "capture_rows": None, "frame_samples": None,
        "capture_duration_s": None, "capture_bad_rows": None,
    }
    files = sorted(run.glob("VRV-performance-*.csv"))
    if not files:
        return out, []
    out["capture_files"] = len(files)
    data, bad, _ = _read_capture(files[0])
    out["capture_rows"] = len(data)
    out["frame_samples"] = len(data)
    out["capture_bad_rows"] = bad
    if data:
        out["capture_duration_s"] = data[-1][0] / 1e6
    return out, data


PERF_WIN = re.compile(
    r"Perf window: wall (?P<wall>[\d.]+)s \(fg (?P<fg>[\d.]+)s esc (?P<esc>[\d.]+)s bg (?P<bg>[\d.]+)s trans (?P<trans>[\d.]+)s load (?P<load>[\d.]+)s unknown (?P<unknown>[\d.]+)s\), "
    r"presents fg (?P<pfg>\d+) esc (?P<pesc>\d+) bg (?P<pbg>\d+) trans (?P<ptrans>\d+) load (?P<pload>\d+) unknown (?P<punknown>\d+), "
    r"fg fps (?P<fps>[\d.]+), p50 (?P<p50>[\d.]+), p95 (?P<p95>[\d.]+), p99 (?P<p99>[\d.]+), p99\.9 (?P<p999>[\d.]+) ms, "
    r"1% low (?P<low1>[\d.]+) fps, 0\.1% low (?P<low01>[\d.]+) fps, "
    r"slowest 1% mean (?P<s1ms>[\d.]+) ms \((?P<s1fps>[\d.]+) fps\), slowest 0\.1% mean (?P<s01ms>[\d.]+) ms \((?P<s01fps>[\d.]+) fps\), "
    r"fg min (?P<fmin>[\d.]+) max (?P<fmax>[\d.]+) ms, long (?P<long>\d+) \(>=500ms included\), trimmed fg (?P<trimmed>\d+) \(<500ms only\), "
    r"turns (?P<turns>\d+) \((?P<tpsfg>[\d.]+) tps of fg time, (?P<tpswall>[\d.]+) tps of wall\), attr samples (?P<attr>\d+), "
    r"focus (?P<focus>\d+) esc (?P<escflag>\d+), world (?P<world>-?\d+), map (?P<map>.+?), build (?P<build>.+)$"
)


def perf_windows(log):
    out = []
    for line in log.splitlines():
        m = PERF_WIN.search(line)
        if not m:
            continue
        g = m.groupdict()
        try:
            for k in ("wall", "fg", "esc", "bg", "trans", "load", "unknown", "fps",
                      "p50", "p95", "p99", "p999", "low1", "low01", "fmin", "fmax",
                      "tpsfg", "tpswall"):
                g[k] = float(g[k])
                if not math.isfinite(g[k]):
                    raise ValueError(k)
            for k in ("pfg", "pesc", "pbg", "ptrans", "pload", "punknown", "long",
                      "trimmed", "turns", "attr", "focus", "escflag", "world"):
                g[k] = int(g[k])
        except (ValueError, TypeError):
            continue
        out.append(g)
    return out


def _parse_vrv_log(run):
    out = {
        "dll_turns": None, "dll_turn_ms_per_turn": None, "perf_windows": None,
        "pw_turns": None, "pw_wall_s": None, "pw_fg_s": None, "pw_fg_fps": None,
        "pw_bg_frames": None, "pw_trans_frames": None, "pw_esc_frames": None,
        "pw_load_frames": None, "pw_long": None, "pw_tps_fg": None,
        "pw_tps_wall": None, "pw_p50": None, "pw_p95": None, "pw_p99": None,
        "pw_p999": None, "pw_low1": None, "pw_low01": None, "pw_map": None,
        "pw_build": None, "pw_world": None, "pw_fg_frames": None,
        "pw_presents_total": None, "pw_window_findings": [],
        "pw_window_durations": None, "nominal_tps": None,
        "mission_tps": None, "pw_first_frame_allowance_s": None,
    }
    path = run / "VRV.log"
    if not path.exists():
        return out, ""
    try:
        log = path.read_text(errors="ignore")
    except OSError:
        return out, ""
    calls = [int(m.group(2)) for m in re.finditer(
        r"turn max ([\d.]+) ms in (\d+) call\(s\), total ([\d.]+) ms", log)]
    totals = [float(m.group(3)) for m in re.finditer(
        r"turn max ([\d.]+) ms in (\d+) call\(s\), total ([\d.]+) ms", log)]
    if calls:
        out["dll_turns"] = sum(calls)
        if sum(calls):
            out["dll_turn_ms_per_turn"] = sum(totals) / sum(calls)
    windows = perf_windows(log)
    out["perf_windows"] = len(windows)
    if windows:
        wall = sum(w["wall"] for w in windows)
        fg = sum(w["fg"] for w in windows)
        out["pw_wall_s"] = wall
        out["pw_fg_s"] = fg
        out["pw_turns"] = sum(w["turns"] for w in windows)
        out["pw_fg_frames"] = sum(w["pfg"] for w in windows)
        presents_total = sum(
            w["pfg"] + w["pesc"] + w["pbg"] + w["ptrans"] + w["pload"] + w["punknown"]
            for w in windows)
        out["pw_presents_total"] = presents_total
        out["pw_fg_fps"] = out["pw_fg_frames"] / fg if fg > 0 else None
        out["pw_bg_frames"] = sum(w["pbg"] for w in windows)
        out["pw_trans_frames"] = sum(w["ptrans"] for w in windows)
        out["pw_esc_frames"] = sum(w["pesc"] for w in windows)
        out["pw_load_frames"] = sum(w["pload"] for w in windows)
        out["pw_long"] = sum(w["long"] for w in windows)
        out["pw_tps_fg"] = sum(w["turns"] for w in windows) / fg if fg > 0 else None
        out["pw_tps_wall"] = sum(w["turns"] for w in windows) / wall if wall > 0 else None
        findings = []
        nominal_votes = []
        first_frame_allowance = 0.0
        for w in windows:
            # Impossible time budgets and inconsistent subintervals are rejected
            # before any TPS derived from them can be trusted. A window's sumUs
            # includes the interval of its first recorded frame before the
            # window's first timestamp, so one real frame (bounded by the
            # window's maximum printed fg frame duration) may legitimately sit
            # above intervalUs; without that allowance a legitimate 1 s stall
            # would look like an impossible time budget.
            frame_allowance = max(
                PERF_WINDOW_FG_LE_WALL_TOLERANCE_S,
                w["fmax"] / 1000.0 + 0.05)
            first_frame_allowance += frame_allowance
            if not (PERF_WINDOW_MIN_S <= w["wall"] <= PERF_WINDOW_MAX_S):
                findings.append(f"PERF_WINDOW_DURATION({w['wall']})")
            classes = (w["fg"] + w["esc"] + w["bg"] + w["trans"]
                       + w["load"] + w["unknown"])
            # The first recorded frame may belong to any lifecycle class; its
            # duration is not printed per class, so allow up to half the window
            # beyond intervalUs while rejecting a truly impossible (>1.5x) budget.
            budget_allowance = max(frame_allowance, 0.5 * w["wall"])
            if (classes < w["wall"] - max(PERF_WINDOW_CLASS_SUM_TOLERANCE_S, 0.02 * w["wall"])
                    or classes > w["wall"] + budget_allowance):
                findings.append(
                    f"PERF_WINDOW_TIME_BUDGET(wall={w['wall']},classes={classes:.2f})")
            if w["fg"] > w["wall"] + frame_allowance:
                findings.append(f"PERF_WINDOW_FG_GT_WALL({w['fg']}>{w['wall']})")
            for duration_key, logged_key, tag in (
                    ("fg", "tpsfg", "fg"), ("wall", "tpswall", "wall")):
                duration = w[duration_key]
                turns = w["turns"]
                logged = w[logged_key]
                if duration <= 0:
                    if turns > 0 or logged > 0:
                        findings.append(f"PERF_TPS_ZERO_DURATION({tag})")
                    continue
                calculated = turns / duration
                tolerance = max(TPS_LOGGED_ABS_TOLERANCE,
                                TPS_LOGGED_REL_TOLERANCE * abs(calculated))
                if abs(logged - calculated) > tolerance:
                    findings.append(
                        f"PERF_TPS_LOGGED_INCONSISTENT({tag}:{logged}!={calculated:.2f})")
            # Foreground turns per second must sit near one of the engine's
            # documented rates (EnableHighTPS: 10/15/20/30/60, default 20).
            if w["fg"] > 0 and w["turns"] > 0:
                tps_fg = w["turns"] / w["fg"]
                nearest = min(ENGINE_TPS_RATES, key=lambda r: abs(tps_fg - r))
                if abs(tps_fg - nearest) / nearest > TPS_WINDOW_TOLERANCE:
                    findings.append(f"PERF_TPS_IMPLAUSIBLE({tps_fg:.1f})")
                else:
                    nominal_votes.append(nearest)
                if w["wall"] > 0:
                    tps_wall = w["turns"] / w["wall"]
                    if tps_wall > ENGINE_MAX_TPS * (1.0 + TPS_WINDOW_TOLERANCE):
                        findings.append(f"PERF_TPS_WALL_IMPLAUSIBLE({tps_wall:.1f})")
            if w["turns"] > 0 and w["fg"] <= 0:
                findings.append("PERF_TPS_WITHOUT_FG_TIME")
            # The producer prints fg fps as present count / foreground sumUs;
            # the printed value must agree with its own count and duration.
            if w["fg"] > 0 and w["pfg"] > 0:
                calculated_fps = w["pfg"] / w["fg"]
                if abs(w["fps"] - calculated_fps) > max(
                        0.25, 0.01 * abs(calculated_fps)):
                    findings.append(
                        f"PERF_WINDOW_FPS_INCONSISTENT({w['fps']}!={calculated_fps:.1f})")
        if nominal_votes:
            # Modal allowed rate; ties resolve to the engine default. Windows
            # within one run must agree on the simulation rate.
            counts = Counter(nominal_votes)
            nominal = max(
                counts, key=lambda r: (counts[r], r == ENGINE_DEFAULT_TPS, -r))
            out["nominal_tps"] = nominal
            if any(v != nominal for v in nominal_votes):
                findings.append("PERF_TPS_RATE_INCONSISTENT")
        out["pw_window_durations"] = [w["wall"] for w in windows]
        out["pw_first_frame_allowance_s"] = first_frame_allowance + 0.05 * len(windows)
        declared = re.search(r"Mission TPS:\s*(\d+)", log)
        if declared:
            declared_tps = int(declared.group(1))
            out["mission_tps"] = declared_tps
            if float(declared_tps) not in ENGINE_TPS_RATES:
                findings.append(f"MISSION_TPS_UNKNOWN({declared_tps})")
            elif out["nominal_tps"] is not None and float(declared_tps) != out["nominal_tps"]:
                findings.append(
                    f"MISSION_TPS_WINDOW_MISMATCH({declared_tps}!={out['nominal_tps']})")
        # De-duplicate diagnostics but keep deterministic order.
        seen = set()
        out["pw_window_findings"] = [f for f in findings if not (f in seen or seen.add(f))]
        for key, out_key in (("p50", "pw_p50"), ("p95", "pw_p95"), ("p99", "pw_p99"),
                             ("p999", "pw_p999"), ("low1", "pw_low1"),
                             ("low01", "pw_low01")):
            out[out_key] = statistics.median([w[key] for w in windows])
        out["pw_world"] = windows[-1]["world"]
        out["pw_map"] = windows[-1]["map"]
        out["pw_build"] = windows[-1]["build"]
    return out, log


def _read_exit_receipt(run):
    """Return (state, exit_code, error) for exit.txt.

    state is "valid", "missing" or "malformed". A completed.txt marker is
    never evidence of a clean stop by itself.
    """
    path = Path(run) / "exit.txt"
    if not path.exists():
        return "missing", None, "missing"
    try:
        text = path.read_text(encoding="utf-8-sig", errors="ignore")
    except OSError:
        return "malformed", None, "malformed"
    match = re.fullmatch(r"\s*exit=(-?\d+)\s*", text)
    if not match:
        return "malformed", None, "malformed"
    try:
        return "valid", int(match.group(1)), None
    except ValueError:
        return "malformed", None, "malformed"


def _load_termination_receipt(run):
    """Return (receipt, error) for a documented authorized stop receipt.

    The receipt (termination-receipt.json) must state authorized=true,
    kind=HARNESS_STOP, an integer exitCode, a non-empty reason and a
    timestamp. Anything else is malformed, never silently accepted.
    """
    path = Path(run) / "termination-receipt.json"
    if not path.exists():
        return None, None
    obj, error = _load_json(path)
    if error:
        return None, "malformed"
    if obj.get("authorized") is not True or obj.get("kind") != "HARNESS_STOP":
        return None, "malformed"
    if not _is_int(obj.get("exitCode")) or not _nonempty_str(obj.get("reason")):
        return None, "malformed"
    stamp = obj.get("timestamp") if _nonempty_str(obj.get("timestamp")) else obj.get("recordedUtc")
    if not _nonempty_str(stamp):
        return None, "malformed"
    return obj, None


def load_process_attribution(run):
    """Aggregate processes.csv external CPU deltas by process name."""
    path = Path(run) / "processes.csv"
    if not path.exists():
        return []
    totals = defaultdict(int)
    try:
        lines = path.read_text(encoding="utf-8-sig", errors="ignore").splitlines()
    except OSError:
        return []
    reader = csv.DictReader(lines)
    for row in reader:
        try:
            name = str(row.get("name") or "").strip()
            ticks = int(float(row.get("cpu_ticks") or 0))
        except (TypeError, ValueError):
            continue
        if name and ticks > 0:
            totals[name.lower()] += ticks
    return [
        {"name": name, "cpu_seconds": round(ticks / 1e7, 3)}
        for name, ticks in sorted(totals.items(), key=lambda item: (-item[1], item[0]))[:8]
    ]


def _load_disposition(run):
    """Return (disposition, errors) for an explicit run disposition receipt."""
    path = Path(run) / "disposition.json"
    if not path.exists():
        return None, []
    obj, error = _load_json(path)
    if error:
        return None, ["MALFORMED"]
    errors = []
    if obj.get("disposition") not in ALLOWED_DISPOSITIONS:
        errors.append("INVALID")
    if not _nonempty_str(obj.get("reason")):
        errors.append("MISSING_REASON")
    if not _nonempty_str(obj.get("timestamp") or obj.get("recordedUtc")):
        errors.append("MISSING_TIMESTAMP")
    if errors:
        return None, errors
    return obj, []


def evidence_findings(row):
    """Qualification problems that are missing/malformed/contradictory evidence.

    Environmental contamination is separate (reported by external_findings);
    product outcomes are separate (reliability_findings). An incomplete run's
    "INCOMPLETE" marker is a product outcome, not an evidence schema defect.
    """
    reasons = row.get("qual_reasons")
    if reasons is None and isinstance(row, dict):
        reasons = qualification(row)
    if not isinstance(reasons, list):
        return []
    out = []
    for reason in reasons:
        if not isinstance(reason, str):
            continue
        if reason == "INCOMPLETE":
            continue
        if reason.startswith(EXTERNAL_REASON_PREFIXES):
            continue
        out.append(reason)
    return out


def _finalize_row(row):
    row["qual_reasons"] = qualification(row)
    row["qual"] = "OK" if not row["qual_reasons"] else "REJECT:" + ";".join(row["qual_reasons"])
    row["accepted_environment"] = not row["qual_reasons"]
    row["external_findings"] = external_findings(row)
    row["product_findings"] = reliability_findings(row)
    row["reliability_status"] = "PRODUCT_FAILURE" if row["product_findings"] else "OK"
    row["evidence_findings"] = evidence_findings(row)
    row["evidence_complete"] = not row["evidence_findings"]
    disposition = row.get("disposition")
    row["evidence_resolved"] = bool(row["evidence_complete"] or (
        isinstance(disposition, dict) and disposition.get("disposition") in ALLOWED_DISPOSITIONS
        and _nonempty_str(disposition.get("reason"))))
    return row


def summarize(run):
    """Summarise one run directory; never raises for malformed run files."""
    run = Path(run)
    row = {"run": run.name, "map": None, "label": None, "arm": "?"}
    try:
        manifest, manifest_error = _load_json(run / "manifest.json")
        if manifest_error:
            row["manifest_error"] = manifest_error
        man = manifest or {}
        row["map"] = man.get("map") if _nonempty_str(man.get("map")) else None
        row["label"] = man.get("label") if _nonempty_str(man.get("label")) else None
        row["arm"] = (row["label"] or "?")[:1]
        row["benchmark_type"] = man.get("benchmarkType") or ("map" if row["map"] else None)
        for key in ("campaignId", "blockId", "blockOrdinal", "runId", "pairId",
                    "pairPosition", "armRole", "baselineManifest",
                    "baselineManifestSha256", "candidateManifest",
                    "candidateManifestSha256", "configIdentity", "scenarioIdentity",
                    "seed", "workload", "measurementToolVersion",
                    "measurementToolSha256", "control", "armDir", "directMap", "mode",
                    "myrace", "cpurace", "requestedLodOff", "requestedKillfeedOff"):
            row[key] = man.get(key)
        row["expected_map"] = man.get("map") if _nonempty_str(man.get("map")) else None
        map_identity = man.get("mapIdentity")
        row["expected_map_sha"] = (map_identity.get("sha256")
                                   if isinstance(map_identity, dict) else None)
        row["expected_mission_dll"] = (man.get("mapMissionDll")
                                       if _nonempty_str(man.get("mapMissionDll")) else None)
        row["dependency_hashes"] = man.get("arm") if isinstance(man.get("arm"), dict) else None
        row["package_sha256"] = man.get("package") if _nonempty_str(man.get("package")) else None
        row["expected_capture_s"] = (man.get("seconds")
                                     if _is_num(man.get("seconds")) and man.get("seconds") > 0
                                     else None)
        row["expected_session"] = (man.get("profile")
                                   if _nonempty_str(man.get("profile")) else None)
        row["strategy"] = (str(man.get("strategy") or ""))[:12]

        loaded, loaded_error = _load_json(run / "loaded.json")
        if loaded_error:
            row["loaded_error"] = loaded_error
        loaded = loaded or {}
        decision = loaded.get("decision")
        row["prov_decision"] = decision if isinstance(decision, dict) else None
        row["prov_ok"] = (decision.get("code") if isinstance(decision, dict)
                          and isinstance(decision.get("code"), str) else None)
        row["observed_map"] = (loaded.get("loadedMap")
                               if _nonempty_str(loaded.get("loadedMap")) else None)
        row["session"] = (loaded.get("session")
                          if _nonempty_str(loaded.get("session")) else None)
        row["mission_pid"] = (loaded.get("missionPid")
                              if _is_int(loaded.get("missionPid")) else None)
        row["observed_mission_dll"] = (loaded.get("mapMissionDll")
                                       if _nonempty_str(loaded.get("mapMissionDll"))
                                       else None)
        loaded_map_identity = loaded.get("mapIdentity")
        row["map_sha"] = (loaded_map_identity.get("sha256")
                          if isinstance(loaded_map_identity, dict) else None)
        records = []
        observed = {}
        observed_conflicts = []
        for item in loaded.get("toolhelp") or []:
            if not isinstance(item, dict):
                records.append(item)
                continue
            leaf = item.get("leaf") or item.get("name") or item.get("path")
            records.append({
                "leaf": leaf, "sha256": item.get("sha256"), "source": "toolhelp32",
                "pid": item.get("pid"), "session": item.get("session"),
            })
            leaf_norm = _leaf(leaf)
            sha = item.get("sha256")
            if leaf_norm and _hex64(sha):
                sha_up = sha.upper()
                if leaf_norm in observed and observed[leaf_norm] != sha_up:
                    observed_conflicts.append(leaf_norm)
                observed[leaf_norm] = sha_up
        for item in loaded.get("provenance") or []:
            if not isinstance(item, dict):
                records.append(item)
                continue
            leaf = item.get("leaf") or item.get("name") or item.get("path")
            records.append({
                "leaf": leaf, "sha256": item.get("sha256"),
                "source": item.get("source") or "provenance-pid",
                "pid": item.get("pid"), "session": item.get("session"),
            })
            leaf_norm = _leaf(leaf)
            sha = item.get("sha256")
            if leaf_norm and _hex64(sha):
                sha_up = sha.upper()
                if leaf_norm in observed and observed[leaf_norm] != sha_up:
                    observed_conflicts.append(leaf_norm)
                observed[leaf_norm] = sha_up
        row["evidence_records"] = records if (loaded_error is None and
                                              isinstance(loaded.get("toolhelp"), list)
                                              and isinstance(loaded.get("provenance"), list)
                                              and loaded.get("toolhelp") is not None
                                              and loaded.get("provenance") is not None) else None
        # If loaded.json exists but lacks either list, evidence_records stays
        # None so qualification reports missing/malformed evidence.
        if loaded_error is None:
            if isinstance(loaded.get("toolhelp"), list) and isinstance(loaded.get("provenance"), list):
                row["evidence_records"] = records
            else:
                row["evidence_records"] = None
        row["observed_dependency_hashes"] = observed or None
        row["observed_dependency_conflicts"] = observed_conflicts or None

        # Process attribution: external CPU consumers recorded by the probe.
        row["process_attribution"] = load_process_attribution(run)

        # system.csv: focus and CPU telemetry.
        system = load_system(run)
        for key in ("focus_samples", "system_samples", "system_bad_rows", "focus_pct",
                    "system_cpu_pct", "game_cpu_pct", "external_cpu_pct",
                    "process_cpu_pct_of_core", "peak_ws_mb",
                    "peak_private_mb", "peak_virtual_mb"):
            row[key] = system[key]

        # Capture CSV: frame samples, duration and inclusive frame metrics.
        capture, data = load_capture(run)
        row.update(capture)
        window = [(t, ft) for t, ft in data if t >= CAPTURE_WINDOW_START_US]
        if window:
            row.update(metrics([ft / 1000.0 for _, ft in window]))
        else:
            for key in ("frames", "seconds", "mean_fps", "median_ms", "p95_ms",
                        "p99_ms", "p999_ms", "max_ms", "low1_fps", "low01_fps",
                        "over50ms", "over100ms"):
                row[key] = None
        if system.get("unfocused") and window:
            try:
                capture_file = sorted(run.glob("VRV-performance-*.csv"))[0]
                end_utc = capture_file.stat().st_mtime
                start_utc = end_utc - data[-1][0] / 1e6
                keep = []
                for t, ft in window:
                    at = start_utc + t / 1e6
                    if not any(a <= at <= b for a, b in system["unfocused"]):
                        keep.append(ft / 1000.0)
                focused = metrics(keep)
                row["focused"] = {k: focused.get(k) for k in (
                    "frames", "mean_fps", "median_ms", "p95_ms", "p99_ms",
                    "p999_ms", "low1_fps", "low01_fps", "over50ms")}
                row["unfocused_frames"] = len(window) - len(keep)
            except (OSError, IndexError, ValueError):
                pass

        # Optional GPU telemetry.
        gpu_values = []
        gpu_path = run / "gpu.csv"
        if gpu_path.exists():
            try:
                for line in gpu_path.read_text(errors="ignore").splitlines():
                    try:
                        value = float(line.split(",")[-1])
                        if math.isfinite(value):
                            gpu_values.append(value)
                    except (ValueError, IndexError):
                        pass
            except OSError:
                pass
        row["gpu_pct"] = round(statistics.mean(gpu_values), 1) if gpu_values else None

        # Native engine logs: their presence and catch-up evidence.
        native = sorted(run.glob("Battlezone*.log"))
        if native:
            total_bytes = 0
            catchups = 0
            crash_log = False
            for path in native:
                try:
                    raw = path.read_bytes()
                except OSError:
                    raw = b""
                total_bytes += len(raw)
                text = raw.decode("utf-8", errors="ignore")
                catchups += len(re.findall(r"Updated \d+ turns at once", text))
                # The engine may name its normal active log "Battlezone-Crashed
                # <time>.log" after a previous failed session; the filename alone
                # is explicitly not crash evidence (MPI_PERFORMANCE_20261026.md).
                # Only a clear crash signature in the content counts here.
                if re.search(r"(?i)(unhandled exception|access violation|fatal error|0xc0000005)", text):
                    crash_log = True
            row["native_logs"] = len(native)
            row["native_log_bytes"] = total_bytes
            row["catchups"] = catchups
            row["crash_log"] = crash_log
        else:
            row["native_logs"] = None
            row["native_log_bytes"] = None
            row["catchups"] = None
            row["crash_log"] = False

        # VRV.log: engine Perf windows, TPS and DLL turn cost.
        log_fields, log_text = _parse_vrv_log(run)
        row.update(log_fields)
        if row.get("observed_map") is None and _nonempty_str(row.get("pw_map")):
            row["observed_map"] = row["pw_map"]
        if _nonempty_str(row.get("expected_map")) and _nonempty_str(row.get("pw_map")):
            if row["pw_map"].strip().casefold() != row["expected_map"].strip().casefold():
                row["scenario_map_conflict"] = True
        if "scenario_map_conflict" in row:
            # qualification checks observed vs expected and pw_map conflict.
            pass
        mesh = re.search(r"Mesh build guard: (\d+) group and (\d+) edge builds", log_text)
        row["mesh_builds"] = f"{mesh.group(1)}+{mesh.group(2)}" if mesh else None

        # Perf-window coverage and correspondence with the measured capture.
        # A handful of tiny windows cannot stand in for the gameplay interval.
        findings = list(row.get("pw_window_findings") or [])
        pw_wall = row.get("pw_wall_s")
        pw_fg = row.get("pw_fg_s")
        if _is_num(pw_wall):
            expected_capture = row.get("expected_capture_s")
            if _is_num(expected_capture) and pw_wall > expected_capture + 120.0:
                findings.append(f"PERF_WINDOW_COVERAGE_TOO_LONG({pw_wall}>{expected_capture})")
            capture_duration = row.get("capture_duration_s")
            if _is_num(capture_duration):
                measured = max(0.0, capture_duration - CAPTURE_WINDOW_START_US / 1e6)
                if measured > 0 and pw_wall < PERF_COVERAGE_MIN_FRACTION * measured:
                    findings.append(
                        f"PERF_WINDOW_COVERAGE({pw_wall:.2f}<{PERF_COVERAGE_MIN_FRACTION * measured:.2f})")
            if _is_num(pw_fg) and _is_num(pw_wall):
                allowance = row.get("pw_first_frame_allowance_s")
                if not _is_num(allowance):
                    allowance = 0.25 + 0.05 * (row.get("perf_windows") or 0)
                if pw_fg > pw_wall + allowance:
                    findings.append(f"PERF_WINDOW_FG_GT_WALL_TOTAL({pw_fg}>{pw_wall})")
        pw_presents = row.get("pw_presents_total")
        capture_rows = row.get("capture_rows")
        if _is_int(pw_presents) and _is_int(capture_rows) and capture_rows > 0:
            if pw_presents < PERF_PRESENTS_MIN_FRACTION * capture_rows:
                findings.append(
                    f"PERF_PRESENTS_COVERAGE({pw_presents}<{PERF_PRESENTS_MIN_FRACTION * capture_rows:.0f})")
        pw_fps = row.get("pw_fg_fps")
        mean_fps = row.get("mean_fps")
        if (_is_num(pw_fps) and _is_num(mean_fps) and mean_fps > 0):
            ratio = pw_fps / mean_fps
            if not (PERF_WINDOW_FG_FPS_RATIO_LOW <= ratio <= PERF_WINDOW_FG_FPS_RATIO_HIGH):
                findings.append(f"PERF_WINDOW_FPS_VS_CAPTURE({ratio:.2f})")
        row["pw_window_findings"] = findings

        # Completion / terminal evidence. completed.txt alone is only a marker;
        # normal completion also needs exit=0 (or a documented authorized stop).
        completed = (run / "completed.txt").exists()
        row["completed_marker"] = completed
        exit_state, exit_code, exit_error = _read_exit_receipt(run)
        row["exit_receipt_state"] = exit_state
        row["exit_code"] = exit_code
        if exit_error:
            row["exit_error"] = exit_error
        termination_receipt, termination_error = _load_termination_receipt(run)
        if termination_error:
            row["termination_receipt_error"] = termination_error
        row["authorized_termination"] = False
        if (isinstance(termination_receipt, dict)
                and (exit_code is None or termination_receipt.get("exitCode") == exit_code)):
            row["authorized_termination"] = True
            row["termination_receipt"] = {
                "kind": termination_receipt.get("kind"),
                "exitCode": termination_receipt.get("exitCode"),
                "reason": termination_receipt.get("reason"),
                "timestamp": termination_receipt.get("timestamp") or termination_receipt.get("recordedUtc"),
            }
        disposition, disposition_errors = _load_disposition(run)
        if disposition is not None:
            row["disposition"] = disposition
        if disposition_errors:
            row["disposition_errors"] = disposition_errors

        row["native_timeout"] = (not completed) and (run / "timeout.txt").exists()
        row["status"] = "INCOMPLETE"
        row["failure_class"] = None
        if row.get("crash_log"):
            row["failure_class"] = "CRASH"
            row["termination_kind"] = "CRASH"
        elif completed:
            if exit_state == "valid" and exit_code == 0:
                row["status"] = "COMPLETE"
                row["termination_kind"] = "NORMAL_COMPLETION"
            elif row["authorized_termination"]:
                row["status"] = "COMPLETE"
                row["termination_kind"] = "INTENTIONAL_HARNESS_STOP"
                if exit_state != "valid":
                    row["exit_receipt_state"] = "authorized"
                    row["exit_code"] = row["termination_receipt"].get("exitCode")
                    row.pop("exit_error", None)
            else:
                if exit_state == "missing":
                    row["failure_class"] = "MISSING_EXIT"
                    row["termination_kind"] = "MISSING_EXIT"
                    row["exit_error"] = "missing"
                elif exit_state == "malformed":
                    row["failure_class"] = "MALFORMED_EXIT"
                    row["termination_kind"] = "MALFORMED_EXIT"
                    row["exit_error"] = "malformed"
                elif exit_code is not None and exit_code != 0:
                    row["failure_class"] = "NONZERO_EXIT"
                    row["termination_kind"] = "UNEXPECTED_EXIT"
                    row["exit_contradiction"] = True
                else:
                    row["failure_class"] = "INCOMPLETE"
                    row["termination_kind"] = "INCOMPLETE"
        else:
            if "partial CSV" in log_text:
                row["failure_class"] = "PARTIAL_CAPTURE"
                row["termination_kind"] = "PARTIAL_CAPTURE"
            elif row["native_timeout"]:
                row["failure_class"] = "TIMEOUT"
                row["termination_kind"] = "TIMEOUT"
            elif exit_state == "valid" and exit_code != 0:
                row["failure_class"] = "NONZERO_EXIT"
                row["termination_kind"] = "UNEXPECTED_EXIT"
            elif exit_state == "malformed":
                row["failure_class"] = "MALFORMED_EXIT"
                row["termination_kind"] = "MALFORMED_EXIT"
            elif exit_state == "missing":
                row["failure_class"] = "INCOMPLETE"
                row["termination_kind"] = "MISSING_EXIT"
            else:
                row["failure_class"] = "INCOMPLETE"
                row["termination_kind"] = "INCOMPLETE"

        return _finalize_row(row)
    except Exception as exc:  # malformed evidence must never end the campaign
        row.setdefault("status", "ERROR")
        row["error"] = f"{type(exc).__name__}: {exc}"
        row["qual_reasons"] = ["MALFORMED_EVIDENCE:run"] + qualification(row)
        row["qual"] = "REJECT:" + ";".join(row["qual_reasons"])
        row["accepted_environment"] = False
        row["external_findings"] = []
        row["product_findings"] = ["INCOMPLETE"]
        row["reliability_status"] = "PRODUCT_FAILURE"
        row["evidence_findings"] = ["MALFORMED_EVIDENCE:run"]
        row["evidence_complete"] = False
        row["evidence_resolved"] = False
        return row


# ---------------------------------------------------------------------------
# Paired controlled comparison (Wave III strict identities)
# ---------------------------------------------------------------------------

_T_CRITICAL_95 = {
    1: 12.706, 2: 4.303, 3: 3.182, 4: 2.776, 5: 2.571, 6: 2.447,
    7: 2.365, 8: 2.306, 9: 2.262, 10: 2.228, 11: 2.201, 12: 2.179,
    13: 2.160, 14: 2.145, 15: 2.131, 16: 2.120, 17: 2.110, 18: 2.101,
    19: 2.093, 20: 2.086, 21: 2.080, 22: 2.074, 23: 2.069, 24: 2.064,
    25: 2.060, 26: 2.056, 27: 2.052, 28: 2.048, 29: 2.045, 30: 2.042,
}


def _t_critical(df):
    if df in _T_CRITICAL_95:
        return _T_CRITICAL_95[df]
    if df <= 0:
        return None
    # Cornish-Fisher expansion of the 95 % Student-t quantile for df > 30;
    # accurate to < 0.002 here (1.96 alone underestimates the 1.96-2.04 range).
    z = 1.959963984540054
    d = float(df)
    return (z + (z ** 3 + z) / (4.0 * d)
            + (5.0 * z ** 5 + 16.0 * z ** 3 + 3.0 * z) / (96.0 * d * d)
            + (3.0 * z ** 7 + 19.0 * z ** 5 + 17.0 * z ** 3 - 15.0 * z)
              / (384.0 * d ** 3))


PAIR_METRICS = (
    "mean_fps", "low1_fps", "low01_fps", "median_ms", "p95_ms", "p99_ms",
    "p999_ms", "max_ms", "pw_tps_fg", "pw_tps_wall", "pw_fg_fps",
    "peak_ws_mb", "peak_private_mb", "peak_virtual_mb",
)
LOWER_IS_BETTER = {
    "median_ms", "p95_ms", "p99_ms", "p999_ms", "max_ms",
    "peak_ws_mb", "peak_private_mb", "peak_virtual_mb",
}


def _canonical_arm(hashes):
    if not isinstance(hashes, dict):
        return None
    pairs = []
    for key in sorted(hashes, key=str.lower):
        pairs.append(f"{str(key).lower()}={str(hashes[key]).upper()}")
    return "|".join(pairs)


def _pair_binding_problems(a, b, baseline_role="A", candidate_role="B"):
    problems = []
    fields = (
        "expected_map", "expected_map_sha", "map_sha", "package_sha256",
        "expected_mission_dll", "observed_mission_dll", "configIdentity",
        "scenarioIdentity", "seed", "workload", "measurementToolVersion",
        "campaignId", "blockId", "blockOrdinal", "pairId",
        "baselineManifestSha256", "candidateManifestSha256",
        "measurementToolSha256",
    )
    if a.get("control") is not b.get("control"):
        problems.append("PAIR_BINDING_MISMATCH:control")
    for field in fields:
        av, bv = a.get(field), b.get(field)
        if av is None or bv is None:
            problems.append(f"PAIR_BINDING_MISSING:{field}")
            continue
        if field in ("expected_map", "expected_mission_dll", "observed_mission_dll") and isinstance(av, str) and isinstance(bv, str):
            if av.strip().casefold() != bv.strip().casefold():
                problems.append(f"PAIR_BINDING_MISMATCH:{field}")
        elif field in ("expected_map_sha", "map_sha", "package_sha256",
                       "baselineManifestSha256", "candidateManifestSha256",
                       "configIdentity", "scenarioIdentity",
                       "measurementToolSha256"):
            if not (_hex64(av) and _hex64(bv) and av.upper() == bv.upper()):
                problems.append(f"PAIR_BINDING_MISMATCH:{field}")
        elif av != bv:
            problems.append(f"PAIR_BINDING_MISMATCH:{field}")
    # Exact baseline/candidate manifests and own arm hash binding.
    for field_obj, field_sha, label in (
            ("baselineManifest", "baselineManifestSha256", "baseline"),
            ("candidateManifest", "candidateManifestSha256", "candidate")):
        obj_a, obj_b = a.get(field_obj), b.get(field_obj)
        if obj_a is None or obj_b is None:
            problems.append(f"PAIR_BINDING_MISSING:{field_obj}")
            continue
        if obj_a != obj_b:
            problems.append(f"PAIR_BINDING_MISMATCH:{field_obj}")
        for row in (a, b):
            obj = row.get(field_obj)
            sha = row.get(field_sha)
            if isinstance(obj, dict) and _hex64(sha):
                computed = manifest_identity_sha256(obj)
                if computed != sha.upper():
                    problems.append(f"PAIR_BINDING_MISMATCH:{field_sha}_HASH")
            arm = _norm_arm_hashes(obj.get("arm")) if isinstance(obj, dict) else None
            role = "A" if label == "baseline" else "B"
            if row.get("armRole") == role:
                own = _norm_arm_hashes(row.get("dependency_hashes"))
                if arm is None or own != arm:
                    problems.append(f"PAIR_BINDING_MISMATCH:{label}_arm_hashes")
                manifest_label = obj.get("label") if isinstance(obj, dict) else None
                if not isinstance(manifest_label, str) or row.get("label") != manifest_label:
                    problems.append(f"PAIR_BINDING_MISMATCH:{label}_label")
    if _canonical_arm(a.get("dependency_hashes")) != _canonical_arm(b.get("dependency_hashes")):
        pass  # the two arms differ by design; each is bound to its manifest above.
    # A/A control: labels differ, arm role still A/B; manifests may be equal.
    return problems


def _sign_test_p(nonzero, better, higher_is_better):
    # two-sided exact binomial sign test against 50/50, ties excluded
    if nonzero <= 0:
        return 1.0
    k = min(better, nonzero - better)
    tail = sum(math.comb(nonzero, j) for j in range(0, k + 1)) / (2 ** nonzero)
    return min(1.0, 2.0 * tail)


def _metric_summary(values, abs_values, higher_is_better, min_pairs):
    n = len(values)
    out = {
        "pairs": n,
        "relative_mean_pct": round(statistics.mean(values), 3) if n else None,
        "relative_median_pct": round(statistics.median(values), 3) if n else None,
        "absolute_mean": round(statistics.mean(abs_values), 4) if n else None,
        "absolute_median": round(statistics.median(abs_values), 4) if n else None,
    }
    if n >= 2:
        sd = statistics.stdev(values)
        mean = statistics.mean(values)
        critical = _t_critical(n - 1)
        half = critical * sd / math.sqrt(n) if critical is not None else None
        out["stdev_pct"] = round(sd, 3)
        out["ci95_half_width_pct"] = round(half, 3) if half is not None else None
        if half is not None:
            out["ci95_low_pct"] = round(mean - half, 3)
            out["ci95_high_pct"] = round(mean + half, 3)
        if higher_is_better:
            better = sum(1 for v in values if v > 0)
        else:
            better = sum(1 for v in values if v < 0)
        nonzero = sum(1 for v in values if v != 0)
        out["nonzero_pairs"] = nonzero
        out["better_pairs"] = better
        out["sign_test_p"] = round(_sign_test_p(nonzero, better, higher_is_better), 4)
    else:
        out["stdev_pct"] = None
        out["ci95_half_width_pct"] = None
        out["ci95_low_pct"] = None
        out["ci95_high_pct"] = None
        out["better_pairs"] = None
        out["sign_test_p"] = None
    if n < min_pairs:
        out["status"] = "INSUFFICIENT_PAIRS"
    else:
        low = out.get("ci95_low_pct")
        high = out.get("ci95_high_pct")
        if low is None or high is None:
            out["status"] = "INSUFFICIENT_PAIRS"
        elif high < 0:
            out["status"] = "BETTER" if not higher_is_better else "WORSE"
        elif low > 0:
            out["status"] = "BETTER" if higher_is_better else "WORSE"
        else:
            out["status"] = "NO_SIGNIFICANT_EFFECT"
    return out


def _metric_acceptance(report, higher_is_better, tolerance):
    """ACCEPTABLE / REGRESSION / INCONCLUSIVE / UNVERIFIED.

    Acceptance requires the entire 95 % CI to sit on the non-regression side
    of the pre-declared material-regression line. A wide CI that crosses the
    line is INCONCLUSIVE, never "equivalent" because p > 0.05.
    """
    if report.get("status") in ("INSUFFICIENT_PAIRS", None):
        return "UNVERIFIED"
    low = report.get("ci95_low_pct")
    high = report.get("ci95_high_pct")
    if low is None or high is None:
        return "UNVERIFIED"
    if higher_is_better:
        if high < -tolerance:
            return "REGRESSION"
        if low >= -tolerance:
            return "ACCEPTABLE"
        return "INCONCLUSIVE"
    if low > tolerance:
        return "REGRESSION"
    if high <= tolerance:
        return "ACCEPTABLE"
    return "INCONCLUSIVE"


def build_controlled_report(rows, min_pairs=MIN_QUALIFIED_PAIRS):
    pairs = []
    unformed = []
    unidentified = []
    groups = defaultdict(list)
    run_id_counts = Counter(
        r.get("runId") for r in rows if _nonempty_str(r.get("runId")))
    duplicate_run_ids = sorted(
        run_id for run_id, count in run_id_counts.items() if count > 1)
    duplicate_run_set = set(duplicate_run_ids)
    for row in rows:
        campaign = row.get("campaignId")
        block = row.get("blockId")
        pair = row.get("pairId")
        if not (_nonempty_str(campaign) and _nonempty_str(block) and _nonempty_str(pair)):
            unidentified.append({
                "run": row.get("run"), "status": row.get("status"),
                "reason": "PAIR_IDENTITY_MISSING",
            })
            continue
        groups[(campaign, block, pair)].append(row)

    for (campaign, block, pair_id), group in sorted(groups.items(), key=lambda item: str(item[0])):
        map_values = {r.get("expected_map") for r in group if _nonempty_str(r.get("expected_map"))}
        scenario = next(iter(map_values)) if len(map_values) == 1 else None
        record = {
            "campaign_id": campaign, "block_id": block, "pair_id": pair_id,
            "map": scenario, "scenario_identity": next(
                (r.get("scenarioIdentity") for r in group
                 if _nonempty_str(r.get("scenarioIdentity"))), None),
            "block_ordinal": next(
                (r.get("blockOrdinal") for r in group
                 if _is_int(r.get("blockOrdinal"))), None),
            "run_ids": [r.get("runId") or r.get("run") for r in group],
            "control": next(
                (r.get("control") for r in group
                 if isinstance(r.get("control"), bool)), None),
            "reasons": [],
            "qualified": False,
        }
        if len(group) != 2:
            record["reasons"].append(f"PAIR_INCOMPLETE(runs={len(group)})")
            unformed.append(record)
            continue
        if any(r.get("runId") in duplicate_run_set for r in group) or not all(
                _nonempty_str(r.get("runId")) for r in group):
            record["reasons"].append("PAIR_DUPLICATE_RUN_ID")
            pairs.append(record)
            continue
        if len({r.get("runId") for r in group}) != 2:
            record["reasons"].append("PAIR_DUPLICATE_RUN_ID")
            pairs.append(record)
            continue
        positions = [r.get("pairPosition") for r in group]
        if sorted(p for p in positions if _is_int(p)) != [1, 2] or not all(_is_int(p) for p in positions):
            record["reasons"].append("PAIR_POSITION_INVALID")
            pairs.append(record)
            continue
        ordered = sorted(group, key=lambda r: r["pairPosition"])
        roles = [r.get("armRole") for r in ordered]
        if sorted(roles) != ["A", "B"]:
            record["reasons"].append("PAIR_ARM_ROLE_INVALID")
            pairs.append(record)
            continue
        a_row = next(r for r in ordered if r.get("armRole") == "A")
        b_row = next(r for r in ordered if r.get("armRole") == "B")
        record["baseline_label"] = a_row.get("label")
        record["candidate_label"] = b_row.get("label")
        record["labels_by_position"] = [r.get("label") for r in ordered]
        # Environmental validity: both runs must qualify. Product outcomes do
        # not reject a pair here - they are reported in the inclusive report.
        env_problems = []
        for row in ordered:
            if not row.get("accepted_environment"):
                reasons = row.get("qual_reasons") or [row.get("qual") or "REJECT"]
                env_problems.append(
                    f"ENV:{row.get('label') or row.get('armRole')}:" + ";".join(str(x) for x in reasons))
        if env_problems:
            record["reasons"].extend(env_problems)
            pairs.append(record)
            continue
        binding = _pair_binding_problems(a_row, b_row)
        if binding:
            record["reasons"].extend(binding)
            pairs.append(record)
            continue
        record["protocol_identity"] = (
            f"{a_row.get('measurementToolVersion')}+{str(a_row.get('measurementToolSha256') or '').upper()}")
        # Pair is qualified: compute B vs A deltas for every measurable metric.
        deltas = {}
        for metric in PAIR_METRICS:
            av = a_row.get(metric)
            bv = b_row.get(metric)
            if _is_num(av) and _is_num(bv) and av > 0:
                delta = bv - av
                deltas[metric] = {
                    "baseline": av, "candidate": bv,
                    "absolute": round(delta, 4),
                    "relative_pct": round(100.0 * (bv / av - 1.0), 3),
                }
        record["metrics"] = deltas
        record["qualified"] = True
        pairs.append(record)

    # Aggregate qualified pairs only inside one campaign, one scenario identity,
    # one exact baseline/candidate manifest pair and one measurement protocol.
    # Independent campaigns or candidates are never pooled implicitly, and A/A
    # control campaigns stay separate from experimental campaigns.
    by_scenario = defaultdict(list)
    for pair_record in pairs:
        if not pair_record.get("qualified"):
            continue
        group_rows = groups[(pair_record["campaign_id"], pair_record["block_id"],
                             pair_record["pair_id"])]
        a_row = next(r for r in group_rows if r.get("armRole") == "A")
        b_row = next(r for r in group_rows if r.get("armRole") == "B")
        key = (
            pair_record["campaign_id"],
            pair_record.get("map") or "?",
            pair_record.get("scenario_identity") or "",
            str(a_row.get("baselineManifestSha256") or "").upper(),
            str(a_row.get("candidateManifestSha256") or "").upper(),
            str(a_row.get("measurementToolVersion") or ""),
            str(a_row.get("measurementToolSha256") or "").upper(),
            bool(a_row.get("control")),
        )
        by_scenario[key].append(pair_record)
    scenarios = []
    for key, pair_records in sorted(by_scenario.items(), key=lambda item: str(item[0])):
        (campaign_id, map_name, scenario_identity, baseline_sha, candidate_sha,
         tool_version, tool_sha, control) = key
        metric_reports = {}
        for metric in PAIR_METRICS:
            rel = []
            absolute = []
            for pair_record in pair_records:
                delta = (pair_record.get("metrics") or {}).get(metric)
                if delta:
                    rel.append(delta["relative_pct"])
                    absolute.append(delta["absolute"])
            if not rel:
                continue
            report = _metric_summary(
                [float(v) for v in rel], [float(v) for v in absolute],
                metric not in LOWER_IS_BETTER, min_pairs)
            tolerance = REGRESSION_TOLERANCES_PCT.get(metric)
            if tolerance is not None:
                report["regression_tolerance_pct"] = tolerance
                report["acceptance"] = _metric_acceptance(
                    report, metric not in LOWER_IS_BETTER, tolerance)
            metric_reports[metric] = report
        scenarios.append({
            "campaign_id": campaign_id,
            "map": map_name,
            "scenario_identity": scenario_identity,
            "baseline_manifest_sha256": baseline_sha,
            "candidate_manifest_sha256": candidate_sha,
            "measurement_tool_version": tool_version,
            "measurement_tool_sha256": tool_sha,
            "control": control,
            "qualified_pairs": len(pair_records),
            "min_qualified_pairs": min_pairs,
            "sufficient": len(pair_records) >= min_pairs,
            "metrics": metric_reports,
        })
    return {
        "pairs": pairs,
        "unformed": unformed,
        "unidentified": unidentified,
        "duplicate_run_ids": duplicate_run_ids,
        "scenarios": scenarios,
        "min_qualified_pairs": min_pairs,
        "regression_tolerances_pct": dict(REGRESSION_TOLERANCES_PCT),
    }


def _infer_candidate_label(rows):
    labels = []
    for row in rows:
        label = row.get("label")
        if _nonempty_str(label) and label not in labels:
            labels.append(label)
    for label in labels:
        if "CAND" in label.upper():
            return label
    for label in labels:
        if any(r.get("label") == label and r.get("armRole") == "B" for r in rows):
            return label
    return labels[-1] if labels else None


def build_reliability_report(rows, controlled, min_pairs=MIN_QUALIFIED_PAIRS):
    by_label = {}
    receipts = []
    unresolved_evidence_receipts = []
    dispositions = []
    for row in rows:
        label = row.get("label") if _nonempty_str(row.get("label")) else (
            row.get("armRole") or "?")
        entry = by_label.setdefault(label, {
            "attempted": 0, "complete": 0, "environment_valid": 0,
            "external_contaminated": 0, "product_failure_runs": 0,
            "confirmed_product_failures": 0, "unresolved_product_findings": 0,
            "incomplete_runs": 0, "crash_runs": 0, "timeout_runs": 0,
            "catchup_runs": 0, "long_stall_runs": 0, "tps_degradation_runs": 0,
            "total_catchups": 0, "findings": {},
            "evidence_complete_runs": 0, "evidence_defect_runs": 0,
            "evidence_disposed_runs": 0, "unresolved_evidence_runs": 0,
            "evidence_findings": {},
        })
        entry["attempted"] += 1
        if row.get("status") == "COMPLETE":
            entry["complete"] += 1
        if row.get("accepted_environment"):
            entry["environment_valid"] += 1
        external = row.get("external_findings") or []
        if external:
            entry["external_contaminated"] += 1
        findings = row.get("product_findings") or []
        if findings:
            entry["product_failure_runs"] += 1
            if row.get("accepted_environment"):
                entry["confirmed_product_failures"] += 1
            else:
                entry["unresolved_product_findings"] += 1
        if row.get("status") != "COMPLETE":
            entry["incomplete_runs"] += 1
        failure = row.get("failure_class")
        if failure == "CRASH" or row.get("crash_log"):
            entry["crash_runs"] += 1
        if failure == "TIMEOUT" or row.get("native_timeout"):
            entry["timeout_runs"] += 1
        if _is_int(row.get("catchups")) and row["catchups"] > 0:
            entry["catchup_runs"] += 1
            entry["total_catchups"] += row["catchups"]
        if any(str(f).startswith("LONG_STALL") for f in findings):
            entry["long_stall_runs"] += 1
        if any(str(f).startswith("SIM_DEGRADATION") for f in findings):
            entry["tps_degradation_runs"] += 1
        for finding in findings:
            key = str(finding).split("(", 1)[0]
            entry["findings"][key] = entry["findings"].get(key, 0) + 1
        evidence = row.get("evidence_findings")
        if evidence is None:
            evidence = evidence_findings(row)
        evidence_complete = row.get("evidence_complete")
        if evidence_complete is None:
            evidence_complete = not evidence
        if evidence_complete:
            entry["evidence_complete_runs"] += 1
        else:
            entry["evidence_defect_runs"] += 1
            disposition = row.get("disposition")
            if (isinstance(disposition, dict)
                    and disposition.get("disposition") in ALLOWED_DISPOSITIONS
                    and _nonempty_str(disposition.get("reason"))):
                entry["evidence_disposed_runs"] += 1
                dispositions.append({
                    "run": row.get("run"),
                    "label": row.get("label"),
                    "disposition": disposition.get("disposition"),
                    "reason": disposition.get("reason"),
                    "evidence_findings": evidence,
                })
            else:
                entry["unresolved_evidence_runs"] += 1
                unresolved_evidence_receipts.append({
                    "run": row.get("run"),
                    "label": row.get("label"),
                    "status": row.get("status"),
                    "evidence_findings": evidence,
                    "qual": row.get("qual"),
                })
            for finding in evidence:
                key = str(finding).split("(", 1)[0]
                entry["evidence_findings"][key] = entry["evidence_findings"].get(key, 0) + 1
        receipts.append({
            "run": row.get("run"),
            "runId": row.get("runId"),
            "label": row.get("label"),
            "armRole": row.get("armRole"),
            "map": row.get("expected_map") or row.get("map"),
            "status": row.get("status"),
            "qual": row.get("qual"),
            "qual_reasons": row.get("qual_reasons") or [],
            "external_findings": external,
            "product_findings": findings,
            "evidence_findings": evidence,
            "evidence_complete": bool(evidence_complete),
            "evidence_resolved": bool(row.get("evidence_resolved")),
            "disposition": row.get("disposition"),
            "failure_class": row.get("failure_class"),
            "termination_kind": row.get("termination_kind"),
            "exit_code": row.get("exit_code"),
            "exit_receipt_state": row.get("exit_receipt_state"),
            "catchups": row.get("catchups"),
            "max_ms": row.get("max_ms"),
            "pw_tps_fg": row.get("pw_tps_fg"),
            "pw_tps_wall": row.get("pw_tps_wall"),
            "system_cpu_pct": row.get("system_cpu_pct"),
            "game_cpu_pct": row.get("game_cpu_pct"),
            "external_cpu_pct": row.get("external_cpu_pct"),
            "process_attribution": row.get("process_attribution") or [],
        })

    candidate_label = _infer_candidate_label(rows)
    reliability_reasons = []
    candidate = by_label.get(candidate_label) if candidate_label else None
    if candidate is None:
        reliability_reasons.append("CANDIDATE_LABEL_UNKNOWN")
    else:
        if candidate["product_failure_runs"] > 0:
            reliability_reasons.append(
                f"CANDIDATE_PRODUCT_FAILURES({candidate['product_failure_runs']})")
        if candidate["unresolved_product_findings"] > 0:
            reliability_reasons.append(
                f"CANDIDATE_UNRESOLVED_FINDINGS({candidate['unresolved_product_findings']})")
        if candidate["confirmed_product_failures"] > 0:
            reliability_reasons.append(
                f"CANDIDATE_CONFIRMED_FAILURES({candidate['confirmed_product_failures']})")
    reliability_acceptable = not reliability_reasons

    # Evidence completeness is independent of product reliability: an attempt
    # with missing/malformed product evidence and no explicit disposition stays
    # unresolved and blocks combined acceptance.
    evidence_reasons = []
    if not rows:
        evidence_reasons.append("NO_RUNS")
    for label, entry in by_label.items():
        if entry["unresolved_evidence_runs"] > 0:
            evidence_reasons.append(
                f"UNRESOLVED_EVIDENCE({label}:{entry['unresolved_evidence_runs']})")
    if any(isinstance(r.get("disposition_errors"), list) and r.get("disposition_errors")
           for r in rows):
        evidence_reasons.append("MALFORMED_DISPOSITION")
    if (controlled or {}).get("duplicate_run_ids"):
        evidence_reasons.append(
            "DUPLICATE_RUN_IDS(" + ",".join((controlled or {}).get("duplicate_run_ids")) + ")")
    evidence_complete = not evidence_reasons

    # Legacy two-report split: candidate_acceptable covers evidence + product
    # reliability + sufficient controlled pairs only; performance acceptance is
    # a separate status in build_release_report().
    reasons = list(reliability_reasons)
    if candidate is not None and candidate["unresolved_evidence_runs"] > 0:
        reasons.append(
            f"CANDIDATE_UNRESOLVED_EVIDENCE({candidate['unresolved_evidence_runs']})")
    if (controlled or {}).get("duplicate_run_ids"):
        reasons.append("DUPLICATE_RUN_IDS")
    if not evidence_complete:
        reasons.append("EVIDENCE_INCOMPLETE")
        reasons.extend(evidence_reasons)
    scenarios = (controlled or {}).get("scenarios") or []
    if not scenarios:
        reasons.append("NO_CONTROLLED_SCENARIOS")
    for scenario in scenarios:
        if scenario.get("qualified_pairs", 0) < min_pairs:
            reasons.append(
                f"INSUFFICIENT_CONTROLLED_PAIRS({scenario.get('campaign_id')}:"
                f"{scenario.get('map')}:{scenario.get('qualified_pairs')}<{min_pairs})")
    candidate_acceptable = not reasons
    return {
        "candidate_label": candidate_label,
        "candidate_acceptable": candidate_acceptable,
        "candidate_acceptance_scope": "evidence_and_reliability_only",
        "candidate_reasons": reasons,
        "evidence_complete": evidence_complete,
        "evidence_status": "COMPLETE" if evidence_complete else "INCOMPLETE",
        "evidence_reasons": evidence_reasons,
        "unresolved_evidence": unresolved_evidence_receipts,
        "dispositions": dispositions,
        "reliability_acceptable": reliability_acceptable,
        "reliability_reasons": reliability_reasons,
        "min_qualified_pairs": min_pairs,
        "by_label": by_label,
        "runs": receipts,
    }


def build_release_report(rows, controlled, reliability, reconciliation=None,
                         min_pairs=MIN_QUALIFIED_PAIRS):
    """Independent evidence / reliability / performance / gameplay / release."""
    evidence_reasons = list(reliability.get("evidence_reasons") or [])
    if not reliability.get("evidence_complete"):
        evidence_reasons = evidence_reasons or ["EVIDENCE_INCOMPLETE"]
    if reconciliation:
        if not reconciliation.get("plan_valid", False):
            evidence_reasons.append("CAMPAIGN_PLAN_INVALID")
        for err in reconciliation.get("errors") or []:
            evidence_reasons.append(f"CAMPAIGN_{err}")
        if reconciliation.get("duplicate_run_ids"):
            evidence_reasons.append(
                "CAMPAIGN_DUPLICATE_RUN_IDS("
                + ",".join(str(x) for x in reconciliation["duplicate_run_ids"]) + ")")
        if reconciliation.get("foreign_runs"):
            evidence_reasons.append("CAMPAIGN_FOREIGN_RUNS")
        if reconciliation.get("unidentified_runs"):
            evidence_reasons.append("CAMPAIGN_UNIDENTIFIED_RUNS")
        states = reconciliation.get("states") or {}
        if states.get("missing", 0) > 0:
            evidence_reasons.append(f"CAMPAIGN_MISSING_RUNS({states['missing']})")
        if states.get("started", 0) > 0:
            evidence_reasons.append(f"CAMPAIGN_STARTED_UNFINISHED({states['started']})")
        if states.get("unaccounted_receipts", 0) > 0:
            evidence_reasons.append("CAMPAIGN_UNACCOUNTED_ATTEMPTS")
    evidence_complete = not evidence_reasons

    reliability_acceptable = bool(reliability.get("reliability_acceptable"))
    reliability_reasons = list(reliability.get("reliability_reasons") or [])

    performance_reasons = []
    scenarios = (controlled or {}).get("scenarios") or []
    experimental = [s for s in scenarios if not s.get("control")]
    control_scenarios = [s for s in scenarios if s.get("control")]
    performance_status = "ACCEPTABLE"
    if not experimental:
        performance_status = "UNVERIFIED"
        performance_reasons.append(
            "CONTROL_ONLY_CAMPAIGN" if control_scenarios else "NO_EXPERIMENTAL_SCENARIO")
    for scenario in experimental:
        tag = f"{scenario.get('campaign_id')}:{scenario.get('map')}"
        if scenario.get("qualified_pairs", 0) < min_pairs:
            performance_reasons.append(
                f"INSUFFICIENT_PAIRS({tag}:{scenario.get('qualified_pairs')}<{min_pairs})")
            if performance_status == "ACCEPTABLE":
                performance_status = "UNVERIFIED"
        metrics = scenario.get("metrics") or {}
        for metric in REQUIRED_PERFORMANCE_METRICS:
            report = metrics.get(metric)
            if not report:
                performance_reasons.append(f"METRIC_MISSING({tag}:{metric})")
                if performance_status == "ACCEPTABLE":
                    performance_status = "UNVERIFIED"
                continue
            verdict = report.get("acceptance")
            if verdict == "REGRESSION":
                performance_reasons.append(
                    f"REGRESSION({tag}:{metric}:mean={report.get('relative_mean_pct')}%"
                    f",CI=[{report.get('ci95_low_pct')},{report.get('ci95_high_pct')}],"
                    f"tol={report.get('regression_tolerance_pct')}%)")
                performance_status = "REGRESSION"
            elif verdict == "INCONCLUSIVE":
                performance_reasons.append(
                    f"INCONCLUSIVE({tag}:{metric}:CI=[{report.get('ci95_low_pct')},"
                    f"{report.get('ci95_high_pct')}])")
                if performance_status in ("ACCEPTABLE", "UNVERIFIED"):
                    performance_status = "INCONCLUSIVE"
            elif verdict != "ACCEPTABLE":
                performance_reasons.append(f"UNVERIFIED({tag}:{metric})")
                if performance_status == "ACCEPTABLE":
                    performance_status = "UNVERIFIED"
    performance_acceptable = performance_status == "ACCEPTABLE" and not performance_reasons

    gameplay_parity = "UNVERIFIED"
    gameplay_reasons = ["GAMEPLAY_PARITY_NOT_ESTABLISHED"]

    release_reasons = []
    if not evidence_complete:
        release_reasons.append("EVIDENCE_INCOMPLETE")
        release_reasons.extend(evidence_reasons)
    if not reliability_acceptable:
        release_reasons.append("RELIABILITY_NOT_ACCEPTABLE")
        release_reasons.extend(reliability_reasons)
    if not performance_acceptable:
        release_reasons.append("PERFORMANCE_NOT_ACCEPTED")
        release_reasons.extend(performance_reasons)
    if gameplay_parity != "VERIFIED":
        release_reasons.append("GAMEPLAY_PARITY_UNVERIFIED")
    release_reasons = list(dict.fromkeys(release_reasons))
    return {
        "evidence_complete": evidence_complete,
        "evidence_status": "COMPLETE" if evidence_complete else "INCOMPLETE",
        "evidence_reasons": list(dict.fromkeys(evidence_reasons)),
        "reliability_acceptable": reliability_acceptable,
        "reliability_status": "ACCEPTABLE" if reliability_acceptable else "RELIABILITY_FAILURE",
        "reliability_reasons": list(dict.fromkeys(reliability_reasons)),
        "performance_acceptable": performance_acceptable,
        "performance_status": performance_status,
        "performance_reasons": list(dict.fromkeys(performance_reasons)),
        "gameplay_parity": gameplay_parity,
        "gameplay_parity_reasons": gameplay_reasons,
        "release_acceptable": not release_reasons,
        "release_status": "ACCEPTABLE" if not release_reasons else "NOT_RELEASED",
        "release_reasons": release_reasons,
        "regression_tolerances_pct": dict(REGRESSION_TOLERANCES_PCT),
        "product_failure_tolerance": PRODUCT_FAILURE_TOLERANCE,
        "min_qualified_pairs": min_pairs,
    }


def _file_sha256(path):
    h = hashlib.sha256()
    try:
        with open(path, "rb") as stream:
            for chunk in iter(lambda: stream.read(1024 * 1024), b""):
                h.update(chunk)
    except OSError:
        return None
    return h.hexdigest().upper()


def _norm_manifest(obj):
    if not isinstance(obj, dict):
        return None
    arm = _norm_arm_hashes(obj.get("arm"))
    if arm is None:
        return None
    return {
        "label": str(obj.get("label", "")),
        "buildManifestSha256": str(obj.get("buildManifestSha256", "")).upper(),
        "arm": arm,
    }


def _load_campaign_plan(root):
    root = Path(root)
    files = sorted(f for f in root.glob("campaign-*.json")
                   if f.name != "campaign-reconciliation.json")
    if not files:
        return None
    errors = []
    if len(files) > 1:
        errors.append("MULTIPLE_CAMPAIGN_MANIFESTS")
    plan = {"plan_file": files[0].name if files else None,
            "plan_sha256": _file_sha256(files[0]) if files else None,
            "valid": False, "errors": errors, "planned_runs": {},
            "planned_entries": [], "blocks": None}
    if len(files) != 1:
        return plan
    try:
        obj = json.loads(files[0].read_text(encoding="utf-8-sig"))
    except Exception:
        plan["errors"].append("CAMPAIGN_MANIFEST_MALFORMED")
        return plan
    if not isinstance(obj, dict):
        plan["errors"].append("CAMPAIGN_MANIFEST_MALFORMED")
        return plan
    campaign_id = obj.get("campaignId")
    if not _nonempty_str(campaign_id):
        errors.append("CAMPAIGN_ID_MISSING")
    planned = obj.get("plannedRuns")
    if not isinstance(planned, list) or not planned:
        errors.append("CAMPAIGN_PLANNED_RUNS_MISSING")
        planned = []
    entries = []
    seen = set()
    for index, entry in enumerate(planned):
        if not isinstance(entry, dict):
            errors.append(f"PLANNED_RUN_MALFORMED:{index}")
            continue
        missing = [k for k in (
            "campaignId", "blockId", "blockOrdinal", "pairId", "pairPosition",
            "armRole", "label", "map", "runId") if entry.get(k) is None]
        if missing:
            errors.append(f"PLANNED_RUN_FIELDS_MISSING:{index}:" + ",".join(missing))
            continue
        run_id = entry.get("runId")
        if not _nonempty_str(run_id):
            errors.append(f"PLANNED_RUN_ID_MISSING:{index}")
            continue
        if run_id in seen:
            errors.append(f"PLANNED_RUN_DUPLICATE:{run_id}")
            continue
        seen.add(run_id)
        if entry.get("campaignId") != campaign_id:
            errors.append(f"PLANNED_RUN_CAMPAIGN_MISMATCH:{run_id}")
        if entry.get("armRole") not in ("A", "B"):
            errors.append(f"PLANNED_RUN_ROLE_INVALID:{run_id}")
        if not _is_int(entry.get("pairPosition")) or entry.get("pairPosition") not in (1, 2):
            errors.append(f"PLANNED_RUN_POSITION_INVALID:{run_id}")
        if not _is_int(entry.get("blockOrdinal")) or entry.get("blockOrdinal") < 1:
            errors.append(f"PLANNED_RUN_BLOCK_INVALID:{run_id}")
        entries.append(entry)
        plan["planned_runs"][run_id] = entry
    arm_a = _norm_manifest(obj.get("armA"))
    arm_b = _norm_manifest(obj.get("armB"))
    if arm_a is None or arm_b is None:
        errors.append("CAMPAIGN_ARM_MANIFEST_MISSING")
    else:
        if (not _hex64(obj.get("armAManifestSha256"))
                or manifest_identity_sha256(obj.get("armA")) != str(
                    obj.get("armAManifestSha256")).upper()):
            errors.append("ARM_A_MANIFEST_HASH_MISMATCH")
        if (not _hex64(obj.get("armBManifestSha256"))
                or manifest_identity_sha256(obj.get("armB")) != str(
                    obj.get("armBManifestSha256")).upper()):
            errors.append("ARM_B_MANIFEST_HASH_MISMATCH")
    if not isinstance(obj.get("control"), bool):
        errors.append("CAMPAIGN_CONTROL_FLAG_MISSING")
    probe_sha = obj.get("probeSha256")
    if not _hex64(probe_sha):
        errors.append("CAMPAIGN_PROBE_SHA_MISSING")
    translator = _file_sha256(Path(__file__).resolve())
    if _hex64(obj.get("summarizerSha256")):
        if translator != str(obj.get("summarizerSha256")).upper():
            errors.append("SUMMARIZER_SHA_MISMATCH")
    else:
        errors.append("CAMPAIGN_SUMMARIZER_SHA_MISSING")
    blocks = obj.get("blocks")
    if not _is_int(blocks) or blocks < 1:
        errors.append("CAMPAIGN_BLOCKS_INVALID")
    plan.update({
        "campaignId": campaign_id,
        "armA": obj.get("armA"),
        "armB": obj.get("armB"),
        "armA_norm": arm_a,
        "armB_norm": arm_b,
        "armAManifestSha256": str(obj.get("armAManifestSha256") or "").upper(),
        "armBManifestSha256": str(obj.get("armBManifestSha256") or "").upper(),
        "probeSha256": str(probe_sha or "").upper(),
        "summarizerSha256": str(obj.get("summarizerSha256") or "").upper(),
        "control": obj.get("control") if isinstance(obj.get("control"), bool) else None,
        "adaptive": bool(obj.get("adaptive", False)),
        "blocks": blocks,
        "planned_entries": entries,
        "maps": obj.get("maps") if isinstance(obj.get("maps"), list) else [],
        "errors": errors,
        "valid": not errors,
    })
    return plan


def _load_attempt_info(root, plan):
    """Collect per-run attempt start/result receipts from root/attempts."""
    root = Path(root)
    info = {"receipts": {}, "errors": [], "unaccounted": []}
    attempts_dir = root / "attempts"
    if not attempts_dir.is_dir():
        return info
    pattern = re.compile(r"^(?P<run_id>.+)\.attempt-(?P<n>\d+)\.(?P<kind>start|result)\.json$")
    for path in sorted(attempts_dir.iterdir()):
        if not path.is_file():
            continue
        match = pattern.match(path.name)
        if not match:
            info["unaccounted"].append(path.name)
            continue
        run_id = match.group("run_id")
        number = int(match.group("n"))
        kind = match.group("kind")
        obj, error = _load_json(path)
        if error:
            info["errors"].append(f"ATTEMPT_RECEIPT_MALFORMED:{path.name}")
            continue
        entry = info["receipts"].setdefault(run_id, {}).setdefault(
            number, {"start": None, "result": None, "errors": []})
        entry[kind] = obj
        if obj.get("runId") != run_id:
            entry["errors"].append("RUN_ID_MISMATCH")
        planned_entries = plan.get("planned_runs") if plan else None
        if planned_entries is None or run_id not in planned_entries:
            entry["errors"].append("RUN_NOT_IN_PLAN")
            continue
        plan_entry = planned_entries[run_id]
        if obj.get("campaignId") != plan.get("campaignId"):
            entry["errors"].append("CAMPAIGN_MISMATCH")
        if str(obj.get("planSha256") or "").upper() != str(plan.get("plan_sha256") or "").upper():
            entry["errors"].append("PLAN_SHA_MISMATCH")
        for field in ("blockId", "pairId", "pairPosition", "armRole", "label", "map"):
            if field in obj and obj.get(field) != plan_entry.get(field):
                entry["errors"].append(f"ENTRY_MISMATCH:{field}")
        if kind == "start":
            if not _nonempty_str(obj.get("startedUtc")):
                entry["errors"].append("START_TIMESTAMP_MISSING")
        else:
            if not _is_int(obj.get("probeExit")):
                entry["errors"].append("PROBE_EXIT_MISSING")
            if not _nonempty_str(obj.get("finishedUtc")):
                entry["errors"].append("FINISH_TIMESTAMP_MISSING")
            if obj.get("probeExit") not in (None, 0):
                entry["errors"].append(f"PROBE_EXIT_NONZERO({obj.get('probeExit')})")
            if obj.get("outcome") not in (None, "OK"):
                entry["errors"].append(f"PROBE_OUTCOME({obj.get('outcome')})")
    return info


def _load_adaptive_termination(root, plan):
    path = Path(root) / "adaptive-termination.json"
    if not path.exists():
        return None, []
    obj, error = _load_json(path)
    if error:
        return None, ["ADAPTIVE_TERMINATION_MALFORMED"]
    errors = []
    if not _nonempty_str(obj.get("timestamp")):
        errors.append("ADAPTIVE_TERMINATION_TIMESTAMP_MISSING")
    if not _nonempty_str(obj.get("reason")):
        errors.append("ADAPTIVE_TERMINATION_REASON_MISSING")
    if obj.get("campaignId") != plan.get("campaignId"):
        errors.append("ADAPTIVE_TERMINATION_CAMPAIGN_MISMATCH")
    if (obj.get("planSha256") is not None
            and str(obj.get("planSha256")).upper() != str(plan.get("plan_sha256") or "").upper()):
        errors.append("ADAPTIVE_TERMINATION_PLAN_MISMATCH")
    completed_blocks = obj.get("completedBlocks")
    if not _is_int(completed_blocks) or completed_blocks < 0:
        errors.append("ADAPTIVE_TERMINATION_BLOCKS_INVALID")
    if not isinstance(obj.get("settled"), bool):
        errors.append("ADAPTIVE_TERMINATION_SETTLED_MISSING")
    if errors:
        return None, errors
    return obj, []


def _plan_identity_errors(row, entry, plan):
    errors = []
    for field, row_field in (
            ("campaignId", "campaignId"), ("blockId", "blockId"),
            ("blockOrdinal", "blockOrdinal"), ("runId", "runId"),
            ("pairId", "pairId"), ("pairPosition", "pairPosition"),
            ("armRole", "armRole"), ("label", "label")):
        if row.get(row_field) != entry.get(field):
            errors.append(f"{field}_MISMATCH")
    expected_map = row.get("expected_map")
    if not (_nonempty_str(expected_map) and _nonempty_str(entry.get("map"))
            and expected_map.strip().casefold() == entry.get("map").strip().casefold()):
        errors.append("MAP_MISMATCH")
    if "directMap" in entry and isinstance(entry.get("directMap"), bool):
        if bool(row.get("directMap")) != bool(entry.get("directMap")):
            errors.append("DIRECTMAP_MISMATCH")
    if row.get("control") is not plan.get("control"):
        errors.append("CONTROL_MISMATCH")
    if str(row.get("baselineManifestSha256") or "").upper() != plan.get("armAManifestSha256"):
        errors.append("BASELINE_MANIFEST_SHA_MISMATCH")
    if str(row.get("candidateManifestSha256") or "").upper() != plan.get("armBManifestSha256"):
        errors.append("CANDIDATE_MANIFEST_SHA_MISMATCH")
    expected_tool_sha = plan.get("probeSha256") or ""
    if str(row.get("measurementToolSha256") or "").upper() != expected_tool_sha:
        errors.append("PROBE_SHA_MISMATCH")
    expected_version = "vrv-map-probe-2.0+" + expected_tool_sha[:16].lower()
    if row.get("measurementToolVersion") != expected_version:
        errors.append("PROBE_VERSION_MISMATCH")
    role = entry.get("armRole")
    plan_arm = plan.get("armA_norm") if role == "A" else plan.get("armB_norm")
    row_arm = _norm_arm_hashes(row.get("dependency_hashes"))
    if plan_arm is None or row_arm != plan_arm.get("arm"):
        errors.append("ARM_HASHES_MISMATCH")
    row_baseline = _norm_manifest(row.get("baselineManifest"))
    row_candidate = _norm_manifest(row.get("candidateManifest"))
    if row_baseline != plan.get("armA_norm"):
        errors.append("BASELINE_MANIFEST_MISMATCH")
    if row_candidate != plan.get("armB_norm"):
        errors.append("CANDIDATE_MANIFEST_MISMATCH")
    return errors


def summarize_directory(root, want_pairs=False, min_pairs=MIN_QUALIFIED_PAIRS,
                        write_receipts=True):
    root = Path(root)
    plan = _load_campaign_plan(root) if root.is_dir() else None
    runs = []
    foreign_runs = []
    unidentified_runs = []
    run_dirs_by_id = defaultdict(list)
    if root.is_dir():
        for path in sorted(root.iterdir(), key=lambda p: p.name):
            if not path.is_dir():
                continue
            if not ((path / "manifest.json").exists() or path.name.startswith("map-")):
                continue
            if plan is None:
                runs.append(path)
                continue
            manifest, error = _load_json(path / "manifest.json")
            if plan.get("valid") and manifest is not None and error is None:
                run_id = manifest.get("runId")
                campaign_id = manifest.get("campaignId")
                if (run_id in plan["planned_runs"]
                        and campaign_id == plan.get("campaignId")):
                    runs.append(path)
                    run_dirs_by_id[run_id].append(path)
                else:
                    foreign_runs.append({
                        "run": path.name,
                        "campaignId": campaign_id,
                        "runId": run_id,
                        "reason": "FOREIGN_OR_OLD_CAMPAIGN",
                    })
            else:
                unidentified_runs.append({
                    "run": path.name,
                    "reason": "MALFORMED_OR_MISSING_MANIFEST_OR_PLAN",
                })
    runs.sort(key=lambda p: p.name)
    rows = [summarize(run) for run in runs]

    reconciliation = None
    if plan is not None:
        attempt_info = _load_attempt_info(root, plan) if plan.get("valid") else {
            "receipts": {}, "errors": [], "unaccounted": []}
        adaptive, adaptive_errors = (
            _load_adaptive_termination(root, plan) if plan.get("valid") else (None, []))
        reconciliation = {
            "campaignId": plan.get("campaignId"),
            "plan_file": plan.get("plan_file"),
            "planSha256": plan.get("plan_sha256"),
            "plan_valid": bool(plan.get("valid")),
            "errors": list(plan.get("errors") or []) + list(adaptive_errors)
                      + list(attempt_info.get("errors") or []),
            "adaptive_termination": adaptive,
            "foreign_runs": foreign_runs,
            "unidentified_runs": unidentified_runs,
            "duplicate_run_ids": [],
            "planned": [],
            "states": {
                "planned": len(plan.get("planned_entries") or []),
                "completed": 0, "rejected": 0, "started": 0,
                "missing": 0, "retried": 0, "skipped": 0,
                "unaccounted_receipts": len(attempt_info.get("unaccounted") or []),
            },
        }
        if plan.get("valid"):
            rows_by_dir = {row.get("run"): row for row in rows}
            duplicate_ids = sorted(
                rid for rid, dirs in run_dirs_by_id.items() if len(dirs) > 1)
            reconciliation["duplicate_run_ids"] = duplicate_ids
            planned_run_ids = set(plan["planned_runs"])
            for run_id in sorted(planned_run_ids):
                entry = plan["planned_runs"][run_id]
                attempts = attempt_info.get("receipts", {}).get(run_id, {})
                attempt_numbers = sorted(attempts)
                retried = len(attempt_numbers) > 1
                attempt_issues = []
                previous_attempt_errors = []
                if not attempts:
                    attempt_issues.append("MISSING_ATTEMPT_RECEIPT")
                latest_attempt = max(attempt_numbers) if attempt_numbers else None
                for number in attempt_numbers:
                    rec = attempts[number]
                    issues = []
                    if rec.get("start") is None:
                        issues.append(f"ATTEMPT_{number}_START_MISSING")
                    if rec.get("result") is None:
                        issues.append(f"ATTEMPT_{number}_RESULT_MISSING")
                    issues.extend(
                        f"ATTEMPT_{number}:{e}" for e in rec.get("errors") or [])
                    if number == latest_attempt:
                        attempt_issues.extend(issues)
                    else:
                        previous_attempt_errors.extend(issues)
                dirs = run_dirs_by_id.get(run_id, [])
                row = rows_by_dir.get(dirs[0].name) if len(dirs) == 1 else None
                reasons = []
                state = None
                if run_id in duplicate_ids:
                    state = "REJECTED"
                    reasons.append("DUPLICATE_RUN_ID")
                    for path in dirs:
                        dup_row = rows_by_dir.get(path.name)
                        if dup_row is not None:
                            dup_row.setdefault("plan_identity_errors", []).append("DUPLICATE_RUN_ID")
                            _finalize_row(dup_row)
                elif row is not None:
                    identity = _plan_identity_errors(row, entry, plan)
                    errors = identity + attempt_issues
                    if errors:
                        row.setdefault("plan_identity_errors", []).extend(errors)
                        _finalize_row(row)
                    reasons.extend(errors)
                    if errors:
                        state = "REJECTED"
                    elif row.get("status") != "COMPLETE" or row.get("qual") != "OK":
                        state = "REJECTED"
                        reasons.extend(
                            row.get("qual_reasons") or [row.get("failure_class") or "REJECTED"])
                    else:
                        state = "COMPLETED"
                else:
                    latest_start = bool(
                        latest_attempt is not None
                        and attempts[latest_attempt].get("start") is not None)
                    latest_result_obj = (attempts[latest_attempt].get("result")
                                         if latest_attempt is not None else None)
                    latest_result = [latest_result_obj] if latest_result_obj else []
                    if attempt_issues:
                        reasons.extend(attempt_issues)
                    if latest_result and any(
                            r.get("probeExit") not in (None, 0) for r in latest_result):
                        state = "REJECTED"
                    elif adaptive and entry.get("blockOrdinal", 1) > adaptive.get("completedBlocks", 0):
                        state = "SKIPPED"
                        reasons.append(f"ADAPTIVE_TERMINATION({adaptive.get('completedBlocks')})")
                    elif latest_start:
                        state = "STARTED"
                    else:
                        state = "MISSING"
                if adaptive and entry.get("blockOrdinal", 1) > adaptive.get("completedBlocks", 0) \
                        and row is None and state in ("MISSING", None):
                    state = "SKIPPED"
                    reasons = [f"ADAPTIVE_TERMINATION({adaptive.get('completedBlocks')})"]
                if state is None:
                    state = "MISSING"
                reconciliation["states"][state.lower()] += 1
                if retried:
                    reconciliation["states"]["retried"] += 1
                reconciliation["planned"].append({
                    "runId": run_id,
                    "campaignId": entry.get("campaignId"),
                    "blockId": entry.get("blockId"),
                    "blockOrdinal": entry.get("blockOrdinal"),
                    "pairId": entry.get("pairId"),
                    "pairPosition": entry.get("pairPosition"),
                    "armRole": entry.get("armRole"),
                    "label": entry.get("label"),
                    "map": entry.get("map"),
                    "state": state,
                    "retried": retried,
                    "attempts": attempt_numbers,
                    "attempt_history_errors": previous_attempt_errors,
                    "run": dirs[0].name if len(dirs) == 1 else None,
                    "row_status": row.get("status") if row else None,
                    "qual": row.get("qual") if row else None,
                    "failure_class": row.get("failure_class") if row else None,
                    "reasons": list(dict.fromkeys(str(x) for x in reasons)),
                })

    rejections = [{
        "run": row.get("run"), "map": row.get("map"), "label": row.get("label"),
        "status": row.get("status"), "qual": row.get("qual"),
        "qual_reasons": row.get("qual_reasons"),
        "evidence_findings": row.get("evidence_findings"),
        "focus_pct": row.get("focus_pct"),
        "system_cpu_pct": row.get("system_cpu_pct"),
        "catchups": row.get("catchups"),
        "pw_trans_frames": row.get("pw_trans_frames"),
        "pw_esc_frames": row.get("pw_esc_frames"),
        "external_findings": row.get("external_findings"),
        "product_findings": row.get("product_findings"),
        "error": row.get("error"),
    } for row in rows if row.get("qual") != "OK"]
    controlled = build_controlled_report(rows, min_pairs=min_pairs)
    reliability = build_reliability_report(rows, controlled, min_pairs=min_pairs)
    release = build_release_report(
        rows, controlled, reliability, reconciliation=reconciliation, min_pairs=min_pairs)
    result = {
        "rows": rows,
        "rejections": rejections,
        "controlled": controlled,
        "reliability": reliability,
        "release": release,
    }
    if reconciliation is not None:
        result["reconciliation"] = reconciliation
    if write_receipts and root.is_dir():
        try:
            (root / "protocol-rejections.json").write_text(
                json.dumps(rejections, indent=1), encoding="utf-8")
            (root / "controlled-comparison.json").write_text(
                json.dumps(controlled, indent=1), encoding="utf-8")
            (root / "reliability-report.json").write_text(
                json.dumps(reliability, indent=1), encoding="utf-8")
            (root / "release-status.json").write_text(
                json.dumps(release, indent=1), encoding="utf-8")
            if reconciliation is not None:
                (root / "campaign-reconciliation.json").write_text(
                    json.dumps(reconciliation, indent=1), encoding="utf-8")
        except OSError as exc:
            result["receipt_write_error"] = str(exc)
    return result


def _print_summary(root, want_pairs, min_pairs):
    result = summarize_directory(root, want_pairs=want_pairs, min_pairs=min_pairs)
    if result.get("receipt_write_error"):
        print("ERROR: could not write receipts: " + result["receipt_write_error"], file=sys.stderr)
    rows = result["rows"]
    cols = ['map', 'label', 'status', 'frames', 'mean_fps', 'median_ms', 'p95_ms',
            'p99_ms', 'p999_ms', 'low1_fps', 'low01_fps', 'over50ms', 'max_ms',
            'focus_pct', 'process_cpu_pct_of_core', 'system_cpu_pct', 'gpu_pct',
            'peak_ws_mb', 'peak_private_mb', 'peak_virtual_mb', 'dll_turns',
            'dll_turn_ms_per_turn', 'catchups', 'pw_fg_fps', 'pw_p50', 'pw_p99',
            'pw_low1', 'pw_tps_fg', 'pw_bg_frames', 'pw_trans_frames', 'pw_world',
            'prov_ok', 'mission_dll', 'map_sha', 'qual']
    print('| ' + ' | '.join(cols) + ' |')
    print('|' + '---|' * len(cols))
    for row in rows:
        if row.get('mission_dll') is None and row.get('observed_mission_dll'):
            row['mission_dll'] = row.get('observed_mission_dll')
        if row.get('map_sha') and isinstance(row.get('map_sha'), str):
            row['map_sha_short'] = row['map_sha'][:12]
        values = []
        for col in cols:
            if col == 'map_sha':
                values.append(str(row.get('map_sha_short') or row.get('map_sha') or ''))
            else:
                values.append(str(row.get(col, '') if row.get(col) is not None else ''))
        print('| ' + ' | '.join(values) + ' |')
    if want_pairs:
        print()
        controlled = result["controlled"]
        for pair in controlled["pairs"]:
            if pair.get("qualified"):
                deltas = pair.get("metrics") or {}
                fps = deltas.get("mean_fps", {})
                low = deltas.get("low1_fps", {})
                p99 = deltas.get("p99_ms", {})
                print(
                    f"pair {pair.get('map')}: {pair.get('baseline_label')} -> "
                    f"{pair.get('candidate_label')} [{pair.get('pair_id')}]: "
                    f"FPS {fps.get('relative_pct', 0):+.2f} %, "
                    f"1% low {low.get('relative_pct', 0):+.2f} %, "
                    f"P99 {p99.get('relative_pct', 0):+.2f} %")
            else:
                print(f"pair {pair.get('map')}: [{pair.get('pair_id')}] NOT QUALIFIED: "
                      + "; ".join(pair.get("reasons") or []))
        for unformed in controlled["unformed"]:
            print(f"pair {unformed.get('map')}: [{unformed.get('pair_id')}] NOT FORMED: "
                  + "; ".join(unformed.get("reasons") or []))
        for scenario in controlled["scenarios"]:
            print(f"scenario {scenario['map']} ({scenario['scenario_identity']}): "
                  f"{scenario['qualified_pairs']}/{min_pairs} qualified pairs")
            for metric, report in scenario["metrics"].items():
                if metric not in ("mean_fps", "low1_fps", "low01_fps", "p99_ms",
                                  "p999_ms", "pw_tps_fg", "pw_tps_wall"):
                    continue
                print(
                    f"  {metric}: {report['status']} n={report['pairs']} "
                    f"relative mean {report['relative_mean_pct']:+.2f} % "
                    f"median {report['relative_median_pct']:+.2f} % "
                    f"absolute mean {report['absolute_mean']:+.4f} "
                    f"CI95 [{report['ci95_low_pct']}, {report['ci95_high_pct']}] % "
                    f"p={report['sign_test_p']}")
        reliability = result["reliability"]
        print("reliability: candidate acceptable = "
              f"{reliability['candidate_acceptable']} "
              f"({'; '.join(reliability['candidate_reasons']) or 'OK'})")
        for label, report in reliability["by_label"].items():
            print(f"  {label}: attempted {report['attempted']}, complete {report['complete']}, "
                  f"environment valid {report['environment_valid']}, "
                  f"external contaminated {report['external_contaminated']}, "
                  f"product failures {report['product_failure_runs']}, "
                  f"catchups {report['total_catchups']}, findings {report['findings']}, "
                  f"unresolved evidence {report['unresolved_evidence_runs']}")
        release = result.get("release") or {}
        print("release status: evidence_complete=%s reliability_acceptable=%s "
              "performance_acceptable=%s performance_status=%s gameplay_parity=%s "
              "release_acceptable=%s" % (
                  release.get("evidence_complete"), release.get("reliability_acceptable"),
                  release.get("performance_acceptable"), release.get("performance_status"),
                  release.get("gameplay_parity"), release.get("release_acceptable")))
        if release.get("release_reasons"):
            print("release reasons: " + "; ".join(release["release_reasons"]))
        reconciliation = result.get("reconciliation")
        if reconciliation:
            states = reconciliation.get("states") or {}
            print("campaign reconciliation: plan_valid=%s states=%s foreign=%d" % (
                reconciliation.get("plan_valid"), states,
                len(reconciliation.get("foreign_runs") or [])))
    print()
    print('Definitions: inclusive foreground frame times (all frames in the capture, long stalls kept); '
          'P50/P95/P99/P99.9 = nearest-rank percentile of frame_ms (ceil(N*p)-1); '
          '1%/0.1% low = 1000 / mean(slowest 1%/0.1% frame durations); '
          'focused = frames outside +/-0.5 s of an unfocused probe sample; '
          'pw_* = engine "Perf window" records (fg/bg/trans/esc/load separate, TPS = DLL turns per second).')
    print('JSON=' + json.dumps(rows))
    print('CONTROLLED_JSON=' + json.dumps(result["controlled"]))
    print('RELIABILITY_JSON=' + json.dumps(result["reliability"]))
    print('RELEASE_JSON=' + json.dumps(result.get("release") or {}))
    if result.get("reconciliation") is not None:
        print('RECONCILIATION_JSON=' + json.dumps(result["reconciliation"]))
    return result


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    positional = []
    want_pairs = False
    min_pairs = MIN_QUALIFIED_PAIRS
    index = 0
    while index < len(argv):
        arg = argv[index]
        if arg == "--pairs":
            want_pairs = True
        elif arg == "--min-pairs":
            index += 1
            min_pairs = int(argv[index])
        elif arg.startswith("--min-pairs="):
            min_pairs = int(arg.split("=", 1)[1])
        elif arg in ("-h", "--help"):
            print(__doc__)
            return 0
        else:
            positional.append(arg)
        index += 1
    root = Path(positional[0] if positional else ".")
    result = _print_summary(root, want_pairs, min_pairs)
    return 1 if result.get("receipt_write_error") else 0


if __name__ == "__main__":
    raise SystemExit(main())
