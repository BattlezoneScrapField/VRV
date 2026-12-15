"""T-1112 §15 soak: frame time and memory per time window of one long run.

Usage: python Summarize-Soak.py <run dir> [window seconds, default 300]

Frames come from the VRV frame CSV (elapsed_us, frame_us); focus, process
working set and system CPU come from the probe's system.csv (.NET UTC ticks).
Each window reports all-frame and focused-frame metrics, so focus loss is not
read as degradation. The working-set trend is a least-squares slope over the
samples after the first two minutes of the mission.
"""
import contextlib
import csv
import importlib.util
import io
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('sp', here / 'Summarize-Perf.py')
sp = importlib.util.module_from_spec(spec)
sys_argv = sys.argv
sys.argv = [sys.argv[0]]  # Summarize-Perf reads argv at import
with contextlib.redirect_stdout(io.StringIO()):  # it prints its own summary at import
    spec.loader.exec_module(sp)
sys.argv = sys_argv

run = Path(sys.argv[1])
window = int(sys.argv[2]) if len(sys.argv) > 2 else 300
if not (run / 'completed.txt').exists():
    print(f'INCOMPLETE: {run.name} has no completed.txt')
    sys.exit(1)
csvs = sorted(run.glob('VRV-performance-*.csv'))
data = []
with csvs[0].open(newline='') as f:
    for rec in csv.DictReader(f):
        try:
            data.append((int(rec['elapsed_us']), int(rec['frame_us'])))
        except (KeyError, ValueError):
            pass
unfocused, focus_pct, sys_cpu, proc_cpu, peak, peak_private, peak_virtual = sp.load_focus(run)
end_utc = csvs[0].stat().st_mtime
start_utc = end_utc - data[-1][0] / 1e6

lines = [l.split(',') for l in (run / 'system.csv').read_text(errors='ignore').splitlines() if l.strip()]
lines = [l for l in lines if len(l) >= 6]
ws = []  # (seconds from capture start, MB)
for l in lines:
    try:
        at = int(l[0]) / 1e7 - 62135596800.0 - start_utc
        ws.append((at, int(l[5]) / 1048576.0))
    except ValueError:
        pass

print(f'run {run.name}: {len(data)} frames over {data[-1][0] / 1e6:.0f} s, focus {focus_pct:.1f} %, '
      f'system CPU {sys_cpu:.1f} %, peak working set {peak:.1f} MB')
print('| window | frames | mean FPS | median ms | P99 ms | 1 % low | focused mean FPS | focused P99 ms | focused % | working set MB |')
print('|---|---|---|---|---|---|---|---|---|---|')
t0 = 15_000_000
end = data[-1][0]
w = 0
rows = []
while t0 + w * window * 1_000_000 < end:
    a = t0 + w * window * 1_000_000
    b = a + window * 1_000_000
    chunk = [(t, ft) for t, ft in data if a <= t < b]
    if len(chunk) < 100:
        break
    allm = sp.metrics([ft / 1000.0 for _, ft in chunk])
    keep = [ft / 1000.0 for t, ft in chunk
            if not any(x <= start_utc + t / 1e6 <= y for x, y in unfocused)]
    fm = sp.metrics(keep) if keep else {}
    wsw = [m for s, m in ws if a / 1e6 <= s < b / 1e6]
    wsm = sum(wsw) / len(wsw) if wsw else float('nan')
    if b <= end:
        rows.append((a, allm, fm, wsm))
    tag = '' if b <= end else ' (partial)'
    print(f"| {a / 1e6:.0f}-{min(b, end) / 1e6:.0f} s{tag} | {allm['frames']} | {allm['mean_fps']} | {allm['median_ms']} | {allm['p99_ms']} | "
          f"{allm['low1_fps']} | {fm.get('mean_fps', '-')} | {fm.get('p99_ms', '-')} | {100.0 * len(keep) / len(chunk):.1f} | {wsm:.1f} |")
    w += 1

pts = [(s, m) for s, m in ws if s >= 120.0]
if len(pts) >= 3:
    n = len(pts)
    mx = sum(s for s, _ in pts) / n
    my = sum(m for _, m in pts) / n
    sxx = sum((s - mx) ** 2 for s, _ in pts)
    sxy = sum((s - mx) * (m - my) for s, m in pts)
    slope = sxy / sxx * 60.0 if sxx else 0.0
    first = [m for s, m in pts[: max(1, n // 10)]]
    last = [m for s, m in pts[-max(1, n // 10):]]
    print(f'working set after 120 s: {n} samples, slope {slope:+.3f} MB/min, '
          f'first tenth {sum(first) / len(first):.1f} MB, last tenth {sum(last) / len(last):.1f} MB')
if len(rows) >= 2:
    f0, f1 = rows[0][2], rows[-1][2]
    if f0 and f1:
        print(f"focused mean FPS first window {f0['mean_fps']} -> last window {f1['mean_fps']}; "
              f"focused P99 {f0['p99_ms']} -> {f1['p99_ms']} ms")
