"""Exercise real inventory/conversion with generated, redistributable PCM fixtures."""
import hashlib
import importlib.util
from pathlib import Path
import struct
import tempfile
import unittest
import wave

spec = importlib.util.spec_from_file_location("prepare_announcer", Path(__file__).parents[1] / "Prepare-Announcer.py")
prepare = importlib.util.module_from_spec(spec)
spec.loader.exec_module(prepare)


class Assets(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="vrv-announcer-assets-")
        self.root = Path(self.temp.name)
        self.source = self.root / "source"
        self.source.mkdir()
        self.output = self.root / "cache"

    def tearDown(self):
        self.temp.cleanup()

    def wav(self, name, channels, width, data):
        path = self.source / name
        with wave.open(str(path), "wb") as wav:
            wav.setparams((channels, width, 22050, 0, "NONE", "not compressed"))
            wav.writeframes(data)
        return path

    def test_stereo_average_and_source_immutability(self):
        path = self.wav("doublekill.wav", 2, 2, struct.pack("<hhhh", 1000, 3000, -1000, -3000))
        original = path.read_bytes()
        result = prepare.prepare(self.source, self.output)
        row = result["assets"][0]
        self.assertEqual(path.read_bytes(), original)
        self.assertEqual(row["sha256"], hashlib.sha256(original).hexdigest())
        with wave.open(str(self.output / row["cache"]), "rb") as wav:
            self.assertEqual(wav.getparams()[:4], (1, 2, 22050, 2))
            self.assertEqual(wav.readframes(2), struct.pack("<hh", 2000, -2000))

    def test_deterministic_and_preserve_user_mapping(self):
        self.wav("firstblood.wav", 1, 1, bytes([0, 128, 255]))
        first = prepare.prepare(self.source, self.output)
        row = first["assets"][0]
        data = (self.output / row["cache"]).read_bytes()
        (self.output / "mapping.txt").write_text("firstblood=my_voice.wav\n")
        second = prepare.prepare(self.source, self.output)
        self.assertEqual(first, second)
        self.assertEqual((self.output / row["cache"]).read_bytes(), data)
        self.assertEqual((self.output / "mapping.txt").read_text(), "firstblood=my_voice.wav\n")

    def test_duplicates_corrupt_and_cancellation(self):
        path = self.wav("a.wav", 1, 2, struct.pack("<h", 123))
        (self.source / "b.wav").write_bytes(path.read_bytes())
        (self.source / "broken.wav").write_bytes(b"RIFFbad")
        self.wav("cancel.wav", 2, 2, struct.pack("<hh", 1000, -1000))
        result = prepare.prepare(self.source, self.output)
        self.assertEqual(len(result["duplicates"]), 1)
        self.assertEqual(sum(a["status"] == "ready" for a in result["assets"]), 2)
        self.assertTrue(any("cancellation" in a.get("error", "") for a in result["assets"]))

    def test_disjoint_trees_required(self):
        with self.assertRaises(ValueError):
            prepare.prepare(self.source, self.source / "derived")
        self.assertFalse((self.source / "derived").exists())

    def test_24_bit_pcm(self):
        self.wav("sample.wav", 2, 3, (256000).to_bytes(3, "little", signed=True) * 2)
        row = prepare.prepare(self.source, self.output)["assets"][0]
        with wave.open(str(self.output / row["cache"]), "rb") as wav:
            self.assertEqual(wav.readframes(1), struct.pack("<h", 1000))


if __name__ == "__main__":
    unittest.main()
