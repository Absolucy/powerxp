"""Assemble the PowerXP source tree without writing through links to XP or overlays."""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import tempfile
from pathlib import Path

LAYERS = ("common", "kernel")


def git(directory: Path, *args: str) -> bytes:
	result = subprocess.run(["git", *args], cwd=directory, capture_output=True, check=False)
	if result.returncode:
		raise RuntimeError(f"git {' '.join(args)}\n{os.fsdecode(result.stderr).strip()}")
	return result.stdout


def source_path(name: str) -> Path:
	rel = Path(name)
	if not rel.parts or rel.is_absolute() or ".." in rel.parts or ".git" in rel.parts:
		raise RuntimeError(f"Invalid XP source path: {name}")
	return rel


def patch_paths(work: Path, patch: Path) -> list[Path]:
	# Let Git parse quoted filenames, whitespace and hunk boundaries.
	stats = git(work, "apply", "--numstat", "-z", str(patch))
	if not stats:
		raise RuntimeError(f"{patch}: no targets")
	return [source_path(os.fsdecode(row.split(b"\t", 2)[2])) for row in stats.rstrip(b"\0").split(b"\0")]


def add_overlays(root: Path, layer: str, xp: Path, files: dict[Path, Path]) -> None:
	directory = root / "overlays" / layer
	manifest = directory.with_suffix(".replacements")
	allowed = set()
	if manifest.exists():
		allowed = {
			source_path(line.strip()) for line in manifest.read_text().splitlines()
			if line.strip() and not line.lstrip().startswith("#")
		}
	for src in sorted(directory.rglob("*")):
		if src.is_symlink():
			raise RuntimeError(f"Expected a real overlay source at {src}")
		if src.is_dir():
			continue
		rel = src.relative_to(directory)
		if rel in files or (xp / rel).exists():
			if rel not in allowed:
				raise RuntimeError(f"{src} would replace {rel}. Use a patch or list it in {manifest}.")
			allowed.remove(rel)
		files[rel] = src
	if allowed:
		raise RuntimeError(f"{manifest}: unused replacement for {min(allowed)}")


def copy_sources(xp: Path, files: dict[Path, Path], work: Path, paths: list[Path], patch: Path) -> None:
	for rel in paths:
		src = files.get(rel, xp / rel)
		if not src.is_file():
			raise RuntimeError(f"{patch}: missing source {rel}. Put new files in overlays/{patch.parent.name}/.")
		if src != work / rel:
			(work / rel).parent.mkdir(parents=True, exist_ok=True)
			shutil.copyfile(src, work / rel)


def apply_layers(root: Path, xp: Path, work: Path, before: Path | None = None) -> dict[Path, Path]:
	"""Apply the series to private copies. Only the paths touched by a diff need copying."""
	git(work, "init", "-q", "--template=")
	files: dict[Path, Path] = {}
	for layer in LAYERS:
		add_overlays(root, layer, xp, files)
		series = root / "patches" / layer
		for patch in sorted(series.glob("*.patch")):
			if before and before.parent == series and patch >= before:
				break
			paths = patch_paths(work, patch)
			copy_sources(xp, files, work, paths, patch)
			git(work, "apply", "--whitespace=nowarn", str(patch))
			for rel in paths:
				if (work / rel).is_symlink() or not (work / rel).is_file():
					raise RuntimeError(f"{patch}: expected a regular file at {rel}")
				files[rel] = work / rel
		if before and before.parent == series:
			break
	return files


def link_xp(xp: Path, dst: Path, subtrees: list[str], aliases: list[tuple[str, str]]) -> None:
	for subtree in subtrees:
		for path, dirs, names in os.walk(xp / subtree):
			dirs[:] = [d for d in dirs if d.lower() not in ("obj", "objfre", "objchk")]
			dest = dst / Path(path).relative_to(xp)
			dest.mkdir(parents=True, exist_ok=True)
			for name in names:
				(dest / name).symlink_to(Path(path) / name)
	for rel, target in aliases:
		link = dst / rel
		if not os.path.lexists(link):
			link.parent.mkdir(parents=True, exist_ok=True)
			link.symlink_to(target)


def prepare_sources(
	root: Path, xp: Path, dst: Path, subtrees: list[str], aliases: list[tuple[str, str]], clean: bool = False,
) -> list[Path]:
	"""Stage sources and return the layered headers for builds outside Ninja's depfile tracking."""
	if not xp.is_dir():
		raise RuntimeError(f"Missing XP source tree: {xp}")
	dst.parent.mkdir(parents=True, exist_ok=True)
	# Use the same filesystem for atomic renames. Validate all patches before publishing any.
	with tempfile.TemporaryDirectory(dir=dst.parent, prefix=".prepare-") as tmp:
		scratch = Path(tmp)
		work = scratch / "work"
		work.mkdir()
		files = apply_layers(root, xp, work)

		# A removed patch can restore a symlink whose target predates its object.
		# Recreate the forest on layout changes and give Ninja a fresh input in that case.
		stamp = dst.with_suffix(".layers")
		paths = {str(rel): "patched" if src == work / rel else str(src) for rel, src in files.items()}
		layout = json.dumps([str(xp), subtrees, aliases, paths], sort_keys=True, indent=2) + "\n"
		rebuild = clean or not dst.exists() or not stamp.exists() or stamp.read_text() != layout
		tree = scratch / "src" if rebuild else dst
		if rebuild:
			tree.mkdir()
			link_xp(xp, tree, subtrees, aliases)

		for rel, src in files.items():
			dest = tree / rel
			dest.parent.mkdir(parents=True, exist_ok=True)
			if src == work / rel:
				if not dest.is_symlink() and dest.is_file() and dest.read_bytes() == src.read_bytes():
					continue
				src.replace(dest)
			elif not dest.is_symlink() or dest.readlink() != src:
				link = scratch / "link"
				link.symlink_to(src)
				link.replace(dest)

		if rebuild:
			if dst.exists():
				dst.rename(scratch / "old")
			tree.rename(dst)
			stamp.write_text(layout)
		return [dst / rel for rel in files if rel.suffix.lower() in (".h", ".inc")]
