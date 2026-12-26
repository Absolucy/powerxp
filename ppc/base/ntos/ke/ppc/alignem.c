/*++

Copyright (c) 1993   IBM Corporation and Microsoft Corporation

Module Name:

    alignem.c

Abstract:

    This module implements the code necessary to emulate unaligned data
    references and dcbz on uncached memory.

Environment:

    Kernel mode only.

--*/

#include "ki.h"

VOID
KiSetFloatRegisterValue (
    IN ULONG,
    IN DOUBLE,
    OUT PKEXCEPTION_FRAME,
    OUT PKTRAP_FRAME
    );

DOUBLE
KiGetFloatRegisterValue (
    IN ULONG,
    IN PKEXCEPTION_FRAME,
    IN PKTRAP_FRAME
    );

typedef struct _ALFAULT {
    ULONG Valid    : 1;
    ULONG Load     : 1;
    ULONG Length   : 2;
    ULONG Signed   : 1;
    ULONG Fixed    : 1;
    ULONG Update   : 1;
    ULONG Escape   : 1;
} ALFAULT, *PALFAULT;

#define LDARX_INDEX_VALUE     1
#define LD_INDEX_VALUE       13
#define STD_INDEX_VALUE      15
#define STWCX_INDEX_VALUE    66
#define STDCX_INDEX_VALUE    67
#define LWBRX_INDEX_VALUE    72
#define STWBRX_INDEX_VALUE   74
#define LHBRX_INDEX_VALUE    76
#define STHBRX_INDEX_VALUE   78
#define ECIWX_INDEX_VALUE    84
#define ECOWX_INDEX_VALUE    86
#define DCBZ_INDEX_VALUE     95
#define STFIWX_INDEX_VALUE  111

static ALFAULT AlFault[128] = {
    { 1, 1, 2, 0, 1, 0, 0 },  //   0   lwz, lwarx
    { 1, 1, 3, 0, 1, 0, 1 },  //   1   ldarx
    { 1, 0, 2, 0, 1, 0, 0 },  //   2   stw
    { 0, 0, 0, 0, 0, 0, 0 },  //   3
    { 1, 1, 1, 0, 1, 0, 0 },  //   4   lhz
    { 1, 1, 1, 1, 1, 0, 0 },  //   5   lha
    { 1, 0, 1, 0, 1, 0, 0 },  //   6   sth
    { 0, 0, 0, 0, 0, 0, 0 },  //   7
    { 1, 1, 2, 0, 0, 0, 0 },  //   8   lfs
    { 1, 1, 3, 0, 0, 0, 0 },  //   9   lfd
    { 1, 0, 2, 0, 0, 0, 0 },  //  10   stfs
    { 1, 0, 3, 0, 0, 0, 0 },  //  11   stfd
    { 0, 0, 0, 0, 0, 0, 0 },  //  12
    { 1, 1, 0, 0, 0, 0, 1 },  //  13   ld, ldu, lwa
    { 0, 0, 0, 0, 0, 0, 0 },  //  14
    { 1, 0, 0, 0, 0, 0, 1 },  //  15   std, stdu
    { 1, 1, 2, 0, 1, 1, 0 },  //  16   lwzu
    { 0, 0, 0, 0, 0, 0, 0 },  //  17
    { 1, 0, 2, 0, 1, 1, 0 },  //  18   stwu
    { 0, 0, 0, 0, 0, 0, 0 },  //  19
    { 1, 1, 1, 0, 1, 1, 0 },  //  20   lhzu
    { 1, 1, 1, 1, 1, 1, 0 },  //  21   lhau
    { 1, 0, 1, 0, 1, 1, 0 },  //  22   sthu
    { 0, 0, 0, 0, 0, 0, 0 },  //  23
    { 1, 1, 2, 0, 0, 1, 0 },  //  24   lfsu
    { 1, 1, 3, 0, 0, 1, 0 },  //  25   lfdu
    { 1, 0, 2, 0, 0, 1, 0 },  //  26   stfsu
    { 1, 0, 3, 0, 0, 1, 0 },  //  27   stfdu
    { 0, 0, 0, 0, 0, 0, 0 },  //  28
    { 0, 0, 0, 0, 0, 0, 0 },  //  29
    { 0, 0, 0, 0, 0, 0, 0 },  //  30
    { 0, 0, 0, 0, 0, 0, 0 },  //  31
    { 1, 1, 3, 0, 1, 0, 0 },  //  32   ldx
    { 0, 0, 0, 0, 0, 0, 0 },  //  33
    { 1, 0, 3, 0, 1, 0, 0 },  //  34   stdx
    { 0, 0, 0, 0, 0, 0, 0 },  //  35
    { 0, 0, 0, 0, 0, 0, 0 },  //  36
    { 1, 1, 2, 1, 1, 0, 0 },  //  37   lwax
    { 0, 0, 0, 0, 0, 0, 0 },  //  38
    { 0, 0, 0, 0, 0, 0, 0 },  //  39
    { 0, 0, 0, 0, 0, 0, 0 },  //  40
    { 0, 0, 0, 0, 0, 0, 0 },  //  41
    { 0, 0, 0, 0, 0, 0, 0 },  //  42
    { 0, 0, 0, 0, 0, 0, 0 },  //  43
    { 0, 0, 0, 0, 0, 0, 0 },  //  44
    { 0, 0, 0, 0, 0, 0, 0 },  //  45
    { 0, 0, 0, 0, 0, 0, 0 },  //  46
    { 0, 0, 0, 0, 0, 0, 0 },  //  47
    { 1, 1, 3, 0, 1, 1, 0 },  //  48   ldux
    { 0, 0, 0, 0, 0, 0, 0 },  //  49
    { 1, 0, 3, 0, 1, 1, 0 },  //  50   stdux
    { 0, 0, 0, 0, 0, 0, 0 },  //  51
    { 0, 0, 0, 0, 0, 0, 0 },  //  52
    { 1, 1, 2, 1, 1, 1, 0 },  //  53   lwaux
    { 0, 0, 0, 0, 0, 0, 0 },  //  54
    { 0, 0, 0, 0, 0, 0, 0 },  //  55
    { 0, 0, 0, 0, 0, 0, 0 },  //  56
    { 0, 0, 0, 0, 0, 0, 0 },  //  57
    { 0, 0, 0, 0, 0, 0, 0 },  //  58
    { 0, 0, 0, 0, 0, 0, 0 },  //  59
    { 0, 0, 0, 0, 0, 0, 0 },  //  60
    { 0, 0, 0, 0, 0, 0, 0 },  //  61
    { 0, 0, 0, 0, 0, 0, 0 },  //  62
    { 0, 0, 0, 0, 0, 0, 0 },  //  63
    { 0, 0, 0, 0, 0, 0, 0 },  //  64
    { 0, 0, 0, 0, 0, 0, 0 },  //  65
    { 1, 0, 2, 0, 1, 0, 1 },  //  66   stwcx.
    { 1, 0, 3, 0, 1, 0, 1 },  //  67   stdcx.
    { 0, 0, 0, 0, 0, 0, 0 },  //  68
    { 0, 0, 0, 0, 0, 0, 0 },  //  69
    { 0, 0, 0, 0, 0, 0, 0 },  //  70
    { 0, 0, 0, 0, 0, 0, 0 },  //  71
    { 1, 1, 2, 0, 1, 0, 1 },  //  72   lwbrx
    { 0, 0, 0, 0, 0, 0, 0 },  //  73
    { 1, 0, 2, 0, 1, 0, 1 },  //  74   stwbrx
    { 0, 0, 0, 0, 0, 0, 0 },  //  75
    { 1, 1, 1, 0, 1, 0, 1 },  //  76   lhbrx
    { 0, 0, 0, 0, 0, 0, 0 },  //  77
    { 1, 0, 1, 0, 1, 0, 1 },  //  78   sthbrx
    { 0, 0, 0, 0, 0, 0, 0 },  //  79
    { 0, 0, 0, 0, 0, 0, 0 },  //  80
    { 0, 0, 0, 0, 0, 0, 0 },  //  81
    { 0, 0, 0, 0, 0, 0, 0 },  //  82
    { 0, 0, 0, 0, 0, 0, 0 },  //  83
    { 1, 1, 2, 0, 1, 0, 1 },  //  84   eciwx
    { 0, 0, 0, 0, 0, 0, 0 },  //  85
    { 1, 0, 2, 0, 1, 0, 1 },  //  86   ecowx
    { 0, 0, 0, 0, 0, 0, 0 },  //  87
    { 0, 0, 0, 0, 0, 0, 0 },  //  88
    { 0, 0, 0, 0, 0, 0, 0 },  //  89
    { 0, 0, 0, 0, 0, 0, 0 },  //  90
    { 0, 0, 0, 0, 0, 0, 0 },  //  91
    { 0, 0, 0, 0, 0, 0, 0 },  //  92
    { 0, 0, 0, 0, 0, 0, 0 },  //  93
    { 0, 0, 0, 0, 0, 0, 0 },  //  94
    { 1, 0, 0, 0, 0, 0, 1 },  //  95   dcbz
    { 1, 1, 2, 0, 1, 0, 0 },  //  96   lwzx
    { 0, 0, 0, 0, 0, 0, 0 },  //  97
    { 1, 0, 2, 0, 1, 0, 0 },  //  98   stwzx
    { 0, 0, 0, 0, 0, 0, 0 },  //  99
    { 1, 1, 1, 0, 1, 0, 0 },  // 100   lhzx
    { 1, 1, 1, 1, 1, 0, 0 },  // 101   lhax
    { 1, 0, 1, 0, 1, 0, 0 },  // 102   sthx
    { 0, 0, 0, 0, 0, 0, 0 },  // 103
    { 1, 1, 2, 0, 0, 0, 0 },  // 104   lfsx
    { 1, 1, 3, 0, 0, 0, 0 },  // 105   lfdx
    { 1, 0, 2, 0, 0, 0, 0 },  // 106   stfsx
    { 1, 0, 3, 0, 0, 0, 0 },  // 107   stfdx
    { 0, 0, 0, 0, 0, 0, 0 },  // 108
    { 0, 0, 0, 0, 0, 0, 0 },  // 109
    { 0, 0, 0, 0, 0, 0, 0 },  // 110
    { 1, 0, 2, 0, 1, 0, 1 },  // 111   stfiwx
    { 1, 1, 2, 0, 1, 1, 0 },  // 112   lwzux
    { 0, 0, 0, 0, 0, 0, 0 },  // 113
    { 1, 0, 2, 0, 1, 1, 0 },  // 114   stwux
    { 0, 0, 0, 0, 0, 0, 0 },  // 115
    { 1, 1, 1, 0, 1, 1, 0 },  // 116   lhzux
    { 1, 1, 1, 1, 1, 1, 0 },  // 117   lhaux
    { 1, 0, 1, 0, 1, 1, 0 },  // 118   sthux
    { 0, 0, 0, 0, 0, 0, 0 },  // 119
    { 1, 1, 2, 0, 0, 1, 0 },  // 120   lfsux
    { 1, 1, 3, 0, 0, 1, 0 },  // 121   lfdux
    { 1, 0, 2, 0, 0, 1, 0 },  // 122   stfsux
    { 1, 0, 3, 0, 0, 1, 0 },  // 123   stfdux
    { 0, 0, 0, 0, 0, 0, 0 },  // 124
    { 0, 0, 0, 0, 0, 0, 0 },  // 125
    { 0, 0, 0, 0, 0, 0, 0 },  // 126
    { 0, 0, 0, 0, 0, 0, 0 }   // 127
};

BOOLEAN
KiEmulateReference (
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    IN OUT PKEXCEPTION_FRAME ExceptionFrame,
    IN OUT PKTRAP_FRAME TrapFrame
    )
{

    ULONG BranchAddress;
    PUCHAR DataAddress;
    union {
        DOUBLE Double;
        float  Float;
        ULONG  Long;
        SHORT  Short;
    } DataReference;
    PUCHAR DataValue = (PUCHAR)&DataReference;
    PVOID ExceptionAddress;
    DSISR DsisrValue;
    ULONG TableIndex;
    ULONG DataRegNum;
    ALFAULT Info;
    KIRQL OldIrql;

    if (KiProfileAlignmentFixup) {
        if (++KiProfileAlignmentFixupCount >= KiProfileAlignmentFixupInterval) {
            KeRaiseIrql(PROFILE_LEVEL, &OldIrql);
            KiProfileAlignmentFixupCount = 0;
            KeProfileInterruptWithSource(TrapFrame, ProfileAlignmentFixup);
            KeLowerIrql(OldIrql);
        }
    }

    ExceptionAddress = ExceptionRecord->ExceptionAddress;

    try {
        BranchAddress = TrapFrame->Iar + 4;
        DataAddress = (PUCHAR)(ExceptionRecord->ExceptionInformation[1]);

        if ((ULONG)DataAddress < MM_USER_PROBE_ADDRESS) {
            DsisrValue = *(DSISR *)&(ExceptionRecord->ExceptionInformation[2]);
            TableIndex = DsisrValue.Index;
            DataRegNum = DsisrValue.DataReg;
            Info = AlFault[TableIndex];

            if (!Info.Valid) {
                return FALSE;
            }

            if (!Info.Escape) {
                if (Info.Fixed) {
                    if (Info.Load) {
                        switch (Info.Length) {
                          case 1:
                            DataValue[0] = DataAddress[0];
                            DataValue[1] = DataAddress[1];
                            KiSetRegisterValue(
                                DataRegNum,
                                Info.Signed ?
                                    (ULONG)((LONG)DataReference.Short) :
                                    (ULONG)((USHORT)DataReference.Short),
                                ExceptionFrame,
                                TrapFrame);
                            break;

                          case 2:
                            DataValue[0] = DataAddress[0];
                            DataValue[1] = DataAddress[1];
                            DataValue[2] = DataAddress[2];
                            DataValue[3] = DataAddress[3];
                            KiSetRegisterValue(
                                DataRegNum,
                                DataReference.Long,
                                ExceptionFrame,
                                TrapFrame);
                            break;

                          case 3:
                            return FALSE;
                        }

                    } else {
                        switch (Info.Length) {
                          case 1:
                            DataReference.Short = (SHORT)
                                KiGetRegisterValue(DataRegNum,
                                                   ExceptionFrame,
                                                   TrapFrame);
                            DataAddress[0] = DataValue[0];
                            DataAddress[1] = DataValue[1];
                            break;

                          case 2:
                            DataReference.Long =
                                KiGetRegisterValue(DataRegNum,
                                                   ExceptionFrame,
                                                   TrapFrame);
                            DataAddress[0] = DataValue[0];
                            DataAddress[1] = DataValue[1];
                            DataAddress[2] = DataValue[2];
                            DataAddress[3] = DataValue[3];
                            break;

                          case 3:
                            return FALSE;
                        }
                    }

                } else {
                    if (Info.Load) {
                        if (Info.Length == 2) {
                            DataValue[0] = DataAddress[0];
                            DataValue[1] = DataAddress[1];
                            DataValue[2] = DataAddress[2];
                            DataValue[3] = DataAddress[3];
                            KiSetFloatRegisterValue(DataRegNum,
                                                    (DOUBLE)DataReference.Float,
                                                    ExceptionFrame,
                                                    TrapFrame);
                        } else {
                            DataValue[0] = DataAddress[0];
                            DataValue[1] = DataAddress[1];
                            DataValue[2] = DataAddress[2];
                            DataValue[3] = DataAddress[3];
                            DataValue[4] = DataAddress[4];
                            DataValue[5] = DataAddress[5];
                            DataValue[6] = DataAddress[6];
                            DataValue[7] = DataAddress[7];
                            KiSetFloatRegisterValue(DataRegNum,
                                                    DataReference.Double,
                                                    ExceptionFrame,
                                                    TrapFrame);
                        }

                    } else {
                        if (Info.Length == 2) {
                            DataReference.Float = (float)
                                KiGetFloatRegisterValue(DataRegNum,
                                                        ExceptionFrame,
                                                        TrapFrame);
                            DataAddress[0] = DataValue[0];
                            DataAddress[1] = DataValue[1];
                            DataAddress[2] = DataValue[2];
                            DataAddress[3] = DataValue[3];
                        } else {
                            DataReference.Double =
                                KiGetFloatRegisterValue(DataRegNum,
                                                        ExceptionFrame,
                                                        TrapFrame);
                            DataAddress[0] = DataValue[0];
                            DataAddress[1] = DataValue[1];
                            DataAddress[2] = DataValue[2];
                            DataAddress[3] = DataValue[3];
                            DataAddress[4] = DataValue[4];
                            DataAddress[5] = DataValue[5];
                            DataAddress[6] = DataValue[6];
                            DataAddress[7] = DataValue[7];
                        }
                    }
                }

                if (Info.Update) {
                    KiSetRegisterValue(DsisrValue.UpdateReg,
                                       (ULONG)DataAddress,
                                       ExceptionFrame,
                                       TrapFrame);
                }

            } else {
                switch (TableIndex) {
                  case LD_INDEX_VALUE:
                  case STD_INDEX_VALUE:
                  case LDARX_INDEX_VALUE:
                  case STWCX_INDEX_VALUE:
                  case STDCX_INDEX_VALUE:
                  case ECIWX_INDEX_VALUE:
                  case ECOWX_INDEX_VALUE:
                    return FALSE;

                  case LWBRX_INDEX_VALUE:
                    DataValue[0] = DataAddress[3];
                    DataValue[1] = DataAddress[2];
                    DataValue[2] = DataAddress[1];
                    DataValue[3] = DataAddress[0];
                    KiSetRegisterValue(DataRegNum,
                                       DataReference.Long,
                                       ExceptionFrame,
                                       TrapFrame);
                    break;

                  case STWBRX_INDEX_VALUE:
                    DataReference.Long =
                        KiGetRegisterValue(DataRegNum,
                                           ExceptionFrame,
                                           TrapFrame);
                    DataAddress[0] = DataValue[3];
                    DataAddress[1] = DataValue[2];
                    DataAddress[2] = DataValue[1];
                    DataAddress[3] = DataValue[0];
                    break;

                  case LHBRX_INDEX_VALUE:
                    DataValue[0] = DataAddress[1];
                    DataValue[1] = DataAddress[0];
                    KiSetRegisterValue(
                        DataRegNum,
                        Info.Signed ?
                            (ULONG)((LONG)DataReference.Short) :
                            (ULONG)((USHORT)DataReference.Short),
                        ExceptionFrame,
                        TrapFrame);
                    break;

                  case STHBRX_INDEX_VALUE:
                    DataReference.Short = (SHORT)
                        KiGetRegisterValue(DataRegNum,
                                           ExceptionFrame,
                                           TrapFrame);
                    DataAddress[0] = DataValue[1];
                    DataAddress[1] = DataValue[0];
                    break;

                  case DCBZ_INDEX_VALUE: {
                    PULONG DcbAddress = (PULONG)((ULONG)DataAddress & ~0x1f);

                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    *DcbAddress++ = 0;
                    break;
                  }

                  case STFIWX_INDEX_VALUE:
                    DataReference.Double =
                        KiGetFloatRegisterValue(DataRegNum,
                                                ExceptionFrame,
                                                TrapFrame);
                    DataAddress[0] = DataValue[0];
                    DataAddress[1] = DataValue[1];
                    DataAddress[2] = DataValue[2];
                    DataAddress[3] = DataValue[3];
                    break;
                }
            }

            TrapFrame->Iar = BranchAddress;
            return TRUE;
        }

    } except (KiCopyInformation(ExceptionRecord,
                                (GetExceptionInformation())->ExceptionRecord)) {
        ExceptionRecord->ExceptionAddress = ExceptionAddress;
    }

    return FALSE;
}

BOOLEAN
KiEmulateDcbz (
    IN OUT PEXCEPTION_RECORD ExceptionRecord,
    IN OUT PKEXCEPTION_FRAME ExceptionFrame,
    IN OUT PKTRAP_FRAME TrapFrame
    )
{

    PUCHAR DataAddress;
    PVOID ExceptionAddress;
    DSISR DsisrValue;
    ULONG TableIndex;
    ALFAULT Info;

    UNREFERENCED_PARAMETER(ExceptionFrame);

    ExceptionAddress = ExceptionRecord->ExceptionAddress;

    try {
        DataAddress = (PUCHAR)(ExceptionRecord->ExceptionInformation[1]);
        DsisrValue = *(DSISR *)&(ExceptionRecord->ExceptionInformation[2]);
        TableIndex = DsisrValue.Index;
        Info = AlFault[TableIndex];

        if (Info.Valid && Info.Escape && (TableIndex == DCBZ_INDEX_VALUE)) {
            PULONG DcbAddress = (PULONG)((ULONG)DataAddress & ~0x1f);

            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;
            *DcbAddress++ = 0;

            TrapFrame->Iar += 4;
            return TRUE;
        }

    } except (KiCopyInformation(ExceptionRecord,
                                (GetExceptionInformation())->ExceptionRecord)) {
        ExceptionRecord->ExceptionAddress = ExceptionAddress;
    }

    return FALSE;
}
