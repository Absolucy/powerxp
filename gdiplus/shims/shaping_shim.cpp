// Minimal ShapingCache and FallbackFactory implementation for GDI+ text imager
// using GpFontFace cmap/hmtx and GpFaceRealization (replaces stripped engine/text/uniscribe).

#include "precomp.hpp"

const WCHAR languageDigits[64][10] = { { 0 } };

extern "C" {
const GUID IID_IUnknown = { 0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
const GUID IID_ISequentialStream = { 0x0C733A30, 0x2A1C, 0x11CE, { 0xAD, 0xE5, 0x00, 0xAA, 0x00, 0x44, 0x77, 0x3D } };
const GUID IID_IStream = { 0x0000000C, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
const GUID IID_IPropertySetStorage = { 0x0000013A, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
}

DoubleWideCharMappedString::DoubleWideCharMappedString(const WCHAR *string, int length)
	: pwchString(string),
	  pdwchString(NULL),
	  wchLength(length),
	  dwchLength(length),
	  piMap(NULL),
	  fIdentical(1)
{
	if (!string || length <= 0)
		return;

	BOOL hasSurrogate = FALSE;
	for (int i = 0; i < length - 1; i++) {
		if (HISURROGATE(string[i]) && LOSURROGATE(string[i + 1])) {
			hasSurrogate = TRUE;
			break;
		}
	}
	if (!hasSurrogate)
		return;

	if (length <= MAX_STRINGLENGTH) {
		pdwchString = rgdwchString;
		piMap = rgiMap;
	} else {
		pdwchString = new DWCHAR[length];
		piMap = new int[length];
		if (!pdwchString || !piMap) {
			delete[] pdwchString;
			delete[] piMap;
			pdwchString = NULL;
			piMap = NULL;
			return;
		}
	}

	fIdentical = 0;
	int out = 0;
	for (int i = 0; i < length; i++) {
		if (i < length - 1 && HISURROGATE(string[i]) && LOSURROGATE(string[i + 1])) {
			pdwchString[out] = ((((DWCHAR)string[i] & 0x03FF) << 10) | ((DWCHAR)string[i + 1] & 0x03FF)) + 0x10000;
			piMap[i] = out;
			piMap[i + 1] = out;
			i++;
			out++;
		} else {
			pdwchString[out] = (DWCHAR)string[i];
			piMap[i] = out;
			out++;
		}
	}
	dwchLength = out;
}

DoubleWideCharMappedString::~DoubleWideCharMappedString()
{
	if (pdwchString && pdwchString != rgdwchString)
		delete[] pdwchString;
	if (piMap && piMap != rgiMap)
		delete[] piMap;
}

void LoadVerticalSubstitution(
	const BYTE *gsub,
	UINT16 *substitutionCount,
	const UINT16 **originals,
	const UINT16 **substitutions)
{
	(void)gsub;
	if (substitutionCount) *substitutionCount = 0;
	if (originals) *originals = NULL;
	if (substitutions) *substitutions = NULL;
}

void LoadMortVerticalSubstitution(
	BYTE *mort,
	UINT16 *substitutionCount,
	const UINT16 **originals,
	const UINT16 **substitutions)
{
	(void)mort;
	if (substitutionCount) *substitutionCount = 0;
	if (originals) *originals = NULL;
	if (substitutions) *substitutions = NULL;
}

void SubstituteVerticalGlyphs(
	UINT16 *glyphs,
	UINT16 glyphCount,
	UINT16 substitutionCount,
	const UINT16 *originals,
	const UINT16 *substitutions)
{
	(void)glyphs;
	(void)glyphCount;
	(void)substitutionCount;
	(void)originals;
	(void)substitutions;
}

GpStatus ShapingCacheFactory::Create(const GpFontFace *face)
{
	if (!Cache) {
		Cache = new ShapingCache(face);
		if (!Cache)
			return OutOfMemory;
	}
	return Ok;
}

void ShapingCacheFactory::Destroy()
{
	if (Cache) {
		delete Cache;
		Cache = NULL;
	}
}

GpStatus FallbackFactory::Create(const GpFontFamily *family)
{
	(void)family;
	familyfallback = NULL;
	return Ok;
}

void FallbackFactory::Destroy()
{
	if (familyfallback) {
		delete familyfallback;
		familyfallback = NULL;
	}
}

GpStatus ShapingCache::GetGlyphs(
	const GpTextItem *item,
	const WCHAR *string,
	INT length,
	INT formatFlags,
	BOOL hotkeyPrefix,
	GMAP **glyphMap,
	UINT16 **glyphs,
	SCRIPT_VISATTR **glyphProperties,
	INT *glyphCount,
	USHORT *engineState)
{
	(void)item;
	(void)formatFlags;
	(void)hotkeyPrefix;

	if (engineState)
		*engineState = 0;

	if (length <= 0) {
		*glyphMap = NULL;
		*glyphs = NULL;
		*glyphProperties = NULL;
		*glyphCount = 0;
		return Ok;
	}

	GMAP *map = new GMAP[length];
	UINT16 *outGlyphs = new UINT16[length];
	SCRIPT_VISATTR *vis = new SCRIPT_VISATTR[length];
	if (!map || !outGlyphs || !vis) {
		delete[] map;
		delete[] outGlyphs;
		delete[] vis;
		return OutOfMemory;
	}

	UINT count = 0;
	Face->GetCmap().LookupUnicode(
		string,
		length,
		outGlyphs,
		&count,
		FALSE
	);

	GpMemset(vis, 0, sizeof(SCRIPT_VISATTR) * length);
	for (INT i = 0; i < length; i++) {
		map[i] = (GMAP)i;
		vis[i].fClusterStart = 1;
		if (string[i] == L' ')
			vis[i].uJustification = SCRIPT_JUSTIFY_BLANK;
		else
			vis[i].uJustification = SCRIPT_JUSTIFY_CHARACTER;
	}

	*glyphMap = map;
	*glyphs = outGlyphs;
	*glyphProperties = vis;
	*glyphCount = (INT)count;
	return Ok;
}

GpStatus ShapingCache::GetRunCharWidths(
	const GpTextItem *item,
	INT style,
	const WCHAR *string,
	INT length,
	INT formatFlags,
	REAL fontToIdeal,
	INT maxWidth,
	INT *advance,
	INT *width,
	INT *countAdvance)
{
	(void)formatFlags;
	BOOL vertical = (item && (item->Flags & ItemVertical)) ? TRUE : FALSE;

	AutoBuffer<UINT16, 64> glyphs(length);
	if (!glyphs)
		return OutOfMemory;

	UINT count = 0;
	Face->GetCmap().LookupUnicode(string, length, glyphs.Get(), &count, FALSE);

	Face->GetGlyphDesignAdvancesIdeal(
		glyphs.Get(),
		length,
		style,
		vertical,
		fontToIdeal,
		1.0f,
		advance
	);

	INT total = 0;
	INT i;
	for (i = 0; i < length; i++) {
		total += advance[i];
		if (maxWidth > 0 && total > maxWidth) {
			i++;
			break;
		}
	}

	if (width)
		*width = total;
	if (countAdvance)
		*countAdvance = i;
	return Ok;
}

GpStatus ShapingCache::GetGlyphPositions(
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
	USHORT *engineState)
{
	(void)glyphProperties;
	(void)formatFlags;
	(void)hdc;
	(void)idealEmHeight;
	(void)idealCellHeight;
	(void)engineState;

	BOOL vertical = (item && (item->Flags & ItemVertical)) ? TRUE : FALSE;

	if (glyphCount > 0 && glyphAdvance) {
		Face->GetGlyphDesignAdvancesIdeal(
			glyphIndices,
			glyphCount,
			style,
			vertical,
			TOREAL(designToIdeal),
			tracking,
			glyphAdvance
		);
	}

	if (glyphCount > 0 && glyphOffset)
		GpMemset(glyphOffset, 0, sizeof(GOFFSET) * glyphCount);

	if (abc) {
		INT sum = 0;
		for (INT i = 0; i < glyphCount; i++)
			sum += glyphAdvance ? glyphAdvance[i] : 0;
		abc->abcA = 0;
		abc->abcB = (UINT)(sum > 0 ? sum : 0);
		abc->abcC = 0;
	}
	return Ok;
}

GpStatus ShapingCache::GetRealizedGlyphPlacement(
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
	INT *totalAdvance)
{
	(void)glyphProperties;
	(void)formatFlags;
	(void)emSize;

	if (glyphCount <= 0) {
		if (totalAdvance)
			*totalAdvance = 0;
		return Ok;
	}

	BOOL vertical = (item && (item->Flags & ItemVertical)) ? TRUE : FALSE;
	REAL scale = 1.0f;
	if (worldToDevice) {
		REAL m11 = worldToDevice->GetM11();
		REAL m12 = worldToDevice->GetM12();
		REAL s = REALABS(m11) + REALABS(m12);
		if (s > 1e-6f)
			scale = REALSQRT(m11 * m11 + m12 * m12);
	}
	REAL deviceToIdeal = (scale > 1e-6f) ? (worldToIdeal / scale) : worldToIdeal;

	GpStatus status = faceRealization->GetGlyphStringIdealAdvanceVector(
		glyphs,
		glyphCount,
		deviceToIdeal,
		vertical,
		adjustedAdvances
	);
	if (status != Ok)
		return status;

	if (adjustedOffsets)
		GpMemset(adjustedOffsets, 0, sizeof(GOFFSET) * glyphCount);

	if (totalAdvance) {
		INT sum = 0;
		for (INT i = 0; i < glyphCount; i++)
			sum += adjustedAdvances[i];
		*totalAdvance = sum;
	}
	return Ok;
}
