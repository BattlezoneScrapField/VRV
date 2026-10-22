"""Writes the Alt jet's HUD (mod/Data/Config/Game): vrv_jet_hud.cfg and its
segment textures vrv_jet_seg<N>.dds / vrv_jet_back<N>.dds.

The game draws its hull and ammo gauge itself, a half ring of flat segments
(bz2r_res HUD/gauge.dds is only a white 64 x 64 tile), so there is no sprite
to cut a piece from. This draws VRV's own band in the same shape: measured
in play at 1920 x 1080 (owner's screenshots 2026-10-22). Screenshots of
the game's window differ in where its client area sits, so the gauge is
measured in a shot that also shows an earlier band, whose HUD units are
known: the gauge is an ellipse ring centred 277 px left of the right edge
and 89.5 px above the bottom, the ammo half's outer edge 137 x 77 px (the
corners of its flat segments up to 4.4 % beyond), its separators about
every eight to ten degrees of the ellipse's angle (0 straight down, 90 to
the left), its top at 92. (A first measure, on a shot with the owner's
marks over the edge, had the arc too small: the band ran into it at the
bottom and out of it at the top.)
The band lies just outside that edge, split as the ammo arc is; a dark
segment shows where it is, a faint yellow one over it fills from the bottom
up as the cooldown runs, and all turn full yellow once the jet is ready
(UnitOrders::JetHud). HUD units are two pixels each at
1080 lines, anchored like the game's StatusPanel (RIGHT, BOTTOM). Python
standard library only.

    python tools/New-JetHud.py
"""
import math
import os
import struct

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "mod", "Data", "Config", "Game")
# The container: 260 x 120 units at the bottom right, 520 x 240 px.
BOX_W, BOX_H = 260, 120
PX = 2  # pixels per unit at 1080 lines
LEFT, TOP = 1920 - BOX_W * PX, 1080 - BOX_H * PX
CX, CY = 1643.0, 990.5           # ring centre, px
RX, RY = 137.0, 77.25            # the ellipse the ammo arc's outer edge is measured against
# The edge as a factor of that ellipse by the angle t in degrees: the outer
# side of the arc's blue (the upper envelope of its flat segments), measured
# in two shots registered on the earlier bands they show, each placed to the
# pixel by its HUD units: below 39 degrees a full-size shot (0.3.14 test
# build 88bfee5), above it a fourfold zoom of the top (10f93f2), which agree
# at 39 to 42 degrees. Cubic fit within half a pixel: 1.008 at the bottom,
# 1.04 at 60 to 70 degrees, 1.01 at the top. A plain ellipse left the band's
# tip 3 to 4 px off the arc at the top, a fit from a shot registered less
# exactly ran it 2 to 4 px into the arc there (seen in the zoom).
EDGE = (-3.3324901e-07, 3.33624274e-05, -0.000257886512, 1.00836606)
BAND = (1.5, 7.5)                # band from / to, px out from the edge along its normal
EDGES = [0.0, 9.8, 20.1, 30.0, 39.5, 48.8, 57.8, 66.2, 74.7, 82.6, 90.0]  # degrees
GAP = 0.6                        # degrees left open at each separator
# A charging segment is a faint yellow, every segment the full one once the
# jet is ready: readiness seen at a glance, from the corner of the eye.
LIT = (255, 160, 40, 235)
DIM = (220, 175, 60, 110)
BACK = (0, 0, 0, 150)
SUPER = 4                        # supersamples per pixel and axis

# The shield (UnitOrders::ShieldHud): a thinner band along the hull gauge's
# outer edge (its green arc, from the ring's left to its top, 90 to 180
# degrees), measured in two 1:1 shots of a 1914 x 1055 client (the gauge sits
# at the bottom right, so the ring centre moves by the client's size); cubic
# fit within one pixel: 1.01 of the ellipse at the left, 0.82 at the top.
# Purple, lit for what is left; dim while a broken one recharges.
SHIELD_EDGE = (2.39922151e-07, -8.36257366e-05, 0.00684147558, 0.905314921)
SHIELD_BAND = (1.5, 4.5)
SHIELD_EDGES = [90.0 + 9.0 * i for i in range(11)]
SHIELD_LIT = (175, 70, 255, 230)
SHIELD_DIM = (140, 80, 210, 110)
SHIELD_BACK = (0, 0, 0, 120)
# The target's shield: a bar of ten under the reticle, 5 x 2 units a segment.
TARGET_SEG = (5, 2)
TARGET_GAP = 1
TARGET_BELOW = 22                # units under the screen's centre


def edge(t, coefficients=EDGE):
    """An arc's outer edge at angle t (degrees), px: the ammo arc's by default."""
    k = ((coefficients[0] * t + coefficients[1]) * t + coefficients[2]) * t + coefficients[3]
    a = math.radians(t)
    return CX - RX * k * math.sin(a), CY + RY * k * math.cos(a)


def offset(t, d, coefficients=EDGE):
    """The point d px out from the edge at t, along the edge's normal."""
    x0, y0 = edge(t - 0.05, coefficients)
    x1, y1 = edge(t + 0.05, coefficients)
    x, y = edge(t, coefficients)
    tx, ty = x1 - x0, y1 - y0
    n = math.hypot(tx, ty)
    nx, ny = ty / n, -tx / n  # outward: away from the ring's centre
    if (x - CX) * nx + (y - CY) * ny < 0:
        nx, ny = -nx, -ny
    return x + d * nx, y + d * ny


def polygon(a0, a1, steps=24, coefficients=EDGE, band=BAND):
    inner = [offset(a0 + (a1 - a0) * i / steps, band[0], coefficients) for i in range(steps + 1)]
    outer = [offset(a1 - (a1 - a0) * i / steps, band[1], coefficients) for i in range(steps + 1)]
    return inner + outer


def inside(poly, x, y):
    hit = False
    j = len(poly) - 1
    for i in range(len(poly)):
        xi, yi = poly[i]
        xj, yj = poly[j]
        if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi) + xi:
            hit = not hit
        j = i
    return hit


def segment(a0, a1, coefficients=EDGE, band=BAND):
    """Pixel box (left, top, width, height), even and unit-aligned, and coverage rows."""
    poly = polygon(a0, a1, 24, coefficients, band)
    xs = [p[0] for p in poly]
    ys = [p[1] for p in poly]
    left = int(math.floor(min(xs) / PX)) * PX
    top = int(math.floor(min(ys) / PX)) * PX
    right = int(math.ceil(max(xs) / PX)) * PX
    bottom = int(math.ceil(max(ys) / PX)) * PX
    w, h = right - left, bottom - top
    cover = []
    for py in range(h):
        row = []
        for px in range(w):
            n = 0
            for sy in range(SUPER):
                for sx in range(SUPER):
                    if inside(poly, left + px + (sx + 0.5) / SUPER, top + py + (sy + 0.5) / SUPER):
                        n += 1
            row.append(n / float(SUPER * SUPER))
        cover.append(row)
    return left, top, w, h, cover


def dds(path, w, h, cover, colour):
    """Uncompressed 32-bit DDS (B, G, R, A bytes), alpha from coverage."""
    header = [124, 0x100F, h, w, w * 4, 0, 1] + [0] * 11 + [32, 0x41, 0, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, -16777216, 0x1000, 0, 0, 0, 0]
    data = bytearray(b"DDS ")
    for v in header:
        data += struct.pack("<i", v)
    r, g, b, a = colour
    for row in cover:
        for c in row:
            data += bytes((b, g, r, int(round(a * c))))
    with open(path, "wb") as f:
        f.write(data)


def main():
    os.makedirs(OUT, exist_ok=True)
    lines = [
        "// VRV: the jet's HUD by the hull and ammo gauge (UnitOrders::JetHud).",
        "// Generated by vrv\\tools\\New-JetHud.py - edit that script, not this file.",
        "//",
        'CreateControl("VrvJetHud", "STATIC")',
        "{",
        '\tGeom("RIGHT", "BOTTOM");',
        "\tPos(0, 0);",
        "\tSize(%d, %d);" % (BOX_W, BOX_H),
        '\tStyle("TRANSPARENT");',
    ]
    for k in range(len(EDGES) - 1):
        left, top, w, h, cover = segment(EDGES[k] + GAP, EDGES[k + 1] - GAP)
        n = k + 1
        dds(os.path.join(OUT, "vrv_jet_back%d.dds" % n), w, h, cover, BACK)
        dds(os.path.join(OUT, "vrv_jet_dim%d.dds" % n), w, h, cover, DIM)
        dds(os.path.join(OUT, "vrv_jet_seg%d.dds" % n), w, h, cover, LIT)
        pos = ((left - LEFT) // PX, (top - TOP) // PX, w // PX, h // PX)
        lines.append('\tCreateControl("Back%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, %d); Size(%d, %d); Image("vrv_jet_back%d.tga"); }' % ((n,) + pos + (n,)))
        lines.append('\tCreateControl("Dim%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, %d); Size(%d, %d); Image("vrv_jet_dim%d.tga"); }' % ((n,) + pos + (n,)))
        lines.append('\tCreateControl("Seg%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, %d); Size(%d, %d); Image("vrv_jet_seg%d.tga"); }' % ((n,) + pos + (n,)))
    lines += [
        '\tCreateControl("Wait", "STATIC") { ColorGroup("COMMANDTEXT"); Pos(10, 106); Size(55, 12); Style("TRANSPARENT"); JustifyText("RIGHT"); Font("MEDIUM"); Text("JET %d"); UseVar("vrv.jet.wait"); }',
        '\tCreateControl("Ready", "STATIC") { ColorGroup("HULLGAUGE"); Pos(10, 106); Size(55, 12); Style("TRANSPARENT"); JustifyText("RIGHT"); Font("MEDIUM"); Text("JET"); }',
        "}",
    ]
    with open(os.path.join(OUT, "vrv_jet_hud.cfg"), "w", newline="\r\n") as f:
        f.write("\n".join(lines) + "\n")
    print("Wrote vrv_jet_hud.cfg and %d segments to %s" % (len(EDGES) - 1, OUT))
    shield()


def shield():
    """vrv_shield_hud.cfg: the player's band along the hull arc and the target's bar."""
    lines = [
        "// VRV: the shields' HUD (UnitOrders::ShieldHud): the player's own along the hull",
        "// gauge, the target's under the reticle.",
        "// Generated by vrv\\tools\\New-JetHud.py - edit that script, not this file.",
        "//",
        'CreateControl("VrvShieldHud", "STATIC")',
        "{",
        '\tGeom("RIGHT", "BOTTOM");',
        "\tPos(0, 0);",
        "\tSize(%d, %d);" % (BOX_W, BOX_H),
        '\tStyle("TRANSPARENT");',
    ]
    for k in range(len(SHIELD_EDGES) - 1):
        left, top, w, h, cover = segment(SHIELD_EDGES[k] + GAP, SHIELD_EDGES[k + 1] - GAP, SHIELD_EDGE, SHIELD_BAND)
        n = k + 1
        dds(os.path.join(OUT, "vrv_shield_back%d.dds" % n), w, h, cover, SHIELD_BACK)
        dds(os.path.join(OUT, "vrv_shield_dim%d.dds" % n), w, h, cover, SHIELD_DIM)
        dds(os.path.join(OUT, "vrv_shield_seg%d.dds" % n), w, h, cover, SHIELD_LIT)
        pos = ((left - LEFT) // PX, (top - TOP) // PX, w // PX, h // PX)
        for kind in ("Back", "Dim", "Seg"):
            lines.append('\tCreateControl("%s%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, %d); Size(%d, %d); Image("vrv_shield_%s%d.tga"); }' %
                         ((kind, n) + pos + (kind.lower(), n)))
    lines.append("}")
    # The target's bar: one texture a state, every segment alike.
    w, h = TARGET_SEG[0] * PX, TARGET_SEG[1] * PX
    full = [[1.0] * w for _ in range(h)]
    dds(os.path.join(OUT, "vrv_shield_bar_back.dds"), w, h, full, SHIELD_BACK)
    dds(os.path.join(OUT, "vrv_shield_bar_seg.dds"), w, h, full, SHIELD_LIT)
    width = 10 * TARGET_SEG[0] + 9 * TARGET_GAP
    lines += [
        'CreateControl("VrvShieldTarget", "STATIC")',
        "{",
        '\tGeom("HCENTRE", "VCENTRE");',
        "\tPos(0, %d);" % TARGET_BELOW,
        "\tSize(%d, %d);" % (width, TARGET_SEG[1]),
        '\tStyle("TRANSPARENT");',
    ]
    for i in range(10):
        x = i * (TARGET_SEG[0] + TARGET_GAP)
        lines.append('\tCreateControl("Back%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, 0); Size(%d, %d); Image("vrv_shield_bar_back.tga"); }' %
                     (i + 1, x, TARGET_SEG[0], TARGET_SEG[1]))
        lines.append('\tCreateControl("Seg%d", "STATIC") { ColorGroup("WHITE"); Pos(%d, 0); Size(%d, %d); Image("vrv_shield_bar_seg.tga"); }' %
                     (i + 1, x, TARGET_SEG[0], TARGET_SEG[1]))
    lines.append("}")
    with open(os.path.join(OUT, "vrv_shield_hud.cfg"), "w", newline="\r\n") as f:
        f.write("\n".join(lines) + "\n")
    print("Wrote vrv_shield_hud.cfg, %d band segments and the target's bar to %s" % (len(SHIELD_EDGES) - 1, OUT))


if __name__ == "__main__":
    main()
