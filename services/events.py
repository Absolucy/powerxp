"""Translate the XP SCM event provider's field order and MOF into ReportEvent inputs."""

import re
from pathlib import Path


def event_formats(server: Path) -> str:
	# The MOF classes are not in the order of the provider's event indices.
	provider = (server / "ncevents.cxx").read_text(encoding="cp1252")
	mof = (server / "scm.mof").read_text(encoding="cp1252")
	templates = {
		name: (message, kind, re.findall(r'"([^"]+)"', fields))
		for message, kind, fields, name in re.findall(
			r"EventId\((0x\w+)\)[^]]*?EventType\((\d+)\)([^]]*)\]\s*class (\w+)", mof
		)
	}
	rows = []
	for name, schema in re.findall(r'L"(MSFT_Net\w+)",\s*L"([^"]*)"', provider):
		message, kind, fields = templates[name]
		formats = []
		for arg in schema.split():
			field, ty, _ = arg.split("!")
			if field == "sid":
				continue  # The user SID is separate from the insertion strings.
			template = fields[len(formats)]
			if template == f"%{field}%":
				fmt = ty
			elif template == "%%%%%Error%" and ty == "u":
				fmt = "e"
			elif template == "%Error% (%Error(0x%X)%)" and ty == "u":
				fmt = "x"
			else:
				raise ValueError(f"Unexpected insert for {name}.{field}: {template}")
			formats.append(fmt)
		if len(formats) != len(fields) or len(fields) > 5:
			raise ValueError(f"Unexpected field count for {name}")
		rows.append(f'    {{ {message}, {kind}, "{"".join(formats)}" }},')
	return "\n".join(rows) + "\n"
