"""Brings vacuum34's BZ1 User Interface into extras\\bzui, fixed for 2.0.185 (T-496).

BZ1 User Interface (Steam Workshop 3741883483, the owner's copy in
___vacuum34\\BZ1 User Interface) is the whole look of BZ1 for the menus and
the HUD, made for the game's CommunityPatch (2.0.205/206). VRV carries it for
its switch on the VRV Extras page (src/shared/Extras.h). In 2.0.185 the item
as published breaks or falls short in these ways, each found in the game:

- bzgame_base.cfg and bzgame_command.cfg: the base panel's lights are gauges
  on control.base.health1-3, variables 2.0.206 added. 2.0.185 stops at the
  first ("Var [control.base.health3] not found", Internal exception) when
  the base panel shows (F1). VRV's copy makes them 2.0.185's STATIC Light,
  which the game colours itself, in BZui's place and size.
- bzgame_init.cfg: the cockpit radar's camera (Play_CockpitRadarDist, Near,
  Far, FOV, Angle, CameraWidth, CameraHeight) is 2.0.206's; 2.0.185 draws
  the radar into its box, so a 550 x 550 box covered a quarter of the
  screen. The target view sat at TargetViewXDiff 1428 HUD units, off the
  screen at HUD scale 2 and somewhere else at each scale. VRV's copy (kLAYOUT)
  gives the radar a box that makes BZ1's ellipse at the bottom left and puts
  the target view at a share of the screen.
- bzgame_keys.cfg: the KeyName() table is 2.0.206's (keynames.cfg); 2.0.185
  answers each line with "Unknown command" on the console. Commented out.
  2.0.185's playback keys (Ctrl+R, Ctrl+P), which 2.0.206 dropped, stay.
- The shell's screens are 2.0.206's with BZui's changes. 2.0.185's own differ
  (the multiplayer pages' Friendly Fire, the chat buttons): BZui's changes
  from 2.0.206 are merged onto 2.0.185's screens (git merge-file); where they
  meet, the side named in kSIDE stays.

Left out: VRV's own screens (main menu, Instant Action, the unit warning, the
Options page VRV Menu writes; BZui's MAGENTA is its green, so they match),
the game's own files BZui carries unchanged or with other comments only
(2.0.185's multiplayer pages among them), and BZui's spare layouts the game
never loads (bzgame_*_<variant>.cfg). BZui's bzgame_init.cfg runs its
colour, cursor, font and sound files itself (2.0.206 runs them).

Usage: python Import-BZui.py <published addonAssets> <2.0.185 bz2r_res>
<2.0.206 bz2r_res> [<repo>]; the two bz2r_res are the game's files of each
version (BZDECOMP reference\\BZCC-2.0.185, reference\\BZCC-2.0.206.10).
Output: extras\\bzui (BZui's own folders) and extras\\bzui.tsv, a line a
published file: what became of it, its sha256 as published and as carried.
"""
import hashlib, os, re, shutil, subprocess, sys, tempfile

SKIP = {'bzshell.cfg', 'bzshell_instant.cfg', 'bzshell_multi_warn_unit.cfg', 'bzshell_option.cfg'}
# The HUD files BZui rewrote whole: as published, fixed below.
WHOLE = {'bzgame_base.cfg', 'bzgame_command.cfg', 'bzgame_group.cfg', 'bzgame_init.cfg', 'bzgame_weapon.cfg'}
INIT = {'bzgame_init_color.cfg', 'bzgame_init_cursor.cfg', 'bzgame_init_font.cfg', 'bzgame_init_sound.cfg'}
# Where BZui's change from 2.0.206 meets 2.0.185's own: which side stays.
# keys: BZui's (its own key table); scrap: BZui's black (2.0.185's line set
# state 3 twice); the multiplayer options: 2.0.185's, it has no team chat.
kSIDE = {'bzgame_keys.cfg': 'theirs', 'bzgame_scrap.cfg': 'theirs',
         'bzshell_multi_option.cfg': 'mine', 'bzshell_multi_clientoption.cfg': 'mine'}

# bzgame_init.cfg's layout for 2.0.185, measured in the game (T-496): the
# radar's ellipse is 0.9 of its box wide, its top 0.2 of the box down, and
# the box's bottom YDiff below the screen's; all in HUD units, so the HUD
# keeps its shape at every scale.
kLAYOUT = """// Default UI size/position. 2.0.185 has no cockpit radar camera
// (Play_CockpitRadarDist, Near, Far, FOV, Angle, CameraWidth, CameraHeight
// are 2.0.206's): it draws the radar into the box below, which gives BZ1's
// ellipse at the bottom left. Sizes and diffs are HUD units, so the layout
// keeps its shape at every HUD scale; the target view's place is a share of
// the screen (BZui's XDiff 1428 left it at a different place at each scale).
Cmd("gameprefs.Play_MapRadarHeight 196");
Cmd("gameprefs.Play_MapRadarWidth 196");
Cmd("gameprefs.Play_MapRadarXDiff 51");
Cmd("gameprefs.Play_MapRadarYDiff -8");

Cmd("gameprefs.Edit_MapRadarHeight 196");
Cmd("gameprefs.Edit_MapRadarWidth 196");
Cmd("gameprefs.Edit_MapRadarXDiff 0");
Cmd("gameprefs.Edit_MapRadarYDiff 0");

Cmd("gameprefs.Play_CockpitRadarHeight 240");
Cmd("gameprefs.Play_CockpitRadarWidth 305");
Cmd("gameprefs.Play_CockpitRadarXDiff 15");
Cmd("gameprefs.Play_CockpitRadarYDiff 10");

Cmd("gameprefs.TargetViewWidthMult 0.208");
Cmd("gameprefs.TargetViewHeightMult 0.22");
Cmd("gameprefs.TargetViewXMult 0.792");
Cmd("gameprefs.TargetViewXDiff -10");
Cmd("gameprefs.TargetViewYMult 0");
Cmd("gameprefs.TargetViewYDiff 60");
Cmd("game.teamcolors 2");

"""

LIGHT = re.compile(r'CreateControl\("Light", "GAUGE"\)\n(\s*)\{\n\s*ColorGroup\("HULLGAUGE"\);\n\s*Pos\(32, 6\);\n\s*Size\(135, 4\);\n'
                   r'\s*Orientation\("HORIZONTAL"\);\n\s*UseVar\("control\.base\.health\d"\);\n\s*Style\("INERT"\);\n'
                   r'\s*GaugeImage\("white\.tga", 0, 0, 32, 32\);\n(\s*)\}')


def index(root):
    m = {}
    for d, _, fs in os.walk(root):
        for f in fs:
            m.setdefault(f.lower(), os.path.join(d, f))
    return m


def text(path):
    return open(path, 'rb').read().decode('latin-1').replace('\r\n', '\n')


def crlf(t):
    return t.replace('\n', '\r\n').encode('latin-1')


def meaning(t):
    """A cfg's lines as the game reads them: no comment lines, no blank ones."""
    return [l.strip() for l in t.split('\n') if l.strip() and not l.strip().startswith('//')]


def sha(b):
    return hashlib.sha256(b).hexdigest()


def resolve(merged, side):
    out, state = [], None
    for line in merged.split('\n'):
        if line.startswith('<<<<<<< '):
            state = 'mine'
            continue
        if line == '=======' and state == 'mine':
            state = 'theirs'
            continue
        if line.startswith('>>>>>>> ') and state == 'theirs':
            state = None
            continue
        if state is None or state == side:
            out.append(line)
    return '\n'.join(out)


def merge(mine, base, theirs, tmp):
    files = []
    for name, t in (('mine', mine), ('base', base), ('theirs', theirs)):
        path = os.path.join(tmp, name)
        open(path, 'w', encoding='latin-1', newline='\n').write(t)
        files.append(path)
    r = subprocess.run(['git', 'merge-file', '-p'] + files, capture_output=True)
    if r.returncode < 0:
        raise SystemExit('git merge-file failed')
    return r.stdout.decode('latin-1'), r.returncode


def carry(path, low, rel, i185, i206, tmp):
    """The file's bytes for VRV and what became of it."""
    raw = open(path, 'rb').read()
    how = 'as published'
    if low.endswith('.cfg') and low in i185 and low in i206 and low not in WHOLE:
        theirs = text(path)
        t, conflicts = merge(text(i185[low]), text(i206[low]), theirs, tmp)
        if conflicts:
            if low not in kSIDE:
                raise SystemExit('%s: %d conflicts and no side' % (rel, conflicts))
            t = resolve(t, kSIDE[low])
            how = 'merged onto 2.0.185, %s side where they meet' % ('BZui\'s' if kSIDE[low] == 'theirs' else '2.0.185\'s')
        elif t != theirs:
            how = 'merged onto 2.0.185'
        if low == 'bzgame_keys.cfg':
            old = 'Bind("+ctrl G", "iface.screenshot");'
            if t.count(old) != 1:
                raise SystemExit('bzgame_keys.cfg: no screenshot key')
            t = t.replace(old, '// Playback controls (2.0.185)\nBind("+ctrl R", "playback.restart");\nBind("+ctrl P", "playback.stop");\n\n' + old)
            t, n = re.subn(r'(?m)^KeyName\(', '// KeyName(', t)
            if n != 29:
                raise SystemExit('bzgame_keys.cfg: %d KeyName lines' % n)
            how += '; 2.0.185 playback keys kept, KeyName() commented out'
        if how != 'as published':
            raw = crlf(t)
    if low in ('bzgame_base.cfg', 'bzgame_command.cfg'):
        t, n = LIGHT.subn(lambda m: 'CreateControl("Light", "STATIC")\n%s{\n%s    ColorGroup("WHITE");\n%s    Pos(32, 6);\n%s    Size(135, 4);\n%s    Style("INERT");\n%s}'
                          % ((m.group(1),) * 5 + (m.group(2),)), text(path))
        if n != 3:
            raise SystemExit('%s: %d base light gauges' % (rel, n))
        raw, how = crlf(t), 'fixed: base lights 2.0.185 STATIC Light (no control.base.health1-3)'
    if low == 'bzgame_init.cfg':
        t = text(path)
        start, end = t.index('// Default UI size/position'), t.index('Cmd("gameprefs.Play_CockpitRadarColorR')
        raw, how = crlf(t[:start] + kLAYOUT + t[end:]), 'fixed: radars and target view for 2.0.185 at every HUD scale'
    return raw, how


def main():
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    src, r185, r206 = sys.argv[1:4]
    repo = sys.argv[4] if len(sys.argv) > 4 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out, listing = os.path.join(repo, 'extras', 'bzui'), os.path.join(repo, 'extras', 'bzui.tsv')
    i185, i206, game = index(os.path.join(r185, 'config')), index(os.path.join(r206, 'config')), index(r185)
    if os.path.isdir(out):
        shutil.rmtree(out)
    lines, tmp, counts = [], tempfile.mkdtemp(), {}
    for d, _, fs in sorted(os.walk(src)):
        for f in sorted(fs, key=str.lower):
            path = os.path.join(d, f)
            rel = os.path.relpath(path, src).replace('\\', '/')
            low = f.lower()
            published = open(path, 'rb').read()
            raw = None
            if low in SKIP:
                how = 'left out: VRV\'s own screen'
            elif low in game and open(game[low], 'rb').read() == published:
                how = 'left out: the game\'s own file'
            elif low.endswith('.cfg') and low not in i185 and low not in INIT:
                how = 'left out: a spare layout the game never loads'
            else:
                raw, how = carry(path, low, rel, i185, i206, tmp)
            if raw is not None and low.endswith('.cfg') and low in i185 and meaning(raw.decode('latin-1').replace('\r\n', '\n')) == meaning(text(i185[low])):
                raw, how = None, 'left out: the game\'s own but for comments and blank lines'
            if raw is not None:
                dst = os.path.join(out, rel)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, 'wb').write(raw)
            lines.append('%s\t%s\t%s\t%s' % (rel, sha(published), sha(raw) if raw is not None else '-', how))
            counts[how] = counts.get(how, 0) + 1
    open(listing, 'w', encoding='ascii', newline='\n').write('path\tpublished sha256\tcarried sha256\twhat became of it\n' + ''.join(l + '\n' for l in lines))
    for k, v in sorted(counts.items()):
        print(v, k)


if __name__ == '__main__':
    main()
