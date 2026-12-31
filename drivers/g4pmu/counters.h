// SPDX-License-Identifier: GPL-2.0-only
// MPC7410/MPC7400 Reference Manual rev. 2, tables 11-9 through 11-12.
// The includer provides literal SPR access, barriers and the time base.
#pragma once

#define G4_FREEZE 0x80000000u
#define G4_USER_ONLY 0x40000000u
#define G4_GROUPS 4

// PMU1 wire format. Each group has four PMCs in hardware order, followed
// by accepted time-base ticks, accepted intervals and rejected intervals.
typedef struct {
    ULONG Version, Pvr, Status, Clients;
    ULONGLONG Group[G4_GROUPS][7];
} G4_SNAPSHOT;

enum {
    G4_ACTIVE, G4_EMULATOR, G4_UNSUPPORTED, G4_MULTIPROCESSOR,
    G4_IN_USE, G4_NO_FIRMWARE, G4_CHANGED
};

typedef struct {
    G4_SNAPSHOT Total;
    ULONG OldControl;
    ULONG Saved[4];
    ULONG Current;
    ULONG MaxTicks;
    ULONGLONG Start;
} G4_MONITOR;

// Only these fixed selector fields and FCS may be set when running.
// PMXE stays clear even during reconfiguration (MPC7400 erratum 19).
#define SELECT(a,b,c,d) { G4_USER_ONLY | ((a) << 6) | (b), ((c) << 27) | ((d) << 22) }
static const ULONG G4Selectors[G4_GROUPS][2] = {
    SELECT(1, 17, 2, 5),  // cycles, L1D misses, completed, mispredictions
    SELECT(32, 25, 2, 1), // L1I miss fetches, reloads, completed, cycles
    SELECT(1, 6, 6, 2),   // cycles, ITLB misses, DTLB misses, completed
    SELECT(1, 10, 12, 10) // cycles, lwarx, stwcx., successful stwcx.
};
#undef SELECT

static ULONG G4Support(ULONG pvr, ULONG cpuMask, int firmware, int emulator)
{
    if (!firmware) return G4_NO_FIRMWARE;
    if (emulator) return G4_EMULATOR;
    if (cpuMask != 1) return G4_MULTIPROCESSOR;
    if ((pvr >> 16) != 0x000c && (pvr >> 16) != 0x800c) return G4_UNSUPPORTED;
    return G4_ACTIVE;
}

static void G4ReadCounters(ULONG values[4])
{
    values[0] = READ_SPR(953);
    values[1] = READ_SPR(954);
    values[2] = READ_SPR(957);
    values[3] = READ_SPR(958);
}

static void G4Arm(G4_MONITOR *m)
{
    WRITE_SPR(956, G4Selectors[m->Current][1]);
    WRITE_SPR(953, 0);
    WRITE_SPR(954, 0);
    WRITE_SPR(957, 0);
    WRITE_SPR(958, 0);
    G4Barrier();
    m->Start = G4Time();
    WRITE_SPR(952, G4Selectors[m->Current][0]);
    G4Barrier();
}

static void G4Start(G4_MONITOR *m)
{
    if (m->Total.Status != G4_ACTIVE) return;
    m->OldControl = READ_SPR(952);
    // Claim only idle, unconfigured hardware. Never touch MMCR2 or
    // restore an exception-enable bit from another profiler.
    if ((m->OldControl & ~G4_FREEZE) || READ_SPR(956) || READ_SPR(944)) {
        m->Total.Status = G4_IN_USE;
        return;
    }
    WRITE_SPR(952, G4_FREEZE);
    G4Barrier();
    G4ReadCounters(m->Saved);
    m->Current = 0;
    G4Arm(m);
}

static void G4Poll(G4_MONITOR *m, int rotate)
{
    ULONG values[4], i;
    ULONGLONG ticks;
    ULONGLONG *row;
    if (m->Total.Status != G4_ACTIVE) return;
    if (READ_SPR(952) != G4Selectors[m->Current][0] ||
        READ_SPR(956) != G4Selectors[m->Current][1] || READ_SPR(944)) {
        m->Total.Status = G4_CHANGED;
        return;
    }
    WRITE_SPR(952, G4_FREEZE);
    G4Barrier();
    ticks = G4Time() - m->Start;
    G4ReadCounters(values);
    row = m->Total.Group[m->Current];
    // Discard the entire group on a long scheduling gap, even if a
    // counter already wrapped through zero. Never infer missing wraps.
    if (ticks > m->MaxTicks || ((values[0] | values[1] | values[2] | values[3]) >> 31)) {
        row[6]++;
    } else {
        for (i = 0; i < 4; ++i) row[i] += values[i];
        row[4] += ticks;
        row[5]++;
    }
    if (rotate) m->Current = (m->Current + 1) % G4_GROUPS;
    G4Arm(m);
}

static void G4Stop(G4_MONITOR *m)
{
    if (m->Total.Status != G4_ACTIVE) return;
    if (READ_SPR(952) != G4Selectors[m->Current][0] ||
        READ_SPR(956) != G4Selectors[m->Current][1] || READ_SPR(944)) return;
    WRITE_SPR(952, G4_FREEZE);
    G4Barrier();
    WRITE_SPR(956, 0);
    WRITE_SPR(953, m->Saved[0]);
    WRITE_SPR(954, m->Saved[1]);
    WRITE_SPR(957, m->Saved[2]);
    WRITE_SPR(958, m->Saved[3]);
    G4Barrier();
    WRITE_SPR(952, m->OldControl);
    G4Barrier();
}
