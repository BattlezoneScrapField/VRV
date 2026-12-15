"""T-1112: fold sample_stack.py output ("EIP | caller ; caller ...") into
exclusive and inclusive rankings. Engine addresses are folded into functions of
.freebuff/public-port-185/functions.tsv (absolute at base 0xde0000); mission
DLL frames keep their symbol; other modules fold to the module name.
Inclusive counts each function at most once per sample, so recursion and the
scanner's duplicate stack words do not inflate it. Stack callers are heuristic
(stack words that follow a call), so inclusive numbers are an upper bound.

usage: python -I Fold-Stacks.py samples.txt [samples.txt ...] [--top N]
"""
import bisect
import collections
import re
import sys
from pathlib import Path

# T-1114: promoted to vrv/tools; the function table lives in the workspace
# .freebuff tree, so search the script ancestors for it.
root = next((p for p in Path(__file__).resolve().parents if (p / ".freebuff/public-port-185/functions.tsv").is_file()), None)
if root is None: raise SystemExit("functions.tsv not found; pass the workspace root")
starts, sizes = [], []
for line in (root / ".freebuff/public-port-185/functions.tsv").read_text().splitlines():
    parts = line.split("\t")
    if len(parts) >= 3:
        starts.append(int(parts[0], 16) - 0xDE0000)
        sizes.append(int(parts[1]))
order = sorted(range(len(starts)), key=starts.__getitem__)
starts = [starts[i] for i in order]
sizes = [sizes[i] for i in order]


def fold(frame):
    frame = frame.strip()
    m = re.fullmatch(r"battlezone2\.exe\+0x([0-9a-f]+)", frame, re.I)
    if m:
        rva = int(m[1], 16)
        i = bisect.bisect_right(starts, rva) - 1
        if i >= 0 and rva < starts[i] + max(sizes[i], 1):
            return "exe:%06x" % starts[i]
        return "exe:?%05x" % (rva >> 8 << 8)
    if "!" in frame:
        return frame
    m = re.fullmatch(r"([^+\s]+)\+0x[0-9a-f]+", frame, re.I)
    return m[1] if m else frame or "?"


def module(name):
    if name.startswith("exe:"):
        return "battlezone2.exe"
    return name.split("!", 1)[0]


args = [a for a in sys.argv[1:] if not a.startswith("--")]
top = 30
if "--top" in sys.argv:
    top = int(sys.argv[sys.argv.index("--top") + 1])
    args = [a for a in args if a != str(top)]
exclusive = collections.Counter()
inclusive = collections.Counter()
modules = collections.Counter()
mission_incl = collections.Counter()
total = 0
for path in args:
    for line in Path(path).read_text(errors="replace").splitlines():
        if " | " not in line:
            continue
        head, _, tail = line.partition(" | ")
        frames = [fold(head)] + [fold(c) for c in tail.split(" ; ") if c.strip() and c.strip() != "?"]
        total += 1
        exclusive[frames[0]] += 1
        modules[module(frames[0])] += 1
        for name in set(frames):
            inclusive[name] += 1
        if any(module(f).lower() in ("strategy02.dll", "vrvprepare.dll") for f in frames):
            mission_incl["any VRV frame on stack"] += 1
print(f"{total} samples (main thread)")
print("\n## Exclusive by module")
for name, n in modules.most_common(12):
    print(f"{n:6} {100 * n / total:5.1f} %  {name}")
print(f"\nany VRV frame on stack (inclusive upper bound): "
      f"{mission_incl['any VRV frame on stack']} = "
      f"{100 * mission_incl['any VRV frame on stack'] / max(total, 1):.1f} %")
print(f"\n## Exclusive top {top}")
for name, n in exclusive.most_common(top):
    print(f"{n:6} {100 * n / total:5.1f} %  {name}")
print(f"\n## Inclusive top {top} (VRV symbols and engine functions)")
for name, n in inclusive.most_common(top):
    print(f"{n:6} {100 * n / total:5.1f} %  {name}")
print(f"\n## Inclusive VRV symbols top {top}")
for name, n in [(k, v) for k, v in inclusive.most_common() if "!" in k][:top]:
    print(f"{n:6} {100 * n / total:5.1f} %  {name}")
