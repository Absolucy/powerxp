// Extended ATI Rage 128 register definitions for XP SP1 2D/colorkey/line/CCE/3D acceleration.
#pragma once

#include "r128_regs.h"

// Capability bits returned in R128_HW_INFO.AccelEnabled (backward compatible with bits 0..1).
#define R128_CAP_2D_BASIC                   (1u << 0) // PATCOPY/BLACK/WHITE, SRCCOPY, offscreen pitch/offset
#define R128_CAP_2D_FULL                    (1u << 1) // all ROP3s, 8x8 mono brush, MONO_FG_LA text, colorkey, Bresenham lines
#define R128_CAP_CCE_3D                     (1u << 2) // verified PIO CCE + 3D engine (AlphaBlend, StretchBlt, GradientFill)
#define R128_CAP_VRAM_WC                    (1u << 3) // VRAM mapped MmWriteCombined (G3/G4 store gathering)

// PM4 / CCE registers.
#define R128_PM4_BUFFER_OFFSET              0x0700u
#define R128_PM4_BUFFER_WM_CNTL             0x0708u
#define R128_PM4_VC_FPU_SETUP               0x071Cu
#define R128_PM4_STAT                       0x07B8u
#define R128_PM4_MICROCODE_ADDR             0x07D4u
#define R128_PM4_MICROCODE_RADDR            0x07D8u
#define R128_PM4_MICROCODE_DATAH            0x07DCu
#define R128_PM4_MICROCODE_DATAL            0x07E0u
#define R128_PM4_BUFFER_ADDR                0x07F0u
#define R128_PM4_MICRO_CNTL                 0x07FCu
#define R128_PM4_FIFO_DATA_EVEN             0x1000u
#define R128_PM4_FIFO_DATA_ODD              0x1004u

#define R128_PM4_NONPM4                     (0u << 28)
#define R128_PM4_192PIO                     (1u << 28)
#define R128_PM4_64PIO_64VCBM_64INDBM       (7u << 28)
#define R128_PM4_64PIO_64VCPIO_64INDPIO     (15u << 28)
#define R128_PM4_BUFFER_CNTL_NOUPDATE       (1u << 27)
#define R128_PM4_MICRO_FREERUN              (1u << 30)

#define R128_PM4_FIFOCNT_MASK               0x0FFFu
#define R128_PM4_BUSY                       (1u << 16)
#define R128_PM4_GUI_ACTIVE                 (1u << 31)

// CCE packet encoders.
#define R128_CCE_PACKET0(reg, cnt_m1) \
	((((ULONG)(cnt_m1) & 0x3FFFu) << 16) | (((ULONG)(reg) >> 2) & 0x07FFu))
#define R128_CCE_PACKET0_ONE_REG(reg, cnt_m1) \
	(R128_CCE_PACKET0((reg), (cnt_m1)) | 0x00008000u)
#define R128_CCE_PACKET2                    0x80000000u
#define R128_CCE_PACKET3(op, cnt_m1) \
	((ULONG)(op) | (((ULONG)(cnt_m1) & 0x3FFFu) << 16))
#define R128_CCE_PACKET3_3D_RNDR_GEN_PRIM   0xC0002500u

// CCE vertex format & primitive control bits.
#define R128_CCE_VC_FRMT_RHW                0x00000001u
#define R128_CCE_VC_FRMT_DIFFUSE_ARGB       0x00000008u
#define R128_CCE_VC_FRMT_SPEC_FRGB          0x00000040u
#define R128_CCE_VC_FRMT_S_T                0x00000080u
#define R128_CCE_VC_FRMT_S2_T2              0x00000100u

#define R128_CCE_VC_CNTL_PRIM_TYPE_POINT_LIST 0x00000001u
#define R128_CCE_VC_CNTL_PRIM_TYPE_LINE_LIST  0x00000002u
#define R128_CCE_VC_CNTL_PRIM_TYPE_LINE_STRIP 0x00000003u
#define R128_CCE_VC_CNTL_PRIM_TYPE_TRI_LIST   0x00000004u
#define R128_CCE_VC_CNTL_PRIM_TYPE_TRI_FAN    0x00000005u
#define R128_CCE_VC_CNTL_PRIM_TYPE_TRI_STRIP  0x00000006u
#define R128_CCE_VC_CNTL_PRIM_WALK_RING       0x00000030u
#define R128_CCE_VC_CNTL_NUM_SHIFT            16u

// 2D color compare (hardware colorkey) & scratch registers.
#define R128_CLR_CMP_CNTL                   0x15C0u
#define R128_CLR_CMP_CLR_SRC                0x15C4u
#define R128_CLR_CMP_CLR_DST                0x15C8u
#define R128_CLR_CMP_MASK                   0x15CCu
#define R128_GUI_SCRATCH_REG0               0x15E0u

#define R128_CLR_CMP_FCN_SRC_FALSE          0u
#define R128_CLR_CMP_FCN_SRC_EQ             4u
#define R128_CLR_CMP_FCN_SRC_NE             5u
#define R128_CLR_CMP_SRC_SOURCE             (1u << 24)

// 2D Bresenham line registers.
#define R128_DST_BRES_ERR                   0x1628u
#define R128_DST_BRES_INC                   0x162Cu
#define R128_DST_BRES_DEC                   0x1630u
#define R128_DST_BRES_LNTH                  0x1634u
#define R128_DP_CNTL_XDIR_YDIR_YMAJOR       0x16D0u

#define R128_DP_CNTL_BRES_SIGN              (1u << 8)
#define R128_DP_CNTL_LINE_YMAJOR            (1u << 2)
#define R128_DP_CNTL_LINE_XDIR              (1u << 31)
#define R128_DP_CNTL_LINE_YDIR              (1u << 15)

// Extra DP_GUI_MASTER_CNTL / pixel cache flags.
#define R128_GMC_3D_FCN_EN                  (1u << 27)
#define R128_PC_FLUSH_GUI                   3u
#define R128_PC_RI_GUI                      (1u << 2)

// 3D setup, Z/stencil, texture, fog, and blend registers.
#define R128_SETUP_CNTL                     0x1BC4u
#define R128_WINDOW_XY_OFFSET               0x1BCCu
#define R128_Z_OFFSET_C                     0x1C90u
#define R128_Z_PITCH_C                      0x1C94u
#define R128_Z_STEN_CNTL_C                  0x1C98u
#define R128_TEX_CNTL_C                     0x1C9Cu
#define R128_MISC_3D_STATE_CNTL_REG         0x1CA0u
#define R128_FOG_COLOR_C                    0x1CACu
#define R128_PRIM_TEX_CNTL_C                0x1CB0u
#define R128_PRIM_TEXTURE_COMBINE_CNTL_C    0x1CB4u
#define R128_TEX_SIZE_PITCH_C               0x1CB8u
#define R128_PRIM_TEX_0_OFFSET_C            0x1CBCu
#define R128_SEC_TEX_CNTL_C                 0x1D00u
#define R128_SEC_TEXTURE_COMBINE_CNTL_C     0x1D04u
#define R128_SEC_TEX_0_OFFSET_C             0x1D08u
#define R128_CONSTANT_COLOR_C               0x1D34u
#define R128_PRIM_TEX_BORDER_COLOR_C        0x1D38u
#define R128_SEC_TEX_BORDER_COLOR_C         0x1D3Cu
#define R128_STEN_REF_MASK_C                0x1D40u
#define R128_PLANE_3D_MASK_C                0x1D44u

// PM4_VC_FPU_SETUP bits.
#define R128_FRONT_DIR_CW                   (0u << 0)
#define R128_FRONT_DIR_CCW                  (1u << 0)
#define R128_BACKFACE_NONE                  (0u << 1)
#define R128_BACKFACE_POINT                 (1u << 1)
#define R128_BACKFACE_LINE                  (2u << 1)
#define R128_BACKFACE_SOLID                 (3u << 1)
#define R128_FRONTFACE_NONE                 (0u << 3)
#define R128_FRONTFACE_POINT                (1u << 3)
#define R128_FRONTFACE_LINE                 (2u << 3)
#define R128_FRONTFACE_SOLID                (3u << 3)
#define R128_FPU_COLOR_SOLID                (0u << 5)
#define R128_FPU_COLOR_FLAT                 (1u << 5)
#define R128_FPU_COLOR_GOURAUD              (2u << 5)
#define R128_FPU_SUB_PIX_4BITS              (1u << 7)
#define R128_FPU_MODE_3D                    (1u << 8)
#define R128_TRAP_BITS_DISABLE              (1u << 9)
#define R128_XFACTOR_2                      (0u << 12)
#define R128_YFACTOR_2                      (0u << 13)
#define R128_FLAT_SHADE_VERTEX_D3D          (0u << 14)
#define R128_FLAT_SHADE_VERTEX_OGL          (1u << 14)
#define R128_FPU_ROUND_TRUNCATE             (0u << 15)
#define R128_WM_SEL_8DW                     (0u << 16)

// Z_STEN_CNTL_C bits.
#define R128_Z_PIX_WIDTH_16                 (0u << 1)
#define R128_Z_PIX_WIDTH_24                 (1u << 1)
#define R128_Z_PIX_WIDTH_32                 (2u << 1)
#define R128_Z_TEST_SHIFT                   4u
#define R128_STENCIL_TEST_SHIFT             12u
#define R128_STENCIL_FAIL_SHIFT             16u
#define R128_STENCIL_ZPASS_SHIFT            20u
#define R128_STENCIL_ZFAIL_SHIFT            24u

// SCALE_3D_CNTL bits.
#define R128_SCALE_DITHER_TABLE             (1u << 1)
#define R128_TEX_CACHE_SIZE_FULL            (0u << 2)
#define R128_DITHER_INIT_RESET              (1u << 3)
#define R128_SCALE_3D_NOOP                  (0u << 6)
#define R128_SCALE_3D_TEXMAP_SHADE          (2u << 6)
#define R128_SCALE_PIX_REPLICATE            (1u << 8)
#define R128_TEX_CACHE_SPLIT                (1u << 9)
#define R128_TEX_MAP_ALPHA_IN_TEXTURE       (1u << 30)
#define R128_TEX_CACHE_LINE_SIZE_4QW        (1u << 31)

// SETUP_CNTL bits.
#define R128_COLOR_GOURAUD                  (4u << 3)
#define R128_PRIM_TYPE_TRI                  (0u << 7)
#define R128_TEXTURE_ST_MULT_W              (0u << 9)
#define R128_STARTING_VERTEX_1              (1u << 14)
#define R128_ENDING_VERTEX_3                (3u << 16)
#define R128_SUB_PIX_4BITS                  (1u << 19)

// TEX_CNTL_C bits.
#define R128_Z_ENABLE                       (1u << 0)
#define R128_Z_WRITE_ENABLE                 (1u << 1)
#define R128_STENCIL_ENABLE                 (1u << 3)
#define R128_TEXMAP_ENABLE                  (1u << 4)
#define R128_SEC_TEXMAP_ENABLE              (1u << 5)
#define R128_FOG_ENABLE                     (1u << 7)
#define R128_DITHER_ENABLE                  (1u << 8)
#define R128_ALPHA_ENABLE                   (1u << 9)
#define R128_ALPHA_TEST_ENABLE              (1u << 10)
#define R128_SPECULAR_ENABLE                (1u << 11)
#define R128_TEX_CACHE_FLUSH                (1u << 23)
#define R128_LOD_BIAS_SHIFT                 24u

// MISC_3D_STATE_CNTL_REG bits.
#define R128_MISC_SCALE_3D_NOOP             (0u << 8)
#define R128_MISC_SCALE_3D_TEXMAP_SHADE     (2u << 8)
#define R128_MISC_SCALE_PIX_REPLICATE       (1u << 10)
#define R128_ALPHA_COMB_ADD_CLAMP           (0u << 12)
#define R128_ALPHA_COMB_SUB_CLAMP           (2u << 12)
#define R128_FOG_VERTEX                     (0u << 14)
#define R128_FOG_TABLE                      (1u << 14)
#define R128_ALPHA_BLEND_ZERO               0u
#define R128_ALPHA_BLEND_ONE                1u
#define R128_ALPHA_BLEND_SRCCOLOR           2u
#define R128_ALPHA_BLEND_INVSRCCOLOR        3u
#define R128_ALPHA_BLEND_SRCALPHA           4u
#define R128_ALPHA_BLEND_INVSRCALPHA        5u
#define R128_ALPHA_BLEND_DESTALPHA          6u
#define R128_ALPHA_BLEND_INVDESTALPHA       7u
#define R128_ALPHA_BLEND_DESTCOLOR          8u
#define R128_ALPHA_BLEND_INVDESTCOLOR       9u
#define R128_ALPHA_BLEND_SRCALPHASAT        10u
#define R128_ALPHA_BLEND_BOTHSRCALPHA       11u
#define R128_ALPHA_BLEND_BOTHINVSRCALPHA    12u
#define R128_ALPHA_BLEND_SRC_SHIFT          16u
#define R128_ALPHA_BLEND_DST_SHIFT          20u
#define R128_ALPHA_TEST_SHIFT               24u

// PRIM_TEX_CNTL_C / SEC_TEX_CNTL_C bits.
#define R128_SEC_SELECT_PRIM_ST             (0u << 0)
#define R128_SEC_SELECT_SEC_ST              (1u << 0)
#define R128_MIN_BLEND_NEAREST              (0u << 1)
#define R128_MIN_BLEND_LINEAR               (1u << 1)
#define R128_MIN_BLEND_MIP_NEAREST          (2u << 1)
#define R128_MIN_BLEND_MIP_LINEAR           (3u << 1)
#define R128_MIN_BLEND_TRILINEAR            (5u << 1)
#define R128_MAG_BLEND_NEAREST              (0u << 4)
#define R128_MAG_BLEND_LINEAR               (1u << 4)
#define R128_MIP_MAP_DISABLE                (1u << 7)
#define R128_TEX_CLAMP_S_WRAP               (0u << 8)
#define R128_TEX_CLAMP_S_MIRROR             (1u << 8)
#define R128_TEX_CLAMP_S_CLAMP              (2u << 8)
#define R128_TEX_CLAMP_S_BORDER             (3u << 8)
#define R128_TEX_CLAMP_T_WRAP               (0u << 11)
#define R128_TEX_CLAMP_T_MIRROR             (1u << 11)
#define R128_TEX_CLAMP_T_CLAMP              (2u << 11)
#define R128_TEX_CLAMP_T_BORDER             (3u << 11)
#define R128_DATATYPE_ARGB1555              (3u << 16)
#define R128_DATATYPE_RGB565                (4u << 16)
#define R128_DATATYPE_ARGB8888              (6u << 16)
#define R128_DATATYPE_ARGB4444              (15u << 16)

// PRIM_TEXTURE_COMBINE_CNTL_C / SEC_TEXTURE_COMBINE_CNTL_C bits.
#define R128_COMB_DIS                       (0u << 0)
#define R128_COMB_COPY                      (1u << 0)
#define R128_COMB_COPY_INP                  (2u << 0)
#define R128_COMB_MODULATE                  (3u << 0)
#define R128_COMB_MODULATE2X                (4u << 0)
#define R128_COMB_MODULATE4X                (5u << 0)
#define R128_COMB_ADD                       (6u << 0)
#define R128_COMB_ADDSIGNED                 (7u << 0)
#define R128_COMB_BLEND_ITERATE_ALPHA       (8u << 0)
#define R128_COMB_BLEND_TEX_ALPHA           (9u << 0)
#define R128_COMB_BLEND_CONST_ALPHA         (10u << 0)
#define R128_COMB_ADDSIGNED2X               (14u << 0)
#define R128_COLOR_FACTOR_CONST_COLOR       (0u << 4)
#define R128_COLOR_FACTOR_NCONST_COLOR      (1u << 4)
#define R128_COLOR_FACTOR_TEX               (4u << 4)
#define R128_COLOR_FACTOR_NTEX              (5u << 4)
#define R128_COLOR_FACTOR_ALPHA             (6u << 4)
#define R128_COLOR_FACTOR_NALPHA            (7u << 4)
#define R128_COLOR_FACTOR_PREV_COLOR        (8u << 4)
#define R128_INPUT_FACTOR_CONST_COLOR       (2u << 10)
#define R128_INPUT_FACTOR_CONST_ALPHA       (3u << 10)
#define R128_INPUT_FACTOR_INT_COLOR         (4u << 10)
#define R128_INPUT_FACTOR_INT_ALPHA         (5u << 10)
#define R128_INPUT_FACTOR_PREV_COLOR        (8u << 10)
#define R128_INPUT_FACTOR_PREV_ALPHA        (9u << 10)
#define R128_COMB_ALPHA_DIS                 (0u << 14)
#define R128_COMB_ALPHA_COPY                (1u << 14)
#define R128_COMB_ALPHA_COPY_INP            (2u << 14)
#define R128_COMB_ALPHA_MODULATE            (3u << 14)
#define R128_COMB_ALPHA_MODULATE2X          (4u << 14)
#define R128_COMB_ALPHA_MODULATE4X          (5u << 14)
#define R128_COMB_ALPHA_ADD                 (6u << 14)
#define R128_COMB_ALPHA_ADDSIGNED           (7u << 14)
#define R128_COMB_ALPHA_ADDSIGNED2X         (14u << 14)
#define R128_ALPHA_FACTOR_TEX_ALPHA         (6u << 18)
#define R128_ALPHA_FACTOR_NTEX_ALPHA        (7u << 18)
#define R128_INP_FACTOR_A_CONST_ALPHA       (1u << 25)
#define R128_INP_FACTOR_A_INT_ALPHA         (2u << 25)
#define R128_INP_FACTOR_A_PREV_ALPHA        (4u << 25)

// TEX_SIZE_PITCH_C shifts.
#define R128_TEX_PITCH_SHIFT                0u
#define R128_TEX_SIZE_SHIFT                 4u
#define R128_TEX_HEIGHT_SHIFT               8u
#define R128_TEX_MIN_SIZE_SHIFT             12u

// Helper to pack SRC_PITCH_OFFSET / DST_PITCH_OFFSET (offset in 32-byte units, pitch in 8-pixel units).
#define R128_PACK_PITCH_OFFSET(byteOffset, pitchPixels) \
	((((ULONG)(byteOffset) >> 5) & 0x1FFFFFu) | ((((ULONG)(pitchPixels) >> 3) & 0x3FFu) << 21))

// CRTC vertical blank, scanline counter, and vsync page-flip bits.
#define R128_CRTC_STATUS                    0x005Cu
#define R128_CRTC_VBLANK_CUR                (1u << 0)
#define R128_CRTC_VBLANK_SAVE               (1u << 1)
#define R128_CRTC_VLINE_CRNT_VLINE          0x0210u
#define R128_CRTC_CRNT_VLINE_SHIFT          16u
#define R128_CRTC_CRNT_VLINE_MASK           0x7FFu
#define R128_CRTC_OFFSET_FLIP_CNTL          (1u << 16)
