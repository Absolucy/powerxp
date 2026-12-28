import os
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from edit_patch import edit_patch
from sources import prepare_sources


class SourceStageTests(unittest.TestCase):
	def setUp(self):
		temp = tempfile.TemporaryDirectory()
		self.addCleanup(temp.cleanup)
		self.root = Path(temp.name)
		self.xp = self.root / "xp"
		self.dst = self.root / "out/src"
		for layer in ("common", "kernel"):
			(self.root / "patches" / layer).mkdir(parents=True)
			(self.root / "overlays" / layer / "inc").mkdir(parents=True)
		(self.xp / "inc").mkdir(parents=True)
		self.original = self.xp / "inc/sdk.h"
		self.original.write_bytes(self.header(b"xp"))
		(self.xp / "inc/other.h").write_bytes(b"unmodified\n")
		self.staged = self.dst / "inc/sdk.h"
		self.extra = self.root / "overlays/kernel/inc/ppc.h"

	@staticmethod
	def header(value):
		return b"// caf\xe9\r\n" + value + b"\r\n"

	def patch(self, name, old, new):
		path = self.root / "patches" / (name + ".patch")
		path.write_bytes(
			b"diff --git a/inc/sdk.h b/inc/sdk.h\n"
			b"--- a/inc/sdk.h\n+++ b/inc/sdk.h\n"
			b"@@ -1,2 +1,2 @@\n // caf\xe9\r\n-" + old + b"\r\n+" + new + b"\r\n"
		)
		return path

	def prepare(self, clean=False):
		prepare_sources(self.root, self.xp, self.dst, ["inc"], [("inc/SDK.h", "sdk.h")], clean=clean)

	def test_order_bytes_aliases_and_incremental_build(self):
		self.patch("kernel/01", b"two", b"kernel")
		self.patch("common/20", b"one", b"two")
		self.patch("common/10", b"xp", b"one")
		self.prepare(clean=True)
		self.assertEqual(self.staged.read_bytes(), self.header(b"kernel"))
		self.assertEqual(self.original.read_bytes(), self.header(b"xp"))
		self.assertEqual((self.dst / "inc/SDK.h").resolve(), self.staged.resolve())
		self.assertEqual((self.dst / "inc/other.h").resolve(), self.xp / "inc/other.h")
		os.utime(self.staged, (1, 1))
		self.prepare()
		self.assertEqual(self.staged.stat().st_mtime_ns, 1_000_000_000)

	def test_removed_patch_and_overlay(self):
		patch = self.patch("common/01", b"xp", b"modified")
		self.extra.write_bytes(b"new file\n")
		self.prepare()
		extra = self.dst / "inc/ppc.h"
		self.assertEqual(extra.resolve(), self.extra)
		self.extra.write_bytes(b"live edit\n")
		self.assertEqual(extra.read_bytes(), self.extra.read_bytes())
		self.assertEqual(self.staged.read_bytes(), self.header(b"modified"))
		patch.unlink()
		self.extra.unlink()
		self.prepare()
		self.assertEqual(self.staged.resolve(), self.original)
		self.assertFalse(os.path.lexists(extra))

	def test_replacement_requires_explicit_path(self):
		replacement = self.root / "overlays/common/inc/sdk.h"
		replacement.write_bytes(b"full replacement\n")
		with self.assertRaises(RuntimeError):
			self.prepare()
		(self.root / "overlays/common.replacements").write_text("inc/sdk.h\n")
		self.prepare()
		self.assertEqual(self.staged.read_bytes(), replacement.read_bytes())
		self.assertEqual(self.original.read_bytes(), self.header(b"xp"))

	def test_failed_patch_preserves_previous_stage(self):
		self.patch("common/01", b"xp", b"working")
		self.prepare()
		self.patch("common/01", b"xp", b"new")
		self.patch("kernel/01", b"missing", b"broken")
		self.extra.write_bytes(b"pending\n")
		with self.assertRaises(RuntimeError):
			self.prepare()
		self.assertEqual(self.staged.read_bytes(), self.header(b"working"))
		self.assertFalse(os.path.lexists(self.dst / "inc/ppc.h"))
		self.assertEqual(self.original.read_bytes(), self.header(b"xp"))

	def test_refresh_respects_predecessors_and_keeps_description(self):
		self.patch("common/01", b"xp", b"shared")
		patch = self.patch("kernel/01", b"shared", b"old")
		patch.write_bytes(b"Reason for change\n\n" + patch.read_bytes())
		edit_patch(self.root, self.xp, patch, [], refresh=False)
		edited = self.root / "out/edit/kernel/01/inc/sdk.h"
		self.assertEqual(edited.read_bytes(), self.header(b"old"))
		edited.write_bytes(self.header(b"new"))
		edit_patch(self.root, self.xp, patch, [], refresh=True)
		self.assertTrue(patch.read_bytes().startswith(b"Reason for change\n\ndiff --git "))
		self.prepare()
		self.assertEqual(self.staged.read_bytes(), self.header(b"new"))
		self.assertEqual(self.original.read_bytes(), self.header(b"xp"))

	def test_refresh_rejects_conflict_with_later_patch(self):
		patch = self.patch("common/01", b"xp", b"shared")
		original = patch.read_bytes()
		self.patch("kernel/01", b"shared", b"kernel")
		edit_patch(self.root, self.xp, patch, [], refresh=False)
		edited = self.root / "out/edit/common/01/inc/sdk.h"
		edited.write_bytes(self.header(b"conflict"))
		with self.assertRaisesRegex(RuntimeError, "kernel/01.patch"):
			edit_patch(self.root, self.xp, patch, [], refresh=True)
		self.assertEqual(patch.read_bytes(), original)
		self.assertEqual(edited.read_bytes(), self.header(b"conflict"))

	def test_new_patch_and_concurrent_change(self):
		patch = self.root / "patches/kernel/new.patch"
		edit_patch(self.root, self.xp, patch, ["inc/sdk.h"], refresh=False)
		edited = self.root / "out/edit/kernel/new/inc/sdk.h"
		edited.write_bytes(self.header(b"new"))
		edit_patch(self.root, self.xp, patch, [], refresh=True)
		self.prepare()
		self.assertEqual(self.staged.read_bytes(), self.header(b"new"))
		self.patch("kernel/new", b"xp", b"other")
		with self.assertRaisesRegex(RuntimeError, "changed since checkout"):
			edit_patch(self.root, self.xp, patch, [], refresh=True)
		self.prepare()
		self.assertEqual(self.staged.read_bytes(), self.header(b"other"))

	def test_refresh_catches_untracked_additions(self):
		patch = self.patch("kernel/01", b"xp", b"changed")
		edit_patch(self.root, self.xp, patch, [], refresh=False)
		added = self.root / "out/edit/kernel/01/inc/new.h"
		added.write_text("new file\n")
		with self.assertRaisesRegex(RuntimeError, "overlays/"):
			edit_patch(self.root, self.xp, patch, [], refresh=True)
