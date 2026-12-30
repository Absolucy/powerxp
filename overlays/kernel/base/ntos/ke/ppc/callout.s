//++
//
// Module Name:
//
//    callout.s
//
// Abstract:
//
//    This module implements the code necessary to call out from kernel
//    mode to user mode and switch kernel stacks on PowerPC.
//
// Environment:
//
//    Kernel mode only.
//
//--

#include "ksppc.h"

        .extern KeUserCallbackDispatcher

        .extern ..MmGrowKernelStack
        .extern ..KiServiceExit
        .extern ..RtlCopyMemory
        .extern .._savegpr_14
        .extern .._restgpr_14
        .extern .._savefpr_14
        .extern .._restfpr_14

//++
//
// NTSTATUS
// KiCallUserMode (
//    IN PVOID *OutputBuffer,
//    IN PULONG OutputLength
//    )
//
//--

        NESTED_ENTRY_S(KiCallUserMode, CuFrameLength, 18, 18, _TEXT$01)

        PROLOGUE_END(KiCallUserMode)

        // PowerPC NT ABI makes CR2..CR4 callee-saved; Clang win32k keeps live
        // booleans in CR2 across KeUserModeCallback, so preserve them here.
        mfcr    r.5
        stw     r.5, CuFrame+12(r.sp)

        lwz     r.6, KiPcr+PcCurrentThread(r.0) // get current thread address
        stw     r.4, CuR4(r.sp)                 // save output length address
        stw     r.3, CuR3(r.sp)                 // save output buffer address

        lwz     r.9, ThStackLimit(r.6)          // get current stack limit
        subi    r.7, r.sp, KERNEL_LARGE_STACK_COMMIT // compute bottom address
        cmplw   r.7, r.9                        // check if limit exceeded
        bge     Cu.10                           // if ge, limit not exceeded

        ori     r.3, r.sp, 0                    // current kernel stack address
        bl      ..MmGrowKernelStack             // attempt to grow kernel stack
        cmpwi   r.3, 0                          // did it work?
        lwz     r.6, KiPcr+PcCurrentThread(r.0) // reload current thread address
        bne     Cu.20                           // jump if it failed
        lwz     r.9, ThStackLimit(r.6)          // get new stack limit
        stw     r.9, KiPcr+PcStackLimit(r.0)    // set new stack limit

Cu.10:

        lwz     r.9, [toc]KeUserCallbackDispatcher(r.toc)
        lwz     r.5, KiPcr+PcInitialStack(r.0)  // get initial stack address
        lwz     r.12, ThTrapFrame(r.6)          // get trap frame address
        lwz     r.7, ThCallbackStack(r.6)       // get callback stack address
        lwz     r.9, 0(r.9)                     // get address of descriptor
        stw     r.5, CuInStk(r.sp)              // save initial stack address
        stw     r.12, CuTrFr(r.sp)              // save trap frame address
        stw     r.7, CuCbStk(r.sp)              // save callback stack address
        stw     r.sp, ThCallbackStack(r.6)      // set callback stack address
        lwz     r.10, 0(r.9)                    // get continuation IAR
        lwz     r.11, 4(r.9)                    // get continuation TOC

        DISABLE_INTERRUPTS(r.7, r.8)

        lwz     r.7, TrIar(r.12)                // get trap IAR
        lwz     r.8, TrGpr2(r.12)               // get trap TOC
        stw     r.sp, ThInitialStack(r.6)       // reset initial stack address
        stw     r.sp, KiPcr+PcInitialStack(r.0)
        stw     r.10, TrIar(r.12)               // set trap IAR
        stw     r.11, TrGpr2(r.12)              // set trap TOC
        stw     r.7, CuTrIar(r.sp)              // save trap IAR
        stw     r.8, CuTrToc(r.sp)              // save trap TOC

        lwz     r.10, TrMsr(r.12)               // get caller's MSR value
        lbz     r.8, KiPcr+PcCurrentIrql(r.0)   // get current IRQL

        b       ..KiServiceExit

Cu.20:
        lwz     r.0, CuLr(r.sp)
        addi    r.sp, r.sp, CuFrameLength
        mtlr    r.0
        SPECIAL_EXIT(KiCallUserMode)

//++
//
// PVOID
// KeSwitchKernelStack (
//    IN PVOID StackBase,
//    IN PVOID StackLimit
//    )
//
//--

                .struct 0
SsFrame:        .space  StackFrameHeaderLength
SsSp:           .space  4               // saved new stack pointer
SsR3:           .space  4               // saved R3 (StackBase)
SsR4:           .space  4               // saved R4 (StackLimit)
SsLr:           .space  4               // saved LR
SsGpr:          .space  4 * 2           // saved GPRs
                .align  3
SsFrameLength:

        NESTED_ENTRY_S(KeSwitchKernelStack, SsFrameLength, 2, 0, _TEXT$01)

        PROLOGUE_END(KeSwitchKernelStack)

        stw     r.3, SsR3(r.sp)                 // save new kernel stack base
        lwz     r.31, KiPcr+PcCurrentThread(r.0)
        stw     r.4, SsR4(r.sp)                 // save new kernel stack limit
        lwz     r.6, ThTrapFrame(r.31)          // get current trap frame
        lwz     r.5, ThStackBase(r.31)          // get current stack base
        sub     r.30, r.3, r.5                  // offset from old stack to new
        ori     r.4, r.sp, 0                    // source address of copy
        sub     r.5, r.5, r.sp                  // length of copy
        add     r.6, r.6, r.30                  // relocate trap frame address
        sub     r.3, r.3, r.5                   // destination address of copy
        stw     r.6, ThTrapFrame(r.31)          // store relocated trap frame
        stw     r.3, SsSp(r.sp)                 // save new stack pointer
        bl      ..RtlCopyMemory                 // copy old stack to new stack

        DISABLE_INTERRUPTS(r.4, r.5)

        lwz     r.3, ThStackBase(r.31)          // return old kernel stack base
        lwz     r.5, SsR3(r.sp)                 // new kernel stack base
        lwz     r.6, SsR4(r.sp)                 // new kernel stack limit
        li      r.7, TRUE
        lwz     r.sp, SsSp(r.sp)                // switch to new kernel stack
        stw     r.5, KiPcr+PcInitialStack(r.0)
        stw     r.5, ThInitialStack(r.31)
        lwz     r.8, SsFrameLength(r.sp)        // caller's stack frame link
        stw     r.5, ThStackBase(r.31)
        stw     r.6, KiPcr+PcStackLimit(r.0)
        add     r.8, r.8, r.30                  // relocate caller's frame link
        stw     r.6, ThStackLimit(r.31)
        stb     r.7, ThLargeStack(r.31)
        stw     r.8, SsFrameLength(r.sp)

        ENABLE_INTERRUPTS(r.4)

        NESTED_EXIT(KeSwitchKernelStack, SsFrameLength, 2, 0)

//++
//
// NTSTATUS
// NtCallbackReturn (
//    IN PVOID OutputBuffer OPTIONAL,
//    IN ULONG OutputLength,
//    IN NTSTATUS Status
//    )
//
//--

        LEAF_ENTRY_S(NtCallbackReturn, _TEXT$01)

        lwz     r.7, KiPcr+PcCurrentThread(r.0)
        lwz     r.8, ThCallbackStack(r.7)
        cmpwi   r.8, 0
        beq-    cr.10

        lwz     r.9, CuR3(r.8)
        lwz     r.10, CuR4(r.8)
        lwz     r.11, CuTrFr(r.8)
        lwz     r.12, CuCbStk(r.8)
        stw     r.3, 0(r.9)
        lwz     r.3, CuTrIar(r.8)
        stw     r.4, 0(r.10)
        lwz     r.4, CuTrToc(r.8)
        stw     r.11, ThTrapFrame(r.7)
        stw     r.12, ThCallbackStack(r.7)
        stw     r.3, TrIar(r.11)
        stw     r.4, TrGpr2(r.11)

        ori     r.3, r.5, 0                     // set callback service status

        lwz     r.4, CuInStk(r.8)

        DISABLE_INTERRUPTS(r.5, r.9)

        stw     r.4, ThInitialStack(r.7)
        stw     r.4, KiPcr+PcInitialStack(r.0)
        ori     r.sp, r.8, 0                    // trim stack back to callback frame

        ENABLE_INTERRUPTS(r.5)

        lwz     r.4, CuFrame+12(r.sp)           // restore caller's CR2..CR4
        mtcrf   0x38, r.4

        NESTED_EXIT(NtCallbackReturn, CuFrameLength, 18, 18)

cr.10:
        LWI(r.3, STATUS_NO_CALLBACK_ACTIVE)
        ALTERNATE_EXIT(NtCallbackReturn)
