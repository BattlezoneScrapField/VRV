"""Writes docs\\iface\\GAMEPREFS.md: every setting of the game's GamePrefs.ini (T-494).

The engine 2.0.185 reads GamePrefs.ini once as it starts, then the profile's
addon\\LocalPrefs.ini over it (the file says so; VRV writes MaxColorFade there,
VrvPreferences.h). Its key names are not strings in battlezone2.exe (looked
for, none found: the engine hashes them), so the game's own GamePrefs.ini is
the inventory of what 2.0.185 reads. A few settings are also the engine's
gameprefs.* variables (docs\\iface\\catalogue.json): those the game reads
again while it runs, so a change shows at once. What VRV offers of each is
read from VRV's own tables: the Ctrl+. panel's rows (src\\shared\\HudTuner.h
kROWS, live) and its settings pages (src\\shared\\GamePrefs.h kLINES: the
view and team colours at once, the start-up settings into LocalPrefs.ini
from the next start).

Usage: python -I tools\\Get-GamePrefs.py <2.0.185 GamePrefs.ini> [<repo>]
(BZDECOMP reference\\BZCC-2.0.185\\bz2r_res\\config\\GamePrefs.ini).
"""
import json, os, re, sys

# GamePrefs.ini keys whose variable has another name.
kVAR_NAMES = {'Play_HistogramPosX': 'gameprefs.HistogramPosX', 'Play_HistogramPosY': 'gameprefs.HistogramPosY'}


def kind(value):
    v = value.strip().rstrip(';').strip()
    if v.lower() in ('true', 'false'):
        return 'bool'
    if re.fullmatch(r'"\s*\d+\s+\d+\s+\d+\s+\d+\s*"', v):
        return 'colour'
    if v.startswith('"'):
        return 'text'
    if re.fullmatch(r'-?0x[0-9a-fA-F]+|-?\d+', v):
        return 'integer'
    if re.fullmatch(r'-?\d*\.\d*f?', v):
        return 'float'
    return 'other'


def first_sentence(lines):
    text = ' '.join(l.strip() for l in lines).strip()
    text = re.sub(r'\s+', ' ', text)
    # A sentence ends at . ! ? before a space, not at e.g. or i.e.
    m = re.match(r'(.+?(?<!\be\.g)(?<!\bi\.e)[.!?])(\s|$)', text)
    out = m.group(1) if m else text
    return (out[:157] + '...') if len(out) > 160 else out


def parse(ini):
    """[(key, default, comment)]: a key's comment is the comment block above it
    (shared by the keys under one block), else its line's own."""
    out, block, gap = [], [], True
    for raw in ini:
        line = raw.rstrip()
        s = line.strip()
        if s.startswith('//'):
            body = s[2:].strip()
            if gap:
                block = []
            gap = False
            if body and not re.fullmatch(r'[-=*/ ]+', body):
                block.append(body)
            continue
        m = re.match(r'([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*?)\s*(?://\s*(.*))?$', s)
        if m:
            key, value, own = m.group(1), m.group(2), m.group(3)
            out.append((key, value.strip(), first_sentence(block) if block else (own or '').strip()))
            gap = True
            continue
        if not s:
            gap = True
    return out


def offered(repo):
    """{key or variable: what VRV offers}."""
    out = {}
    tuner = open(os.path.join(repo, 'src', 'shared', 'HudTuner.h'), encoding='latin-1').read()
    for m in re.finditer(r'\{ "([^"]+)", "([^"]+)", "(gameprefs\.[A-Za-z_]+)", (?:true|false)', tuner):
        out[m.group(3)] = 'Ctrl+. %s, live' % m.group(1)
    path = os.path.join(repo, 'src', 'shared', 'GamePrefs.h')
    if os.path.exists(path):
        prefs = open(path, encoding='latin-1').read()
        when = {'LIVE': 'at once', 'START': 'from the next start', 'TEAMS': 'at once (game.teamcolors)'}
        for m in re.finditer(r'\{ "([^"]+)", "([A-Za-z_][A-Za-z0-9_.]*)", k(?:NUMBER|CHOICE|SWITCH), k(LIVE|START|TEAMS|LOOK),', prefs):
            label, key, target = m.group(1), m.group(2), m.group(3)
            if target == 'LOOK':
                continue
            # The team colours' line is the game's TeamplayColors.
            out.setdefault('TeamplayColors' if key == 'teams.colours' else key, 'Ctrl+. %s, %s' % (label, when[target]))
    return out


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    ini_path = sys.argv[1]
    repo = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ini = open(ini_path, encoding='latin-1').read().splitlines()
    keys = parse(ini)
    cat = json.load(open(os.path.join(repo, 'docs', 'iface', 'catalogue.json'), encoding='utf-8'))
    variables = {}
    for e in cat['entries']:
        if e['name'].startswith('gameprefs.'):
            variables[e['name']] = '/'.join(k for k in e['kinds'] if k != 'command') or 'variable'
    vrv = offered(repo)
    rows, seen_vars = [], set()
    for key, value, what in keys:
        var = kVAR_NAMES.get(key, 'gameprefs.' + key)
        live = var if var in variables else ''
        if live:
            seen_vars.add(var)
        how = vrv.get(live) or vrv.get(key) or ''
        rows.append((key, value, kind(value), live, how, what))
    extra = sorted(v for v in variables if v not in seen_vars)
    n_live = sum(1 for r in rows if r[3])
    n_vrv = sum(1 for r in rows if r[4]) + sum(1 for v in extra if v in vrv)
    md = ['# GamePrefs of the engine 2.0.185', '',
          'Generated by `tools\\Get-GamePrefs.py` from the game\'s own `GamePrefs.ini` (2.0.185) and',
          '[catalogue.json](catalogue.json); edit the script, not this file.', '',
          'The engine reads `GamePrefs.ini` as it starts, then `<profile>\\addon\\LocalPrefs.ini` over it:',
          'a setting written there takes effect from the next start of the game. Settings that are also',
          'an engine variable (`gameprefs.*`) are read again while the game runs: setting the variable',
          '(`IFace_SetInteger/Float`, the console) changes them at once, until the next mission start runs',
          '`bzgame_init.cfg` again. The key names are not strings in `battlezone2.exe` (the engine hashes',
          'them), so this file is the inventory, not the exe.', '',
          '**%d settings**, **%d** of them live as a variable, **%d** more variables with no line in the file;' % (len(rows), n_live, len(extra)),
          '**%d** offered by VRV (*VRV* column: the GamePrefsSettings panel, Ctrl+. in play).' % n_vrv, '',
          'The HUD\'s colours (its `DefineColorGroup`s in `bzgame_init.cfg`) are not a GamePrefs setting.',
          'A control takes its group\'s colours as it is made, and the game makes its HUD as a mission',
          'starts, before the mission DLL: a group defined again changes only controls made after it',
          '(seen in play, T-494). VRV\'s *HUD colours* page projects the player\'s groups into',
          '`bzgame_init.cfg`, `bzgame_scrap.cfg` and `vrv_shell_colors.cfg` before their controls.',
          'The next mission and menu read them through `<profile>\\Runtime\\Colours` and the',
          'startup/trip overlays (`src\\shared\\GamePrefs.h`). Gauges (including scrap) default On;',
          'Gauges Off and Menus Off retain those parts\' original colours. Standard restores the',
          'original resource bytes; menu/editor returns preserve the saved palette. PLAY NOW and',
          'MPI NOW retain a native brightness pulse when a palette merges their original blink hues.', '',
          '| Setting | Default | Type | Live variable | VRV | What it does |', '| --- | --- | --- | --- | --- | --- |']
    for key, value, k, live, how, what in rows:
        v = value.replace('|', '\\|')
        md.append('| `%s` | `%s` | %s | %s | %s | %s |' % (key, v, k, '`%s`' % live if live else '', how, what.replace('|', '\\|')))
    if extra:
        md += ['', '## Variables with no line in GamePrefs.ini', '', '| Variable | Type | VRV |', '| --- | --- | --- |']
        for v in extra:
            md.append('| `%s` | %s | %s |' % (v, variables[v], vrv.get(v, '')))
    out = os.path.join(repo, 'docs', 'iface', 'GAMEPREFS.md')
    text = '\n'.join(md) + '\n'
    # Unchanged text is not written again: the suite's other scripts may be
    # reading the docs at the same time (T-651).
    try:
        with open(out, 'r', encoding='utf-8', newline='') as f:
            same = f.read() == text
    except OSError:
        same = False
    if not same:
        open(out, 'w', encoding='utf-8', newline='\n').write(text)
    print('%d settings, %d live, %d extra variables, %d offered: %s' % (len(rows), n_live, len(extra), n_vrv, out))


if __name__ == '__main__':
    main()
