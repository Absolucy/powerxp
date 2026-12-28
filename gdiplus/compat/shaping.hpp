#pragma once
#include "item.hpp"

class GpFaceRealization;
class GpFontFace;

struct ScriptAnalysis
{
	SCRIPT_ANALYSIS Sa;

	ScriptAnalysis(const GpTextItem *item, INT formatFlags, INT style)
	{
		(void)formatFlags;
		(void)style;
		GpMemset(&Sa, 0, sizeof(Sa));
		if (item) {
			Sa.eScript = item->Script;
			Sa.fRTL = (item->Level & 1) ? 1 : 0;
		}
	}
};

class ShapingCache
{
public:
	explicit ShapingCache(const GpFontFace *face) : Face(face) {}
	~ShapingCache() {}

	GpStatus GetGlyphs(
		const GpTextItem *item,
		const WCHAR *string,
		INT length,
		INT formatFlags,
		BOOL hotkeyPrefix,
		GMAP **glyphMap,
		UINT16 **glyphs,
		SCRIPT_VISATTR **glyphProperties,
		INT *glyphCount,
		USHORT *engineState
	);

	GpStatus GetRunCharWidths(
		const GpTextItem *item,
		INT style,
		const WCHAR *string,
		INT length,
		INT formatFlags,
		REAL fontToIdeal,
		INT maxWidth,
		INT *advance,
		INT *width,
		INT *countAdvance
	);

	GpStatus GetGlyphPositions(
		const GpTextItem *item,
		const WORD *glyphIndices,
		const SCRIPT_VISATTR *glyphProperties,
		INT glyphCount,
		INT formatFlags,
		HDC hdc,
		INT style,
		INT idealEmHeight,
		INT idealCellHeight,
		double designToIdeal,
		REAL tracking,
		INT *glyphAdvance,
		GOFFSET *glyphOffset,
		ABC *abc,
		USHORT *engineState
	);

	GpStatus GetRealizedGlyphPlacement(
		const GpTextItem *item,
		const UINT16 *glyphs,
		const SCRIPT_VISATTR *glyphProperties,
		INT glyphCount,
		INT formatFlags,
		const GpMatrix *worldToDevice,
		REAL worldToIdeal,
		REAL emSize,
		const GpFaceRealization *faceRealization,
		INT *adjustedAdvances,
		GOFFSET *adjustedOffsets,
		INT *totalAdvance
	);

private:
	const GpFontFace *Face;
};
