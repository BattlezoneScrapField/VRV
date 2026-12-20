#!/usr/bin/env python3
"""Summarize sustained workload runs (SAIHANDOFF XVI Wave I).

Reads live-sustained-* directories, verifies the test-only population
maintenance (ours/theirs never below the requested living count), extracts
phase timings from TEST sustained lines and computes frame-rate distributions
from VRV-performance-*.csv. Output is JSON; with --aa pairs two same-size runs
and prints their relative noise floor.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import statistics
import sys
from pathlib import Path

LINE_RE = re.compile(
    r"TEST sustained: t (\d+) s phase (\w+), (\d+) turns took (\d+) ms wall \(slowest (\d+)\), "
    r"ours (\d+)/(\d+) enemy (\d+)/(\d+), objects (\d+), frames (\d+), hole drawing ([\d.]+) ms, holes (\d+), spawns (\d+)"
)
DONE_RE = re.compile(r"TEST sustained: done at (\d+) s \(recorded from (\d+) s\), slowest recorded second (\d+) ms, total spawns (\d+)")
SETUP_RE = re.compile(r"TEST sustained: setup ours (\d+) theirs (\d+) warmup (\d+) s total (\d+) s anchor ([-\d.]+) ([-\d.]+)")
WINDOW_RE = re.compile(r"Perf window: wall ([\d.]+)s \(fg ([\d.]+)s esc ([\d.]+)s bg ([\d.]+)s.*?fg fps ([\d.]+), p50 ([\d.]+), p95 ([\d.]+), p99 ([\d.]+), p99\.9 ([\d.]+) ms, "
                       r"1% low ([\d.]+) fps, 0\.1% low ([\d.]+) fps.*?long (\d+) ")


def quantile(values, q):
    if not values:
        return None
    values = sorted(values)
    pos = (len(values) - 1) * q
    lo = int(pos)
    hi = min(lo + 1, len(values) - 1)
    frac = pos - lo
    return values[lo] * (1 - frac) + values[hi] * frac


def analyze_run(run: Path) -> dict:
    manifest = {}
    for name in ("manifest.json", "options.json"):
        p = run / name
        if p.is_file():
            try:
                manifest[name[:-5]] = json.loads(p.read_text(encoding="utf-8"))
            except Exception:
                pass
    log = (run / "VRV.log").read_text(encoding="utf-8", errors="replace") if (run / "VRV.log").is_file() else ""
    setup = None
    samples = []
    done = None
    windows = []
    batchpool = []
    object_telemetry = []
    for line in log.splitlines():
        m = SETUP_RE.search(line)
        if m:
            setup = {"ours": int(m.group(1)), "theirs": int(m.group(2)), "warmup": int(m.group(3)),
                     "total": int(m.group(4)), "anchor": [float(m.group(5)), float(m.group(6))]}
        m = LINE_RE.search(line)
        if m:
            samples.append({
                "t": int(m.group(1)), "phase": m.group(2), "turns": int(m.group(3)),
                "wall_ms": int(m.group(4)), "slowest_ms": int(m.group(5)),
                "ours": int(m.group(6)), "ours_target": int(m.group(7)),
                "theirs": int(m.group(8)), "theirs_target": int(m.group(9)),
                "objects": int(m.group(10)), "frames": int(m.group(11)),
                "hole_ms": float(m.group(12)), "holes": int(m.group(13)), "spawns": int(m.group(14)),
            })
        m = DONE_RE.search(line)
        if m:
            done = {"done_at_s": int(m.group(1)), "recorded_from_s": int(m.group(2)),
                    "slowest_recorded_ms": int(m.group(3)), "total_spawns": int(m.group(4))}
        if "BATCHPOOL TEST:" in line:
            values = {}
            for key, value in re.findall(r"([A-Za-z][A-Za-z0-9]*)=([0-9]+)", line):
                values[key] = int(value)
            batchpool.append(values)
        if "TEST sustained objects: t " in line:
            om = re.search(r"TEST sustained objects: t (\d+) s marks total (\d+) attached (\d+) ground (\d+) allocated (\d+) regions (\d+) parentGroups (\d+); objects (\d+) kinds (\d+): (.*)$", line)
            if om:
                kinds = {}
                for item in om.group(10).split("; "):
                    if "=" in item:
                        k, v = item.rsplit("=", 1)
                        try:
                            kinds[k] = int(v)
                        except ValueError:
                            pass
                object_telemetry.append({
                    "t": int(om.group(1)), "marks_total": int(om.group(2)), "marks_attached": int(om.group(3)),
                    "marks_ground": int(om.group(4)), "marks_allocated": int(om.group(5)),
                    "regions": int(om.group(6)), "parent_groups": int(om.group(7)),
                    "objects": int(om.group(8)), "kinds": kinds,
                })
        m = WINDOW_RE.search(line)
        if m:
            windows.append({
                "wall_s": float(m.group(1)), "fg_s": float(m.group(2)), "esc_s": float(m.group(3)),
                "bg_s": float(m.group(4)), "fg_fps": float(m.group(5)), "p50_ms": float(m.group(6)),
                "p95_ms": float(m.group(7)), "p99_ms": float(m.group(8)), "p999_ms": float(m.group(9)),
                "low1_fps": float(m.group(10)), "low01_fps": float(m.group(11)), "long": int(m.group(12)),
            })
    # Frame trace CSV.
    csvs = sorted(run.glob("VRV-performance-*.csv"))
    frames = []
    if csvs:
        for row in csvs[0].read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
            parts = row.split(",")
            if len(parts) < 2:
                continue
            try:
                elapsed_us = int(parts[0])
                frame_us = int(parts[1])
            except ValueError:
                continue
            if frame_us > 0:
                frames.append((elapsed_us / 1e6, frame_us / 1000.0))
    warmup_s = setup["warmup"] if setup else 10
    total_s = setup["total"] if setup else (samples[-1]["t"] if samples else 0)
    phases = {"warmup": [], "record": []}
    for elapsed_s, frame_ms in frames:
        if 2.0 <= elapsed_s < warmup_s:
            phases["warmup"].append(frame_ms)
        elif warmup_s <= elapsed_s <= total_s:
            phases["record"].append(frame_ms)

    def phase_stats(ms):
        if not ms:
            return {"frames": 0, "seconds": 0.0, "fps": None, "low1_fps": None, "p50_ms": None,
                    "p95_ms": None, "p99_ms": None, "max_ms": None}
        # Elapsed span from frame timestamps is more exact for FPS; derive from frames count / phase seconds.
        seconds = (warmup_s - 2.0) if ms is phases["warmup"] else (total_s - warmup_s)
        fps = len(ms) / seconds if seconds > 0 else None
        low1 = None
        if len(ms) >= 10:
            slow = sorted(ms, reverse=True)[:max(1, len(ms) // 100)]
            low1 = 1000.0 / statistics.mean(slow)
        return {
            "frames": len(ms), "seconds": round(seconds, 3), "fps": round(fps, 2) if fps else None,
            "low1_fps": round(low1, 2) if low1 else None,
            "p50_ms": round(quantile(ms, 0.50), 3), "p95_ms": round(quantile(ms, 0.95), 3),
            "p99_ms": round(quantile(ms, 0.99), 3), "max_ms": round(max(ms), 3),
        }

    # Process memory/CPU telemetry from system.csv (stamp,fg,idle,kernelUser,cpuTicks,workingSet,privateBytes,virtualBytes,peakWorkingSet).
    system_summary = {"samples": 0}
    system_path = run / "system.csv"
    if system_path.is_file():
        rows = []
        try:
            with system_path.open("r", encoding="utf-8", errors="replace", newline="") as handle:
                reader = csv.reader(handle)
                header = next(reader, None)
                for row in reader:
                    if len(row) < 7:
                        continue
                    try:
                        stamp = int(row[0]); fg = int(float(row[1]))
                        idle = int(row[2]) if row[2] else 0
                        kernel_user = int(row[3]) if row[3] else 0
                        cpu_ticks = int(row[4]) if row[4] else 0
                        ws = int(row[5]) if row[5] else 0
                        priv = int(row[6]) if row[6] else 0
                        virt = int(row[7]) if len(row) > 7 and row[7] else 0
                        peak_ws = int(row[8]) if len(row) > 8 and row[8] else 0
                    except ValueError:
                        continue
                    rows.append((stamp, fg, cpu_ticks, ws, priv, virt, peak_ws, idle, kernel_user))
        except OSError:
            rows = []
        if rows:
            def mb(v): return round(v / (1024.0 * 1024.0), 2)
            idle_delta = rows[-1][7] - rows[0][7]
            # GetSystemTimes kernel time already includes idle, so the sum is
            # kernel+user (not idle+kernelUser).
            total_delta = rows[-1][8] - rows[0][8]
            game_delta = rows[-1][2] - rows[0][2]
            external_busy = None
            external_idle = None
            if total_delta > 0:
                all_busy = total_delta - idle_delta
                external_busy = round(max(0, all_busy - game_delta) / total_delta, 4)
                external_idle = round(1.0 - external_busy, 4)
            ext_intervals = []
            for a, b in zip(rows, rows[1:]):
                dt_total = b[8] - a[8]
                if dt_total > 0 and b[0] > a[0]:
                    d_idle = b[7] - a[7]
                    d_busy = dt_total - d_idle
                    ext_intervals.append(max(0, d_busy - (b[2] - a[2])) / dt_total)
            ext_p95 = None
            if ext_intervals:
                ordered = sorted(ext_intervals)
                ext_p95 = round(ordered[min(len(ordered) - 1, int(len(ordered) * 0.95))], 4)
            system_summary = {
                "samples": len(rows),
                "foreground_fraction": round(sum(r[1] for r in rows) / len(rows), 3),
                "game_cpu_share": round(max(0, game_delta) / total_delta, 4) if total_delta > 0 else None,
                "external_cpu_busy_fraction": external_busy,
                "external_cpu_idle_fraction": external_idle,
                "external_cpu_busy_p95": ext_p95,
                "working_set_start_mb": mb(rows[0][3]), "working_set_max_mb": mb(max(r[3] for r in rows)),
                "working_set_end_mb": mb(rows[-1][3]),
                "private_bytes_start_mb": mb(rows[0][4]), "private_bytes_max_mb": mb(max(r[4] for r in rows)),
                "private_bytes_end_mb": mb(rows[-1][4]),
                "virtual_bytes_start_mb": mb(rows[0][5]), "virtual_bytes_max_mb": mb(max(r[5] for r in rows)),
                "virtual_bytes_end_mb": mb(rows[-1][5]),
                "peak_working_set_mb": mb(max(r[6] for r in rows)),
                "cpu_time_start_s": round(rows[0][2] / 1e7, 2), "cpu_time_end_s": round(rows[-1][2] / 1e7, 2),
                "cpu_time_delta_s": round((rows[-1][2] - rows[0][2]) / 1e7, 2),
                "cpu_cores_used": round((rows[-1][2] - rows[0][2]) / 1e7 / max(0.1, (rows[-1][0] - rows[0][0]) / 1e7), 2),
            }
    rec_samples = [s for s in samples if s["phase"] == "record" and s["t"] <= total_s]
    maintained = bool(samples) and all(
        s["ours"] >= s["ours_target"] and s["theirs"] >= s["theirs_target"] for s in samples if s["t"] >= 2
    )
    counts_exact = bool(rec_samples) and all(
        s["ours"] == s["ours_target"] and s["theirs"] == s["theirs_target"] for s in rec_samples
    )
    foreground_fraction = None
    if system_summary.get("samples", 0):
        foreground_fraction = system_summary.get("foreground_fraction")
    external_busy = system_summary.get("external_cpu_busy_fraction")
    external_p95 = system_summary.get("external_cpu_busy_p95")
    meaningful = [w for w in windows if w["wall_s"] >= 2.0]
    record_windows = [w for w in meaningful if w["fg_s"] >= w["wall_s"] * 0.9 and w["esc_s"] <= 0.1]
    contamination = []
    if not system_summary.get("samples", 0):
        contamination.append("no system.csv foreground/memory samples")
    if external_busy is not None and external_busy > 0.15:
        contamination.append(f"external CPU busy {external_busy * 100:.1f}% > 15% (machine not idle)")
    if external_p95 is not None and external_p95 > 0.30:
        contamination.append(f"external CPU busy p95 {external_p95 * 100:.1f}% > 30% (background spikes)")
    if not meaningful:
        contamination.append("no gameplay perf windows >= 2s")
    if meaningful:
        escaped = [w for w in meaningful if w["esc_s"] > 0.1]
        if escaped:
            contamination.append(f"{len(escaped)}/{len(meaningful)} gameplay perf windows had the escape menu open (esc_s > 0.1)")
        unfocused = [w for w in meaningful if w["fg_s"] < w["wall_s"] * 0.9]
        if unfocused:
            contamination.append(f"{len(unfocused)}/{len(meaningful)} gameplay perf windows were not foreground >= 90%")
    result = {
        "run": run.name,
        "manifest": manifest.get("manifest", {}),
        "setup": setup, "done": done,
        "fixture": {
            "deterministic_slots": True,
            "population_maintained": maintained,
            "record_counts_exact": counts_exact,
            "control_parameters": {"testDllSha256": manifest.get("manifest", {}).get("testDllSha256"),
                                   "config": manifest.get("manifest", {}).get("config"),
                                   "settings": manifest.get("manifest", {}).get("settings")},
            "rng_note": "Fixture setup and replacement slots are deterministic; engine AI combat randomness is not seeded by a public API.",
        },
        "phases": {"warmup": phase_stats(phases["warmup"]), "record": phase_stats(phases["record"])},
        "record_samples": {
            "seconds": len(rec_samples),
            "ours_min_max": [min(s["ours"] for s in rec_samples), max(s["ours"] for s in rec_samples)] if rec_samples else None,
            "theirs_min_max": [min(s["theirs"] for s in rec_samples), max(s["theirs"] for s in rec_samples)] if rec_samples else None,
            "objects_start_end_max": [rec_samples[0]["objects"], rec_samples[-1]["objects"], max(s["objects"] for s in rec_samples)] if rec_samples else None,
            "holes_start_end_max": [rec_samples[0]["holes"], rec_samples[-1]["holes"], max(s["holes"] for s in rec_samples)] if rec_samples else None,
            "hole_ms_max": max(s["hole_ms"] for s in rec_samples) if rec_samples else None,
            "wall_ms_mean": round(statistics.mean(s["wall_ms"] for s in rec_samples), 1) if rec_samples else None,
            "wall_ms_max": max(s["wall_ms"] for s in rec_samples) if rec_samples else None,
            "spawns_total": done["total_spawns"] if done else (rec_samples[-1]["spawns"] if rec_samples else None),
        },
        "perf_windows": windows,
        "system": system_summary,
        "batchpool": batchpool[-1] if batchpool else None,
        "object_telemetry": object_telemetry,
        "validity": {
            "valid": len(contamination) == 0 and bool(counts_exact) and bool(setup),
            "contamination": contamination,
            "foreground_fraction": foreground_fraction,
            "external_cpu_busy_fraction": external_busy,
            "external_cpu_busy_p95": external_p95,
            "clean_record_windows": len(record_windows),
            "total_windows": len(meaningful),
        },
    }
    return result


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+", type=Path)
    ap.add_argument("--aa", action="store_true", help="Compare two same-size runs for A/A noise floor")
    ap.add_argument("--json-out", type=Path)
    args = ap.parse_args(argv)
    results = [analyze_run(p) for p in args.runs]
    output = {"runs": results}
    if args.aa and len(results) == 2:
        a, b = results
        fa, fb = a["phases"]["record"]["fps"], b["phases"]["record"]["fps"]
        output["aa"] = {
            "a_fps": fa, "b_fps": fb,
            "relative_diff_pct": round((fb - fa) / fa * 100.0, 3) if fa and fb else None,
            "same_fixture": a["setup"] == b["setup"],
            "same_dll": a["manifest"].get("testDllSha256") == b["manifest"].get("testDllSha256"),
        }
    text = json.dumps(output, indent=2, ensure_ascii=True)
    if args.json_out:
        args.json_out.write_text(text + "\n", encoding="utf-8")
    print(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
