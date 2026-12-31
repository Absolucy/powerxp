// SPDX-License-Identifier: GPL-2.0-only
// Host test of the production counter state machine with deterministic SPRs.
#include <assert.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t ULONG;
typedef uint64_t ULONGLONG;
static ULONG spr[1024], reads, writes;
static ULONGLONG clockTicks;

static void write_spr(unsigned number, ULONG value)
{
    assert(number == 952 || number == 953 || number == 954 ||
           number == 956 || number == 957 || number == 958);
    if (number == 952) {
        assert((value & ~0xc0001fffu) == 0); // no exceptions, triggers or thresholds
    } else {
        assert(spr[952] == 0x80000000);
    }
    spr[number] = value;
    writes++;
}

#define READ_SPR(n) (++reads, spr[n])
#define WRITE_SPR(n,v) write_spr(n,v)
#define G4Barrier() ((void)0)
#define G4Time() clockTicks
#include "../drivers/g4pmu/counters.h"

int main(void)
{
    G4_MONITOR m = {0};
    unsigned i;
    assert(sizeof(m.Total) == 240);
    assert(G4Support(0x000c0209, 1, 1, 0) == G4_ACTIVE);
    assert(G4Support(0x800c1103, 1, 1, 0) == G4_ACTIVE);
    assert(G4Support(0x000c0209, 1, 1, 1) == G4_EMULATOR);
    assert(G4Support(0x000c0209, 3, 1, 0) == G4_MULTIPROCESSOR);
    assert(G4Support(0x000c0209, 1, 0, 0) == G4_NO_FIRMWARE);
    assert(G4Support(0x00080000, 1, 1, 0) == G4_UNSUPPORTED);
    assert(G4Support(0x80030000, 1, 1, 0) == G4_UNSUPPORTED);
    for (i = 1; i <= G4_CHANGED; ++i) {
        m.Total.Status = i;
        G4Start(&m);
        G4Poll(&m, 1);
        G4Stop(&m);
    }
    assert(!reads && !writes);
    m.Total.Status = 0;
    spr[952] = 0x04000000;
    G4Start(&m);
    G4Stop(&m);
    assert(!writes && m.Total.Status == G4_IN_USE);

    m.Total.Status = 0;
    m.MaxTicks = 250000;
    spr[952] = 0x80000000;
    spr[953] = 11; spr[954] = 22; spr[957] = 33; spr[958] = 44;
    G4Start(&m);
    assert(spr[952] == 0x40000051 && spr[956] == 0x11400000);
    for (i = 0; i < 12; ++i) {
        assert(m.Current == i % 4);
        assert(!spr[953] && !spr[954] && !spr[957] && !spr[958]);
        spr[953] = 0x70000000; spr[954] = 17; spr[957] = 18; spr[958] = 19;
        clockTicks += 10000;
        G4Poll(&m, 1);
    }
    for (i = 0; i < 4; ++i) {
        ULONGLONG expected[] = {0x150000000ULL, 51, 54, 57, 30000, 3, 0};
        assert(!memcmp(expected, m.Total.Group[i], sizeof(expected)));
    }
    spr[958] = 0x80000000;
    G4Poll(&m, 0);
    clockTicks += 250001;
    G4Poll(&m, 0);
    assert(m.Current == 0 && m.Total.Group[0][6] == 2 && m.Total.Group[0][5] == 3);
    G4Stop(&m);
    assert(spr[952] == 0x80000000 && !spr[956] && !spr[944]);
    assert(spr[953] == 11 && spr[954] == 22 && spr[957] == 33 && spr[958] == 44);
    G4Start(&m);
    spr[956] = 1;
    writes = 0;
    G4Poll(&m, 1);
    G4Stop(&m);
    assert(m.Total.Status == G4_CHANGED && !writes);
    return 0;
}
