"""Map shared shell headers and per-DLL sources into the shell build layout."""

from pathlib import Path

from sources import publish, stage_component


def stage_shell_inputs(
	root: Path, xp: Path, component: str, inc: Path, patched: Path, gen: Path,
) -> dict[Path, Path]:
	"""Return only the active source overrides, keyed by their original paths."""
	shared = stage_component(root, xp, "shell-headers")
	stage = stage_component(root, xp, component)
	headers = {name: shared / "shell/inc" / name for name in ("cfdefs.h", "droptgt.h", "shobjidlp.h")}
	headers["atlmisc.h"] = headers["AtlMisc.h"] = shared / "public/sdk/inc/wtl10/atlmisc.h"
	if component in ("browseui", "shdocvw"):
		headers["droptgt.cpp"] = xp / "shell/inc/droptgt.cpp"

	# Keep each DLL's sources away from the original local headers so quoted
	# includes search the patched include directory first. The builders use
	# flat source names to disambiguate the legacy and desktop2 files.
	base = stage / "shell" / component
	patched.mkdir(parents=True, exist_ok=True)
	sources: dict[Path, Path] = {}
	for src in stage.rglob("*"):
		if not src.is_file():
			continue
		if src.suffix == ".h":
			headers[src.name] = src
		elif src.suffix in (".rc", ".manifest"):
			publish(src, gen / src.name)
		elif src.suffix in (".c", ".cpp"):
			rel = src.relative_to(base)
			name = "_".join(rel.parts)
			publish(src, patched / name)
			sources[rel] = patched / name

	# The casing wrappers share inc/ with these files. Retire only our own
	# former overrides so a removed patch can fall back to XP's declarations.
	manifest = gen / "shell-inputs.list"
	previous = set(manifest.read_text().splitlines()) if manifest.is_file() else set()
	for name, src in headers.items():
		publish(src, inc / name)
	for name in previous - headers.keys():
		if name == Path(name).name:
			(inc / name).unlink(missing_ok=True)
	if previous != headers.keys():
		manifest.write_text("".join(f"{name}\n" for name in sorted(headers)))
	return sources
