"""Red-first portability tests for vrv_portable.py (Addendum A)."""
from __future__ import annotations

import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import vrv_portable as vp


def record(kind: int, payload: bytes) -> bytes:
    return struct.pack("<BH", kind, len(payload)) + payload


def string(value: bytes) -> bytes:
    return record(2, bytes([len(value)])) + record(2, value)


def header(version: int, binary: bool = True) -> bytes:
    return (f"version [1] =\r\n{version}\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\n"
            f"{'true' if binary else 'false'}\r\n").encode()


def old_bzn(stem: str = "mymap", dll: str = "Instant.dll", tokens=(), terrain: str | None = None) -> bytes:
    terrain = terrain or stem
    data = header(1192) + string((stem + ".bzn").encode())
    data += record(2, terrain.encode().ljust(100, b"\0"))
    for token in tokens:
        data += string(token.encode())
    data += string(dll.encode())
    return data


def modern_bzn(stem: str = "mymap", dll: str = "Instant.dll", craft: str = "testcraft",
               terrain: str | None = None) -> bytes:
    terrain = terrain or stem
    sequence = 17 | 0x800000
    obj = string(craft.encode()) + record(4, struct.pack("<I", sequence)) + record(2, b"\x01")
    obj += record(1, b"\x01") + record(8, struct.pack("<I", 1)) + record(12, bytes(range(64)))
    obj += record(4, struct.pack("<i", 0))
    for value in (22.0, 100.0, 1.0):
        obj += record(5, struct.pack("<f", value))
    obj += string(b"testpilot")
    obj += record(5, struct.pack("<f", 0.3))
    for value in (1.0, 200.0, 0.005, 0.0, 1e30, 80.0, 0.0125):
        obj += record(5, struct.pack("<f", value))
    for value in (1, 2, 3):
        obj += record(9, bytes([value]) * 12)
    obj += string(b"Test craft")
    return (header(1196) + string((stem + ".bzn").encode())
            + record(4, struct.pack("<i", 1)) + record(4, struct.pack("<i", 0))
            + record(2, terrain.encode().ljust(100, b"\0")) + record(4, struct.pack("<i", 1))
            + obj + record(0, b"opaque-tail") + string(dll.encode()))


class PortabilityTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix="vrv-portable-test-")
        self.root = Path(self.tmp.name)
        self.stock = self.root / "stock"
        self.vrv = self.root / "vrvroot"
        self.vsr = self.root / "vsrroot"
        for d in (self.stock, self.vrv, self.vsr, self.root / "maps"):
            d.mkdir(parents=True)
        self.roots = [
            vp.Root("vrv-mod", "VRV", self.vrv, "vrv:project", None, "VRV", True, "PROJECT_OWNED"),
            vp.Root("vsr-123", "VSR", self.vsr, "vsr:123", "123", "Vet Strat Recycler Variant", False, "UNRESOLVED_RIGHTS"),
            vp.Root("stock-0", "STOCK", self.stock, "stock", None, "BZCC 2.0.185", False, "STOCK"),
        ]

    def tearDown(self):
        self.tmp.cleanup()

    def write(self, base: Path, rel: str, data: bytes | str) -> Path:
        path = base / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        if isinstance(data, str):
            path.write_text(data, encoding="utf-8", newline="")
        else:
            path.write_bytes(data)
        return path

    def make_map(self, name="testmap", bzn=None, inf=None, trn=None, assets=None):
        folder = self.root / "maps" / name
        folder.mkdir(parents=True, exist_ok=True)
        bzn = bzn if bzn is not None else old_bzn(name)
        self.write(folder, name + ".bzn", bzn)
        if inf is not None:
            self.write(folder, name + ".inf", inf)
        if trn is not None:
            self.write(folder, name + ".trn", trn)
        for rel, data in (assets or {}).items():
            self.write(folder, rel, data)
        return folder / (name + ".bzn")

    def export(self, bzn, allow_mods=None, out_name="pkg"):
        out = self.root / out_name
        result = vp.export_map(bzn, out, self.roots, allow_mods=allow_mods or set())
        return result, out

    # -- tests ---------------------------------------------------------------
    def test_stock_map_is_stock_compatible_and_verified(self):
        self.write(self.stock, "ground.dds", b"STOCK-DDS")
        self.write(self.stock, "base.odf", 'geometryName = "base.msh"\ntextureName = "ground.dds"\n')
        self.write(self.stock, "base.msh", b"STOCK-MSH")
        inf = '[DESCRIPTION]\r\nmissionName = "Test"\r\nmapTga = "intro.dds"\r\n[NetVars]\r\nivar0 = 0\r\n'
        trn = '[Size]\r\nWidth = 1024.0\r\n[Texture]\r\nTileTexture1 = "ground.tga"\r\n'
        bzn = old_bzn("testmap", tokens=["base"])
        bzn_path = self.make_map(inf=inf, trn=trn, bzn=bzn)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_STOCK)
        self.assertEqual(result["included_assets"], 0)
        self.assertEqual((out / "testmap.inf").read_bytes().decode("latin1"), inf)
        self.assertTrue((out / "testmap.bzn").is_file())
        self.assertNotIn("assets", [p.name for p in out.iterdir()])
        check = vp.verify_package(out)
        self.assertTrue(check["ok"], check)

    def test_vrv_metadata_moves_to_sidecar_and_unknown_inf_preserved(self):
        self.write(self.stock, "ivtank.odf", "classLabel = \"tank\"\n")
        inf = ('[DESCRIPTION]\r\nmissionName = "VRV Map"\r\nmapLoadTga = "intro.dds"\r\n'
               'CustomNativeField = 77\r\n[CustomSection]\r\nkeep = yes\r\n'
               'ExtraOptions = "VRV"\r\n[VRV]\r\nsandbox = 1\r\nride = "ivtank"\r\n')
        bzn_path = self.make_map(bzn=old_bzn("testmap"), inf=inf)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_STOCK)
        clean = (out / "testmap.inf").read_bytes().decode("latin1")
        self.assertNotIn("[VRV]", clean)
        self.assertNotIn("ExtraOptions", clean)
        self.assertIn("CustomNativeField = 77", clean)
        self.assertIn("[CustomSection]\r\nkeep = yes", clean)
        sidecar = (out / "testmap.vrvmeta").read_text()
        self.assertIn("sandbox = 1", sidecar)
        self.assertIn('ride = "ivtank"', sidecar)
        meta = json.loads((out / "metadata" / "vrv.json").read_text())
        self.assertTrue(meta["sandbox"])
        self.assertEqual(meta["ride"], "ivtank")
        self.assertEqual(meta["extra_options"], "VRV")
        report = json.loads((out / "compatibility-report.json").read_text())
        self.assertTrue(report["stock_checks"]["inf_stock_clean"])
        self.assertIn("ride metadata", " ".join(report["explanations"]).lower())
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_recursive_map_local_dependencies_are_copied(self):
        assets = {
            "myunit.odf": 'geometryName = "mymodel.msh"\ntextureName = "mytex.dds"\nfireSound = "optional_missing.wav"\n',
            "mymodel.msh": b"MY-MODEL",
            "mytex.dds": b"MY-TEX",
        }
        bzn = old_bzn("testmap", tokens=["myunit"])
        trn = "[Size]\r\nWidth = 1024.0\r\n"
        bzn_path = self.make_map(bzn=bzn, inf='[DESCRIPTION]\r\nmissionName = "Portable"\r\n', trn=trn, assets=assets)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_INCLUDED)
        manifest = json.loads((out / "manifest.json").read_text())
        included = {a["name"]: a for a in manifest["included_assets"]}
        self.assertIn("myunit.odf", included)
        self.assertIn("mymodel.msh", included)
        self.assertIn("mytex.dds", included)
        self.assertEqual(included["myunit.odf"]["classification"], "MAP_LOCAL")
        self.assertTrue((out / included["mymodel.msh"]["package_path"]).is_file())
        report = json.loads((out / "compatibility-report.json").read_text())
        # Missing audio is optional and must not turn the package UNVERIFIED.
        self.assertEqual(report["status"], vp.STATUS_INCLUDED)
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_conflicting_map_local_odf_is_namespaced_and_bzn_rewritten(self):
        self.write(self.stock, "base.odf", "stock version\n")
        bzn = old_bzn("testmap", tokens=["base"])
        assets = {"base.odf": 'geometryName = "local.msh"\n', "local.msh": b"LOCAL-MSH"}
        bzn_path = self.make_map(bzn=bzn, inf='[DESCRIPTION]\r\nmissionName = "Conflict"\r\n', assets=assets)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_INCLUDED)
        self.assertGreaterEqual(result["conflicts"], 1)
        manifest = json.loads((out / "manifest.json").read_text())
        renamed = {r["from"]: r["to"] for r in manifest["renamed_assets"]}
        self.assertIn("base.odf", renamed)
        new_name = renamed["base.odf"]
        self.assertTrue(new_name.startswith("vrvpm_"))
        new_stem = new_name[:-4]
        self.assertTrue((out / "assets" / "map" / new_name).is_file())
        bzn_out = (out / "testmap.bzn").read_bytes()
        self.assertIn(new_stem.encode(), bzn_out)
        self.assertNotIn(b"\x02\x04\x00base", bzn_out)
        odf_text = (out / "assets" / "map" / new_name).read_text()
        self.assertIn("local.msh", odf_text)
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_vsr_dependency_requires_permission_and_can_be_included(self):
        self.write(self.vsr, "vehicles/vsrunit.odf", 'geometryName = "vsrmesh.msh"\n')
        self.write(self.vsr, "vehicles/vsrmesh.msh", b"VSR-MSH")
        bzn_path = self.make_map(bzn=old_bzn("testmap", tokens=["vsrunit"]),
                                 inf='[DESCRIPTION]\r\nmissionName = "VSR"\r\n')
        result, out = self.export(bzn_path, out_name="pkg-denied")
        self.assertEqual(result["status"], vp.STATUS_MOD_DEP)
        report = json.loads((out / "compatibility-report.json").read_text())
        self.assertEqual(report["dependency_summary"]["mod_dependencies"], 1)
        self.assertEqual(report["mod_dependencies"][0]["classification"], "VSR")
        self.assertEqual(report["mod_dependencies"][0]["rights"], "UNRESOLVED_RIGHTS")
        self.assertTrue(vp.verify_package(out)["ok"])
        # Explicit permission enables copying just the transitive closure, not a whole mod.
        result2, out2 = self.export(bzn_path, allow_mods={"123"}, out_name="pkg-allowed")
        self.assertEqual(result2["status"], vp.STATUS_INCLUDED)
        manifest = json.loads((out2 / "manifest.json").read_text())
        names = {a["name"] for a in manifest["included_assets"]}
        self.assertEqual(names, {"vsrunit.odf", "vsrmesh.msh"})
        self.assertTrue(all(a["rights"] == "EXPLICIT_PERMISSION" for a in manifest["included_assets"]))
        self.assertTrue((out2 / "assets" / "vsr_123" / "vehicles" / "vsrunit.odf").is_file())

    def test_missing_required_dependency_is_unverified(self):
        assets = {"broken.odf": 'geometryName = "missing_model.msh"\n'}
        bzn_path = self.make_map(bzn=old_bzn("testmap", tokens=["broken"]),
                                 inf='[DESCRIPTION]\r\nmissionName = "Broken"\r\n', assets=assets)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_UNVERIFIED)
        report = json.loads((out / "compatibility-report.json").read_text())
        self.assertTrue(any(m["name"] == "missing_model.msh" for m in report["missing"]))
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_modern_bzn_is_converted_to_185_and_vrvprepare_projected(self):
        self.write(self.stock, "testcraft.odf", "classLabel = \"tank\"\n")
        bzn = modern_bzn("testmap", dll="VrvPrepare.dll", craft="testcraft")
        bzn_path = self.make_map(bzn=bzn, inf=None,
                                 trn='[Size]\r\nWidth = 1024.0\r\n[Texture]\r\nTileTexture1 = "mta.tga"\r\n')
        self.write(self.stock, "mta.dds", b"TEX")
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_STOCK, result["report"]["status_reasons"])
        manifest = json.loads((out / "manifest.json").read_text())
        self.assertEqual(len(manifest["bzn_conversion"]), 1)
        self.assertEqual(manifest["bzn_conversion"][0]["to_schema"], "185")
        self.assertEqual(len(manifest["mission_projection"]), 1)
        self.assertEqual(manifest["mission_projection"][0]["to"], "Strategy02.dll")
        self.assertEqual(manifest["map"]["mission_dll"], ["Strategy02.dll"])
        out_bzn = (out / "testmap.bzn").read_bytes()
        self.assertNotIn(b"VrvPrepare.dll", out_bzn)
        self.assertIn(b"Strategy02.dll", out_bzn)
        info = vp.inspect_any_bzn(out_bzn)
        self.assertEqual(info.schema, "185")
        inf = (out / "testmap.inf").read_text()
        self.assertIn("[NetVars]", inf)
        self.assertNotIn("ExtraOptions", inf)
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_vrv_only_gameplay_metadata_requires_vrv_runtime(self):
        inf = '[DESCRIPTION]\r\nmissionName = "Chill"\r\n[VRV]\r\nsandbox = 1\r\nchill = 1\r\nhostile = 5 13 14\r\n'
        bzn_path = self.make_map(inf=inf)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_VRV)
        report = json.loads((out / "compatibility-report.json").read_text())
        self.assertEqual(report["stock_checks"]["vrv_only_features"], ["chill", "hostile"])
        self.assertIn("VRV-only gameplay metadata", " ".join(report["explanations"]))
        self.assertNotIn("[VRV]", (out / "testmap.inf").read_text())
        self.assertIn("chill = 1", (out / "testmap.vrvmeta").read_text())
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_transactional_output_rules_and_verify_tamper(self):
        bzn_path = self.make_map()
        out = self.root / "pkg"
        out.mkdir()
        (out / "sentinel").write_text("keep")
        with self.assertRaises(vp.PortableError):
            vp.export_map(bzn_path, out, self.roots)
        self.assertEqual((out / "sentinel").read_text(), "keep")
        self.assertFalse(list(self.root.glob("pkg.tmp-*")))
        inside = bzn_path.parent / "pkg"
        with self.assertRaises(vp.PortableError):
            vp.export_map(bzn_path, inside, self.roots)
        self.assertFalse(inside.exists())
        # normal export then tamper
        result, good = self.export(bzn_path, out_name="good")
        self.assertTrue(vp.verify_package(good)["ok"])
        target = good / "testmap.bzn"
        target.write_bytes(target.read_bytes() + b"tamper")
        check = vp.verify_package(good)
        self.assertFalse(check["ok"])
        self.assertTrue(any("hash mismatch" in e for e in check["errors"]))
        report = good / "compatibility-report.json"
        data = json.loads(report.read_text())
        data["status"] = "STOCK COMPATIBLE" if data["status"] != "STOCK COMPATIBLE" else "UNVERIFIED"
        report.write_text(json.dumps(data))
        self.assertFalse(vp.verify_package(good)["ok"])

    def test_craft_portability_maps_vsr_craft_and_keeps_ride(self):
        self.write(self.stock, "ivtank.odf", 'classLabel = "tank"\n')
        inf = '[DESCRIPTION]\r\nmissionName = "Craft"\r\n[VRV]\r\nride = "ivtank"\r\n'
        bzn_path = self.make_map(bzn=old_bzn("testmap", tokens=["ivtank_vsr"]), inf=inf)
        result, out = self.export(bzn_path)
        self.assertEqual(result["status"], vp.STATUS_STOCK)
        manifest = json.loads((out / "manifest.json").read_text())
        self.assertEqual(manifest["craft_conversion"][0]["replaced"], {"ivtank_vsr": "ivtank"})
        self.assertIn(b"ivtank", (out / "testmap.bzn").read_bytes())
        self.assertNotIn(b"ivtank_vsr", (out / "testmap.bzn").read_bytes())
        self.assertIn('ride = "ivtank"', (out / "testmap.vrvmeta").read_text())
        self.assertTrue(vp.verify_package(out)["ok"])

    def test_semantic_roundtrip_is_lossless_for_modern_map(self):
        self.write(self.stock, "testcraft.odf", 'classLabel = "tank"\n')
        bzn_path = self.make_map(bzn=modern_bzn("testmap", dll="Instant.dll", craft="testcraft"))
        fp = vp.semantic_fingerprint(bzn_path)
        self.assertEqual(fp["bzn_schema"], "200")
        result = vp.roundtrip_bzn_check(bzn_path)
        self.assertTrue(result["ok"], result)
        self.assertTrue(result["semantics_equal"])
        self.assertTrue(result["proof_restore_exact"])

    def test_no_absolute_paths_leak_into_package_metadata(self):
        bzn_path = self.make_map(inf='[DESCRIPTION]\r\nmissionName = "NoLeak"\r\n[VRV]\r\nsandbox = 1\r\n')
        result, out = self.export(bzn_path)
        for rel in ("manifest.json", "compatibility-report.json", "metadata/vrv.json"):
            text = (out / rel).read_text()
            self.assertNotIn(str(self.root).lower(), text.lower())
            self.assertNotRegex(text, r"[A-Za-z]:[\\/]")
        self.assertTrue(vp.verify_package(out)["ok"])


if __name__ == "__main__":
    unittest.main(verbosity=2)
