#include "ksppc.h"

        LEAF_ENTRY(_RtlCheckStack)
        ALTERNATE_ENTRY(_RtlCheckStack.12)
        ALTERNATE_ENTRY(_chkstk)
        ALTERNATE_ENTRY(__chkstk)

        LEAF_EXIT(_RtlCheckStack)
