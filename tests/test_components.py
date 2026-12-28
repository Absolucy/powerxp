import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from edit_patch import edit_patch
from sources import EXTERNAL_ROOTS, publish, stage_component


class ComponentTests(unittest.TestCase):
	def setUp(self):
		temp = tempfile.TemporaryDirectory()
		self.addCleanup(temp.cleanup)
		self.root = Path(temp.name)
		self.xp = self.root / "xp"
		self.prepared = self.root / "out/src"
		self.reactos = self.root / "reactos"
		self.enterContext(patch.dict(EXTERNAL_ROOTS, {"@reactos": self.reactos}))
		for tree, value in ((self.xp, "xp"), (self.prepared, "kernel"), (self.reactos, "reactos")):
			(tree / "inc").mkdir(parents=True)
			(tree / "inc/api.h").write_text(value + "\n")

	def test_component_edits_keep_inputs_and_variants_separate(self):
		paths = {"inc/api.h": "xp", "@prepared/inc/api.h": "kernel", "@reactos/inc/api.h": "reactos"}
		for name in ("gui", "loader"):
			series = self.root / "patches" / name / "01-api.patch"
			series.parent.mkdir(parents=True)
			edit_patch(self.root, self.xp, series, list(paths), refresh=False)
			for rel, base in paths.items():
				src = self.root / "out/edit" / name / "01-api" / rel
				self.assertEqual(src.read_text(), base + "\n")
				src.write_text(f"{name}-{base}\n")
			edit_patch(self.root, self.xp, series, [], refresh=True)
			stage_component(self.root, self.xp, name)

		for name in ("gui", "loader"):
			for rel, base in paths.items():
				src = self.root / "out/components" / name / rel
				self.assertEqual(src.read_text(), f"{name}-{base}\n")
		self.assertEqual((self.xp / "inc/api.h").read_text(), "xp\n")
		self.assertEqual((self.prepared / "inc/api.h").read_text(), "kernel\n")
		self.assertEqual((self.reactos / "inc/api.h").read_text(), "reactos\n")

	def test_removing_subtree_retires_links_but_keeps_overlay(self):
		overlay = self.root / "overlays/gui/inc/extra.h"
		overlay.parent.mkdir(parents=True)
		overlay.write_text("extra\n")
		stage = stage_component(self.root, self.xp, "gui", subtrees=["inc"])
		self.assertEqual((stage / "inc/api.h").resolve(), self.xp / "inc/api.h")
		stage_component(self.root, self.xp, "gui")
		self.assertFalse(os.path.lexists(stage / "inc/api.h"))
		self.assertEqual((stage / "inc/extra.h").resolve(), overlay)

	def test_overlay_collision_checks_external_root(self):
		overlay = self.root / "overlays/gui/@reactos/inc/api.h"
		overlay.parent.mkdir(parents=True)
		overlay.write_text("collision\n")
		with self.assertRaisesRegex(RuntimeError, "would replace"):
			stage_component(self.root, self.xp, "gui")
		self.assertEqual((self.reactos / "inc/api.h").read_text(), "reactos\n")

	def test_publish_replaces_link_and_preserves_unchanged_mtime(self):
		original = self.xp / "inc/api.h"
		dest = self.root / "api.h"
		dest.symlink_to(original)
		src = self.root / "input.h"
		src.write_bytes(b"// \xe9\r\n")
		publish(src, dest)
		self.assertFalse(dest.is_symlink())
		self.assertEqual(dest.read_bytes(), src.read_bytes())
		self.assertEqual(original.read_text(), "xp\n")
		os.utime(dest, (1, 1))
		publish(src, dest)
		self.assertEqual(dest.stat().st_mtime_ns, 1_000_000_000)

	def test_preapplied_patch_uses_the_same_edit_base(self):
		patch = self.root / "patches/gui/01-header.patch"
		edit_patch(self.root, self.xp, patch, ["inc/api.h"], refresh=False)
		editor = self.root / "out/edit/gui/01-header"
		(editor / "inc/api.h").write_text("ported\n")
		edit_patch(self.root, self.xp, patch, [], refresh=True)
		original_diff = patch.read_bytes()
		stage = stage_component(self.root, self.xp, "gui")
		self.assertEqual((stage / "inc/api.h").read_text(), "ported\n")

		# A local checkout may already contain the complete change.
		original = self.xp / "inc/api.h"
		original.write_text("ported\n")
		stage_component(self.root, self.xp, "gui")
		editor.rename(self.root / "first-edit")
		edit_patch(self.root, self.xp, patch, [], refresh=False)
		edit_patch(self.root, self.xp, patch, [], refresh=True)
		self.assertEqual(patch.read_bytes(), original_diff)
		self.assertEqual(original.read_text(), "ported\n")

		original.write_text("unrelated\n")
		with self.assertRaises(RuntimeError):
			stage_component(self.root, self.xp, "gui")
		self.assertEqual((stage / "inc/api.h").read_text(), "ported\n")
