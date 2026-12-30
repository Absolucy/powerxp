"""Offline installation of the PowerPC 7-Zip distribution."""

from mk_system_hive import REG_SZ, utf16le_z

from .build import build as build

INSTALL = r"C:\Program Files\7-Zip"
PATHS = (INSTALL,)
FM = INSTALL + r"\7zFM.exe"
CLSID = "{23170F69-40C1-278A-1000-000100020000}"
SHORTCUTS = (
	("7-Zip File Manager", FM, "", True),
	("7-Zip Help", r"C:\Program Files\Internet Explorer\iexplore.exe", rf'"{INSTALL}\Help\start.htm"', False),
)

# Icon indices from Bundles/Format7zF/resource.rc. Leave disk images, CABs
# and installer formats with the OS. The context menu still handles them.
ARCHIVES = {
	"7z": 0,
	"zip": 1,
	"bz2": 2,
	"tbz2": 2,
	"rar": 3,
	"arj": 4,
	"lzh": 6,
	"tar": 13,
	"gz": 14,
	"tgz": 14,
	"lzma": 16,
	"xz": 23,
	"txz": 23,
	"zst": 26,
}


def software_keys() -> dict:
	def sz(value):
		return REG_SZ, utf16le_z(value)

	cv = r"Microsoft\Windows\CurrentVersion"
	keys = {
		"7-Zip": {"Path": sz(INSTALL + "\\"), "Path32": sz(INSTALL + "\\")},
		rf"{cv}\Shell Extensions\Approved": {CLSID: sz("7-Zip Shell Extension")},
		rf"Classes\CLSID\{CLSID}": {
			"": sz("7-Zip Shell Extension"),
			"InprocServer32": {"": sz(INSTALL + r"\7-zip.dll"), "ThreadingModel": sz("Apartment")},
		},
	}
	for exe in ("7zFM.exe", "7z.exe", "7zG.exe"):
		keys[rf"{cv}\App Paths\{exe}"] = {"": sz(rf"{INSTALL}\{exe}"), "Path": sz(INSTALL)}
	for handler, types in (("ContextMenu", ("*", "Folder", "Directory")), ("DragDrop", ("Directory", "Drive"))):
		for kind in types:
			keys[rf"Classes\{kind}\shellex\{handler}Handlers\7-Zip"] = {"": sz(CLSID)}
	for ext, icon in ARCHIVES.items():
		progid = f"7-Zip.{ext}"
		keys[rf"Classes\.{ext}"] = {"": sz(progid)}
		keys[rf"Classes\{progid}"] = {
			"": sz(f"{ext.upper()} archive"),
			"DefaultIcon": {"": sz(rf"{INSTALL}\7z.dll,{icon}")},
			r"shell\open\command": {"": sz(f'"{FM}" "%1"')},
		}
	return keys
