"""Assemble the PowerXP source tree without writing through links to XP or overlays."""

from __future__ import annotations

import fcntl
import json
import os
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

LAYERS = ("common", "kernel")
EXTERNAL_ROOTS = {
	"@reactos": Path("/home/lucy/Code/sources/misc/reactos"),
	"@macintosh": Path("/home/lucy/Code/random-bs/maciNTosh"),
}


def source_file(xp: Path, rel: Path, prepared: Path) -> Path:
	"""Unqualified patch paths refer to the original XP checkout."""
	prefix = rel.parts[0]
	if prefix == "@prepared":
		return prepared.joinpath(*rel.parts[1:])
	if prefix in EXTERNAL_ROOTS:
		return EXTERNAL_ROOTS[prefix].joinpath(*rel.parts[1:])
	if prefix.startswith("@"):
		raise RuntimeError(f"Unknown source root in {rel}")
	return xp / rel


def publish(src: Path, dest: Path) -> None:
	"""Place a staged file next to a component's includes without following old links."""
	if not dest.is_symlink() and dest.is_file() and dest.read_bytes() == src.read_bytes():
		return
	dest.parent.mkdir(parents=True, exist_ok=True)
	with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
		candidate = Path(tmp) / dest.name
		shutil.copyfile(src, candidate)
		candidate.replace(dest)


def git(directory: Path, *args: str) -> bytes:
	# Keep the scratch repository independent of hooks and alternate indexes in the caller.
	env = os.environ.copy()
	for name in ("GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_OBJECT_DIRECTORY", "GIT_COMMON_DIR"):
		env.pop(name, None)
	result = subprocess.run(["git", *args], cwd=directory, env=env, capture_output=True, check=False)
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


def add_overlays(root: Path, layer: str, xp: Path, files: dict[Path, Path], prepared: Path) -> None:
	directory = root / "overlays" / layer
	manifest = directory.with_name(layer + ".replacements")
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
		rel = source_path(str(src.relative_to(directory)))
		if rel in files or source_file(xp, rel, prepared).exists():
			if rel not in allowed:
				raise RuntimeError(f"{src} would replace {rel}. Use a patch or list it in {manifest}.")
			allowed.remove(rel)
		files[rel] = src
	if allowed:
		raise RuntimeError(f"{manifest}: unused replacement for {min(allowed)}")


def copy_sources(xp: Path, files: dict[Path, Path], work: Path, paths: list[Path], patch: Path, prepared: Path) -> None:
	for rel in paths:
		src = files.get(rel, source_file(xp, rel, prepared))
		if not src.is_file():
			raise RuntimeError(f"{patch}: missing source {rel}. Put new files in overlays/{patch.parent.name}/.")
		if src != work / rel:
			(work / rel).parent.mkdir(parents=True, exist_ok=True)
			shutil.copyfile(src, work / rel)
	# Some XP checkouts already have individual fixes. Only accept an exact
	# postimage, and reconstruct the preimage in scratch for both editing and building.
	if patch.exists():
		expected = re.findall(rb"^index [0-9a-f]{40}\.\.([0-9a-f]{40})\b", patch.read_bytes(), re.MULTILINE)
		if expected and len(expected) == len(paths):
			actual = git(work, "hash-object", "--no-filters", "--", *map(str, paths)).splitlines()
			if actual == expected:
				git(work, "apply", "--reverse", "--whitespace=nowarn", str(patch))


def apply_layers(
	root: Path, xp: Path, work: Path, before: Path | None = None, *,
	layers: tuple[str, ...] = LAYERS, prepared: Path | None = None,
) -> dict[Path, Path]:
	"""Apply the series to private copies. Only the paths touched by a diff need copying."""
	git(work, "init", "-q", "--template=")
	files: dict[Path, Path] = {}
	prepared = prepared or root / "out/src"
	for layer in layers:
		add_overlays(root, layer, xp, files, prepared)
		series = root / "patches" / layer
		for patch in sorted(series.glob("*.patch")):
			if before and before.parent == series and patch >= before:
				break
			paths = patch_paths(work, patch)
			copy_sources(xp, files, work, paths, patch, prepared)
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
		for path, dirs, names in os.walk(xp / source_path(subtree)):
			dirs[:] = [d for d in dirs if d.lower() not in ("obj", "objfre", "objchk")]
			dest = dst / Path(path).relative_to(xp)
			dest.mkdir(parents=True, exist_ok=True)
			for name in names:
				(dest / name).symlink_to(Path(path) / name)
	for rel, target in aliases:
		link = dst / source_path(rel)
		if not os.path.lexists(link):
			link.parent.mkdir(parents=True, exist_ok=True)
			link.symlink_to(target)


def prepare_sources(
	root: Path, xp: Path, dst: Path, subtrees: list[str], aliases: list[tuple[str, str]], clean: bool = False,
	*, layers: tuple[str, ...] = LAYERS,
) -> list[Path]:
	"""Stage sources and return the layered headers for builds outside Ninja's depfile tracking."""
	if not xp.is_dir():
		raise RuntimeError(f"Missing XP source tree: {xp}")
	if dst.is_symlink():
		raise RuntimeError(f"Expected a staging directory at {dst}, found a symlink")
	dst.parent.mkdir(parents=True, exist_ok=True)
	# Use the same filesystem for atomic renames. Validate all patches before publishing any.
	with tempfile.TemporaryDirectory(dir=dst.parent, prefix=".prepare-") as tmp:
		scratch = Path(tmp)
		work = scratch / "work"
		work.mkdir()
		files = apply_layers(root, xp, work, layers=layers)

		# A removed patch can restore a symlink whose target predates its object.
		# Recreate the forest on layout changes and give Ninja a fresh input in that case.
		stamp = dst.with_name(dst.name + ".layers")
		paths = {str(rel): "patched" if src == work / rel else str(src) for rel, src in files.items()}
		layout = json.dumps([str(xp), subtrees, aliases, paths], sort_keys=True, indent=2) + "\n"
		rebuild = clean or not dst.exists() or not stamp.exists() or stamp.read_text() != layout
		tree = scratch / "src" if rebuild else dst
		if rebuild:
			tree.mkdir()
			link_xp(xp, tree, subtrees, aliases)

		for rel, src in files.items():
			dest = tree / rel
			if not dest.parent.resolve().is_relative_to(tree.resolve()):
				raise RuntimeError(f"Staging path leaves {tree}: {rel}")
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


def stage_component(root: Path, xp: Path, layer: str, *, subtrees: list[str] | None = None) -> Path:
	"""Stage only this component's inputs. A private variant never changes out/src."""
	if not layer or Path(layer).name != layer or layer in (".", ".."):
		raise RuntimeError(f"Invalid source layer: {layer}")
	if not any((root / kind / layer).is_dir() for kind in ("patches", "overlays")):
		raise RuntimeError(f"Unknown source layer: {layer}")
	dst = root / "out/components" / layer
	dst.parent.mkdir(parents=True, exist_ok=True)
	# Independent builders may both need the same set of SDK headers.
	with (dst.parent / f".{layer}.lock").open("a") as lock:
		fcntl.flock(lock, fcntl.LOCK_EX)
		prepare_sources(root, xp, dst, subtrees or [], [], layers=(layer,))
	return dst


def check_component_layers(root: Path, xp: Path) -> None:
	"""Replay private component series without publishing over existing build directories."""
	names = {
		d.name for kind in ("patches", "overlays") for d in (root / kind).iterdir()
		if d.is_dir() and d.name not in LAYERS
	}
	for layer in sorted(names):
		with tempfile.TemporaryDirectory() as tmp:
			files = apply_layers(root, xp, Path(tmp), layers=(layer,))
			print(f"[check] {layer}: {len(files)} files")
	print(f"[check] OK: common, kernel and {len(names)} component layers")
