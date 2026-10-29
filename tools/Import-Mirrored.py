"""Brings vacuum34's Mirrored UI into extras\\mirrored, fixed for 2.0.185 (T-504).

Mirrored UI (Steam Workshop 3716234543, the owner's copy in
___vacuum34\\Mirrored UI) moves the game's HUD to the other side: the base
panel, the command menu and the radars to the right, the group icons next to
the base panel, the objective box, the scoreboard and the weapons to the
left, hull and ammo in a horizontal bar at the bottom (Horizontal Gauge's),
the radar grey. It was made on the game's 2.0.206 files; VRV carries it for
the third choice of the BZ1 User Interface switch (src/shared/Extras.h: the
two looks replace the same files, so one switch keeps them apart). In
2.0.185 the item as published breaks or falls short in these ways:

- bzgame_init.cfg is 2.0.206's: it runs bzgame_init_color/cursor/font/
  sound.cfg, which 2.0.185 does not have (its colours, fonts and sounds are
  in bzgame_init.cfg itself). VRV's copy is 2.0.185's own bzgame_init.cfg
  with Mirrored UI's layout in place of the game's (kLAYOUT).
- The layout put both radars at XDiff 930 HUD units, at the right edge at
  HUD scale 2 only (at 1.0 it is the middle of the screen), and the cockpit
  radar's 300 x 280 box is sized for 2.0.206's radar camera; 2.0.185 draws
  the radar into its box. VRV's layout anchors the radars at the right edge
  (XMult 1) at every scale, the cockpit radar 2.0.185's own box mirrored.
- bzgame_base.cfg is 2.0.206's: its lights are gauges on
  control.base.health1-3, which 2.0.185 does not have (Internal exception
  when the base panel shows, as in BZ1 User Interface, T-496). VRV's copy is
  2.0.185's own base panel in Mirrored UI's order and places: Power, 3, 2,
  1, Nav, at the right.
- bzgame_command, group, info, scrap and stats.cfg: Mirrored UI's changes
  from 2.0.206 merged onto 2.0.185's files (git merge-file); where they meet,
  the side named in kSIDE stays.

bzgame_weapon.cfg (Horizontal Gauge's with the weapons at the left) and the
two textures (Horizontal Gauge's gauge1.dds, a grey radar rim) are carried
as published.

Usage: python Import-Mirrored.py <published addonAssets> <2.0.185 bz2r_res>
<2.0.206 bz2r_res> [<repo>] (BZDECOMP reference\\BZCC-2.0.185,
reference\\BZCC-2.0.206.10). Output: extras\\mirrored (Mirrored UI's own
folders) and extras\\mirrored.tsv, a line a published file: what became of
it, its sha256 as published and as carried.
"""
import importlib.util, os, re, shutil, sys, tempfile

_spec = importlib.util.spec_from_file_location('bzui', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'Import-BZui.py'))
bzui = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(bzui)
index, text, crlf, meaning, sha, resolve, merge = bzui.index, bzui.text, bzui.crlf, bzui.meaning, bzui.sha, bzui.resolve, bzui.merge

# As published: they work in 2.0.185 as they are (Horizontal Gauge's weapon
# panel is VRV's gauge switch, extras\gauge).
AS_PUBLISHED = {'bzgame_weapon.cfg', 'gauge1.dds', 'ihrad00.dds'}
# Where Mirrored UI's change from 2.0.206 meets 2.0.185's own: which side
# stays. command: Mirrored UI's places (2.0.206's widths with them, kept by
# the panels' rows of 230); scrap: Mirrored UI's grey (2.0.185's line set
# state 3 twice); stats: 2.0.185's, which has no backdrop behind the chat.
kSIDE = {'bzgame_command.cfg': 'theirs', 'bzgame_scrap.cfg': 'theirs', 'bzgame_stats.cfg': 'mine'}
# After the merge: the info panel keeps 2.0.185's width, that of its
# contents (2.0.206 widened both).
kAFTER = {'bzgame_command.cfg': [('\tPos(8, 9);\n\tGeom("RIGHT");\n\tSize(227, 47);\n', '\tPos(8, 9);\n\tGeom("RIGHT");\n\tSize(202, 47);\n')]}

# bzgame_init.cfg's layout for 2.0.185 (2.0.185's own last lines, 649 to
# 670, replaced): the game takes the screen's size times the mult plus the diff
# as the top-left corner and turns an item that would leave the screen to
# its right or bottom edge (GamePrefs.ini, HudTuner.h), so a mult of 1 puts
# a radar at the right edge at every HUD scale, the diff counted from there
# (seen in play: the cockpit radar's box 35 units in at HUD scale 1 and 2).
# Mirrored UI's map radar (196 x 196 at the bottom right), the game's cockpit
# radar box mirrored, the target view in pixels of the window at Mirrored
# UI's place, 20 higher (at 170 VRV's bar under it touched the objective box
# at HUD scale 2), the radar grey. Mirrored UI's game.teamcolors 2 is left
# out: 2.0.185 does not know the command when bzgame_init.cfg runs (the
# console's "Unknown command: 'game.teamcolors'" at every start, nothing set).
kLAYOUT = """// Default UI size/position: Mirrored UI's (VRV, T-504). The radars stand
// at the right edge at every HUD scale (XMult 1; Mirrored UI's XDiff 930 was
// the right edge at HUD scale 2 only). 2.0.185 draws the cockpit radar into
// its box: the game's own box, mirrored. The target view 20 pixels above
// Mirrored UI's, clear of the objective box.
Cmd("gameprefs.Play_MapRadarHeight 196");
Cmd("gameprefs.Play_MapRadarWidth 196");
Cmd("gameprefs.Play_MapRadarXMult 1.0");
Cmd("gameprefs.Play_MapRadarXDiff 0");
Cmd("gameprefs.Play_MapRadarYDiff 0");

Cmd("gameprefs.Edit_MapRadarHeight 128");
Cmd("gameprefs.Edit_MapRadarWidth 128");
Cmd("gameprefs.Edit_MapRadarXDiff -30");
Cmd("gameprefs.Edit_MapRadarYDiff 0");

Cmd("gameprefs.Play_CockpitRadarHeight 140");
Cmd("gameprefs.Play_CockpitRadarWidth 260");
Cmd("gameprefs.Play_CockpitRadarXMult 1.0");
Cmd("gameprefs.Play_CockpitRadarXDiff -35");
Cmd("gameprefs.Play_CockpitRadarYDiff 0");
// Cmd("gameprefs.Play_CockpitRadarXSIScale 0.75");  // Don't touch this, just the height/width/pos

Cmd("gameprefs.TargetViewWidthMult 0.25");
Cmd("gameprefs.TargetViewHeightMult 0.25");
Cmd("gameprefs.TargetViewXMult 0");
Cmd("gameprefs.TargetViewXDiff 170");
Cmd("gameprefs.TargetViewYMult 0");
Cmd("gameprefs.TargetViewYDiff 150");

Cmd("gameprefs.Play_CockpitRadarColorR 75");
Cmd("gameprefs.Play_CockpitRadarColorG 75");
Cmd("gameprefs.Play_CockpitRadarColorB 75");

"""

# bzgame_base.cfg: 2.0.185's buttons' places, Mirrored UI's order (Power,
# 3, 2, 1, Nav: 2.0.206 lines them up 5 units apart from Power's 38, in a
# panel of 232 at the right, Pos(5, 5)).
kBASE_PANEL = ('CreateControl("BasePanel", "STATIC")\n{\n\tPos(5, 5);\n\tSize(208, 54);\n',
               'CreateControl("BasePanel", "STATIC")\n{\n\tGeom("RIGHT");\n\tPos(5, 5);\n\tSize(232, 54);\n')
kBASE_BUTTONS = {'Nav': (45, 172), 'Base1': (90, 129), 'Base2': (130, 86), 'Base3': (170, 43)}


def mirror_base(t):
    if t.count(kBASE_PANEL[0]) != 1:
        raise SystemExit('bzgame_base.cfg: not 2.0.185\'s base panel')
    t = t.replace(*kBASE_PANEL)
    for name, (old, new) in kBASE_BUTTONS.items():
        head = 'CreateControl("%s", "BUTTON")\n\t{\n\t\tPos(%d, 0);\n' % (name, old)
        if t.count(head) != 1:
            raise SystemExit('bzgame_base.cfg: no button %s at %d' % (name, old))
        t = t.replace(head, 'CreateControl("%s", "BUTTON")\n\t{\n\t\tPos(%d, 0);\n' % (name, new))
    return t


def carry(path, low, rel, i185, i206, tmp):
    """The file's bytes for VRV and what became of it."""
    raw = open(path, 'rb').read()
    if low in AS_PUBLISHED:
        return raw, 'as published'
    if low == 'bzgame_init.cfg':
        t = text(i185[low])
        start = t.index('// Default UI size/position')
        if not t.rstrip().endswith('Cmd("gameprefs.TargetViewYDiff 60.0");'):
            raise SystemExit('bzgame_init.cfg: the layout is not 2.0.185\'s last lines')
        return crlf(t[:start] + kLAYOUT),'fixed: 2.0.185\'s bzgame_init.cfg with Mirrored UI\'s layout, the radars at the right edge at every HUD scale'
    if low == 'bzgame_base.cfg':
        return crlf(mirror_base(text(i185[low]))), 'fixed: 2.0.185\'s base panel (no control.base.health1-3) in Mirrored UI\'s order and places'
    if not (low.endswith('.cfg') and low in i185 and low in i206):
        raise SystemExit('%s: not a file VRV knows' % rel)
    theirs = text(path)
    t, conflicts = merge(text(i185[low]), text(i206[low]), theirs, tmp)
    how = 'merged onto 2.0.185'
    if conflicts:
        if low not in kSIDE:
            raise SystemExit('%s: %d conflicts and no side' % (rel, conflicts))
        t = resolve(t, kSIDE[low])
        how += ', %s side where they meet' % ('Mirrored UI\'s' if kSIDE[low] == 'theirs' else '2.0.185\'s')
    for old, new in kAFTER.get(low, []):
        if t.count(old) != 1:
            raise SystemExit('%s: no %r' % (rel, old))
        t = t.replace(old, new)
        how += '; the info panel 2.0.185\'s width'
    return crlf(t), how


def main():
    if len(sys.argv) < 4:
        raise SystemExit(__doc__)
    src, r185, r206 = sys.argv[1:4]
    repo = sys.argv[4] if len(sys.argv) > 4 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out, listing = os.path.join(repo, 'extras', 'mirrored'), os.path.join(repo, 'extras', 'mirrored.tsv')
    i185, i206 = index(os.path.join(r185, 'config')), index(os.path.join(r206, 'config'))
    if os.path.isdir(out):
        shutil.rmtree(out)
    lines, tmp, counts = [], tempfile.mkdtemp(), {}
    for d, _, fs in sorted(os.walk(src)):
        for f in sorted(fs, key=str.lower):
            path = os.path.join(d, f)
            rel = os.path.relpath(path, src).replace('\\', '/')
            low = f.lower()
            published = open(path, 'rb').read()
            raw, how = carry(path, low, rel, i185, i206, tmp)
            if low.endswith('.cfg') and low in i185 and meaning(raw.decode('latin-1').replace('\r\n', '\n')) == meaning(text(i185[low])):
                raise SystemExit('%s: 2.0.185\'s own after all' % rel)
            dst = os.path.join(out, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            open(dst, 'wb').write(raw)
            lines.append('%s\t%s\t%s\t%s' % (rel, sha(published), sha(raw), how))
            counts[how] = counts.get(how, 0) + 1
    open(listing, 'w', encoding='ascii', newline='\n').write('path\tpublished sha256\tcarried sha256\twhat became of it\n' + ''.join(l + '\n' for l in lines))
    for k, v in sorted(counts.items()):
        print(v, k)


if __name__ == '__main__':
    main()
