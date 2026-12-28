#pragma once
// Concrete subclasses of DpDriver (the built-in software rasterizer) replacing stripped engine/PDrivers/.

enum GpPrintDriverType
{
	DriverNonPostscript = 0,
	DriverPostscript = 1,
};

class DriverGdi : public DpDriver
{
public:
	explicit DriverGdi(GpDevice *device) : DpDriver(device) {}
};

class DriverMulti : public DpDriver
{
public:
	explicit DriverMulti(GpDevice *device) : DpDriver(device) {}
};

class DriverD3D : public DpDriver
{
public:
	explicit DriverD3D(GpDevice *device) : DpDriver(device) {}
};

class DriverInfo : public DpDriver
{
public:
	explicit DriverInfo(GpDevice *device) : DpDriver(device) {}
};

class DriverMeta : public DpDriver
{
public:
	explicit DriverMeta(GpDevice *device) : DpDriver(device) {}
};

class DriverPrint : public DpDriver
{
public:
	GpPrintDriverType DriverType;
	REAL ScaleX;
	REAL ScaleY;
	BOOL UseClipEscapes;
	BOOL SupportJPEGpassthrough;
	BOOL SupportPNGpassthrough;
	BOOL UseVDP;
	DWORD SupportVDP;
	INT NumColors;

	explicit DriverPrint(GpDevice *device, GpPrintDriverType type = DriverNonPostscript)
		: DpDriver(device),
		  DriverType(type),
		  ScaleX(1.0f),
		  ScaleY(1.0f),
		  UseClipEscapes(FALSE),
		  SupportJPEGpassthrough(FALSE),
		  SupportPNGpassthrough(FALSE),
		  UseVDP(FALSE),
		  SupportVDP(0),
		  NumColors(0)
	{}

	VOID DisableClipEscapes() { UseClipEscapes = FALSE; }
	VOID EnableClipEscapes() {}
};

class DriverPS : public DriverPrint
{
public:
	INT PsLevel;

	DriverPS(GpDevice *device, INT level)
		: DriverPrint(device, DriverPostscript), PsLevel(level) {}
};

class DriverNonPS : public DriverPrint
{
public:
	explicit DriverNonPS(GpDevice *device)
		: DriverPrint(device, DriverNonPostscript) {}
};
