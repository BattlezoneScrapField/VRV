"""Research reader of BZCC baked meshes (.msh, DOCB version 1): the node
hierarchy at the file's tail (docs/WRECK_SPLIT.md). Reads, never writes.

Usage: python Read-DocbMesh.py <folder or .msh> ...   (counts, failures)

The hierarchy is the file's tail and ends with END (f147bbe3). A node: its
name (u16 length with the 0, the name, a 0), u32 index, u32 1, 4 flag bytes,
a 4x4 local matrix (16 f32), vertex colours (u32 count, 4 bytes each, none
on craft), collision planes (u32 count, 4 f32 each, one a triangle),
vertices (u32 count, 8 f32 each: position, normal, uv) and groups (u32
count; a node without any has one more u32, 0). A group: u32 first vertex,
vertex count, index count and first triangle (the first u32 is the node's
index in the files read, not a vertex), then MAT (3e510997: name, 17
f32: diffuse 4, specular 4, power, emissive 4, ambient 4) and TEX records
(0bfc5179: name, 8 bytes). The node's groups share one u16 index buffer
after the last group (IDX 3f510997 and a u32 count; some packs' meshes have
no IDX tag); a group's vertices follow the previous group's and its indices
count from its own first vertex. A node's planes are one per triangle, in
index buffer order. The game draws this hierarchy; the copy of the model
between the root box and it (positions, normals, UVs, colours, faces, per
node parts, face planes, then bind matrices) is not drawn (tested in play). Then its children: CHILD (ee514cf7) and a node, or NONE
(64b83ea9); a child is followed by SIBLING (800899b8) and a node, or NONE.
The root has no sibling part: END follows its children.
"""
import os
import struct
import sys

CHILD, NONE, SIBLING, END = (bytes.fromhex(t) for t in ("ee514cf7", "64b83ea9", "800899b8", "f147bbe3"))
MAT, IDX, TEX = (bytes.fromhex(t) for t in ("3e510997", "3f510997", "0bfc5179"))


class Bad(Exception):
    pass


def name_at(b, at):
    n, = struct.unpack_from("<H", b, at)
    if not 1 <= n <= 256 or b[at + 1 + n] != 0:
        raise Bad("name at %d" % at)
    return b[at + 2:at + 1 + n].decode("latin-1"), at + 2 + n


def node_only(b, at, out, parent, depth):
    if depth > 64:
        raise Bad("depth")
    begin = at
    name, at = name_at(b, at)
    index, one = struct.unpack_from("<II", b, at)
    flags = b[at + 8:at + 12]
    matrix = struct.unpack_from("<16f", b, at + 12)
    colours, = struct.unpack_from("<I", b, at + 76)
    if colours > 200000:
        raise Bad("colours")
    raw = dict(head=bytes(b[begin:at + 76]), colours=bytes(b[at + 80:at + 80 + 4 * colours]))
    at += 12 + 64 + 4 + 4 * colours
    planes, = struct.unpack_from("<I", b, at)
    if planes > 400000:
        raise Bad("planes")
    raw["planes"] = bytes(b[at + 4:at + 4 + 16 * planes])
    at += 4 + 16 * planes
    count, = struct.unpack_from("<I", b, at)
    if count > 200000:
        raise Bad("verts")
    voffset = at + 4
    verts = [struct.unpack_from("<8f", b, at + 4 + 32 * i) for i in range(count)]
    at += 4 + 32 * count
    groups, = struct.unpack_from("<I", b, at)
    at += 4
    if groups > 64:
        raise Bad("groups")
    if groups == 0:
        empty, = struct.unpack_from("<I", b, at)
        if empty != 0:
            raise Bad("empty word %d" % empty)
        at += 4
    gs = []
    ioffset = None
    for _ in range(groups):
        vstart, vcount, icount, tstart = struct.unpack_from("<4I", b, at)
        at += 16
        if b[at:at + 4] != MAT:
            raise Bad("no MAT in %s at %d" % (name, at))
        mat = at
        material, at = name_at(b, at + 4)
        colour = struct.unpack_from("<17f", b, at)
        at += 68
        textures = []
        while b[at:at + 4] == TEX:
            t, at = name_at(b, at + 4)
            textures.append((t,) + struct.unpack_from("<2I", b, at))
            at += 8
        # raw: its material and texture records as they are in the file.
        gs.append(dict(vstart=vstart, vcount=vcount, icount=icount, istart=3 * tstart, material=material,
                       colours=colour, textures=textures, raw=bytes(b[mat:at])))
    raw["idx"] = False
    if groups:
        if b[at:at + 4] == IDX:
            at += 4
            raw["idx"] = True
        n, = struct.unpack_from("<I", b, at)
        if n != max(g["istart"] + g["icount"] for g in gs):
            raise Bad("index count %d in %s" % (n, name))
        ioffset = at + 4
        idx = struct.unpack_from("<%dH" % n, b, at + 4)
        at += 4 + 2 * n
        # A group's vertices follow the previous group's; its indices count
        # from its own first vertex (vbase).
        base = 0
        for g in gs:
            g["vbase"] = base
            g["indices"] = idx[g["istart"]:g["istart"] + g["icount"]]
            if any(i >= g["vcount"] for i in g["indices"]):
                raise Bad("index range in %s" % name)
            base += g["vcount"]
        if base != count:
            raise Bad("group vertices %d of %d in %s" % (base, count, name))
    # voffset/ioffset: where its vertices and its u16 indices start in the file;
    # raw: its bytes up to the colours, its colours and planes, and whether its
    # index buffer had the IDX tag (for writing the node back).
    out.append(dict(name=name, index=index, one=one, flags=flags.hex(), matrix=matrix, colours=colours,
                    planes=planes, verts=verts, groups=gs, parent=parent, voffset=voffset, ioffset=ioffset,
                    raw=raw, depth=depth))
    return at


def node_children(b, at, out, parent, depth):
    mine = len(out)
    at = node_only(b, at, out, parent, depth)
    me = out[mine]["name"]
    tag = b[at:at + 4]
    if tag == CHILD:
        return node_and_siblings(b, at + 4, out, me, depth + 1)
    if tag == NONE:
        return at + 4
    raise Bad("child tag %s after %s at %d" % (tag.hex(), me, at))


def node_and_siblings(b, at, out, parent, depth):
    while True:
        at = node_children(b, at, out, parent, depth)
        tag = b[at:at + 4]
        if tag == SIBLING:
            at += 4
            continue
        if tag == NONE:
            return at + 4
        raise Bad("sibling tag %s at %d" % (tag.hex(), at))


def candidates(b):
    """Offsets where a node's name may start (u16 length, printable name, 0, then index u32)."""
    for at in range(52, len(b) - 16):
        n = b[at] | (b[at + 1] << 8)
        if 2 <= n <= 64 and at + 2 + n < len(b) and b[at + 1 + n] == 0:
            s = b[at + 2:at + 1 + n]
            if all(48 <= c < 123 or c in (95, 45, 46, 32) for c in s) and b[at + 2 + n:at + 6 + n] == b"\0\0\0\0":
                yield at


def read(path):
    """The nodes of a mesh, parents first, and where its hierarchy starts."""
    b = open(path, "rb").read()
    if b[:4] != b"DOCB":
        raise Bad("not DOCB")
    if b[-4:] != END:
        raise Bad("no END")
    for start in candidates(b):
        out = []
        try:
            at = node_children(b, start, out, None, 0)
        except (Bad, struct.error, UnicodeDecodeError, IndexError):
            continue
        if b[at:at + 4] == END and at + 4 == len(b):
            return out, start
    raise Bad("no root")


if __name__ == "__main__":
    files = []
    for arg in sys.argv[1:]:
        if os.path.isfile(arg):
            files.append(arg)
        for d, _, fs in os.walk(arg):
            files += [os.path.join(d, f) for f in fs if f.lower().endswith(".msh")]
    ok, reasons, tris, verts = 0, {}, 0, 0
    for path in files:
        try:
            nodes, _ = read(path)
            ok += 1
            verts += sum(len(n["verts"]) for n in nodes)
            tris += sum(g["icount"] // 3 for n in nodes for g in n["groups"])
        except Exception as e:
            reasons.setdefault(str(e).split(" at ")[0][:50], []).append(os.path.basename(path))
    print("meshes", len(files), "read", ok, "failed", len(files) - ok, "triangles", tris, "vertices", verts)
    for k, v in sorted(reasons.items(), key=lambda kv: -len(kv[1]))[:15]:
        print("%5d  %s  e.g. %s" % (len(v), k, ", ".join(v[:3])))
