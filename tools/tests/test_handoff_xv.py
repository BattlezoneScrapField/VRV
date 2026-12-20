"""Exact negative controls and regression tests for SAIHANDOFF XV P0-01..P0-06."""
import hashlib
import importlib.util
import json
import shutil
import sys
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
SUMMARY = HERE.parent / "Summarize-Perf.py"


def load_module():
    spec = importlib.util.spec_from_file_location("vrv_summarize_perf_xv", SUMMARY)
    module = importlib.util.module_from_spec(spec)
    saved = list(sys.argv)
    sys.argv = ["Summarize-Perf.py", "--help-disabled"]
    try:
        spec.loader.exec_module(module)
    finally:
        sys.argv = saved
    return module


MOD = load_module()
sys.path.insert(0, str(HERE))
import test_summarize_perf as base  # noqa: E402


def write_campaign_plan(root, entries, *, campaign_id=base.CAMPAIGN, blocks=1,
                        adaptive=False, control=False, arm_a=None, arm_b=None):
    arm_a = arm_a or base.BASE_MANIFEST
    arm_b = arm_b or base.CAND_MANIFEST
    plan = {
        "campaignId": campaign_id,
        "armA": arm_a,
        "armB": arm_b,
        "armAManifestSha256": base.manifest_hash(arm_a),
        "armBManifestSha256": base.manifest_hash(arm_b),
        "control": control,
        "maps": [base.MAP_NAME],
        "blocks": blocks,
        "adaptive": adaptive,
        "probeSha256": base.TOOL_SHA,
        "summarizerSha256": hashlib.sha256(SUMMARY.read_bytes()).hexdigest().upper(),
        "plannedRuns": entries,
    }
    path = Path(root) / f"campaign-{campaign_id}.json"
    path.write_text(json.dumps(plan, indent=1), encoding="utf-8")
    return path, hashlib.sha256(path.read_bytes()).hexdigest().upper()


def write_attempt(root, entry, plan_sha, *, probe_exit=0, outcome="OK",
                  attempt=1, start=True, result=True, extra_result=None):
    attempts = Path(root) / "attempts"
    attempts.mkdir(parents=True, exist_ok=True)
    common = {
        "campaignId": entry["campaignId"], "planSha256": plan_sha,
        "runId": entry["runId"], "attempt": attempt,
        "blockId": entry["blockId"], "blockOrdinal": entry["blockOrdinal"],
        "pairId": entry["pairId"], "pairPosition": entry["pairPosition"],
        "armRole": entry["armRole"], "label": entry["label"], "map": entry["map"],
    }
    if start:
        (attempts / f"{entry['runId']}.attempt-{attempt}.start.json").write_text(
            json.dumps(dict(common, startedUtc="2026-12-17T00:00:00Z")), encoding="utf-8")
    if result:
        body = dict(common, finishedUtc="2026-12-17T00:01:00Z",
                    probeExit=probe_exit, outcome=outcome)
        if extra_result:
            body.update(extra_result)
        (attempts / f"{entry['runId']}.attempt-{attempt}.result.json").write_text(
            json.dumps(body), encoding="utf-8")


class HandoffXVDefects(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="vrv-xv-test-")
        self.root = Path(self.temp.name)

    def tearDown(self):
        self.temp.cleanup()

    def summarize(self, **kwargs):
        return MOD.summarize_directory(self.root, **kwargs)

    def _six_pairs(self, campaign=base.CAMPAIGN, base_fps=100.0, cand_fps=None,
                   label_prefix=""):
        for block in range(3):
            for pair in (1, 2):
                pair_id = f"{label_prefix}pair-{block+1}-{pair}"
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    fps = base_fps if role == "A" else (cand_fps if cand_fps is not None else base_fps)
                    base.write_run(
                        self.root,
                        f"{label_prefix}map-quarry-{label}-{block+1}-{pair}-{pos}",
                        label=label, arm_role=role, campaign=campaign,
                        block=f"block-{block+1}", pair=pair_id, position=pos,
                        base_fps=fps)

    def test_p0_01_three_campaigns_are_never_pooled(self):
        for c in range(3):
            campaign = f"camp-x{c}"
            for pair in (1, 2):
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    base.write_run(
                        self.root, f"map-quarry-{campaign}-{pair}-{pos}-{role}",
                        label=label, arm_role=role, campaign=campaign,
                        block="block-1", pair=f"pair-{pair}", position=pos,
                        base_fps=100.0 if role == "A" else 110.0)
        result = self.summarize()
        scenarios = result["controlled"]["scenarios"]
        self.assertEqual(len(scenarios), 3, scenarios)
        for scenario in scenarios:
            self.assertEqual(scenario["qualified_pairs"], 2)
            self.assertFalse(scenario["sufficient"])
        self.assertFalse(result["reliability"]["candidate_acceptable"])
        self.assertTrue(any("INSUFFICIENT_CONTROLLED_PAIRS" in r
                            for r in result["reliability"]["candidate_reasons"]),
                        result["reliability"]["candidate_reasons"])
        self.assertFalse(result["release"]["performance_acceptable"])

    def test_p0_01_protocol_and_control_campaigns_are_not_pooled(self):
        for block in range(3):
            for pair in (1, 2):
                pair_id = f"pair-{block+1}-{pair}"
                alt = pair == 2
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    extra = None
                    if alt:
                        extra = {
                            "control": True,
                            "measurementToolSha256": "8" * 64,
                            "measurementToolVersion": "vrv-map-probe-2.0+8888888888888888",
                        }
                    base.write_run(
                        self.root, f"map-quarry-split-{block+1}-{pair}-{pos}",
                        label=label, arm_role=role,
                        block=f"block-{block+1}", pair=pair_id, position=pos,
                        build_extra_manifest=extra)
        result = self.summarize()
        scenarios = result["controlled"]["scenarios"]
        self.assertEqual(len(scenarios), 2, scenarios)
        self.assertEqual(sorted(s["qualified_pairs"] for s in scenarios), [3, 3])
        self.assertEqual(sorted(bool(s["control"]) for s in scenarios), [False, True])
        self.assertFalse(any(s["sufficient"] for s in scenarios))
        self.assertFalse(result["reliability"]["candidate_acceptable"])

    def test_p0_02_terminal_evidence_semantics(self):
        normal = base.write_run(self.root, "map-quarry-BASE-normal", label="BASE", arm_role="A")
        row = MOD.summarize(normal)
        self.assertEqual(row["status"], "COMPLETE")
        self.assertEqual(row["qual"], "OK", row["qual_reasons"])
        self.assertEqual(row["termination_kind"], "NORMAL_COMPLETION")

        nonzero = base.write_run(self.root, "map-quarry-BASE-exit7", label="BASE",
                                 arm_role="A", exit_code=7)
        row = MOD.summarize(nonzero)
        self.assertEqual(row["status"], "INCOMPLETE")
        self.assertNotEqual(row["qual"], "OK")
        self.assertEqual(row["failure_class"], "NONZERO_EXIT")
        self.assertIn("NONZERO_EXIT(7)", row["product_findings"])
        self.assertTrue(any("EXIT_CONTRADICTION" in r for r in row["qual_reasons"]),
                        row["qual_reasons"])

        missing = base.write_run(self.root, "map-quarry-BASE-noexit", label="BASE",
                                 arm_role="A", omit=("exit",))
        row = MOD.summarize(missing)
        self.assertEqual(row["status"], "INCOMPLETE")
        self.assertNotEqual(row["qual"], "OK")
        self.assertEqual(row["failure_class"], "MISSING_EXIT")
        self.assertIn("MISSING_EXIT_EVIDENCE", row["product_findings"])
        self.assertTrue(any("MISSING" in r for r in row["qual_reasons"]))

        malformed = base.write_run(self.root, "map-quarry-BASE-badexit", label="BASE",
                                   arm_role="A", exit_code=0)
        (malformed / "exit.txt").write_text("exit=seven\n", encoding="utf-8")
        row = MOD.summarize(malformed)
        self.assertEqual(row["status"], "INCOMPLETE")
        self.assertEqual(row["failure_class"], "MALFORMED_EXIT")
        self.assertIn("MALFORMED_EXIT_EVIDENCE", row["product_findings"])
        self.assertTrue(any("MALFORMED" in r for r in row["qual_reasons"]))

        authorized = base.write_run(self.root, "map-quarry-BASE-authstop", label="BASE",
                                    arm_role="A", exit_code=7)
        (authorized / "termination-receipt.json").write_text(json.dumps({
            "authorized": True, "kind": "HARNESS_STOP", "exitCode": 7,
            "reason": "capture complete; harness stopped the process",
            "timestamp": "2026-12-17T00:00:00Z"}), encoding="utf-8")
        row = MOD.summarize(authorized)
        self.assertEqual(row["status"], "COMPLETE", row["qual_reasons"])
        self.assertEqual(row["qual"], "OK", row["qual_reasons"])
        self.assertEqual(row["termination_kind"], "INTENTIONAL_HARNESS_STOP")
        self.assertEqual(row["product_findings"], [])

        # A documented authorized stop can supply terminal evidence when the
        # process exit file was not written; exit state records "authorized".
        auth2 = base.write_run(self.root, "map-quarry-BASE-authonly", label="BASE",
                               arm_role="A", omit=("exit",), exit_code=0)
        (auth2 / "termination-receipt.json").write_text(json.dumps({
            "authorized": True, "kind": "HARNESS_STOP", "exitCode": 0,
            "reason": "harness stopped the process; exit file unavailable",
            "timestamp": "2026-12-17T00:00:00Z"}), encoding="utf-8")
        row = MOD.summarize(auth2)
        self.assertEqual(row["status"], "COMPLETE", row["qual_reasons"])
        self.assertEqual(row["qual"], "OK", row["qual_reasons"])
        self.assertEqual(row["exit_receipt_state"], "authorized")
        self.assertEqual(row["termination_kind"], "INTENTIONAL_HARNESS_STOP")

        timeout = base.write_run(self.root, "map-quarry-BASE-timeout", label="BASE",
                                 arm_role="A", complete=False, exit_code=0)
        (timeout / "timeout.txt").write_text("No complete capture\n", encoding="utf-8")
        row = MOD.summarize(timeout)
        self.assertEqual(row["failure_class"], "TIMEOUT")
        self.assertEqual(row["termination_kind"], "TIMEOUT")
        self.assertIn("TIMEOUT", row["product_findings"])
        crashed = base.write_run(self.root, "map-quarry-BASE-crash", label="BASE",
                                 arm_role="A", complete=False, exit_code=1,
                                 native_crash=True)
        row = MOD.summarize(crashed)
        self.assertEqual(row["failure_class"], "CRASH")
        self.assertEqual(row["termination_kind"], "CRASH")
        self.assertIn("CRASH", row["product_findings"])
        # The engine's normal active log can be named Battlezone-Crashed after
        # a previous failed session; the filename alone is not crash evidence.
        renamed = base.write_run(self.root, "map-quarry-BASE-crashedname", label="BASE",
                                 arm_role="A")
        log = renamed / "Battlezone 2026-12-16 00.00.00.log"
        log.rename(renamed / "Battlezone-Crashed 2026-12-17 00.00.00.log")
        row = MOD.summarize(renamed)
        self.assertEqual(row["status"], "COMPLETE", row["qual_reasons"])
        self.assertEqual(row["qual"], "OK", row["qual_reasons"])
        self.assertEqual(row["product_findings"], [])

    def test_p0_03_missing_candidate_evidence_blocks_acceptance(self):
        self._six_pairs()
        missing = base.write_run(
            self.root, "map-quarry-CAND-missing-capture", label="CAND", arm_role="B",
            block="block-99", pair="pair-99", position=2, omit=("capture",))
        result = self.summarize()
        reliability = result["reliability"]
        self.assertFalse(reliability["evidence_complete"])
        self.assertFalse(reliability["candidate_acceptable"])
        self.assertTrue(any("CANDIDATE_UNRESOLVED_EVIDENCE" in r
                            for r in reliability["candidate_reasons"]),
                        reliability["candidate_reasons"])
        cand = reliability["by_label"]["CAND"]
        self.assertEqual(cand["unresolved_evidence_runs"], 1)
        self.assertEqual(cand["evidence_defect_runs"], 1)
        self.assertFalse(result["release"]["evidence_complete"])
        self.assertFalse(result["release"]["release_acceptable"])
        (missing / "disposition.json").write_text(json.dumps({
            "disposition": "EXCLUDED_ENVIRONMENTAL",
            "reason": "frame capture missing during environmental contamination",
            "timestamp": "2026-12-17T00:00:00Z"}), encoding="utf-8")
        result = self.summarize()
        reliability = result["reliability"]
        self.assertTrue(reliability["evidence_complete"], reliability["evidence_reasons"])
        self.assertTrue(reliability["candidate_acceptable"], reliability["candidate_reasons"])
        self.assertEqual(reliability["by_label"]["CAND"]["evidence_disposed_runs"], 1)
        self.assertEqual(reliability["by_label"]["CAND"]["unresolved_evidence_runs"], 0)
        self.assertEqual(len(reliability["dispositions"]), 1)

    def test_p0_04_campaign_plan_receipts_foreign_and_identity(self):
        entries = []
        for pair in (1, 2):
            pair_id = f"pair-p{pair}"
            for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                name = f"map-quarry-{label}-campaign-a-p{pair}-{pos}"
                entries.append({
                    "campaignId": base.CAMPAIGN, "blockId": "block-1", "blockOrdinal": 1,
                    "pairId": pair_id, "pairPosition": pos, "armRole": role,
                    "label": label, "map": base.MAP_NAME, "runId": "run-" + name,
                    "directMap": False,
                })
                base.write_run(self.root, name, label=label, arm_role=role,
                               campaign=base.CAMPAIGN, block="block-1", pair=pair_id, position=pos)
        plan_path, plan_sha = write_campaign_plan(self.root, entries)
        for entry in entries:
            write_attempt(self.root, entry, plan_sha)
        foreign = base.write_run(self.root, "map-quarry-BASE-foreign", label="BASE",
                                 arm_role="A", campaign="camp-old", block="block-1",
                                 pair="pair-old", position=1)
        result = self.summarize()
        rec = result["reconciliation"]
        self.assertTrue(rec["plan_valid"], rec["errors"])
        self.assertEqual(rec["states"]["completed"], 4, rec)
        self.assertEqual(len(result["rows"]), 4)
        self.assertEqual(len(rec["foreign_runs"]), 1)
        for row in result["rows"]:
            self.assertEqual(row["qual"], "OK", (row.get("run"), row.get("qual_reasons")))
        self.assertFalse(result["release"]["evidence_complete"])
        shutil.rmtree(foreign)
        result = self.summarize()
        self.assertEqual(result["reconciliation"]["foreign_runs"], [])
        self.assertTrue(result["reliability"]["evidence_complete"],
                        result["reliability"]["evidence_reasons"])
        start = self.root / "attempts" / f"{entries[0]['runId']}.attempt-1.start.json"
        start.unlink()
        result = self.summarize()
        row = next(r for r in result["rows"] if r.get("runId") == entries[0]["runId"])
        self.assertNotEqual(row["qual"], "OK")
        self.assertTrue(any("ATTEMPT_1_START_MISSING" in str(r)
                            for r in row["qual_reasons"]), row["qual_reasons"])
        self.assertEqual(result["reconciliation"]["states"]["rejected"], 1)
        self.assertFalse(result["release"]["evidence_complete"])
        # A completed-looking row whose child probe actually exited non-zero is
        # rejected by reconciliation (not merely on a PowerShell exception).
        start.write_text(json.dumps({
            "campaignId": base.CAMPAIGN, "planSha256": plan_sha,
            "runId": entries[0]["runId"], "attempt": 1, "blockId": "block-1",
            "blockOrdinal": 1, "pairId": entries[0]["pairId"], "pairPosition": 1,
            "armRole": "A", "label": "BASE", "map": base.MAP_NAME,
            "startedUtc": "2026-12-17T00:00:00Z"}), encoding="utf-8")
        write_attempt(self.root, entries[0], plan_sha, probe_exit=7, outcome="FAILED")
        result = self.summarize()
        row = next(r for r in result["rows"] if r.get("runId") == entries[0]["runId"])
        self.assertNotEqual(row["qual"], "OK")
        self.assertIn("PROBE_EXIT_NONZERO", " ".join(row["plan_identity_errors"]))
        self.assertEqual(result["reconciliation"]["states"]["rejected"], 1)

    def test_p0_04_strict_identity_error_and_duplicates(self):
        entries = []
        for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
            name = f"map-quarry-{label}-ident-{pos}"
            entries.append({
                "campaignId": base.CAMPAIGN, "blockId": "block-1", "blockOrdinal": 1,
                "pairId": "pair-ident", "pairPosition": pos, "armRole": role,
                "label": label, "map": base.MAP_NAME, "runId": "run-" + name,
                "directMap": False,
            })
            base.write_run(self.root, name, label=label, arm_role=role,
                           campaign=base.CAMPAIGN, block="block-1", pair="pair-ident", position=pos)
        plan_path, plan_sha = write_campaign_plan(self.root, entries)
        for entry in entries:
            write_attempt(self.root, entry, plan_sha)
        bad_manifest = self.root / "map-quarry-BASE-ident-1" / "manifest.json"
        obj = json.loads(bad_manifest.read_text(encoding="utf-8"))
        obj["measurementToolVersion"] = "vrv-map-probe-2.0+0000000000000000"
        bad_manifest.write_text(json.dumps(obj), encoding="utf-8")
        result = self.summarize()
        row = next(r for r in result["rows"] if r.get("run") == "map-quarry-BASE-ident-1")
        self.assertIn("PROBE_VERSION_MISMATCH", " ".join(row["qual_reasons"]))
        self.assertEqual(result["reconciliation"]["states"]["rejected"], 1)
        dup_dir = self.root / "map-quarry-CAND-ident-2-dup"
        shutil.copytree(self.root / "map-quarry-CAND-ident-2", dup_dir)
        result = self.summarize()
        self.assertEqual(result["reconciliation"]["duplicate_run_ids"],
                         [entries[1]["runId"]])
        self.assertFalse(result["release"]["evidence_complete"])

    def test_p0_04_adaptive_termination_receipt_marks_skipped(self):
        entries = []
        for block in (1, 2):
            for pair in (1, 2):
                pair_id = f"pair-b{block}-p{pair}"
                for pos, (label, role) in enumerate((("BASE", "A"), ("CAND", "B")), start=1):
                    name = f"map-quarry-{label}-adapt-b{block}-p{pair}-{pos}"
                    entry = {
                        "campaignId": base.CAMPAIGN, "blockId": f"block-{block}",
                        "blockOrdinal": block, "pairId": pair_id, "pairPosition": pos,
                        "armRole": role, "label": label, "map": base.MAP_NAME,
                        "runId": "run-" + name, "directMap": False,
                    }
                    entries.append(entry)
                    if block == 1:
                        base.write_run(self.root, name, label=label, arm_role=role,
                                       campaign=base.CAMPAIGN, block=f"block-{block}",
                                       pair=pair_id, position=pos)
        plan_path, plan_sha = write_campaign_plan(
            self.root, entries, blocks=2, adaptive=True)
        for entry in entries:
            if entry["blockOrdinal"] == 1:
                write_attempt(self.root, entry, plan_sha)
        (self.root / "adaptive-termination.json").write_text(json.dumps({
            "campaignId": base.CAMPAIGN, "planSha256": plan_sha,
            "completedBlocks": 1, "settled": True,
            "reason": "settled: every map met MinPairs and CI95 half-width target",
            "timestamp": "2026-12-17T00:10:00Z"}), encoding="utf-8")
        result = self.summarize()
        rec = result["reconciliation"]
        self.assertTrue(rec["plan_valid"], rec["errors"])
        self.assertEqual(rec["states"]["planned"], 8)
        self.assertEqual(rec["states"]["completed"], 4)
        self.assertEqual(rec["states"]["skipped"], 4)
        self.assertEqual(rec["states"]["missing"], 0)
        self.assertEqual(rec["adaptive_termination"]["completedBlocks"], 1)
        self.assertTrue(result["reliability"]["evidence_complete"],
                        result["reliability"]["evidence_reasons"])
        self.assertTrue(all(p["state"] == "SKIPPED"
                            for p in rec["planned"] if p["blockOrdinal"] == 2))

    def test_p0_05_invalid_perf_windows_and_archived_values(self):
        run = base.write_run(self.root, "map-quarry-BASE-badwindows", label="BASE",
                             arm_role="A")
        log_path = run / "VRV.log"
        text = log_path.read_text(encoding="utf-8")
        # 100 turns per 10 s window is a valid 10 TPS engine rate.
        text = text.replace("turns 200 (20.0 tps of fg time, 20.0 tps of wall)",
                            "turns 100 (10.0 tps of fg time, 10.0 tps of wall)")
        log_path.write_text(text, encoding="utf-8")
        valid_row = MOD.summarize(run)
        self.assertEqual(valid_row["qual"], "OK", valid_row["qual_reasons"])
        self.assertEqual(valid_row["nominal_tps"], 10.0)
        self.assertEqual(valid_row["pw_tps_wall"], 10.0)
        # Independent reproduction: wall 10.00/1.00 -> 0.01/0.02 s.
        text = text.replace("wall 10.00s (fg 10.00s", "wall 0.01s (fg 0.02s")
        log_path.write_text(text, encoding="utf-8")
        row = MOD.summarize(run)
        self.assertNotEqual(row["qual"], "OK")
        self.assertEqual(row["pw_tps_wall"], 10000.0)
        self.assertEqual(row["pw_tps_fg"], 5000.0)
        self.assertTrue(any("PERF_WINDOW_DURATION" in r for r in row["qual_reasons"]),
                        row["qual_reasons"])
        self.assertTrue(any("PERF_TPS" in r for r in row["qual_reasons"]),
                        row["qual_reasons"])
        self.assertFalse(row["accepted_environment"])
        self.assertGreater(row["pw_tps_wall"] or 0, MOD.ENGINE_MAX_TPS)

        archived = base.write_run(self.root, "map-quarry-CAND-archived", label="CAND",
                                  arm_role="B")
        fixture = HERE / "fixtures" / "archived-cand2-perf-windows.txt"
        provenance = (archived / "VRV.log").read_text(encoding="utf-8").splitlines()[0]
        (archived / "VRV.log").write_text(
            provenance + "\n" + fixture.read_text(encoding="utf-8") + "\n",
            encoding="utf-8")
        row = MOD.summarize(archived)
        self.assertEqual(row["perf_windows"], 8)
        self.assertEqual(row["pw_turns"], 1626)
        self.assertAlmostEqual(row["pw_wall_s"], 0.04, places=2)
        self.assertAlmostEqual(row["pw_fg_s"], 0.10, places=2)
        self.assertNotEqual(row["qual"], "OK")
        self.assertTrue(any("PERF_WINDOW_DURATION" in r for r in row["qual_reasons"]),
                        row["qual_reasons"])
        self.assertTrue(any("PERF_TPS" in r for r in row["qual_reasons"]),
                        row["qual_reasons"])
        self.assertFalse(row["accepted_environment"])
        self.assertEqual(row["product_findings"], [])

        # A runtime-declared Mission TPS must agree with the Perf windows and
        # with the engine's documented rates.
        declared = base.write_run(self.root, "map-quarry-BASE-tps60", label="BASE",
                                  arm_role="A")
        dlog = declared / "VRV.log"
        dlog.write_text("Mission TPS: 60\n" + dlog.read_text(encoding="utf-8"),
                        encoding="utf-8")
        row = MOD.summarize(declared)
        self.assertEqual(row["mission_tps"], 60)
        self.assertNotEqual(row["qual"], "OK")
        self.assertTrue(any("MISSION_TPS_WINDOW_MISMATCH" in r
                            for r in row["qual_reasons"]), row["qual_reasons"])

    def test_wave_iv_external_cpu_attribution(self):
        # High total system CPU caused by the game's own work is not external
        # contamination; external CPU above the threshold still rejects.
        row = base.valid_row(system_cpu_pct=95.0, game_cpu_pct=20.0,
                             external_cpu_pct=75.0)
        self.assertEqual(MOD.qualification(row), [],
                         MOD.qualification(row))
        row = base.valid_row(system_cpu_pct=60.0, game_cpu_pct=5.0,
                             external_cpu_pct=88.0)
        self.assertTrue(any("EXTERNAL_LOAD" in r for r in MOD.qualification(row)),
                        MOD.qualification(row))
        run = base.write_run(self.root, "map-quarry-BASE-attribution",
                             label="BASE", arm_role="A")
        (run / "processes.csv").write_text("stamp,pid,name,cpu_ticks\n1,10,pytest,70000000\n2,11,research_batch,30000000\n3,12,pytest,20000000\n", encoding="utf-8")
        result = MOD.summarize(run)
        self.assertEqual(result["process_attribution"][0],
                         {"name": "pytest", "cpu_seconds": 9.0})
        self.assertEqual(result["process_attribution"][1],
                         {"name": "research_batch", "cpu_seconds": 3.0})
        # Real-ish system.csv: total 16 CPU-seconds, idle 5, game 4, external 7
        # => system 68.75%, game 25%, external 43.75%.
        lines = ["0,1,0,0,0,1000,1000,1000"]
        for i in range(1, 6):
            lines.append(f"{i*10000000},1,{i*50000000},{i*160000000},"
                         f"{i*40000000},{1000+i},{1000+i},{1000+i}")
        (run / "system.csv").write_text("\n".join(lines) + "\n", encoding="utf-8")
        system = MOD.load_system(run)
        self.assertAlmostEqual(system["system_cpu_pct"], 68.75, places=2)
        self.assertAlmostEqual(system["game_cpu_pct"], 25.0, places=2)
        self.assertAlmostEqual(system["external_cpu_pct"], 43.75, places=2)

    def test_p0_06_minus_fifty_percent_fps_blocks_performance_only(self):
        self._six_pairs(base_fps=100.0, cand_fps=50.0)
        result = self.summarize()
        scenario = result["controlled"]["scenarios"][0]
        fps = scenario["metrics"]["mean_fps"]
        self.assertEqual(fps["relative_mean_pct"], -50.0)
        self.assertEqual(fps["ci95_low_pct"], -50.0)
        self.assertEqual(fps["ci95_high_pct"], -50.0)
        self.assertEqual(fps["status"], "WORSE")
        self.assertEqual(fps["acceptance"], "REGRESSION")
        rel = result["reliability"]
        self.assertTrue(rel["reliability_acceptable"], rel["reliability_reasons"])
        self.assertTrue(rel["candidate_acceptable"], rel["candidate_reasons"])
        status = result["release"]
        self.assertTrue(status["evidence_complete"])
        self.assertTrue(status["reliability_acceptable"])
        self.assertFalse(status["performance_acceptable"])
        self.assertEqual(status["performance_status"], "REGRESSION")
        self.assertEqual(status["gameplay_parity"], "UNVERIFIED")
        self.assertFalse(status["release_acceptable"])
        self.assertTrue(any("REGRESSION" in r for r in status["performance_reasons"]),
                        status["performance_reasons"])

    def test_p0_06_uncertain_is_not_equivalence_or_acceptance(self):
        higher = True
        report = {"status": "NO_SIGNIFICANT_EFFECT", "ci95_low_pct": -3.0,
                  "ci95_high_pct": 3.0, "relative_mean_pct": 0.0}
        self.assertEqual(MOD._metric_acceptance(report, higher, 2.0), "INCONCLUSIVE")
        report = {"status": "WORSE", "ci95_low_pct": -1.5,
                  "ci95_high_pct": 1.5, "relative_mean_pct": -0.5}
        self.assertEqual(MOD._metric_acceptance(report, higher, 2.0), "ACCEPTABLE")
        report = {"status": "INSUFFICIENT_PAIRS", "ci95_low_pct": None,
                  "ci95_high_pct": None}
        self.assertEqual(MOD._metric_acceptance(report, higher, 2.0), "UNVERIFIED")
        lower_report = {"status": "WORSE", "ci95_low_pct": 6.0,
                        "ci95_high_pct": 9.0, "relative_mean_pct": 7.0}
        self.assertEqual(MOD._metric_acceptance(lower_report, False, 5.0), "REGRESSION")


if __name__ == "__main__":
    unittest.main()
