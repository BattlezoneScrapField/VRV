"""Export bounded plain-file evidence bundles that New-VrvSourcePack.ps1 includes.

New-VrvSourcePack.ps1 excludes archives by extension (.zip/.gz/...) and files
over 8 MiB, so nested evidence ZIPs were absent from the audit source pack.
This script materialises the required raw evidence as ordinary .log/.csv/
.json/.txt files under docs/evidence and verifies each file is allowed.
Run from vrv/: python -I tools/Export-EvidenceBundle.py
"""
from __future__ import annotations
import argparse, hashlib, json, re, shutil, sys
from pathlib import Path

ALLOWED = {".log", ".csv", ".json", ".txt", ".md", ".sha256"}
MAX_BYTES = 8 * 1024 * 1024

def allowed(p: Path) -> bool:
    return p.suffix.lower() in ALLOWED and p.stat().st_size <= MAX_BYTES

def copy_file(src: Path, dst: Path):
    if not src.is_file():
        return None
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, dst)
    return dst

def export_campaign(camp: Path, dest: Path, summary: Path | None):
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True)
    # top-level plan and reports
    for p in sorted(camp.glob("*.json")):
        if p.is_file(): copy_file(p, dest / p.name)
    for p in sorted((camp / "attempts").glob("*.json")):
        copy_file(p, dest / "attempts" / p.name)
    run_keep = re.compile(r"^(VRV\.log|Battlezone.*\.log|VRV-performance-.*\.csv|system\.csv|processes\.csv|focus-log\.txt|manifest\.json|loaded\.json|exit\.txt|completed\.txt|settings\.json|modules\.csv)$")
    for d in sorted(p for p in camp.iterdir() if p.is_dir() and p.name.startswith("map-")):
        for f in sorted(d.iterdir()):
            if f.is_file() and run_keep.match(f.name):
                copy_file(f, dest / d.name / f.name)
    if summary and summary.is_file():
        copy_file(summary, dest / "summary.txt")
    return dest

def export_hunt(hunt_root: Path, dest: Path, summary: Path | None):
    if dest.exists():
        shutil.rmtree(dest)
    dest.mkdir(parents=True)
    for d in sorted(p for p in hunt_root.iterdir() if p.is_dir() and p.name.startswith("live-")):
        for f in sorted(d.iterdir()):
            if f.is_file() and f.name in ("VRV.log", "system.csv", "manifest.json", "options.json", "completed.txt"):
                copy_file(f, dest / d.name / f.name)
            elif f.is_file() and (f.name.startswith("VRV-performance-") and f.suffix.lower() == ".csv"):
                copy_file(f, dest / d.name / f.name)
        done = d / "signal" / "done.txt"
        if done.is_file(): copy_file(done, dest / d.name / "signal" / "done.txt")
    if summary and summary.is_file():
        copy_file(summary, dest / "hunt-summary.json")
    return dest

def verify(root: Path):
    bad = []
    files = 0; total = 0
    for p in sorted(root.rglob("*")):
        if not p.is_file(): continue
        files += 1; total += p.stat().st_size
        if not allowed(p):
            bad.append(f"{p.relative_to(root)} ({p.stat().st_size} bytes, {p.suffix})")
    return files, total, bad

def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=str(Path(__file__).resolve().parents[1]))
    args = ap.parse_args(argv)
    repo = Path(args.repo).resolve()
    ev = repo / "docs" / "evidence" / "SAIHANDOFF-XV"
    perf = repo / "build" / "performance"
    # Campaigns: preserve clean A/A and ABBA plain evidence. Originals stay in
    # build/performance/campaigns; nothing rerun.
    jobs = [
        ("aa-control", "campaign-20261217T173435Z-68be29cd", "aa13-summary.txt"),
        ("abba-candidate", "campaign-20261217T180814Z-fb508baf", "ab-summary.txt"),
    ]
    for name, cid, summary in jobs:
        src = perf / "campaigns" / cid
        if not src.is_dir():
            print(f"WARN missing campaign source {src}", file=sys.stderr); continue
        dest = ev / "campaigns" / name
        export_campaign(src, dest, perf / summary)
        # remove the old nested zip and top-level duplicate JSONs (now in dir)
        oldzip = ev / "campaigns" / (name + ".zip")
        if oldzip.exists(): oldzip.unlink()
        for f in (ev / "campaigns").glob(name + "-*.json"):
            f.unlink()
    if (perf / "hunt").is_dir():
        export_hunt(perf / "hunt", ev / "hunt-300s" / "runs", ev / "hunt-300s" / "hunt-summary.json")
        for z in (ev / "hunt-300s").glob("*.zip"):
            z.unlink()
    files, total, bad = verify(ev)
    print(f"evidence files={files} bytes={total} ({total/1048576:.2f} MiB) bad={len(bad)}")
    for b in bad[:20]: print("BAD", b, file=sys.stderr)
    return 1 if bad else 0

if __name__ == "__main__":
    raise SystemExit(main())
