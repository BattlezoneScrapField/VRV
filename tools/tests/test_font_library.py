"""Real codec and producer ownership checks; no game or input automation."""
import contextlib
import importlib.util
import io
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / "New-FontLibrary.py"
SPEC = importlib.util.spec_from_file_location("vrv_font_library", SCRIPT)
library = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = library
SPEC.loader.exec_module(library)


def font(value=255):
    return b"FONT" + bytes([1, 5, 4, 1, 65, 3, 0, 0, 1, 1, 1, 1, value])


class LibraryTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="VRV-font-library-test-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.source = self.root / "source"
        self.stock = self.root / "stock"
        self.bz1 = self.root / "bz1"
        self.output = self.root / "output"
        for path in (self.source, self.stock, self.bz1):
            path.mkdir()
        self.pair(self.stock / "ds_6.bmf", font())
        self.pair(self.bz1 / "vac34_ex_bzui_bzone_6.bmf", font(128))
        for name in ("interface_One", "interface_One_alias"):
            folder = self.source / name
            folder.mkdir()
            self.pair(folder / "ds_6.bmf", font(200))

    @staticmethod
    def pair(path, payload):
        path.write_bytes(payload)
        path.with_suffix(".bm2").write_bytes(bytes(library.METRICS_BYTES))

    def build(self, output=None):
        with contextlib.redirect_stdout(io.StringIO()):
            return library.build(self.source, self.stock, self.bz1, output or self.output)

    def test_lossless_codec_and_checksum(self):
        codec = library.Codec()
        packed = codec.pack(font(), bytes(library.METRICS_BYTES))
        self.assertEqual(codec.unpack(packed), (font(), bytes(library.METRICS_BYTES)))
        changed = bytearray(packed)
        changed[16] ^= 1
        with self.assertRaisesRegex(ValueError, "checksum"):
            codec.unpack(bytes(changed))
        changed = bytearray(packed)
        struct.pack_into("<I", changed, 4, 0x7fffffff)
        with self.assertRaisesRegex(ValueError, "lengths"):
            codec.unpack(bytes(changed))

    def test_complete_payload_bounds(self):
        good = font()
        for size in range(len(good)):
            with self.subTest(size=size), self.assertRaises(ValueError):
                library.validate_font(good[:size], bytes(library.METRICS_BYTES))
        with self.assertRaises(ValueError):
            library.validate_font(good + b"x", bytes(library.METRICS_BYTES))

    def test_deduplication_provenance_and_stable_repeat(self):
        result = self.build()
        # Installed stock/BZ1 fonts are named, never copied into the package.
        self.assertEqual((result["families"], result["assets"], result["rejected"]), (3, 1, 0))
        rows = (self.output / "vrv_fonts.list").read_text(encoding="utf-8").splitlines()
        self.assertEqual(rows[0], "VRV-FONTS 2")
        self.assertIn("S\tstock\tds\t6\tinterface/ds_6.bmf", rows)
        self.assertIn("R\tbz1\tbzone\t6\tvac34_ex_bzui_bzone_6.bmf", rows)
        self.assertEqual([row.split("\t")[1] for row in rows if row.startswith("F")][:2], ["stock", "bz1"])
        manifest = json.loads((self.output / "vrv_fonts.sources.json").read_text())
        aliases = [family["aliases"] for family in manifest["families"] if family["id"].startswith("f_")]
        self.assertEqual(len(aliases[0]), 2)
        original = {path.name: (path.read_bytes(), path.stat().st_mtime_ns) for path in self.output.iterdir()}
        self.assertEqual(self.build(), result)
        self.assertEqual(original, {path.name: (path.read_bytes(), path.stat().st_mtime_ns) for path in self.output.iterdir()})
        self.assertEqual((self.source / "interface_One/ds_6.bmf").read_bytes(), font(200))

    def test_stale_owned_members_are_pruned_only(self):
        self.build()
        stale = self.output / ("vrv_f_" + "0" * 24 + ".vfz")
        stale.write_bytes(b"old member")
        foreign = self.output / "vrv_f_notours.vfz"
        foreign.write_bytes(b"keep")
        self.build()
        self.assertFalse(stale.exists())
        self.assertEqual(foreign.read_bytes(), b"keep")

    def test_backup_labels_are_readable(self):
        self.assertEqual(library.family_label("interface_backup_Verdana_m1_1779587940"), "Verdana m1 (backup 1779587940)")
        self.assertEqual(library.family_label("interface_Segoe_UI"), "Segoe UI")
        self.assertEqual(library.family_label("interface"), "Supplied original")

    def test_corrupt_producer_member_is_rebuilt(self):
        self.build()
        path = next(self.output.glob("*.vfz"))
        original = path.read_bytes()
        path.write_bytes(b"broken producer member")
        self.assertEqual(self.build()["rejected"], 0)
        self.assertEqual(path.read_bytes(), original)

    def test_foreign_output_and_input_overlap_are_untouched(self):
        self.output.mkdir()
        marker = self.output / "owner.txt"
        marker.write_text("preserve")
        with self.assertRaisesRegex(ValueError, "producer"):
            self.build()
        self.assertEqual(marker.read_text(), "preserve")
        with self.assertRaisesRegex(ValueError, "disjoint"):
            self.build(self.source / "output")
        self.assertFalse((self.source / "output").exists())

    def test_rejection_and_explicit_missing_metrics_policy(self):
        folder = self.source / "interface_One"
        (folder / "ds_6.bm2").unlink()
        (folder / "bad_7.bmf").write_bytes(b"not a FONT payload")
        result = self.build()
        self.assertEqual((result["rejected"], result["synthesized_metrics"]), (1, 1))
        manifest = json.loads((self.output / "vrv_fonts.sources.json").read_text())
        self.assertIn("zero", manifest["synthesized_metrics"][0]["metrics"])


if __name__ == "__main__":
    unittest.main()
