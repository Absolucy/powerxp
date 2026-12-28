#pragma once
#define _SEH2_TRY if (1) {
#define _SEH2_EXCEPT(x) } else {
#define _SEH2_FINALLY } if (1) {
#define _SEH2_END }
#define _SEH2_YIELD(x) x
#define _SEH2_GetExceptionCode() 0
