#pragma once
#include <sys/stat.h>
#define stat(x, y) _stat((x), (struct _stat *)(y))
