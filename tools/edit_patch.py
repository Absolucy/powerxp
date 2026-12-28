"""Edit one patch against its predecessors in an isolated Git directory."""

from __future__ import annotations

import shutil
import tempfile
from pathlib import Path

from sources import LAYERS, apply_layers, copy_sources, git, patch_paths, source_path


def edit_patch(root: Path, xp: Path, patch: Path, extra: list[str], refresh: bool) -> None:
	patch = patch.resolve()
	if patch.parent not in [root / "patches" / layer for layer in LAYERS] or patch.suffix != ".patch":
		raise RuntimeError("Choose patches/common/NAME.patch or patches/kernel/NAME.patch")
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
			# Keep the rationale and check the complete series, including all later patches.
			preamble = original.partition(b"diff --git ")[0] if b"diff --git " in original else b""
			(temp / "overlays").symlink_to(root / "overlays", target_is_directory=True)
			shutil.copytree(root / "patches", temp / "patches")
			candidate = temp / patch.relative_to(root)
			candidate.write_bytes(preamble + diff)
			apply_layers(temp, xp, work)
			candidate.replace(patch)
			(edit / ".git/original.patch").write_bytes(patch.read_bytes())
			print(f"[patch] refreshed {patch}")
			return

		if edit.exists():
			raise RuntimeError(f"Already checked out in {edit}. Move that directory aside to start over.")
		files = apply_layers(root, xp, work, before=patch)
		paths = [source_path(name) for name in extra]
		if original:
			paths.extend(patch_paths(work, patch))
		if not paths:
			raise RuntimeError("For a new patch, supply the XP-relative source paths to edit.")
		checkout = temp / "edit"
		checkout.mkdir()
		git(checkout, "init", "-q", "--template=")
		git(checkout, "config", "core.autocrlf", "false")
		copy_sources(xp, files, checkout, paths, patch)
		git(checkout, "add", "-f", ".")
		(checkout / ".git/base-tree").write_bytes(git(checkout, "write-tree"))
		(checkout / ".git/original.patch").write_bytes(original)
		if original:
			git(checkout, "apply", "--whitespace=nowarn", str(patch))
		checkout.rename(edit)
		print(f"[patch] edit files in {edit}")
