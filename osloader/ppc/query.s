#include "ksppc.h"

        LEAF_ENTRY(BlQueryImplementationAndRevision)

        mfpvr   r.5
        rlwinm  r.6, r.5,  0, 0x0000ffff
        rlwinm  r.5, r.5, 16, 0x0000ffff
        stw     r.6, 0(r.4)
        stw     r.5, 0(r.3)

        LEAF_EXIT(BlQueryImplementationAndRevision)

        LEAF_ENTRY(__builtin_get_pvr)

        mfpvr   r.3

        LEAF_EXIT(__builtin_get_pvr)
