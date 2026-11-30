/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef NORTHBRIDGE_INTEL_I440BX_I440BX_H
#define NORTHBRIDGE_INTEL_I440BX_I440BX_H

/*
 * Datasheet:
 *   - Name: Intel 440BX AGPset: 82443BX Host Bridge/Controller
 *   - URL: http://www.intel.com/design/chipsets/datashts/290633.htm
 *   - PDF: http://www.intel.com/design/chipsets/datashts/29063301.pdf
 *   - Order Number: 290633-001
 */

/*
 * Host-to-PCI Bridge Registers.
 * The values in parenthesis are the default values as per datasheet.
 * Any addresses between 0x00 and 0xff not listed below are either
 * Reserved or Intel Reserved and should not be touched.
 */

/*
 * Device 0 (Host-to-PCI bridge), datasheet 3.3. Section, size and default
 * of each register in its comment; S = strapping option.
 * Reserved: 09h, 0Ch, 14-2Bh, 30-33h, 35-4Fh, 54-56h, 6F-70h, 7D-7Fh,
 *           84-8Fh, 93h, 9B-9Fh, AC-AFh, B5-B7h, BC-BFh, CD-CFh.
 * Intel Reserved, never write: 71h, 94-9Ah, C0-C9h, D8-DFh, F2-FFh.
 */

/* Standard PCI header registers: no macros (generic names such as DID
   clash with ASL fields); use the <device/pci_def.h> names. Their bits: */
/* VID 0x00: Vendor Identification (8086h), 16 bit, 3.3.1 */
#define  VID_INTEL		0x8086		/* Intel */
/* DID 0x02: Device Identification, 16 bit, 3.3.2 */
#define  DID_82443BX		0x7190		/* PMCR AGP_DIS = 0 */
#define  DID_82443BX_NOAGP	0x7192		/* PMCR AGP_DIS = 1 */
/* PCICMD 0x04: PCI Command (0006h), 16 bit, 3.3.3 */
#define  PCICMD_FB2B		(1 << 9)	/* Fast Back-to-Back (hardwired 0) */
#define  PCICMD_SERRE		(1 << 8)	/* SERR# Enable */
#define  PCICMD_ADSTEP		(1 << 7)	/* Address/Data Stepping (hardwired 0) */
#define  PCICMD_PERRE		(1 << 6)	/* Parity Error Enable (via SERR#) */
#define  PCICMD_MWIE		(1 << 4)	/* Memory Write and Invalidate (hardwired 0) */
#define  PCICMD_SCE		(1 << 3)	/* Special Cycle Enable (hardwired 0) */
#define  PCICMD_BME		(1 << 2)	/* Bus Master Enable (hardwired 1) */
#define  PCICMD_MAE		(1 << 1)	/* Memory Access Enable (hardwired 1) */
#define  PCICMD_IOAE		(1 << 0)	/* I/O Access Enable (hardwired 0) */
/* PCISTS 0x06: PCI Status (0210h/0200h), 16 bit, 3.3.4 */
#define  PCISTS_DPE		(1 << 15)	/* Detected Parity Error (R/WC) */
#define  PCISTS_SSE		(1 << 14)	/* Signaled System Error (R/WC) */
#define  PCISTS_RMAS		(1 << 13)	/* Received Master Abort (R/WC) */
#define  PCISTS_RTAS		(1 << 12)	/* Received Target Abort (R/WC) */
#define  PCISTS_STAS		(1 << 11)	/* Signaled Target Abort (hardwired 0) */
#define  PCISTS_DEVT_SHIFT	9		/* [10:9] DEVSEL# Timing */
#define  PCISTS_DEVT_MASK	(0x3 << 9)
#define  PCISTS_DEVT_MEDIUM	(1 << 9)	/* Medium (hardwired) */
#define  PCISTS_DPD		(1 << 8)	/* Data Parity Detected (hardwired 0) */
#define  PCISTS_FB2B		(1 << 7)	/* Fast Back-to-Back (hardwired 0) */
#define  PCISTS_CLIST		(1 << 4)	/* Capability List (1 when AGP_DIS = 0) */
/* RID 0x08: Revision Identification, 8 bit, 3.3.5 */
#define  RID_B1			0x02		/* B-1 stepping */
/* SUBC 0x0a: Sub-Class Code (00h, host bridge), 8 bit, 3.3.6 */
/* BCC 0x0b: Base Class Code (06h, bridge), 8 bit, 3.3.7 */
/* MLT 0x0d: Master Latency Timer (00h), 8 bit, 3.3.8 */
#define  MLT_COUNT_SHIFT	3		/* [7:3] Count Value (PCI clocks) */
#define  MLT_COUNT_MASK		(0x1f << 3)
/* HDR 0x0e: Header Type (00h), 8 bit, 3.3.9 */
#define APBASE		0x10	/* Aperture Base (00000008h), 32 bit, 3.3.10 */
#define  APBASE_BASE_HI_MASK	(0xfU << 28)	/* [31:28] Upper Base Address (R/W) */
#define  APBASE_BASE_LO_SHIFT	22		/* [27:22] Lower Base Address, R/W per APSIZE */
#define  APBASE_BASE_LO_MASK	(0x3f << 22)
#define  APBASE_PREF		(1 << 3)	/* Prefetchable (hardwired 1) */
#define  APBASE_TYPE_SHIFT	1		/* [2:1] Type (hardwired 00b, 32 bit) */
#define  APBASE_TYPE_MASK	(0x3 << 1)
#define  APBASE_MSI		(1 << 0)	/* Memory Space Indicator (hardwired 0) */
#define SVID		0x2c	/* Subsystem Vendor ID (0000h, R/WO), 16 bit, 3.3.11 */
#define SID		0x2e	/* Subsystem ID (0000h, R/WO), 16 bit, 3.3.12 */
#define CAPPTR		0x34	/* Capabilities Pointer, 8 bit, 3.3.13 */
#define  CAPPTR_AGP		0xa0		/* AGP_DIS = 0 (00h when AGP_DIS = 1) */

/* 3.3.14, 32 bit */
#define NBXCFG  0x50 /* 440BX Configuration (0x0000:00S0_0000_000S_0S00b). */
#define  NBXCFG_ROW_NO_ECC_SHIFT	24	/* [31:24] SDRAM Row n Without ECC */
#define  NBXCFG_ROW_NO_ECC_MASK	(0xffU << 24)
#define  NBXCFG_HBFDRE		(1 << 18)	/* Host Bus Fast Data Ready Enable */
#define  NBXCFG_EDO_ECC_STATIC	(1 << 17)	/* ECC - EDO static Drive mode */
#define  NBXCFG_IDSEL_REDIRECT	(1 << 16)	/* Device 1 on IDSEL7 (AD18), not AD12 */
#define  NBXCFG_WSC_DIS		(1 << 15)	/* WSC# Handshake Disable (1 = UP) */
#define  NBXCFG_FREQ_SHIFT	12		/* [13:12] Host/DRAM Frequency (bit 13 strap) */
#define  NBXCFG_FREQ_MASK	(0x3 << 12)
#define  NBXCFG_FREQ_100	(0 << 12)	/* 100 MHz (illegal for EDO) */
#define  NBXCFG_FREQ_66		(2 << 12)	/* 66 MHz */
#define  NBXCFG_AGP_PCI_EN	(1 << 11)	/* AGP to PCI Access Enable */
#define  NBXCFG_PCI_AP_DIS	(1 << 10)	/* PCI Agent to Aperture Access Disable */
#define  NBXCFG_AP_EN		(1 << 9)	/* Aperture Access Global Enable */
#define  NBXCFG_DDIM_SHIFT	7		/* [8:7] DRAM Data Integrity Mode */
#define  NBXCFG_DDIM_MASK	(0x3 << 7)
#define  NBXCFG_DDIM_NONECC	(0 << 7)	/* Non-ECC */
#define  NBXCFG_DDIM_EC		(1 << 7)	/* EC-only, checking, no correction */
#define  NBXCFG_DDIM_ECC	(2 << 7)	/* ECC, checking and correction */
#define  NBXCFG_DDIM_ECC_SCRUB	(3 << 7)	/* ECC with hardware scrubbing */
#define  NBXCFG_EDME		(1 << 6)	/* ECC Diagnostic Mode Enable */
#define  NBXCFG_MDAP		(1 << 5)	/* MDA Present (on PCI, with BCTRL VGA_EN) */
#define  NBXCFG_UWPIO		(1 << 3)	/* USWC Write Post During I/O Bridge Access */
#define  NBXCFG_IOQD		(1 << 2)	/* In-Order Queue Depth (RO, A7# strap) */

/* 3.3.15, 8 bit */
#define DRAMC   0x57 /* DRAM Control (00S0_0000b). */
#define  DRAMC_MMCONFIG		(1 << 5)	/* Module Mode Configuration (strap) */
#define  DRAMC_DT_SHIFT		3		/* [4:3] DRAM Type */
#define  DRAMC_DT_MASK		(0x3 << 3)
#define  DRAMC_DT_EDO		(0 << 3)	/* EDO */
#define  DRAMC_DT_SDRAM		(1 << 3)	/* SDRAM */
#define  DRAMC_DT_RSDRAM	(2 << 3)	/* Registered SDRAM */
#define  DRAMC_DRR_SHIFT	0		/* [2:0] DRAM Refresh Rate */
#define  DRAMC_DRR_MASK		(0x7 << 0)
#define  DRAMC_DRR_DISABLED	(0 << 0)	/* Refresh disabled */
#define  DRAMC_DRR_15_6US	(1 << 0)	/* 15.6 us */
#define  DRAMC_DRR_31_2US	(2 << 0)	/* 31.2 us */
#define  DRAMC_DRR_62_4US	(3 << 0)	/* 62.4 us */
#define  DRAMC_DRR_124_8US	(4 << 0)	/* 124.8 us */
#define  DRAMC_DRR_249_6US	(5 << 0)	/* 249.6 us */

/* 3.3.16, 8 bit */
#define DRAMT   0x58 /* DRAM Timing (0x03). */
#define  DRAMT_RWS		(1 << 1)	/* EDO RASx# Wait State: 1 = 2 tASR */
#define  DRAMT_CWS		(1 << 0)	/* EDO CASx# Wait State: 1 = 2 tASC */

/*
 * 3.3.17, 8 bit each. PAM0[7:4]: F0000h-FFFFFh, PAM0[3:0] reserved;
 * PAM1[3:0] to PAM6[7:4]: 16 KB segments from C0000h up to EFFFFh.
 */
#define PAM     0x59 /* Programmable Attribute Map, 7 registers (0x00). */
#define PAM0    0x59
#define PAM1    0x5a
#define PAM2    0x5b
#define PAM3    0x5c
#define PAM4    0x5d
#define PAM5    0x5e
#define PAM6    0x5f
#define  PAM_LO_SHIFT		0		/* [3:0] lower segment attribute */
#define  PAM_HI_SHIFT		4		/* [7:4] upper segment attribute */
#define  PAM_RE			(1 << 0)	/* Read Enable (of a segment field) */
#define  PAM_WE			(1 << 1)	/* Write Enable (of a segment field) */
#define  PAM_DISABLED		0x0		/* All accesses to PCI */
#define  PAM_RO			0x1		/* Read Only: reads DRAM, writes PCI */
#define  PAM_WO			0x2		/* Write Only: writes DRAM, reads PCI */
#define  PAM_RW			0x3		/* Read/Write: DRAM */
#define  PAM_MASK		0x3		/* Attribute bits of a segment field */

/* 3.3.18, 8 bit each */
#define DRB     0x60 /* DRAM Row Boundary, 8 registers (0x01). */
#define DRB0    0x60
#define DRB1    0x61
#define DRB2    0x62
#define DRB3    0x63
#define DRB4    0x64
#define DRB5    0x65
#define DRB6    0x66
#define DRB7    0x67
#define  DRB_SHIFT		23		/* Boundary in 8 MB units, A[30:23] */

/* 3.3.19, 8 bit */
#define FDHC    0x68 /* Fixed SDRAM Hole Control (0x00). */
#define  FDHC_HEN_SHIFT		6		/* [7:6] Hole Enable */
#define  FDHC_HEN_MASK		(0x3 << 6)
#define  FDHC_HEN_NONE		(0 << 6)	/* No hole */
#define  FDHC_HEN_512K_640K	(1 << 6)	/* 512 KB-640 KB */
#define  FDHC_HEN_15M_16M	(2 << 6)	/* 15 MB-16 MB */

/* 3.3.20, 48 bit (69h-6Eh), bits relative to 69h */
#define MBSC    0x69 /* Memory Buffer Strength Control (0x0000-0000-0000). */
#define  MBSC_1X		0x0		/* 2-bit field: 1x */
#define  MBSC_2X		0x2		/* 2-bit field: 2x (01b invalid) */
#define  MBSC_3X		0x3		/* 2-bit field: 3x */
#define  MBSC_MAA_SHIFT		38		/* [39:38] MAA[13:0], WEA#, SRASA#, SCASA# */
#define  MBSC_MAA_MASK		(0x3ULL << 38)
#define  MBSC_MAB_SHIFT		36		/* [37:36] MAB[13:0]#, WEB#, SRASB#, SCASB# */
#define  MBSC_MAB_MASK		(0x3ULL << 36)
#define  MBSC_MD2_SHIFT		34		/* [35:34] MD[63:0] Control 2 (FET: DIMM2/3) */
#define  MBSC_MD2_MASK		(0x3ULL << 34)
#define  MBSC_MD1_SHIFT		32		/* [33:32] MD[63:0] Control 1 (FET: DIMM0/1) */
#define  MBSC_MD1_MASK		(0x3ULL << 32)
#define  MBSC_MECC2_SHIFT	30		/* [31:30] MECC[7:0] Control 2 */
#define  MBSC_MECC2_MASK	(0x3ULL << 30)
#define  MBSC_MECC1_SHIFT	28		/* [29:28] MECC[7:0] Control 1 */
#define  MBSC_MECC1_MASK	(0x3ULL << 28)
#define  MBSC_CSB7_CKE5_SHIFT	26		/* [27:26] CSB7#/CKE5 */
#define  MBSC_CSB7_CKE5_MASK	(0x3ULL << 26)
#define  MBSC_CSA7_CKE3_SHIFT	24		/* [25:24] CSA7#/CKE3 */
#define  MBSC_CSA7_CKE3_MASK	(0x3ULL << 24)
#define  MBSC_CSB6_CKE4_SHIFT	22		/* [23:22] CSB6#/CKE4 */
#define  MBSC_CSB6_CKE4_MASK	(0x3ULL << 22)
#define  MBSC_CSA6_CKE2_SHIFT	20		/* [21:20] CSA6#/CKE2 */
#define  MBSC_CSA6_CKE2_MASK	(0x3ULL << 20)
#define  MBSC_CS5_2X		(1ULL << 19)	/* CSA5#/RASA5#, CSB5#/RASB5#: 2x */
#define  MBSC_CS4_2X		(1ULL << 18)	/* CSA4#/RASA4#, CSB4#/RASB4#: 2x */
#define  MBSC_CS3_2X		(1ULL << 17)	/* CSA3#/RASA3#, CSB3#/RASB3#: 2x */
#define  MBSC_CS2_2X		(1ULL << 16)	/* CSA2#/RASA2#, CSB2#/RASB2#: 2x */
#define  MBSC_CS1_2X		(1ULL << 15)	/* CSA1#/RASA1#, CSB1#/RASB1#: 2x */
#define  MBSC_CS0_2X		(1ULL << 14)	/* CSA0#/RASA0#, CSB0#/RASB0#: 2x */
#define  MBSC_DQMA5_SHIFT	12		/* [13:12] DQMA5/CASA5# (3x: 66 MHz only) */
#define  MBSC_DQMA5_MASK	(0x3ULL << 12)
#define  MBSC_DQMA1_SHIFT	10		/* [11:10] DQMA1/CASA1# */
#define  MBSC_DQMA1_MASK	(0x3ULL << 10)
#define  MBSC_DQMB5_SHIFT	8		/* [9:8] DQMB5/CASB5# (3x: 66 MHz only) */
#define  MBSC_DQMB5_MASK	(0x3ULL << 8)
#define  MBSC_DQMB1_SHIFT	6		/* [7:6] DQMB1/CASB1# (3x: 66 MHz only) */
#define  MBSC_DQMB1_MASK	(0x3ULL << 6)
#define  MBSC_DQMA_SHIFT	4		/* [5:4] DQMA[7:6,4:2,0]/CASA[7:6,4:2,0]# */
#define  MBSC_DQMA_MASK		(0x3ULL << 4)
#define  MBSC_CKE1_GCKE_SHIFT	2		/* [3:2] CKE1/GCKE */
#define  MBSC_CKE1_GCKE_MASK	(0x3ULL << 2)
#define  MBSC_CKE0_FENA_SHIFT	0		/* [1:0] CKE0/FENA */
#define  MBSC_CKE0_FENA_MASK	(0x3ULL << 0)

/* 3.3.21, 8 bit */
#define SMRAM   0x72 /* System Management RAM Control (0x02). */
#define  SMRAM_D_OPEN		(1 << 6)	/* SMM Space Open */
#define  SMRAM_D_CLS		(1 << 5)	/* SMM Space Closed (data references) */
#define  SMRAM_D_LCK		(1 << 4)	/* SMM Space Locked */
#define  SMRAM_G_SMRAME		(1 << 3)	/* Global SMRAM Enable */
#define  SMRAM_C_BASE_SEG_SHIFT	0		/* [2:0] Compatible SMM Base Segment (RO) */
#define  SMRAM_C_BASE_SEG_MASK	(0x7 << 0)
#define  SMRAM_C_BASE_SEG_A0000	(2 << 0)	/* A0000h-BFFFFh (hardwired) */

/* 3.3.22, 8 bit */
#define ESMRAMC 0x73 /* Extended System Management RAM Control (0x38). */
#define  ESMRAMC_H_SMRAME	(1 << 7)	/* High SMRAM Enable (100A0000h-100FFFFFh) */
#define  ESMRAMC_E_SMERR	(1 << 6)	/* Extended SMRAM access error (R/WC) */
#define  ESMRAMC_SM_CACHE	(1 << 5)	/* SMRAM Cache (forced 1) */
#define  ESMRAMC_SM_L1		(1 << 4)	/* SMRAM L1 Enable (forced 1) */
#define  ESMRAMC_SM_L2		(1 << 3)	/* SMRAM L2 Enable (forced 1) */
#define  ESMRAMC_TSEG_SZ_SHIFT	1		/* [2:1] TSEG Size (T_SZ) */
#define  ESMRAMC_TSEG_SZ_MASK	(0x3 << 1)
#define  ESMRAMC_TSEG_SZ_128K	(0 << 1)	/* TOM-128 KB to TOM */
#define  ESMRAMC_TSEG_SZ_256K	(1 << 1)	/* TOM-256 KB to TOM */
#define  ESMRAMC_TSEG_SZ_512K	(2 << 1)	/* TOM-512 KB to TOM */
#define  ESMRAMC_TSEG_SZ_1M	(3 << 1)	/* TOM-1 MB to TOM */
#define  ESMRAMC_TSEG_EN	(1 << 0)	/* TSEG Enable (T_EN) */

/* 3.3.23, 16 bit */
#define RPS     0x74 /* SDRAM Row Page Size (0x0000). */
#define  RPS_ROW_BITS		2		/* Row n page size at [2n+1:2n] */
#define  RPS_PS_MASK		0x3		/* Page Size of one row */
#define  RPS_PS_2K		0x0		/* 2 KB */
#define  RPS_PS_4K		0x1		/* 4 KB */
#define  RPS_PS_8K		0x2		/* 8 KB */

/* 3.3.24, 16 bit */
#define SDRAMC  0x76 /* SDRAM Control Register (0x0000). */
#define  SDRAMC_IPDLT_SHIFT	8		/* [9:8] Idle/Pipeline DRAM Leadoff Timing */
#define  SDRAMC_IPDLT_MASK	(0x3 << 8)
#define  SDRAMC_IPDLT_1CLK	(1 << 8)	/* +1 clock leadoff (only legal non-zero) */
#define  SDRAMC_SMS_SHIFT	5		/* [7:5] SDRAM Mode Select */
#define  SDRAMC_SMS_MASK	(0x7 << 5)
#define  SDRAMC_SMS_NORMAL	(0 << 5)	/* Normal operation */
#define  SDRAMC_SMS_NOP		(1 << 5)	/* NOP command */
#define  SDRAMC_SMS_PRECHARGE	(2 << 5)	/* All banks precharge */
#define  SDRAMC_SMS_MRS		(3 << 5)	/* Mode register set */
#define  SDRAMC_SMS_CBR		(4 << 5)	/* CBR refresh */
#define  SDRAMC_SDRAMPWR	(1 << 4)	/* 4 DIMM CKE mode (GCKE only) */
#define  SDRAMC_LCT		(1 << 3)	/* Leadoff Command Timing: 1 = 3 CS# clocks */
#define  SDRAMC_CL		(1 << 2)	/* CAS# Latency: 1 = 2 DCLK, 0 = 3 */
#define  SDRAMC_SRCD		(1 << 1)	/* RAS# to CAS# Delay: 1 = 2 clocks, 0 = 3 */
#define  SDRAMC_SRP		(1 << 0)	/* RAS# Precharge: 1 = 2 clocks, 0 = 3 */

/* 3.3.25, 16 bit */
#define PGPOL   0x78 /* Paging Policy Register (0x00). */
#define  PGPOL_BPR_SHIFT	8		/* [15:8] Banks per Row n at 8+n: 1 = 4 banks */
#define  PGPOL_BPR_MASK		(0xff << 8)
#define  PGPOL_DIT_SHIFT	0		/* [3:0] DRAM Idle Timer */
#define  PGPOL_DIT_MASK		(0xf << 0)
#define  PGPOL_DIT_0		(0 << 0)	/* 0 clocks */
#define  PGPOL_DIT_2		(1 << 0)	/* 2 clocks */
#define  PGPOL_DIT_4		(2 << 0)	/* 4 clocks */
#define  PGPOL_DIT_8		(3 << 0)	/* 8 clocks */
#define  PGPOL_DIT_10		(4 << 0)	/* 10 clocks */
#define  PGPOL_DIT_12		(5 << 0)	/* 12 clocks */
#define  PGPOL_DIT_16		(6 << 0)	/* 16 clocks */
#define  PGPOL_DIT_32		(7 << 0)	/* 32 clocks */
#define  PGPOL_DIT_INFINITE	(8 << 0)	/* 1xxxb: pages never closed on idle */

/* 3.3.26, 8 bit */
#define PMCR    0x7a /* Power Management Control Register (0000_S0S0b). */
#define  PMCR_PDSE		(1 << 7)	/* Power Down SDRAM Enable */
#define  PMCR_SCRE		(1 << 6)	/* PM2_CTL (I/O 22h) Enable */
#define  PMCR_SRT		(1 << 5)	/* EDO Suspend Refresh Type: 1 = self refresh */
#define  PMCR_NREF_EN		(1 << 4)	/* Normal Refresh Enable */
#define  PMCR_QSTART		(1 << 3)	/* Quick Start Mode (RO, strap) */
#define  PMCR_GCLKEN		(1 << 2)	/* Gated Clock Enable */
#define  PMCR_AGP_DIS		(1 << 1)	/* AGP Disable (RO, strap) */
#define  PMCR_CRST_EN		(1 << 0)	/* CPU reset without PCIRST# enable */

/* 3.3.27, 16 bit */
#define SCRR    0x7b /* Suspend CBR Refresh Rate Register (0x0038). */
#define  SCRR_SRRAEN		(1 << 12)	/* Suspend Refresh Rate Auto Adjust */
#define  SCRR_SRR_SHIFT		0		/* [11:0] Suspend CBR Refresh Rate (OSCCLKs) */
#define  SCRR_SRR_MASK		(0xfff << 0)

/* 3.3.28, 32 bit */
#define EAP     0x80 /* Error Address Pointer Register (0x00000000). */
#define  EAP_EAP_MASK		0xfffff000	/* [31:12] Error Address, 4 KB (RO) */
#define  EAP_MBE		(1 << 1)	/* Multiple Bit Error (R/WC) */
#define  EAP_SBE		(1 << 0)	/* Single Bit Error (R/WC) */

/* 3.3.29, 8 bit */
#define ERRCMD  0x90 /* Error Command Register (0x80). */
#define  ERRCMD_AGP_NONAP	(1 << 7)	/* SERR# on AGP access outside aperture */
#define  ERRCMD_AGP_INVDRAM	(1 << 6)	/* SERR# on invalid AGP DRAM access */
#define  ERRCMD_AIGATT		(1 << 5)	/* SERR# on invalid aperture table entry */
#define  ERRCMD_TA		(1 << 4)	/* SERR# on receiving target abort */
#define  ERRCMD_THERMAL		(1 << 3)	/* SERR# on thermal throttling condition */
#define  ERRCMD_SERR_LEVEL	(1 << 2)	/* SERR# level mode (0 = 1 PCI clock pulse) */
#define  ERRCMD_MBE		(1 << 1)	/* SERR# on multiple-bit ECC/parity error */
#define  ERRCMD_SBE		(1 << 0)	/* SERR# on single-bit ECC error */

/* 3.3.30, 16 bit */
#define ERRSTS  0x91 /* Error Status (0x0000). */
#define  ERRSTS_RTT		(1 << 12)	/* Read Thermal Throttling condition (R/WC) */
#define  ERRSTS_WTT		(1 << 11)	/* Write Thermal Throttling condition (R/WC) */
#define  ERRSTS_AGP_NONAP	(1 << 10)	/* AGP access outside aperture (R/WC) */
#define  ERRSTS_AGP_INVDRAM	(1 << 9)	/* Invalid AGP non-snoop DRAM read (R/WC) */
#define  ERRSTS_AIGATT		(1 << 8)	/* Invalid aperture table entry (R/WC) */
#define  ERRSTS_MBFRE_SHIFT	5		/* [7:5] Multi-bit First Row Error (RO) */
#define  ERRSTS_MBFRE_MASK	(0x7 << 5)
#define  ERRSTS_MEF		(1 << 4)	/* Multiple-bit ECC Error Flag (R/WC) */
#define  ERRSTS_SBFRE_SHIFT	1		/* [3:1] Single-bit First Row Error (RO) */
#define  ERRSTS_SBFRE_MASK	(0x7 << 1)
#define  ERRSTS_SEF		(1 << 0)	/* Single-bit ECC Error Flag (R/WC) */

/* 3.3.31, 32 bit */
#define ACAPID  0xa0 /* AGP Capability Identifier (0x00100002 or 0x00000000) */
#define  ACAPID_MAJOR_SHIFT	20		/* [23:20] Major AGP Revision (1) */
#define  ACAPID_MAJOR_MASK	(0xf << 20)
#define  ACAPID_MINOR_SHIFT	16		/* [19:16] Minor AGP Revision (0) */
#define  ACAPID_MINOR_MASK	(0xf << 16)
#define  ACAPID_NEXT_PTR_SHIFT	8		/* [15:8] Next Capability Pointer (0) */
#define  ACAPID_NEXT_PTR_MASK	(0xff << 8)
#define  ACAPID_CAP_ID_SHIFT	0		/* [7:0] Capability ID */
#define  ACAPID_CAP_ID_MASK	(0xff << 0)
#define  ACAPID_CAP_ID_AGP	0x02		/* AGP (00h when AGP_DIS = 1) */

/* 3.3.32, 32 bit */
#define AGPSTAT 0xa4 /* AGP Status Register (0x1f000203, read only) */
#define  AGPSTAT_RQ_SHIFT	24		/* [31:24] Maximum Request Queue Depth (1Fh) */
#define  AGPSTAT_RQ_MASK	(0xffU << 24)
#define  AGPSTAT_SBA		(1 << 9)	/* Side Band Addressing Supported (1) */
#define  AGPSTAT_RATE_SHIFT	0		/* [1:0] Data Transfer Type Supported */
#define  AGPSTAT_RATE_MASK	(0x3 << 0)
#define  AGPSTAT_RATE_1X	(1 << 0)	/* 1x supported */
#define  AGPSTAT_RATE_2X	(1 << 1)	/* 2x supported */

/* 3.3.33, 32 bit */
#define AGPCMD  0xa8 /* AGP Command Register (0x00000000) */
#define  AGPCMD_SBA_EN		(1 << 9)	/* AGP Side Band Enable */
#define  AGPCMD_AGP_EN		(1 << 8)	/* AGP Enable */
#define  AGPCMD_RATE_SHIFT	0		/* [1:0] Data Transfer Rate, one bit only */
#define  AGPCMD_RATE_MASK	(0x3 << 0)
#define  AGPCMD_RATE_1X		(1 << 0)	/* 1x */
#define  AGPCMD_RATE_2X		(1 << 1)	/* 2x */

/* 3.3.34, 32 bit */
#define AGPCTRL 0xb0 /* AGP Control Register (0x00000000) */
#define  AGPCTRL_AGPDCD		(1 << 15)	/* Snoop writes/AGP reads order disable */
#define  AGPCTRL_AGPRSE		(1 << 13)	/* Aperture write / AGP read sync enable */
#define  AGPCTRL_GTLB_EN	(1 << 7)	/* GTLB Enable (0 = flush) */

/* 3.3.35, 8 bit */
#define APSIZE  0xb4 /* Aperture Size Control Register (0x00) */
#define  APSIZE_APSIZE_SHIFT	0		/* [5:0] Aperture Size, APBASE[27:22] R/W */
#define  APSIZE_APSIZE_MASK	(0x3f << 0)
#define  APSIZE_4MB		0x3f		/* 4 MB */
#define  APSIZE_8MB		0x3e		/* 8 MB */
#define  APSIZE_16MB		0x3c		/* 16 MB */
#define  APSIZE_32MB		0x38		/* 32 MB */
#define  APSIZE_64MB		0x30		/* 64 MB */
#define  APSIZE_128MB		0x20		/* 128 MB */
#define  APSIZE_256MB		0x00		/* 256 MB */

/* 3.3.36, 32 bit */
#define ATTBASE 0xb8 /* Aperture Translation Table (0x00000000) */
#define  ATTBASE_MASK		0xfffff000	/* [31:12] Translation Table Base Address */

/* 3.3.37, 24 bit (CAh-CCh), bits relative to CAh; 1 = 100 MHz buffer */
#define MBFS    0xca /* Memory Buffer Frequency Select (0x000000). */
#define  MBFS_MAA		(1 << 22)	/* MAA[13:0], WEA#, SRASA#, SCASA# */
#define  MBFS_MAB		(1 << 21)	/* MAB[13:0]#, WEB#, SRASB#, SCASB# */
#define  MBFS_MD2		(1 << 20)	/* MD[63:0] Control 2 */
#define  MBFS_MD1		(1 << 19)	/* MD[63:0] Control 1 */
#define  MBFS_MECC2		(1 << 18)	/* MECC[7:0] Control 2 */
#define  MBFS_MECC1		(1 << 17)	/* MECC[7:0] Control 1 */
#define  MBFS_CSB7_CKE5		(1 << 16)	/* CSB7#/CKE5 */
#define  MBFS_CSA7_CKE3		(1 << 15)	/* CSA7#/CKE3 */
#define  MBFS_CSB6_CKE4		(1 << 14)	/* CSB6#/CKE4 */
#define  MBFS_CSA6_CKE2		(1 << 13)	/* CSA6#/CKE2 */
#define  MBFS_CS5		(1 << 12)	/* CSA5#/RASA5#, CSB5#/RASB5# */
#define  MBFS_CS4		(1 << 11)	/* CSA4#/RASA4#, CSB4#/RASB4# */
#define  MBFS_CS3		(1 << 10)	/* CSA3#/RASA3#, CSB3#/RASB3# */
#define  MBFS_CS2		(1 << 9)	/* CSA2#/RASA2#, CSB2#/RASB2# */
#define  MBFS_CS1		(1 << 8)	/* CSA1#/RASA1#, CSB1#/RASB1# */
#define  MBFS_CS0		(1 << 7)	/* CSA0#/RASA0#, CSB0#/RASB0# */
#define  MBFS_DQMA5		(1 << 6)	/* DQMA5/CASA5# */
#define  MBFS_DQMA1		(1 << 5)	/* DQMA1/CASA1# */
#define  MBFS_DQMB5		(1 << 4)	/* DQMB5/CASB5# */
#define  MBFS_DQMB1		(1 << 3)	/* DQMB1/CASB1# */
#define  MBFS_DQMA		(1 << 2)	/* DQMA[7:6,4:2,0]/CASA[7:6,4:2,0]# */
#define  MBFS_CKE1_GCKE		(1 << 1)	/* CKE1/GCKE */
#define  MBFS_CKE0_FENA		(1 << 0)	/* CKE0/FENA */

/* 3.3.38, 64 bit */
#define BSPAD   0xd0 /* BIOS Scratch Pad (0x000..000). */
#define BSPAD0  0xd0 /* These are free for our use. */
#define BSPAD1  0xd1
#define BSPAD2  0xd2
#define BSPAD3  0xd3
#define BSPAD4  0xd4
#define BSPAD5  0xd5
#define BSPAD6  0xd6
#define BSPAD7  0xd7

/* 3.3.39, 64 bit, R/W/L (locked by DWTC_TLOCK) */
#define DWTC    0xe0 /* DRAM Write Thermal Throttling Control (0x000..000). */
#define  DWTC_TLOCK		(1ULL << 63)	/* Throttle Lock: E0h-EFh read only */
#define  DWTC_GDWSW_SHIFT	38		/* [45:38] Write Sampling Window (x 4 ms) */
#define  DWTC_GDWSW_MASK	(0xffULL << 38)
#define  DWTC_GQT_SHIFT		26		/* [37:26] QWord Threshold (x 2^15) */
#define  DWTC_GQT_MASK		(0xfffULL << 26)
#define  DWTC_TT_SHIFT		20		/* [25:20] Throttle Time (x GDWSW) */
#define  DWTC_TT_MASK		(0x3fULL << 20)
#define  DWTC_TMW_SHIFT		13		/* [19:13] Monitoring Window (x 16 CLKs) */
#define  DWTC_TMW_MASK		(0x7fULL << 13)
#define  DWTC_TQM_SHIFT		3		/* [12:3] Throttle QWord Maximum */
#define  DWTC_TQM_MASK		(0x3ffULL << 3)
#define  DWTC_MODE_SHIFT	0		/* [2:0] DRAM Write Throttle Mode */
#define  DWTC_MODE_MASK		(0x7ULL << 0)
#define  DWTC_MODE_NORMAL	(4ULL << 0)	/* Normal operation (others Intel Reserved) */

/* 3.3.40, 64 bit, R/W/L (locked by DWTC_TLOCK) */
#define DRTC    0xe8 /* DRAM Read Thermal Throttling Control (0x000..000). */
#define  DRTC_GDRSW_SHIFT	38		/* [45:38] Read Sampling Window (x 4 ms) */
#define  DRTC_GDRSW_MASK	(0xffULL << 38)
#define  DRTC_GRQT_SHIFT	26		/* [37:26] Read QWord Threshold (x 2^15) */
#define  DRTC_GRQT_MASK		(0xfffULL << 26)
#define  DRTC_RTT_SHIFT		20		/* [25:20] Read Throttle Time (x GDRSW) */
#define  DRTC_RTT_MASK		(0x3fULL << 20)
#define  DRTC_RTMW_SHIFT	13		/* [19:13] Read Monitoring Window (x 16 CLKs) */
#define  DRTC_RTMW_MASK		(0x7fULL << 13)
#define  DRTC_RTQM_SHIFT	3		/* [12:3] Read Throttle QWord Maximum */
#define  DRTC_RTQM_MASK		(0x3ffULL << 3)
#define  DRTC_MODE_SHIFT	0		/* [2:0] DRAM Read Throttle Mode */
#define  DRTC_MODE_MASK		(0x7ULL << 0)
#define  DRTC_MODE_NORMAL	(4ULL << 0)	/* Normal operation (others Intel Reserved) */

/* 3.3.41, 16 bit */
#define BUFFC   0xf0 /* Buffer Control Register (0x0000). */
#define  BUFFC_JAM_STRONG_PU	(1 << 9)	/* AGP Jam Latch strong pull-up */
#define  BUFFC_JAM_WEAK_PU	(1 << 8)	/* AGP Jam Latch weak pull-up */
#define  BUFFC_JAM_STRONG_PD	(1 << 7)	/* AGP Jam Latch strong pull-down */
#define  BUFFC_JAM_WEAK_PD	(1 << 6)	/* AGP Jam Latch weak pull-down */

/*
 * Device 1 (PCI-to-PCI bridge to AGP), datasheet 3.4. Present only when
 * PMCR AGP_DIS = 0. Reserved: 09h, 0Ch, 0Fh-17h, 28h-3Dh, 3Fh-FFh.
 */

#define VID1		0x00	/* Vendor Identification (8086h), 16 bit, 3.4.1 */
#define DID1		0x02	/* Device Identification, 16 bit, 3.4.2 */
#define  DID1_82443BX		0x7191		/* 82443BX device 1 */
#define PCICMD1		0x04	/* PCI-to-PCI Command (0000h), 16 bit, 3.4.3 */
#define  PCICMD1_FB2B		(1 << 9)	/* Fast Back-to-Back (hardwired 0) */
#define  PCICMD1_SERRE1		(1 << 8)	/* SERR# Enable for AGP errors */
#define  PCICMD1_ADSTEP		(1 << 7)	/* Address/Data Stepping (hardwired 0) */
#define  PCICMD1_PERRE1		(1 << 6)	/* Parity Error Enable (hardwired 0) */
#define  PCICMD1_MWIE		(1 << 4)	/* Mem Write and Invalidate (R/W, no effect) */
#define  PCICMD1_SCE		(1 << 3)	/* Special Cycle Enable (R/W, no effect) */
#define  PCICMD1_BME1		(1 << 2)	/* Bus Master Enable (R/W, no effect) */
#define  PCICMD1_MAE1		(1 << 1)	/* Memory Access Enable (R/W, no effect) */
#define  PCICMD1_IOAE1		(1 << 0)	/* I/O Access Enable (R/W, no effect) */
#define PCISTS1		0x06	/* PCI-to-PCI Status (0220h), 16 bit, 3.4.4 */
#define  PCISTS1_DPE1		(1 << 15)	/* Detected Parity Error (hardwired 0) */
#define  PCISTS1_RMAS1		(1 << 13)	/* Received Master Abort (hardwired 0) */
#define  PCISTS1_RTAS1		(1 << 12)	/* Received Target Abort (hardwired 0) */
#define  PCISTS1_STAS1		(1 << 11)	/* Signaled Target Abort (hardwired 0) */
#define  PCISTS1_DEVT1_SHIFT	9		/* [10:9] DEVSEL# Timing (hardwired 01b) */
#define  PCISTS1_DEVT1_MASK	(0x3 << 9)
#define  PCISTS1_DPD1		(1 << 8)	/* Data Parity Detected (hardwired 0) */
#define  PCISTS1_FB2B1		(1 << 7)	/* Fast Back-to-Back (hardwired 0) */
#define  PCISTS1_66MHZ		(1 << 5)	/* 66/60 MHz Capability (hardwired 1) */
#define RID1		0x08	/* Revision Identification, 8 bit, 3.4.5 */
#define  RID1_B1		0x02		/* B-1 stepping */
#define SUBC1		0x0a	/* Sub-Class Code (04h, PCI-to-PCI), 8 bit, 3.4.6 */
#define BCC1		0x0b	/* Base Class Code (06h, bridge), 8 bit, 3.4.7 */
#define MLT1		0x0d	/* Master Latency Timer (00h), 8 bit, 3.4.8 */
#define  MLT1_COUNT_SHIFT	3		/* [7:3] R/W, no function */
#define  MLT1_COUNT_MASK	(0x1f << 3)
#define HDR1		0x0e	/* Header Type (01h), 8 bit, 3.4.9 */
#define PBUSN		0x18	/* Primary Bus Number (00h, RO), 8 bit, 3.4.10 */
#define SBUSN		0x19	/* Secondary Bus Number (00h), 8 bit, 3.4.11 */
#define SUBUSN		0x1a	/* Subordinate Bus Number (00h), 8 bit, 3.4.12 */
#define SMLT		0x1b	/* Secondary Master Latency Timer (00h), 8 bit, 3.4.13 */
#define  SMLT_COUNT_SHIFT	3		/* [7:3] Secondary MLT Count (AGP clocks) */
#define  SMLT_COUNT_MASK	(0x1f << 3)
#define IOBASE		0x1c	/* I/O Base Address (F0h), 8 bit, 3.4.14 */
#define  IOBASE_MASK		0xf0		/* [7:4] I/O A[15:12] */
#define IOLIMIT		0x1d	/* I/O Limit Address (00h), 8 bit, 3.4.15 */
#define  IOLIMIT_MASK		0xf0		/* [7:4] I/O A[15:12] */
#define SSTS		0x1e	/* Secondary Status (02A0h), 16 bit, 3.4.16 */
#define  SSTS_DPE1		(1 << 15)	/* Detected Parity Error on AGP (R/WC) */
#define  SSTS_SSE1		(1 << 14)	/* Received System Error (R/WC) */
#define  SSTS_RMAS1		(1 << 13)	/* Received Master Abort on AGP (R/WC) */
#define  SSTS_RTAS1		(1 << 12)	/* Received Target Abort on AGP (R/WC) */
#define  SSTS_STAS1		(1 << 11)	/* Signaled Target Abort (hardwired 0) */
#define  SSTS_DEVT1_SHIFT	9		/* [10:9] DEVSEL# Timing (hardwired 01b) */
#define  SSTS_DEVT1_MASK	(0x3 << 9)
#define  SSTS_DPD1		(1 << 8)	/* Data Parity Detected (hardwired 0) */
#define  SSTS_FB2B1		(1 << 7)	/* Fast Back-to-Back (hardwired 1) */
#define  SSTS_66MHZ		(1 << 5)	/* 66/60 MHz Capability (hardwired 1) */
#define MBASE		0x20	/* Memory Base Address (FFF0h), 16 bit, 3.4.17 */
#define  MBASE_MASK		0xfff0		/* [15:4] MEM_BASE, A[31:20] */
#define MLIMIT		0x22	/* Memory Limit Address (0000h), 16 bit, 3.4.18 */
#define  MLIMIT_MASK		0xfff0		/* [15:4] MEM_LIMIT, A[31:20] */
#define PMBASE		0x24	/* Prefetchable Memory Base (FFF0h), 16 bit, 3.4.19 */
#define  PMBASE_MASK		0xfff0		/* [15:4] PMEM_BASE, A[31:20] */
#define PMLIMIT		0x26	/* Prefetchable Memory Limit (0000h), 16 bit, 3.4.20 */
#define  PMLIMIT_MASK		0xfff0		/* [15:4] PMEM_LIMIT, A[31:20] */
#define BCTRL		0x3e	/* Bridge Control (80h), 8 bit, 3.4.21 */
#define  BCTRL_FB2BE		(1 << 7)	/* Fast Back to Back Enable (hardwired 1) */
#define  BCTRL_SBR		(1 << 6)	/* Secondary Bus Reset (hardwired 0) */
#define  BCTRL_MAM		(1 << 5)	/* Master Abort Mode (hardwired 0) */
#define  BCTRL_VGA_EN		(1 << 3)	/* VGA Enable: VGA ranges to AGP */
#define  BCTRL_ISA_EN		(1 << 2)	/* ISA Enable: no ISA aliases to AGP */
#define  BCTRL_PERE		(1 << 0)	/* Parity Error Response Enable (via SERR#) */

/*
 * I/O registers, datasheet 3.1. CONFADD (0CF8h, 3.1.1) and CONFDATA
 * (0CFCh, 3.1.2) are PCI configuration mechanism #1.
 */
#define PM2_CTL		0x22	/* ACPI Power Control 2 (00h), 8 bit, 3.1.3 */
#define  PM2_CTL_ARB_DIS	(1 << 0)	/* PCI/AGP Arbiter Request Disable */

#define NB PCI_DEV(0, 0, 0)

#endif /* NORTHBRIDGE_INTEL_I440BX_I440BX_H */
