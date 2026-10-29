"""Wire-format, safety, and exact round-trip tests for the BZN converter."""
from __future__ import annotations

import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import bzn_compat as compat


def record(kind: int, payload: bytes) -> bytes:
    return struct.pack("<BH", kind, len(payload)) + payload


def string(value: bytes) -> bytes:
    return record(2, bytes([len(value)])) + record(2, value)


def floating(value: float) -> bytes:
    return record(5, struct.pack("<f", value))


def binary_map(modern: bool = True, named: bool = False, ratio_bits: bytes | None = None) -> bytes:
    prefix = b"version [1] =\r\n1196\r\nsaveType [1] =\r\n0\r\nbinarySave [1] =\r\ntrue\r\n"
    sequence = 17 | (0 if named else 0x800000)
    obj = string(b"testcraft") + record(4, struct.pack("<I", sequence)) + record(2, b"\x01")
    if named:
        obj += string(b"unit_label")
    obj += record(1, b"\x01") + record(8, struct.pack("<I", 1)) + record(12, bytes(range(64)))
    obj += record(4, struct.pack("<i", 0)) + floating(22) + floating(100) + floating(1)
    obj += string(b"testpilot")
    if modern:
        obj += record(5, ratio_bits) if ratio_bits is not None else floating(0.3)
    obj += floating(1) + b"".join(floating(value) for value in (200, 0.005, 0, 1e30, 80, 0.0125))
    obj += b"".join(record(9, bytes([value]) * 12) for value in (1, 2, 3))
    obj += string(b"Test craft")
    return (prefix + string(b"test.bzn") + record(4, struct.pack("<i", 1))
            + record(4, struct.pack("<i", 0)) + record(2, b"terrain\0".ljust(100, b"\0"))
            + record(4, struct.pack("<i", 1)) + obj + record(0, b"opaque-tail"))


def text_map(modern: bool = True, newline: bytes = b"\r\n") -> bytes:
    lines = [b"version [1] =", b"1196", b"saveType [1] =", b"0", b"binarySave [1] =", b"false",
             b"msn_filename = test.bzn", b"[GameObject]", b"objClass = testcraft", b"seqno [1] =",
             b"800011", b"curPilot = testpilot"]
    if modern:
        lines += [b"ejectRatio [1] =", b"3.00000012e-01"]
    lines += [b"illumination [1] =", b"1.00000000e+00", b"euler =", b" mass [1] =", b"200"]
    return newline.join(lines) + newline


class ConverterTests(unittest.TestCase):
    def test_empty_map_is_distinct_from_missing_declared_objects(self):
        source = binary_map(False)
        start, _ = compat.header(source)
        items = compat.records(source, start)
        # The native map header declares the count after filename, sequence,
        # save kind and terrain. A zero-object startup mission is a valid map.
        _, after_name = compat.string_at(items, 0)
        count_index = after_name + 3
        empty = (source[:items[count_index].offset] + record(4, bytes(4))
                 + record(0, b"opaque-tail"))
        self.assertEqual(compat.inspect_map(empty)["objects"], 0)
        self.assertEqual(compat.convert_map(empty, "185")[0], empty)
        with self.assertRaisesRegex(compat.ConversionError, "Declared object count"):
            compat.inspect_map(source[:items[count_index].end] + record(0, b"opaque-tail"))

    def test_binary_conversion_preserves_every_unrelated_byte(self):
        source = binary_map()
        output, proof = compat.convert_map(source, "185")
        self.assertEqual(len(proof["changes"]), 1)
        change = proof["changes"][0]
        self.assertEqual(change["field"], "ejectRatio")
        self.assertEqual(len(bytes.fromhex(change["removed"])), 7)
        self.assertEqual(output, source[:change["offset"]] + source[change["offset"] + 7:])
        self.assertEqual(compat.inspect_map(output)["schema"], "185")

    def test_binary_round_trip_preserves_all_float_bits(self):
        for bits in (b"\x9a\x99\x99\x3e", b"\0\0\0\0", b"\0\0\x80\x3f", b"\x01\0\xc0\x7f"):
            for named in (False, True):
                source = binary_map(named=named, ratio_bits=bits)
                output, proof = compat.convert_map(source, "185")
                restored, _ = compat.convert_map(output, "200", metadata=json.loads(json.dumps(proof)))
                self.assertEqual(restored, source)
                self.assertEqual(compat.digest(restored), proof["source_sha256"])

    def test_ascii_round_trip_keeps_spelling_and_line_endings(self):
        for newline in (b"\r\n", b"\n"):
            source = text_map(newline=newline)
            output, proof = compat.convert_map(source, "185")
            self.assertNotIn(b"ejectRatio", output)
            restored, _ = compat.restore_map(output, proof)
            self.assertEqual(restored, source)

    def test_legacy_without_sidecar_requires_explicit_instance_value(self):
        for source in (binary_map(False), text_map(False)):
            with self.assertRaisesRegex(compat.ConversionError, "explicit"):
                compat.convert_map(source, "200")
            output, proof = compat.convert_map(source, "200", ratio=0.125)
            self.assertEqual(compat.inspect_map(output)["later_crafts"], 1)
            self.assertEqual(compat.restore_map(output, proof)[0], source)

    def test_idempotent_target_conversion(self):
        source = binary_map(False)
        output, proof = compat.convert_map(source, "185")
        self.assertEqual(output, source)
        self.assertEqual(proof["changes"], [])

    def test_idempotence_keeps_original_restoration_proof(self):
        source = binary_map()
        output, proof = compat.convert_map(source, "185")
        repeated, retained = compat.convert_map(output, "185", metadata=proof)
        self.assertEqual(repeated, output)
        self.assertEqual(compat.restore_map(repeated, retained)[0], source)

    def test_later_visibility_mask_is_removed_only_at_its_typed_boundary(self):
        source = binary_map().replace(b"1196", b"1197", 1)
        tail = string(b"Test craft")
        visibility = record(2, b"\x24") + record(3, b"\xff\xff")
        damping = record(3, b"\x12\x34")
        rest = record(4, b"\xff\xff\0\0") + record(3, b"\x02\0")
        source = source.replace(tail, tail + visibility + damping + rest, 1)
        output, proof = compat.convert_map(source, "185")
        self.assertEqual([change["field"] for change in proof["changes"]], ["ejectRatio", "isDamped"])
        self.assertEqual(compat.inspect_map(output)["damping_fields"], 0)
        self.assertEqual(compat.restore_map(output, proof)[0], source)
        # A similar record in an opaque payload must remain byte-exact.
        payload = record(0, source)
        opaque, opaque_proof = compat.convert_map(source + payload, "185")
        self.assertTrue(opaque.endswith(payload))
        self.assertEqual(len(opaque_proof["changes"]), 2)

    def test_text_visibility_mask_requires_the_named_neighbours(self):
        source = text_map().replace(b"1196", b"1200", 1)
        source += b"isVisible [1] =\r\n65535\r\nisDamped [1] =\r\n65535\r\nEffectsMask [1] =\r\n65535\r\n"
        output, proof = compat.convert_map(source, "185")
        self.assertNotIn(b"isDamped", output)
        self.assertEqual(compat.restore_map(output, proof)[0], source)
        with self.assertRaisesRegex(compat.ConversionError, "visibility prefix"):
            compat.convert_map(source.replace(b"isVisible", b"unknown__"), "185")

    def test_pack_preserves_assets_refuses_overlap_and_preflights_all_maps(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            original, converted = root / "original", root / "converted"
            original.mkdir()
            (original / "test.bzn").write_bytes(binary_map())
            (original / "test.ter").write_bytes(b"opaque terrain\x00\xff")
            with self.assertRaisesRegex(compat.ConversionError, "overlap"):
                compat.convert_pack(original, original / "nested", "185")
            rows = compat.convert_pack(original, converted, "185")
            self.assertEqual(len(rows), 1)
            self.assertEqual((converted / "test.ter").read_bytes(), (original / "test.ter").read_bytes())
            self.assertEqual((original / "test.bzn").read_bytes(), binary_map())
            restored = root / "restored"
            compat.convert_pack(converted, restored, "200")
            self.assertEqual((restored / "test.bzn").read_bytes(), binary_map())
            (original / "zz_bad.bzn").write_bytes(b"bad map")
            with self.assertRaises(compat.ConversionError):
                compat.convert_pack(original, root / "rejected", "185")
            self.assertFalse((root / "rejected").exists())

    def test_edited_input_and_corrupt_sidecar_refuse_exact_restoration(self):
        output, proof = compat.convert_map(binary_map(), "185")
        with self.assertRaisesRegex(compat.ConversionError, "changed"):
            compat.restore_map(output + b"edit", proof)
        proof["changes"][0]["removed"] = "00000000000000"
        with self.assertRaisesRegex(compat.ConversionError, "original hash"):
            compat.restore_map(output, proof)

    def test_bad_header_saved_game_and_truncated_records_are_rejected(self):
        for source in (b"not a BZN", binary_map().replace(b"1196", b"1195", 1),
                       binary_map().replace(b"saveType [1] =\r\n0", b"saveType [1] =\r\n1", 1),
                       binary_map()[:-1], binary_map() + b"\x05"):
            with self.assertRaises(compat.ConversionError):
                compat.inspect_map(source)

    def test_opaque_payload_cannot_be_mistaken_for_an_object(self):
        source = binary_map()
        embedded = source[compat.header(source)[0]:]
        with_payload = source + record(0, embedded)
        self.assertEqual(compat.inspect_map(with_payload)["objects"], 1)

    def test_unknown_craft_sequence_is_not_patched_by_pattern_guess(self):
        source = binary_map()
        marker = record(9, bytes([1]) * 12)
        source = source.replace(marker, floating(0.5) + marker, 1)
        with self.assertRaisesRegex(compat.ConversionError, "Unrecognized craft"):
            compat.convert_map(source, "185")

    def test_input_and_existing_different_output_are_protected(self):
        with tempfile.TemporaryDirectory() as temporary:
            source = Path(temporary) / "test.bzn"
            source.write_bytes(binary_map())
            output, proof = compat.convert_map(source.read_bytes(), "185")
            with self.assertRaisesRegex(compat.ConversionError, "overwrite"):
                compat.write_result(source, source, output, proof)
            destination = Path(temporary) / "out/test.bzn"
            compat.write_result(source, destination, output, proof)
            compat.write_result(source, destination, output, proof)
            self.assertEqual(destination.read_bytes(), output)
            with self.assertRaisesRegex(compat.ConversionError, "overwritten"):
                compat.write_result(source, destination, b"different", proof)


class PrefixedCraftTests(unittest.TestCase):
    def test_a_craft_with_its_own_fields_first_loses_its_ratio(self):
        # Turrets, scavengers, the constructor, pilots and Scion spires save
        # their own fields before abandoned (T-493, Chillzone).
        source = binary_map()
        matrix = record(12, bytes(range(64)))
        prefixed = source.replace(matrix, matrix + record(1, b"\x00") + record(0, struct.pack("<i", 2)), 1)
        info = compat.inspect_map(prefixed)
        self.assertEqual((info["crafts"], info["later_crafts"]), (1, 1))
        output, proof = compat.convert_map(prefixed, "185")
        self.assertEqual(len(output), len(prefixed) - 7)
        self.assertEqual(compat.inspect_map(output)["later_crafts"], 0)
        self.assertEqual(compat.restore_map(output, proof)[0], prefixed)


class OwnedMapTests(unittest.TestCase):
    def test_available_owned_pack_round_trips_exactly(self):
        root = Path(__file__).resolve().parents[3] / "vac34_maps"
        files = sorted(root.rglob("*.bzn")) if root.exists() else []
        if not files:
            self.skipTest("The owner's map pack is not part of a public source clone.")
        # Ten MPI maps and Chillzone (T-493).
        self.assertEqual(len(files), 11)
        for path in files:
            with self.subTest(map=path.name):
                source = path.read_bytes()
                info = compat.inspect_map(source)
                output, proof = compat.convert_map(source, "185")
                # ejectRatio (7 bytes a craft) and, in Chillzone's 1200 layout,
                # isDamped (5 bytes an object) go.
                self.assertEqual(len(output), len(source) - 7 * info["later_crafts"] - 5 * info["damping_fields"])
                self.assertEqual(compat.inspect_map(output)["objects"], info["objects"])
                restored, _ = compat.restore_map(output, proof)
                self.assertEqual(restored, source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
