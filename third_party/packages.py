"""Build the default PowerXP extras and collect their offline installation settings."""

import argparse
import os
import sys
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / "qemu_boot"))

import sevenzip
from mk_system_hive import _merge_tree

PACKAGES = (sevenzip,)

# Start Menu label, executable, arguments, also put on the desktop.
Shortcut = tuple[str, str, str, bool]


@dataclass
class Bundle:
	# Each folder installs under Program Files and owns a Start Menu group of the same name.
	folders: dict[Path, tuple[Shortcut, ...]] = field(default_factory=dict)
	paths: tuple[str, ...] = ()
	software: dict = field(default_factory=dict)


def prepare(jobs: int = os.cpu_count() or 8) -> Bundle:
	bundle = Bundle()
	for package in PACKAGES:
		folder = package.build(jobs)
		bundle.folders[folder] = package.SHORTCUTS
		bundle.paths += package.PATHS
		_merge_tree(bundle.software, package.software_keys())
	return bundle


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 8)
	args = parser.parse_args()
	if args.jobs < 1:
		parser.error("--jobs must be positive")
	for folder in prepare(args.jobs).folders:
		print(folder)
