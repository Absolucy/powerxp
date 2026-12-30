"""Content-checked cache for third-party build inputs."""

import hashlib
import tempfile
from pathlib import Path
from urllib.request import urlopen

OUT = Path(__file__).resolve().parents[1] / "out/third_party"


def download(name: str, url: str, sha256: str) -> Path:
	path = OUT / "downloads" / name
	path.parent.mkdir(parents=True, exist_ok=True)
	if not path.exists():
		print(f"[third_party] downloading {url}", flush=True)
		with tempfile.TemporaryDirectory(dir=path.parent) as tmp:
			stage = Path(tmp) / name
			with urlopen(url, timeout=60) as response:
				stage.write_bytes(response.read())
			check(stage, sha256)
			stage.replace(path)
	else:
		check(path, sha256)
	return path


def check(path: Path, sha256: str) -> None:
	with path.open("rb") as src:
		if hashlib.file_digest(src, "sha256").hexdigest() != sha256:
			raise ValueError(f"Unexpected SHA-256 for {path}, expected {sha256}")
