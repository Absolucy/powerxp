"""Build the Windows editions of 7-Zip with the PowerXP SDK."""

import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from download import OUT, download

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "ie"))
import ie_common as sdk

VERSION = "26.06"
COMMIT = "d3296e39e1f1f92c7b41c0c3848e65640428d42d"
WORK = OUT / f"7zip-{VERSION}"
SRC = WORK / f"7zip-{COMMIT}"
ZIP = SRC / "CPP/7zip"
OBJ = WORK / "obj"
TARGETS = {
	"7z.dll": "Bundles/Format7zF",
	"7z.exe": "UI/Console",
	"7zFM.exe": "UI/FileManager",
	"7zG.exe": "UI/GUI",
	"7-zip.dll": "UI/Explorer",
	"7z.sfx": "Bundles/SFXWin",
	"7zCon.sfx": "Bundles/SFXCon",
}


def prepare() -> Path:
	archive = download(
		f"7zip-{VERSION}.tar.gz",
		f"https://codeload.github.com/ip7z/7zip/tar.gz/{COMMIT}",
		"adef737a73a2668d26c0733e496e1600662af2a8779e084e6475a0162e012576",
	)
	release = download(
		"7z2606.exe",
		f"https://github.com/ip7z/7zip/releases/download/{VERSION}/7z2606.exe",
		"5e38f80c3752de43887e7a99ad10668c14bf64dcc929a636510b54616ea7dec7",
	)
	if not SRC.exists():
		with tempfile.TemporaryDirectory(dir=WORK) as tmp, tarfile.open(archive) as src:
			src.extractall(tmp, filter="data")
			(Path(tmp) / SRC.name).rename(SRC)
	return release


def resources(name: str) -> None:
	folder = ZIP / TARGETS[name]
	res = OBJ / name / "resource.res"
	if res.exists() and res.stat().st_mtime_ns >= HERE.joinpath("build.py").stat().st_mtime_ns:
		return
	defines = ["WINNT=1", "_M_PPC", "_PPC_=1", "WIN32=100", "UNICODE", "_UNICODE"]
	defines.extend(d[2:] for d in inputs(folder)[1])
	tmp = res.with_suffix(".tmp.res")
	sdk.compile_rc(folder / "resource.rc", tmp, [folder, sdk.XP_ROOT / "public/sdk/inc"], defines)
	tmp.replace(res)


def copy_data(release: Path, dest: Path) -> None:
	# Never execute the retail installer or include its Intel binaries.
	subprocess.run(
		[
			"7z",
			"x",
			"-y",
			"-bso0",
			f"-o{dest}",
			release,
			"Lang/*.txt",
			"Lang/en.ttt",
			"descript.ion",
			"History.txt",
			"readme.txt",
			"7-zip.chm",
		],
		check=True,
	)
	subprocess.run(
		["7z", "x", "-y", "-bso0", "-r", f"-o{dest / 'Help'}", dest / "7-zip.chm", "*.htm", "*.css"], check=True
	)
	for name in ("License.txt", "copying.txt", "unRarLicense.txt"):
		shutil.copyfile(SRC / "DOC" / name, dest / name)


def inputs(folder: Path) -> tuple[list[Path], list[str]]:
	# Use the Windows makefiles for the object groups and their source directories.
	dirs = dict(re.findall(r"^\$\((\w+)_OBJS\): (.*)/\$\(\*B\)", (ZIP / "7zip.mak").read_text(), re.MULTILINE))
	files = []
	defines = []

	def read(makefile: Path) -> None:
		data = makefile.read_text()
		data = re.sub(r"!IFDEF UNDER_CE.*?(?:!ELSE|!ENDIF)", "", data, flags=re.DOTALL)
		for line in data.replace("\\\n", " ").splitlines():
			if line.startswith("#"):
				continue
			if line.startswith("!include"):
				inc = line.split('"')[1]
				if inc in ("Arc.mak", "Console.mak", "FM.mak"):
					read(folder / inc)
				elif inc != "../../7zip.mak":
					# Select the portable C implementations in place of MASM.
					for stem in dict.fromkeys(re.findall(r"\$O\\(\w+)\.obj", (folder / inc).read_text())):
						if stem == "LzmaDecOpt":
							continue
						files.append(
							SRC
							/ ("CPP/Common/" + stem + ".cpp" if stem.endswith("Prepare") else "C/" + stem + ".c")
						)
			elif line.startswith("CFLAGS"):
				defines.extend(re.findall(r"-DZ7_\w+", line))
			elif match := re.match(r"(\w+)_OBJS =", line):
				group = match[1]
				for stem in re.findall(r"\$O\\(\w+)\.obj", line):
					files.append((folder / dirs[group] / (stem + (".c" if group == "C" else ".cpp"))).resolve())

	read(folder / "makefile")
	return files, defines


def link(name: str, objects: list[Path], dest: Path) -> None:
	dll = name.endswith(".dll")
	console = name in ("7z.exe", "7zCon.sfx")
	entry = "_DllMainCRTStartup" if dll else "mainCRTStartup" if console else "WinMainCRTStartup"
	subsystem = "console" if console else "windows"
	args = [
		"/machine:ppc",
		"/nodefaultlib",
		f"/subsystem:{subsystem},5.01",
		"/version:5.01",
		f"/entry:{entry}",
		"/opt:ref",
		"/opt:icf",
		"/merge:.reldata=.rdata",
		"/dynamicbase:no",
		"/timestamp:0",
		f"/out:{dest / name}",
		f"/map:{OBJ / name}.map",
		f"/libpath:{sdk.LIB_DIR}",
	]
	if dll:
		exports = ZIP / ("Archive/Archive2.def" if name == "7z.dll" else "UI/Explorer/Explorer.def")
		args.extend(["/dll", f"/def:{exports}", "/noimplib"])
	libs = "comdlg32 comctl32 ole32 oleaut32 shell32 shlwapi user32 gdi32 advapi32 msvcrt kernel32 ntdll"
	subprocess.run(
		[sdk.LLD_LINK, *args, *objects, name + "/resource.res", *(lib + ".lib" for lib in libs.split())],
		cwd=OBJ,
		check=True,
	)
	count, missing = sdk.verify_imports(dest / name)
	if missing:
		raise SystemExit(f"{name} missing imports: {missing}")
	print(f"[7zip] {name} ({count} imports checked)")


def build(jobs: int) -> Path:
	OBJ.mkdir(parents=True, exist_ok=True)
	release = prepare()
	includes = sdk.standard_sdk_includes()
	sdk.stage_ci_headers(
		[SRC / "C", *(p for p in (SRC / "CPP").rglob("*") if p.is_dir())],
		[Path(i[2:]) for i in includes],
		OBJ / "inc",
	)
	flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603",
		"-mhard-float",
		"-O2",
		"-fms-extensions",
		"-fms-compatibility",
		"-fms-compatibility-version=13.00",
		"-fno-strict-aliasing",
		"-ffunction-sections",
		"-fdata-sections",
		# The LZH decoder uses NT as a constant.
		*[d for d in sdk.BASE_DEFINES if d != "-DNT"],
		"-DUNICODE",
		"-D_UNICODE",
		"-DZ7_WIN32_WINNT_MIN=0x0501",
		*sdk.COMMON_WARNINGS,
		f"-I{OBJ / 'inc'}",
		*includes,
	]
	ninja = [
		f"cc = {sdk.CLANG}",
		f"flags = {sdk.qflags(flags)}",
		"rule cc",
		"  command = $cc $flags $extra -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
	]
	ninja.append(f"build powerxp.obj: cc {sdk.esc(str(HERE / 'powerxp.c'))}")
	ninja.append(f"build guids.obj: cc {sdk.esc(str(HERE / 'powerxp.c'))}")
	ninja.append("  extra = -DGUIDS_ONLY")
	targets = {}
	for name, rel in TARGETS.items():
		folder = ZIP / rel
		files, defines = inputs(folder)
		objects = [Path("powerxp.obj" if name in ("7zFM.exe", "7zG.exe", "7-zip.dll") else "guids.obj")]
		for src in files:
			if not src.is_file():
				raise FileNotFoundError(src)
			obj = Path(name) / (src.stem + ".obj")
			extra = defines + (
				[
					"-std=c++14",
					"-fexceptions",
					"-fcxx-exceptions",
					"-fno-rtti",
					"-fno-sized-deallocation",
					"-fno-threadsafe-statics",
					"-Xclang",
					"-fno-wchar",
				]
				if src.suffix == ".cpp"
				else ["-std=gnu11"]
			)
			ninja += [f"build {obj}: cc {sdk.esc(str(src))}", f"  extra = {sdk.qflags(extra)}"]
			objects.append(obj)
		targets[name] = objects
	sdk.write_if_changed(OBJ / "build.ninja", "\n".join(ninja) + "\n")
	with ThreadPoolExecutor(max_workers=min(jobs, len(TARGETS))) as pool:
		rc = pool.map(resources, TARGETS)
		subprocess.run(["ninja", "-j", str(jobs)], cwd=OBJ, check=True)
		list(rc)

	dest = WORK / "7-Zip"
	with tempfile.TemporaryDirectory(dir=WORK) as tmp:
		stage = Path(tmp) / dest.name
		stage.mkdir()
		for name, objects in targets.items():
			link(name, objects, stage)
		copy_data(release, stage)
		if dest.exists():
			shutil.rmtree(dest)
		stage.rename(dest)
	return dest
