"""Focused checks for tools/Fix-MapPackNames.py (T-865)."""
import importlib.util
import io
import shutil
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

TOOL = Path(__file__).resolve().parents[1] / "Fix-MapPackNames.py"
SAMPLE = Path(__file__).resolve().parents[2] / "mod/Data/Maps/Hard/vsrhard.bzn"


def load_tool():
    spec = importlib.util.spec_from_file_location("fix_map_pack_names", TOOL)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def run_tool(tool, *args):
    argv = sys.argv
    sys.argv = [str(TOOL), *map(str, args)]
    out = io.StringIO()
    try:
        with redirect_stdout(out):
            code = tool.main()
    finally:
        sys.argv = argv
    return code, out.getvalue()


def embedded_name(path):
    data = path.read_bytes()
    header = data.index(b"binarySave [1] =\r\ntrue\r\n") + len(b"binarySave [1] =\r\ntrue\r\n")
    tool = load_tool()
    name, _, _ = tool.read_record(data, header)
    return name


class FixMapPackNamesTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not SAMPLE.exists():
            raise unittest.SkipTest(f"repository map missing: {SAMPLE}")
        cls.tool = load_tool()
        cls.sample = SAMPLE.read_bytes()

    def setUp(self):
        self.work = Path(tempfile.mkdtemp(prefix="VRV-mapnames-"))

    def tearDown(self):
        shutil.rmtree(self.work, ignore_errors=True)

    def write(self, relative, data=None):
        path = self.work / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(self.sample if data is None else data)
        return path

    def test_a_map_that_embeds_its_own_name_passes(self):
        self.write("Hard/vsrhard.bzn")
        code, out = run_tool(self.tool, self.work)
        self.assertEqual(code, 0, out)
        self.assertIn("PASS: 1 map file", out)

    def test_a_map_that_embeds_another_name_is_reported(self):
        path = self.write("Other/other.bzn")
        code, out = run_tool(self.tool, self.work)
        self.assertEqual(code, 2, out)
        self.assertIn("vsrhard.bzn -> other.bzn", out)
        self.assertEqual(path.read_bytes(), self.sample, "check mode must not write")

    def test_apply_fixes_the_header_and_keeps_every_other_byte(self):
        path = self.write("Other/other.bzn")
        backup = self.work / "backup"
        code, out = run_tool(self.tool, "--apply", "--backup", backup, self.work)
        self.assertEqual(code, 0, out)
        self.assertEqual(embedded_name(path), b"other.bzn")
        self.assertEqual((backup / "Other/other.bzn").read_bytes(), self.sample,
                         "the original bytes must be preserved in the backup")
        fixed = path.read_bytes()
        self.assertNotEqual(fixed, self.sample)
        # The object payload after the two header records is untouched.
        header = b"binarySave [1] =\r\ntrue\r\n"
        old_tail = self.sample[self.sample.index(header) + len(header):]
        new_tail = fixed[fixed.index(header) + len(header):]
        self.assertTrue(old_tail.endswith(new_tail[-4096:]), "payload tail changed")
        self.assertEqual(len(fixed), len(self.sample) + len(b"other.bzn") - len(b"vsrhard.bzn"))

    def test_second_apply_is_a_no_op(self):
        self.write("Other/other.bzn")
        backup = self.work / "backup"
        self.assertEqual(run_tool(self.tool, "--apply", "--backup", backup, self.work)[0], 0)
        before = (self.work / "Other/other.bzn").read_bytes()
        code, out = run_tool(self.tool, "--apply", "--backup", backup, self.work)
        self.assertEqual(code, 0, out)
        self.assertIn("PASS: 1 map file", out)
        self.assertEqual((self.work / "Other/other.bzn").read_bytes(), before)

    def test_a_file_without_the_bzn_header_is_an_error(self):
        path = self.write("Broken/broken.bzn", b"not a bzn")
        code, out = run_tool(self.tool, self.work)
        self.assertEqual(code, 1, out)
        self.assertIn("error", out)
        self.assertEqual(path.read_bytes(), b"not a bzn")

    def test_apply_requires_a_backup_folder(self):
        self.write("Other/other.bzn")
        with self.assertRaises(SystemExit):
            run_tool(self.tool, "--apply", self.work)


if __name__ == "__main__":
    unittest.main()
