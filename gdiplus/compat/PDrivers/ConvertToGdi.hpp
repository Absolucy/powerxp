#pragma once
// Stub ConvertPathToGdi (stripped engine/PDrivers/ConvertToGdi.hpp).
// Returning IsValid() == FALSE makes DpDriver::SetupClipping fall back to region clipping.

enum ConvertPathToGdiMode
{
	ForFill = 0,
	ForStroke = 1,
};

class GpPath;
class GpMatrix;

class ConvertPathToGdi
{
public:
	ConvertPathToGdi(const GpPath *path, const GpMatrix *matrix, ConvertPathToGdiMode mode)
	{
		(void)path;
		(void)matrix;
		(void)mode;
	}

	BOOL IsValid() const { return FALSE; }
	VOID AndClip(HDC hdc) { (void)hdc; }
};
