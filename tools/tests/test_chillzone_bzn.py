"""tools/chillzone_bzn.py (T-493): the spawners and the mission DLL change,
the powered buildings' scriptPowerOverride goes, nothing else; the result is
one 2.0.185 map; bad input is refused."""
from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import bzn_compat as compat  # noqa: E402
import chillzone_bzn as chill  # noqa: E402
from chillzone_fixture import NO_OVERRIDE, depot, fixture_map, header, physics, record, string  # noqa: E402


class ChillzoneMapTests(unittest.TestCase):
    def test_spawners_and_dll_change_and_nothing_else(self):
        source = fixture_map(spawners=3, extra=())
        patched, summary = chill.prepare(source)
        self.assertEqual((summary["spawners"], summary["power_overrides_removed"]), (3, 0))
        self.assertNotIn(b"Empty.dll", patched)
        self.assertEqual(patched.count(b"strategy02.dll"), 1)
        self.assertEqual(patched.count(b"vrvcz_spawn"), 3)
        # Everything else stays byte for byte: undo the two names.
        undone = patched.replace(chill.string_bytes(b"vrvcz_spawn"), chill.string_bytes(b"spawn"))
        undone = undone.replace(chill.string_bytes(b"strategy02.dll"), chill.string_bytes(b"Empty.dll"))
        self.assertEqual(undone, source)
        before, after = compat.inspect_map(source), compat.inspect_map(patched)
        self.assertEqual((before["objects"], before["crafts"]), (after["objects"], after["crafts"]))

    def test_a_spawner_label_is_not_renamed(self):
        patched, _ = chill.prepare(fixture_map())
        self.assertIn(b"ivscout_vsr_n_0", patched)
        self.assertEqual(patched.count(b"ivscout_vsr_n"), 2)

    def test_power_overrides_go_before_and_after_save_class(self):
        source = fixture_map()
        patched, summary = chill.prepare(source)
        self.assertEqual(summary["power_overrides_removed"], 2)
        renames = len(b"strategy02.dll") - len(b"Empty.dll") + len(b"vrvcz_spawn") - len(b"spawn")
        self.assertEqual(len(patched), len(source) + renames - 2 * len(record(4, NO_OVERRIDE)))
        self.assertNotIn(record(4, NO_OVERRIDE), patched)
        # The spire is a craft whose own fields come first: its ejectRatio
        # goes too (bzn_compat.py).
        self.assertEqual(compat.inspect_map(source)["later_crafts"], 3)
        output, _ = compat.convert_map(patched, "185")
        self.assertEqual(compat.inspect_map(output)["later_crafts"], 0)

    def test_unreviewed_override_layouts_are_refused(self):
        with self.assertRaisesRegex(compat.ConversionError, "Unreviewed.*ebsbay"):
            chill.prepare(fixture_map(extra=(depot(b"ebsbay"),)))
        bare = header(b"ibsbay", None, 40) + string(b"") + physics(b"Service Bay")
        with self.assertRaisesRegex(compat.ConversionError, "Unreviewed.*ibsbay"):
            chill.prepare(fixture_map(extra=(bare,)))

    def test_the_map_takes_the_185_layout(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = root / "in/Chillzone_1.bzn"
            source.parent.mkdir()
            source.write_bytes(fixture_map())
            self.assertEqual(chill.main([str(source), "--output-dir", str(root / "out"), "--proof-dir", str(root / "proof")]), 0)
            shipped = (root / "out/Chillzone_1.bzn").read_bytes()
            info = compat.inspect_map(shipped)
            self.assertEqual((info["schema"], info["objects"], info["crafts"]), ("185", 4, 3))
            proof = json.loads((root / "proof/Chillzone_1.bzn.chillzone.json").read_text("ascii"))
            self.assertEqual(proof["target_sha256"], compat.digest(shipped))
            self.assertEqual(proof["source_sha256"], compat.digest(source.read_bytes()))
            self.assertEqual(proof["power_overrides_removed"], 2)
            self.assertEqual(source.read_bytes(), fixture_map())

    def test_the_input_is_never_overwritten(self):
        with tempfile.TemporaryDirectory() as temporary:
            source = Path(temporary) / "Chillzone_1.bzn"
            source.write_bytes(fixture_map())
            self.assertEqual(chill.main([str(source), "--output-dir", temporary]), 1)
            self.assertEqual(source.read_bytes(), fixture_map())

    def test_bad_maps_are_refused(self):
        with self.assertRaisesRegex(compat.ConversionError, "Empty.dll"):
            chill.prepare(fixture_map(dll=b"strategy02.dll"))
        with self.assertRaisesRegex(compat.ConversionError, "spawners"):
            chill.prepare(fixture_map(spawners=0))
        with self.assertRaisesRegex(compat.ConversionError, "binary"):
            chill.prepare(b"version [1] =\r\n1200\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\nfalse\r\n")


if __name__ == "__main__":
    unittest.main(verbosity=2)
