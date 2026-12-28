"""Edit one patch against its predecessors in an isolated Git directory."""

from __future__ import annotations

import shutil
import tempfile
from pathlib import Path

from sources import LAYERS, apply_layers, copy_sources, git, patch_paths, source_path


def edit_patch(root: Path, xp: Path, patch: Path, extra: list[str], refresh: bool) -> None:
	patch = patch.resolve()
	if patch.parent.parent != root / "patches" or patch.suffix != ".patch":
		raise RuntimeError("Choose patches/LAYER/NAME.patch")
	layer = patch.parent.name
	layers = LAYERS if layer in LAYERS else (layer,)
	original = patch.read_bytes() if patch.exists() else b""
	edit = root / "out/edit" / patch.parent.name / patch.stem
	edit.parent.mkdir(parents=True, exist_ok=True)
	with tempfile.TemporaryDirectory(dir=edit.parent) as tmp:
		temp = Path(tmp)
		work = temp / "work"
		work.mkdir()
		if refresh:
			if extra or not (edit / ".git/base-tree").is_file():
				raise RuntimeError(f"Run --edit-patch {patch} first. Only --edit-patch accepts extra paths.")
			if (edit / ".git/original.patch").read_bytes() != original:
				raise RuntimeError(f"{patch} changed since checkout. Your edits are still in {edit}.")
			base = (edit / ".git/base-tree").read_text().strip()
			if git(edit, "ls-files", "--others", "--exclude-standard") or git(edit, "diff", "--name-only", "--diff-filter=ADRT", base):
				raise RuntimeError("Only modify existing sources. Add new files to overlays/ instead.")
			diff = git(
				edit, "diff", "--full-index", "--binary", "--no-ext-diff", "--no-textconv",
				"--no-color", "--src-prefix=a/", "--dst-prefix=b/", base,
			)
			if not diff:
				raise RuntimeError(f"No changes in {edit}")
			# Check all subsequent patches in this build, excluding unrelated components.
			preamble = original.partition(b"diff --git ")[0] if b"diff --git " in original else b""
			(temp / "overlays").symlink_to(root / "overlays", target_is_directory=True)
			for name in layers:
				if (root / "patches" / name).is_dir():
					shutil.copytree(root / "patches" / name, temp / "patches" / name)
			candidate = temp / patch.relative_to(root)
			candidate.parent.mkdir(exist_ok=True, parents=True)
			candidate.write_bytes(preamble + diff)
			apply_layers(temp, xp, work, layers=layers, prepared=root / "out/src")
			patch.parent.mkdir(exist_ok=True, parents=True)
			candidate.replace(patch)
			(edit / ".git/original.patch").write_bytes(patch.read_bytes())
			print(f"[patch] refreshed {patch}")
			return

		if edit.exists():
			raise RuntimeError(f"Already checked out in {edit}. Move that directory aside to start over.")
		files = apply_layers(root, xp, work, before=patch, layers=layers)
		paths = [source_path(name) for name in extra]
		if original:
			paths.extend(patch_paths(work, patch))
		if not paths:
			raise RuntimeError("For a new patch, supply the XP-relative source paths to edit.")
		checkout = temp / "edit"
		checkout.mkdir()
		git(checkout, "init", "-q", "--template=")
		git(checkout, "config", "core.autocrlf", "false")
		copy_sources(xp, files, checkout, paths, patch, root / "out/src")
		git(checkout, "add", "-f", ".")
		(checkout / ".git/base-tree").write_bytes(git(checkout, "write-tree"))
		(checkout / ".git/original.patch").write_bytes(original)
		if original:
			git(checkout, "apply", "--whitespace=nowarn", str(patch))
		checkout.rename(edit)
		print(f"[patch] edit files in {edit}")
