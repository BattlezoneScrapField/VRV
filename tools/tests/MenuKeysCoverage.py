#!/usr/bin/env python3
"""The menu keys' coverage (T-680), over every page file there is: the game's, VSR's and VRV's.

The keys work from the live control tree by class, so a page is covered when its
controls' classes are. This fails on a class nobody has decided about, on a flight
HUD root the keys would take, on a menu root the keys would refuse, and on anything
left of the old cfg keyboard.

MenuKeysCoverage.py <MenuKeysRules.h> <root> [<root>...]"""
import collections
import os
import re
import sys

PRESSED = {'BUTTON', 'LISTBOX', 'SLIDER', 'EDIT', 'CHECKLIST'}
# No key and no click of their own: they hold things, show things or tick, or are a part of a list.
PASSIVE = {'WINDOW', 'STATIC', 'TIMER', 'GAUGE', 'SQUAREGAUGE', 'LISTSLIDER', 'TITLEBAR'}
# Declared: the mouse only drags these to look around, nothing to press.
DRAG_ONLY = {'VIEWER'}
# The engine's flight panels, each under a root the rules leave alone.
HUD_CLASS = re.compile(r'^(COMMANDPANEL|GROUPPANEL|BASEPANEL|TEAMPANEL|INFOPANEL|FACTORYPANEL|WEAPONPANEL|STATUSPANEL|ACTIONPANEL|OBJECTIVE|SCRAP)')

TOKENS = re.compile(r'CreateControl\(\s*"([^"]*)"\s*,\s*"([^"]*)"\s*\)|"[^"\n]*"|[{}]', re.I)


def strip_comments(text):
    out, i = [], 0
    in_string = False
    while i < len(text):
        c = text[i]
        if in_string:
            out.append(c)
            if c == '"' or c == '\n':
                in_string = False
        elif c == '"':
            in_string = True
            out.append(c)
        elif text.startswith('//', i):
            n = text.find('\n', i)
            i = len(text) if n < 0 else n
            continue
        else:
            out.append(c)
        i += 1
    return ''.join(out)


def controls(text):
    """(root, name, class) of every control: the root is the one at the top level."""
    depth, root, found = 0, None, []
    for m in TOKENS.finditer(strip_comments(text)):
        t = m.group(0)
        if t == '{':
            depth += 1
        elif t == '}':
            depth = max(0, depth - 1)
        elif m.group(1) is not None:
            if depth == 0:
                root = m.group(1)
            found.append((root, m.group(1), m.group(2).upper()))
    return found


def hud_roots(path):
    text = open(path, encoding='utf-8').read()
    body = re.search(r'kHUD\[\]\s*=\s*\{(.*?)\};', text, re.S).group(1)
    return {n.lower() for n in re.findall(r'"([^"]+)"', body)}


def own_keys(root):
    r = root.lower()
    return r == 'satellitepanel' or r.startswith('edit') or r.startswith('vrveditor')


def main():
    hud = hud_roots(sys.argv[1])
    errors = []
    grand = collections.Counter()
    in_flight = collections.defaultdict(collections.Counter)
    files = 0
    for root_dir in sys.argv[2:]:
        counts = collections.Counter()
        pages = 0
        for folder, _, names in os.walk(root_dir):
            for name in names:
                if not name.lower().endswith('.cfg'):
                    continue
                path = os.path.join(folder, name)
                text = open(path, encoding='latin-1').read()
                if 'vrv-keys' in text or 'vrv_kb' in text or 'VrvKb' in text:
                    errors.append('%s: the old cfg keyboard is still here' % path)
                found = controls(text)
                if not found:
                    continue
                pages += 1
                lower = name.lower()
                flight = lower.startswith('bzgame_') or lower.startswith('vrv_runtime')
                shell = lower.startswith(('bzshell', 'vrv_shell', 'vrv_escape', 'bzescape'))
                for root, control, cls in found:
                    if cls in PRESSED or cls in PASSIVE or cls in DRAG_ONLY:
                        counts[cls] += 1
                    elif HUD_CLASS.match(cls):
                        counts['HUD ' + cls] += 1
                        if root and root.lower() not in hud:
                            errors.append('%s: %s holds %s, a flight panel, and the keys would take it' % (name, root, cls))
                    else:
                        errors.append('%s: %s has class %s, which nobody has decided about' % (name, control, cls))
                    if cls in PRESSED and root:
                        if shell and own_keys(root):
                            errors.append('%s: menu root %s would switch the keys off' % (name, root))
                        if shell and root.lower() in hud:
                            errors.append('%s: menu root %s counts as the flight HUD' % (name, root))
                        if flight:
                            in_flight[root][cls] += 1
        files += pages
        print('%s: %d page files, %d controls to press: %s' % (root_dir, pages, sum(counts[c] for c in PRESSED),
              ', '.join('%d %s' % (counts[c], c) for c in sorted(PRESSED))))
        print('  no key of their own: ' + ', '.join('%d %s' % (counts[k], k) for k in sorted(k for k in counts if k not in PRESSED)))
        grand.update(counts)
    print('flight and pause files, roots with something to press:')
    for root in sorted(in_flight):
        where = "HUD, keys stay the game's" if root.lower() in hud else ('own keys' if own_keys(root) else 'menu, keys work')
        print('  %-28s %-26s %s' % (root, where, dict(in_flight[root])))
    for e in errors:
        print('FAIL: ' + e)
    pressed = sum(grand[c] for c in PRESSED)
    print('%s: %d controls to press in %d page files, every class handled; %d viewers drag only' % (
        'FAIL' if errors else 'PASS', pressed, files, grand['VIEWER']))
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
