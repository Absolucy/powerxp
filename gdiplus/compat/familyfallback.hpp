#pragma once
class GpFontFace;
class GpFontFamily;

class GpFamilyFallback
{
public:
	GpStatus GetUniformFallbackFace(
		const WCHAR *string,
		INT length,
		INT style,
		INT script,
		const GpFontFace **fallbackFace,
		INT *uniformLength
	)
	{
		if (fallbackFace)
			*fallbackFace = NULL;
		if (uniformLength)
			*uniformLength = length;
		return Ok;
	}
};
