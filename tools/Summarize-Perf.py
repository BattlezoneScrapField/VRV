"""Run summary and paired (ABBA) comparison for the VRV map probe.

T-1114 Wave I (P0-03): promoted from the T-1112 evidence directory into
maintained tooling; reads the measurements the probe records.

Usage: python -I Summarize-Perf.py <dir-with-map-runs> [--pairs]

Every completed run (completed.txt) is listed; a run without completed.txt is
listed as INCOMPLETE with its reason (exit/log), never dropped silently.

Definitions (fixed, used everywhere below):
- Inclusive foreground frame time: every frame the engine presenting in the
  foreground class is included, long stalls included - no trimming.
  Frame metrics come from VRV's own frame CSV from 15 s into the capture.
- P50/P95/P99/P99.9: nearest-rank percentile of frame_ms (sorted index
  ceil(N*p)-1); the same definition the engine's "Perf window" line carries.
- 1 % low / 0.1 % low FPS: 1000 / mean(duration of the slowest 1 % / 0.1 %
  of frame times) - the same definition as the engine's "Perf window".
- Background, escape menu, transition, loading and unknown frames: counted
  separately from the engine's "Perf window" lines (presents and seconds).
- Focused metrics leave out frames within 0.5 s of a sample where the game
  was not the foreground window (an unfocused game draws about 9 FPS).
- Simulation TPS: mission DLL turns per second of foreground time (tps_fg)
  and per second of wall time (tps_wall) from the "Perf window" lines, and
  the mission DLL's own turn cost from the "Perf UI-watch" records;
  engine catch-ups are counted from the native log ("Updated N turns at once").
- Memory: peak working set, peak private bytes and peak virtual bytes of the
  game process from system.csv (one sample about every second).
- Build and run provenance: manifest.json (label, arm hashes, map identity,
  map mission DLL), loaded.json (the complete mission provenance decision).

--pairs: runs of one map are taken in launch order and paired as
consecutive (A,B) or (B,A) runs of the two arms named by manifest label
prefixes (first letter). Each pair gives a delta (B vs A, percent); the
summary reports the median, the spread and a two-sided sign test.
"""
import csv
import json
import math
import re
import statistics
import sys
from pathlib import Path

root = Path(sys.argv[1] if len(sys.argv) > 1 else '.')
want_pairs = '--pairs' in sys.argv

# T-1114 Wave III: the predefined measurement protocol. A run qualifies for a
# pair only when all of these hold; otherwise the run is rejected with its
# named reasons (the rejection receipt is the run's own files plus this row):
#   - COMPLETE: completed.txt exists (an incomplete capture is never a pass);
#   - provenance decision OK (mission DLL at the arm hash, map identity match);
#   - focus >= FOCUS_MIN_PCT: the game was the foreground window >= 95 % of the
#     probe samples (an unfocused game renders about 9 FPS);
#   - system CPU <= SYS_CPU_MAX_PCT: the rest of the machine was not saturated
#     by competing work (external load);
#   - 0 engine catch-ups ("Updated N turns at once" in the native log);
#   - 0 transition or escape-menu frames in the engine's Perf window records.
# Long gameplay stalls (>= 500 ms) are NOT rejected: they stay in the primary
# metrics (the 1 %/0.1 % low and P99/P99.9 include them by definition).
FOCUS_MIN_PCT = 95.0
SYS_CPU_MAX_PCT = 85.0


def qualification(row):
    """Predefined protocol: [] when the run qualifies, else the rejection codes."""
    if row.get('status') != 'COMPLETE':
        return ['INCOMPLETE']
    why = []
    prov = row.get('prov_ok')
    if prov not in (None, '', 'OK'):
        why.append('PROVENANCE_' + str(prov))
    fp = row.get('focus_pct')
    if fp is not None and fp < FOCUS_MIN_PCT:
        why.append(f'FOCUS_LOSS({fp})')
    sc = row.get('system_cpu_pct')
    if sc is not None and sc > SYS_CPU_MAX_PCT:
        why.append(f'EXTERNAL_LOAD({sc})')
    if (row.get('catchups') or 0) > 0:
        why.append(f'SIM_CATCHUP({row.get("catchups")})')
    if row.get('pw_trans_frames'):
        why.append('TRANSITION_FRAMES')
    if row.get('pw_esc_frames'):
        why.append('ESCAPE_FRAMES')
    return why


def ticks_to_s(t):
    return t / 1e7


def load_focus(run):
    """Unfocused intervals as (start_s, end_s) in UTC seconds from system.csv."""
    rows = []
    p = run / 'system.csv'
    if not p.exists():
        return rows, None, None, None, None, None, None
    lines = [l.split(',') for l in p.read_text(errors='ignore').splitlines() if l.strip()]
    lines = [l for l in lines if len(l) >= 6]
    focused = sum(1 for l in lines if l[1] == '1')
    cpu = []
    for a, b in zip(lines, lines[1:]):
        try:
            di = int(b[2]) - int(a[2])
            dt = (int(b[3]) - int(a[3]))
            if dt > 0:
                cpu.append(100.0 * (1.0 - di / dt))
        except ValueError:
            pass
    proc_cpu = None
    try:
        span = (int(lines[-1][0]) - int(lines[0][0]))
        used = int(lines[-1][4]) - int(lines[0][4])
        if span > 0:
            proc_cpu = 100.0 * used / span  # percent of one logical CPU
    except (ValueError, IndexError):
        pass
    peak = None
    try:
        peak = max(int(l[5]) for l in lines) / 1048576.0
    except ValueError:
        pass
    # T-1114 P0-03: columns 6/7 (private bytes, virtual bytes) are written by
    # the promoted probe; older runs without them leave these None.
    peak_private = None
    peak_virtual = None
    try:
        if all(len(l) >= 8 for l in lines):
            peak_private = max(int(l[6]) for l in lines) / 1048576.0
            peak_virtual = max(int(l[7]) for l in lines) / 1048576.0
    except ValueError:
        peak_private = peak_virtual = None
    # system.csv stamps are .NET UTC ticks (from 0001-01-01). An unfocused
    # sample stands for the whole span from the previous focused sample to the
    # next one (the probe samples about once a second and refocuses every 3 s).
    stamps = [int(l[0]) / 1e7 - 62135596800.0 for l in lines]
    for i, l in enumerate(lines):
        if l[1] != '0':
            continue
        a = stamps[i - 1] if i > 0 else stamps[i] - 2.0
        j = i + 1
        while j < len(lines) and lines[j][1] == '0':
            j += 1
        b = stamps[j] if j < len(lines) else stamps[i] + 2.0
        rows.append((a - 0.5, b + 0.5))
    return (rows, (100.0 * focused / len(lines) if lines else None),
            (statistics.mean(cpu) if cpu else None), proc_cpu, peak, peak_private, peak_virtual)


def metrics(times):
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
        'frames': n, 'seconds': round(total / 1000.0, 1),
        'mean_fps': round(n * 1000.0 / total, 1),
        'median_ms': round(statistics.median(s), 3),
        'p95_ms': round(pct(0.95), 3), 'p99_ms': round(pct(0.99), 3), 'p999_ms': round(pct(0.999), 3),
        'max_ms': round(s[-1], 1),
        'low1_fps': round(low(0.01), 1), 'low01_fps': round(low(0.001), 1),
        'over50ms': sum(1 for t in s if t >= 50.0), 'over100ms': sum(1 for t in s if t >= 100.0),
    }


PERF_WIN = re.compile(
    r'Perf window: wall (?P<wall>[\d.]+)s \(fg (?P<fg>[\d.]+)s esc (?P<esc>[\d.]+)s bg (?P<bg>[\d.]+)s trans (?P<trans>[\d.]+)s load (?P<load>[\d.]+)s unknown (?P<unknown>[\d.]+)s\), '
    r'presents fg (?P<pfg>\d+) esc (?P<pesc>\d+) bg (?P<pbg>\d+) trans (?P<ptrans>\d+) load (?P<pload>\d+) unknown (?P<punknown>\d+), '
    r'fg fps (?P<fps>[\d.]+), p50 (?P<p50>[\d.]+), p95 (?P<p95>[\d.]+), p99 (?P<p99>[\d.]+), p99\.9 (?P<p999>[\d.]+) ms, '
    r'1% low (?P<low1>[\d.]+) fps, 0\.1% low (?P<low01>[\d.]+) fps, '
    r'slowest 1% mean (?P<s1ms>[\d.]+) ms \((?P<s1fps>[\d.]+) fps\), slowest 0\.1% mean (?P<s01ms>[\d.]+) ms \((?P<s01fps>[\d.]+) fps\), '
    r'fg min (?P<fmin>[\d.]+) max (?P<fmax>[\d.]+) ms, long (?P<long>\d+) \(>=500ms included\), trimmed fg (?P<trimmed>\d+) \(<500ms only\), '
    r'turns (?P<turns>\d+) \((?P<tpsfg>[\d.]+) tps of fg time, (?P<tpswall>[\d.]+) tps of wall\), attr samples (?P<attr>\d+), '
    r'focus (?P<focus>\d+) esc (?P<escflag>\d+), world (?P<world>-?\d+), map (?P<map>.+?), build (?P<build>.+)$'
)


def perf_windows(log):
    """Parse the engine's own 10 s 'Perf window' records (foreground,
    background, transition, escape, loading, unknown frames; percentiles;
    1 %/0.1 % low; turns/TPS; world; map; build)."""
    out = []
    for line in log.splitlines():
        m = PERF_WIN.search(line)
        if not m:
            continue
        g = m.groupdict()
        for k in ('wall', 'fg', 'esc', 'bg', 'trans', 'load', 'unknown', 'fps', 'p50', 'p95', 'p99',
                  'p999', 'low1', 'low01', 'fmin', 'fmax', 'tpsfg', 'tpswall'):
            g[k] = float(g[k])
        for k in ('pfg', 'pesc', 'pbg', 'ptrans', 'pload', 'punknown', 'long', 'trimmed', 'turns',
                  'attr', 'focus', 'escflag', 'world'):
            g[k] = int(g[k])
        out.append(g)
    return out


def summarize(run):
    manifest = json.loads((run / 'manifest.json').read_text(encoding='utf-8-sig'))
    row = {'run': run.name, 'map': manifest.get('map'), 'label': manifest.get('label'),
           'arm': (manifest.get('label') or '?')[0], 'strategy': (manifest.get('strategy') or '')[:12]}
    if not (run / 'completed.txt').exists():
        why = []
        for name in ('exit.txt',):
            if (run / name).exists():
                why.append((run / name).read_text(errors='ignore').strip())
        log = run / 'VRV.log'
        if log.exists() and 'partial CSV' in log.read_text(errors='ignore'):
            why.append('partial capture (mission ended early)')
        row['status'] = 'INCOMPLETE ' + '; '.join(why)
        row['qual'] = 'REJECT:INCOMPLETE'
        return row
    row['status'] = 'COMPLETE'
    csvs = sorted(run.glob('VRV-performance-*.csv'))
    data = []
    with csvs[0].open(newline='') as f:
        for rec in csv.DictReader(f):
            try:
                data.append((int(rec['elapsed_us']), int(rec['frame_us'])))
            except (KeyError, ValueError):
                pass
    window = [(t, ft) for t, ft in data if t >= 15_000_000]
    row.update(metrics([ft / 1000.0 for _, ft in window]))
    # Focus: map capture time to UTC via the CSV's mtime (written at the end).
    unfocused, focus_pct, sys_cpu, proc_cpu, peak, peak_private, peak_virtual = load_focus(run)
    row['focus_pct'] = None if focus_pct is None else round(focus_pct, 1)
    row['system_cpu_pct'] = None if sys_cpu is None else round(sys_cpu, 1)
    row['process_cpu_pct_of_core'] = None if proc_cpu is None else round(proc_cpu, 1)
    row['peak_ws_mb'] = None if peak is None else round(peak, 1)
    row['peak_private_mb'] = None if peak_private is None else round(peak_private, 1)
    row['peak_virtual_mb'] = None if peak_virtual is None else round(peak_virtual, 1)
    if unfocused and window:
        end_utc = csvs[0].stat().st_mtime  # the CSV is written once, at the end of the capture
        start_utc = end_utc - data[-1][0] / 1e6
        keep = []
        for t, ft in window:
            at = start_utc + t / 1e6
            if not any(a <= at <= b for a, b in unfocused):
                keep.append(ft / 1000.0)
        focused = metrics(keep)
        row['focused'] = {k: focused.get(k) for k in ('frames', 'mean_fps', 'median_ms', 'p95_ms', 'p99_ms', 'p999_ms', 'low1_fps', 'low01_fps', 'over50ms')}
        row['unfocused_frames'] = len(window) - len(keep)
    gpu = []
    if (run / 'gpu.csv').exists():
        for line in (run / 'gpu.csv').read_text(errors='ignore').splitlines():
            try:
                gpu.append(float(line.split(',')[-1]))
            except ValueError:
                pass
    row['gpu_pct'] = round(statistics.mean(gpu), 1) if gpu else None
    # Simulation throughput and mission DLL turn cost.
    log = (run / 'VRV.log').read_text(errors='ignore') if (run / 'VRV.log').exists() else ''
    calls = [int(m.group(2)) for m in re.finditer(r'turn max ([\d.]+) ms in (\d+) call\(s\), total ([\d.]+) ms', log)]
    totals = [float(m.group(3)) for m in re.finditer(r'turn max ([\d.]+) ms in (\d+) call\(s\), total ([\d.]+) ms', log)]
    row['dll_turns'] = sum(calls)
    row['dll_turn_ms_per_turn'] = round(sum(totals) / sum(calls), 3) if sum(calls) else None
    native = sorted(run.glob('Battlezone*.log'))
    catchups = 0
    for n in native:
        catchups += len(re.findall(r'Updated \d+ turns at once', n.read_text(errors='ignore')))
    row['catchups'] = catchups
    m = re.search(r'Mesh build guard: (\d+) group and (\d+) edge builds', log)
    row['mesh_builds'] = f"{m.group(1)}+{m.group(2)}" if m else None
    # T-1114 P0-03: the engine's own 'Perf window' records separate foreground,
    # background, transition, escape and loading frames and carry TPS.
    windows = perf_windows(log)
    row['perf_windows'] = len(windows)
    if windows:
        wall = sum(w['wall'] for w in windows)
        fg = sum(w['fg'] for w in windows)
        row['pw_wall_s'] = round(wall, 1)
        row['pw_fg_s'] = round(fg, 1)
        row['pw_fg_fps'] = round(sum(w['pfg'] for w in windows) / fg, 1) if fg else None
        row['pw_bg_frames'] = sum(w['pbg'] for w in windows)
        row['pw_trans_frames'] = sum(w['ptrans'] for w in windows)
        row['pw_esc_frames'] = sum(w['pesc'] for w in windows)
        row['pw_load_frames'] = sum(w['pload'] for w in windows)
        row['pw_long'] = sum(w['long'] for w in windows)
        row['pw_tps_fg'] = round(sum(w['turns'] for w in windows) / fg, 1) if fg else None
        row['pw_tps_wall'] = round(sum(w['turns'] for w in windows) / wall, 1) if wall else None

        def med(key):
            return round(statistics.median([w[key] for w in windows]), 2)

        row['pw_p50'] = med('p50'); row['pw_p95'] = med('p95'); row['pw_p99'] = med('p99'); row['pw_p999'] = med('p999')
        row['pw_low1'] = med('low1'); row['pw_low01'] = med('low01')
        row['pw_world'] = windows[-1]['world']
        row['pw_map'] = windows[-1]['map']
        row['pw_build'] = windows[-1]['build']
    loaded = run / 'loaded.json'
    if loaded.exists():
        try:
            lj = json.loads(loaded.read_text(encoding='utf-8-sig'))
            row['prov_ok'] = (lj.get('decision') or {}).get('code', '')
            row['mission_dll'] = lj.get('mapMissionDll')
            row['map_sha'] = ((lj.get('mapIdentity') or {}).get('sha256') or '')[:12]
        except ValueError:
            pass
    q = qualification(row)
    row['qual'] = 'OK' if not q else 'REJECT:' + ';'.join(q)
    return row


runs = sorted([p for p in root.glob('map-*') if (p / 'manifest.json').exists()], key=lambda p: p.name.split('-')[-2])
rows = [summarize(r) for r in runs]
# Preserve the rejected runs' receipts next to the runs (the protocol decision
# and the numbers it rested on); nothing is deleted or hidden.
try:
    rejections = [{'run': r['run'], 'map': r.get('map'), 'label': r.get('label'),
                   'status': r.get('status'), 'qual': r.get('qual'),
                   'focus_pct': r.get('focus_pct'), 'system_cpu_pct': r.get('system_cpu_pct'),
                   'catchups': r.get('catchups'), 'pw_trans_frames': r.get('pw_trans_frames'),
                   'pw_esc_frames': r.get('pw_esc_frames')}
                  for r in rows if r.get('qual', 'OK') != 'OK']
    (root / 'protocol-rejections.json').write_text(json.dumps(rejections, indent=1), encoding='utf-8')
except OSError:
    pass
cols = ['map', 'label', 'status', 'frames', 'mean_fps', 'median_ms', 'p95_ms', 'p99_ms', 'p999_ms', 'low1_fps', 'low01_fps',
        'over50ms', 'max_ms', 'focus_pct', 'process_cpu_pct_of_core', 'system_cpu_pct', 'gpu_pct', 'peak_ws_mb',
        'peak_private_mb', 'peak_virtual_mb', 'dll_turns', 'dll_turn_ms_per_turn', 'catchups',
        'pw_fg_fps', 'pw_p50', 'pw_p99', 'pw_low1', 'pw_tps_fg', 'pw_bg_frames', 'pw_trans_frames', 'pw_world',
        'prov_ok', 'mission_dll', 'map_sha', 'qual']
print('| ' + ' | '.join(cols) + ' |')
print('|' + '---|' * len(cols))
for r in rows:
    print('| ' + ' | '.join(str(r.get(c, '')) for c in cols) + ' |')

if want_pairs:
    print()
    by_map = {}
    for r in rows:
        by_map.setdefault(r['map'], []).append(r)
    all_d = {'mean_fps': [], 'low1_fps': [], 'p99_ms': []}
    focused_d = {'mean_fps': [], 'low1_fps': [], 'p99_ms': []}
    for mp, rs in by_map.items():
        arms = sorted({r['arm'] for r in rs})
        if len(arms) != 2:
            continue
        a_arm, b_arm = arms
        i = 0
        while i + 1 < len(rs):
            x, y = rs[i], rs[i + 1]
            qx, qy = x.get('qual', 'OK'), y.get('qual', 'OK')
            if ({x['arm'], y['arm']} == {a_arm, b_arm} and x['status'] == y['status'] == 'COMPLETE'
                    and qx == 'OK' and qy == 'OK'):
                a, b = (x, y) if x['arm'] == a_arm else (y, x)
                d = {k: round(100.0 * (b[k] / a[k] - 1.0), 2) for k in all_d}
                for k in all_d:
                    all_d[k].append(d[k])
                fa, fb = a.get('focused') or {}, b.get('focused') or {}
                fd = {k: round(100.0 * (fb[k] / fa[k] - 1.0), 2) for k in all_d if fa.get(k) and fb.get(k)}
                for k, v in fd.items():
                    focused_d[k].append(v)
                print(f"pair {mp}: {a['label']} -> {b['label']}: FPS {d['mean_fps']:+.2f} %, 1% low {d['low1_fps']:+.2f} %, P99 {d['p99_ms']:+.2f} %"
                      f" | focused FPS {fd.get('mean_fps', float('nan')):+.2f} %, 1% low {fd.get('low1_fps', float('nan')):+.2f} %, P99 {fd.get('p99_ms', float('nan')):+.2f} %"
                      f" | focus {a.get('focus_pct')}/{b.get('focus_pct')} %, system CPU {a.get('system_cpu_pct')}/{b.get('system_cpu_pct')} %")
                i += 2
            else:
                if x['status'] != 'COMPLETE' or y['status'] != 'COMPLETE':
                    print(f"pair {mp}: not formed ({x['label']} {x['status']}, {y['label']} {y['status']})")
                elif qx != 'OK' or qy != 'OK':
                    print(f"pair {mp}: REJECTED by protocol ({x['label']} {qx}; {y['label']} {qy})")
                i += 1
    for k, v in [('all ' + k, v) for k, v in all_d.items()] + [('focused ' + k, v) for k, v in focused_d.items()]:
        if not v:
            continue
        better = sum(1 for d in v if (d > 0 if not k.endswith('p99_ms') else d < 0))
        n = len(v)
        tail = sum(math.comb(n, j) for j in range(0, min(better, n - better) + 1)) / 2 ** n
        print(f"{k}: {n} pairs, median {statistics.median(v):+.2f} %, min {min(v):+.2f}, max {max(v):+.2f}, "
              f"stdev {statistics.pstdev(v):.2f}, {better}/{n} better, sign test p={min(1.0, 2 * tail):.4f}")
print()
print('Definitions: inclusive foreground frame times (all frames in the capture, long stalls kept); '
      'P50/P95/P99/P99.9 = nearest-rank percentile of frame_ms (ceil(N*p)-1); '
      '1%/0.1% low = 1000 / mean(slowest 1%/0.1% frame durations); '
      'focused = frames outside +/-0.5 s of an unfocused probe sample; '
      'pw_* = engine "Perf window" 10 s records (fg/bg/trans/esc/load/unknown separate, TPS = DLL turns per second); '
      'tps_fg/pw_tps_fg = turns per second of foreground time.')
print('JSON=' + json.dumps(rows))
