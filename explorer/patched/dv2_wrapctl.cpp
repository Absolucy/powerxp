#include "stdafx.h"
#include "/home/lucy/Code/compiler-stuff/nt5-kernel-build/explorer/inc/sfthost.h"
#include "/home/lucy/Code/compiler-stuff/nt5-kernel-build/explorer/inc/proglist.h"

BOOL UserPane_RegisterClass();
BOOL MorePrograms_RegisterClass();
BOOL LogoffPane_RegisterClass();

void RegisterDesktopControlClasses()
{
    SFTBarHost::Register();
    UserPane_RegisterClass();
    MorePrograms_RegisterClass();
    LogoffPane_RegisterClass();
}
