"""Exercise real inventory/conversion with generated, redistributable PCM fixtures."""
import hashlib
import importlib.util
import os
import json
import shutil
import subprocess
from pathlib import Path
import struct
import tempfile
import unittest
import wave
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("prepare_announcer", os.environ.get("VRV_ANNOUNCER_CONVERTER", Path(__file__).parents[1] / "Prepare-Announcer.py"))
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

    def test_verified_cache_skips_decode_and_rewrite(self):
        self.wav("doublekill.wav", 1, 2, struct.pack("<h", 123))
        first = prepare.prepare(self.source, self.output)
        cache = self.output / first["assets"][0]["cache"]
        stamp = cache.stat().st_mtime_ns
        with patch.object(prepare, "pcm_samples", side_effect=AssertionError("unnecessary decoding")):
            second = prepare.prepare(self.source, self.output)
        self.assertEqual(first, second)
        self.assertEqual(cache.stat().st_mtime_ns, stamp)

    def test_corrupt_cache_rebuilt_but_source_never_rewritten(self):
        source = self.wav("doublekill.wav", 1, 2, struct.pack("<h", 123))
        original = source.read_bytes()
        first = prepare.prepare(self.source, self.output)
        cache = self.output / first["assets"][0]["cache"]
        correct = cache.read_bytes()
        cache.write_bytes(b"broken cached data")
        prepare.prepare(self.source, self.output)
        self.assertEqual(cache.read_bytes(), correct)
        self.assertEqual(source.read_bytes(), original)

    def test_folder_hints_and_suggestions_preserve_custom_mapping(self):
        self.wav("clip.wav", 1, 2, struct.pack("<h", 123))
        folder = self.source / "2_doublekill"
        folder.mkdir()
        (self.source / "clip.wav").rename(folder / "clip.wav")
        self.output.mkdir()
        (self.output / "mapping.txt").write_text("double=my_custom.wav\n")
        manifest = prepare.prepare(self.source, self.output)
        self.assertEqual(manifest["assets"][0]["category"], "double")
        self.assertIn("double=@2_doublekill", (self.output / "suggested-mapping.txt").read_text())
        self.assertEqual((self.output / "mapping.txt").read_text(), "double=my_custom.wav\n")

    def test_humiliation_defaults_to_the_lose_folder(self):
        folder = self.source / "LOSE"
        folder.mkdir()
        self.wav("humiliation.wav", 1, 2, struct.pack("<h", 321)).rename(folder / "humiliation.wav")
        self.wav("loose_humiliation.wav", 1, 2, struct.pack("<h", 654))
        self.output.mkdir()
        (self.output / "settings.txt").write_text("VRV-ANNOUNCER 1\nenabled=1\n")
        manifest = prepare.prepare(self.source, self.output, use_folders=True)
        categories = {row["path"]: row["category"] for row in manifest["assets"]}
        self.assertEqual(categories["LOSE/humiliation.wav"], "lose")
        self.assertEqual(categories["loose_humiliation.wav"], "humiliation")
        suggested = (self.output / "suggested-mapping.txt").read_text()
        self.assertIn("lose=@lose", suggested)
        self.assertRegex(suggested, r"humiliation=vrv_ann_\w+\.wav")
        shutil.rmtree(self.output)
        (self.source / "loose_humiliation.wav").unlink()
        self.output.mkdir()
        (self.output / "settings.txt").write_text("VRV-ANNOUNCER 1\nenabled=1\n")
        prepare.prepare(self.source, self.output, use_folders=True)
        self.assertIn("humiliation=@lose", (self.output / "suggested-mapping.txt").read_text())
        self.assertIn("humiliation.sound=@lose", (self.output / "settings.txt").read_text())

    def test_folder_meaning_random_pools_and_exact_hit_names(self):
        for folder, name, value in [("2_doublekill", "multikill.wav", 123), ("2_doublekill", "random.wav", 456), ("combo_7+", "godlike.wav", 789)]:
            (self.source / folder).mkdir(exist_ok=True)
            p = self.wav(name, 1, 2, struct.pack("<h", value))
            p.rename(self.source / folder / name)
        hits = self.root / "hits"
        for kind in ["hit_mark", "hit_crit", "hit_kill"]:
            (hits / kind).mkdir(parents=True)
            p = self.wav(kind + ".wav", 1, 2, struct.pack("<h", 123))
            p.rename(hits / kind / p.name)
        (hits / "unrelated.wav").write_bytes(b"unrelated")
        self.output.mkdir()
        (self.output / "settings.txt").write_text("VRV-ANNOUNCER 1\nenabled=1\nvolume=35\ndouble.sound=old.wav\n")
        result = prepare.prepare(self.source, self.output, hitmarks=hits, use_folders=True)
        pools = (self.output / "pools.txt").read_text().splitlines()
        self.assertEqual(sum(line.startswith("2_doublekill=") for line in pools), 2)
        self.assertTrue(any(line.startswith("hit_kill=vrv_hit_kill_") for line in pools))
        self.assertFalse(any(line == "hit_kill=hit_kill.wav" for line in pools))
        self.assertTrue((self.output / "hit_kill.wav").exists())
        self.assertEqual(len(result["assets"]), 6)
        categories = {row["path"]: row["category"] for row in result["assets"]}
        self.assertEqual(categories["2_doublekill/multikill.wav"], "double")
        self.assertEqual(categories["combo_7+/godlike.wav"], "combo7")
        settings = (self.output / "settings.txt").read_text()
        self.assertIn("enabled=1\nvolume=35\n", settings)
        self.assertIn("double.sound=@2_doublekill", settings)
        self.assertIn("combo7.sound=@combo_7+", settings)
        again = prepare.prepare(self.source, self.output, hitmarks=hits)
        self.assertEqual(result, again)

    def test_settings_version_2_and_no_removed_events(self):
        # T-649: three systems; no Monster Kill or Killing Spree..Godlike events.
        removed = {"monster", "spree", "rampage", "unstoppable", "monster_spree", "godlike"}
        self.assertFalse(removed & (set(prepare.FOLDERS.values()) | set(prepare.EVENT_HINTS.values())))
        for name, event in [("killingspree.wav", "combo3"), ("godlike.wav", "combo10"), ("monsterkill.wav", "ultra")]:
            self.assertEqual(prepare.assignment(name), (event, ""))
        (self.source / "combo_3+").mkdir()
        self.wav("tier.wav", 1, 2, struct.pack("<h", 42)).rename(self.source / "combo_3+" / "tier.wav")
        prepare.prepare(self.source, self.output, use_folders=True)
        created = (self.output / "settings.txt").read_text()
        self.assertTrue(created.startswith("VRV-ANNOUNCER 3\n"))
        self.assertIn("combo3.sound=@combo_3+", created)
        self.assertFalse(any(line.split(".", 1)[0] in removed for line in created.splitlines()))
        (self.output / "settings.txt").write_text("VRV-ANNOUNCER 2\nenabled=1\n")
        prepare.prepare(self.source, self.output, use_folders=True)
        self.assertTrue((self.output / "settings.txt").read_text().startswith("VRV-ANNOUNCER 2\nenabled=1\n"))
        (self.output / "settings.txt").write_text("VRV-ANNOUNCER 1\nenabled=1\n")
        prepare.prepare(self.source, self.output, use_folders=True)
        self.assertTrue((self.output / "settings.txt").read_text().startswith("VRV-ANNOUNCER 1\n"))

    def test_hitmark_replacements_get_new_playback_identity(self):
        hits = self.root / "hits"
        (hits / "hit_mark").mkdir(parents=True)
        path = self.wav("hit_mark.wav", 1, 2, struct.pack("<h", 123))
        source = hits / "hit_mark/hit_mark.wav"
        path.rename(source)
        first = prepare.prepare(self.source, self.output, hitmarks=hits)
        old_name = first["assets"][0]["cache"]
        self.assertTrue(old_name.startswith("vrv_hit_mark_"))
        self.assertNotEqual(old_name, "hit_mark.wav")
        with wave.open(str(source), "wb") as wav:
            wav.setparams((1, 2, 22050, 0, "NONE", "not compressed"))
            wav.writeframes(struct.pack("<h", 456))
        second = prepare.prepare(self.source, self.output, hitmarks=hits)
        new_name = second["assets"][0]["cache"]
        self.assertNotEqual(old_name, new_name)
        pools = (self.output / "pools.txt").read_text()
        self.assertIn("hit_mark=" + new_name, pools)
        self.assertNotIn(old_name, pools)
        self.assertEqual((self.output / "hit_mark.wav").read_bytes(), (self.output / new_name).read_bytes())

    @unittest.skipUnless(shutil.which("powershell.exe"), "Windows PowerShell launcher contract")
    def test_local_launcher_passes_converter_arguments_from_another_directory(self):
        repo = self.root / "repo with spaces"
        tools = repo / "tools"
        tools.mkdir(parents=True)
        (repo / "sound/amx_ultrakill/ultrakill_sound").mkdir(parents=True)
        (repo / "sound/hitmark").mkdir(parents=True)
        cache = self.root / "profile cache"
        cache.mkdir()
        wrapper = Path(os.environ.get("VRV_LOCAL_SOUND_PREPARER", Path(__file__).parents[1] / "Prepare-LocalCombatSounds.ps1"))
        script = wrapper.read_text(encoding="utf-8-sig")
        cache_line = next(line for line in script.splitlines() if line.startswith("$cache="))
        script = script.replace(cache_line, "$cache='" + str(cache).replace("'", "''") + "'")
        target = tools / "Prepare-LocalCombatSounds.ps1"
        target.write_text(script, encoding="utf-8-sig")
        converter = tools / "Prepare-Announcer.py"
        converter.write_text("import json,sys\nfrom pathlib import Path\nPath(__file__).with_suffix('.argv.json').write_text(json.dumps(sys.argv[1:]))\n")
        command = ["powershell.exe", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", str(target)]
        result = subprocess.run(command, cwd=self.root, stdin=subprocess.DEVNULL, capture_output=True, timeout=15)
        self.assertEqual(result.returncode, 0, result.stderr.decode(errors="replace"))
        argv_file = converter.with_suffix(".argv.json")
        self.assertTrue(argv_file.exists(), "launcher must invoke the converter rather than bare interactive Python")
        argv = json.loads(argv_file.read_text())
        self.assertEqual(Path(argv[argv.index("--source") + 1]).resolve(), (repo / "sound/amx_ultrakill/ultrakill_sound").resolve())
        self.assertEqual(Path(argv[argv.index("--output") + 1]).resolve(), cache.resolve())
        self.assertEqual(Path(argv[argv.index("--hitmarks") + 1]).resolve(), (repo / "sound/hitmark").resolve())
        self.assertIn("--use-folders", argv)
        subprocess.run(command, cwd=self.root, stdin=subprocess.DEVNULL, capture_output=True, timeout=120, check=True)
        self.assertNotIn("--use-folders", json.loads(argv_file.read_text()))

    def test_rebuild_is_explicit_and_invalid_manifest_recovers(self):
        self.wav("doublekill.wav", 1, 2, struct.pack("<h", 123))
        prepare.prepare(self.source, self.output)
        with patch.object(prepare, "pcm_samples", wraps=prepare.pcm_samples) as decoder:
            prepare.prepare(self.source, self.output, rebuild=True)
            self.assertEqual(decoder.call_count, 1)
        (self.output / "manifest.json").write_text("not json")
        self.assertEqual(prepare.prepare(self.source, self.output)["assets"][0]["status"], "ready")


if __name__ == "__main__":
    unittest.main()
