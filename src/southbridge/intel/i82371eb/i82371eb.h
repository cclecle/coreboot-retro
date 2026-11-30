/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef SOUTHBRIDGE_INTEL_I82371EB_I82371EB_H
#define SOUTHBRIDGE_INTEL_I82371EB_I82371EB_H

#if !defined(__ACPI__)

void enable_pm(void);
void i82371eb_early_init(void);

#endif

/* If 'cond' is true this macro sets the bit(s) specified by 'bits' in the
 * 'reg' variable, otherwise it clears those bits.
 *
 * Examples:
 * reg16 = ONOFF(conf->ide0_enable, reg16, (1 << 5));
 * reg16 = ONOFF(conf->ide0_enable, reg16, (FOO | BAR));
 */
/* TODO: Move into some global header file? */
#define ONOFF(cond,reg,bits) ((cond) ? ((reg) | (bits)) : ((reg) & ~(bits)))

/*
 * Intel 82371AB PIIX4 datasheet, order number 290562-001; section numbers
 * below refer to it. Our boards carry the 82371EB (PIIX4E): this datasheet
 * does not describe its differences.
 * Fixed ISA-compatible I/O (DMA, PIC, PIT, RTC, NMI/61h, 92h, F0h, APM
 * B2h/B3h, ELCR 4D0h/4D1h, reset CF9h) is in the generic pc80/x86 headers.
 */

/* ========== Function 0: PCI-to-ISA bridge, PCI configuration (4.1) ========== */

/*
 * PCI header, all functions: use the <device/pci_def.h> names.
 * 00h VID     16 bit  PCI_VENDOR_ID     8086h (4.1.1, 5.1.1, 6.1.1, 7.1.1)
 * 02h DID     16 bit  PCI_DEVICE_ID     7110h f0, 7111h f1, 7112h f2, 7113h f3
 * 04h PCICMD  16 bit  PCI_COMMAND       (4.1.3, 5.1.3, 6.1.3, 7.1.3)
 *     f0: SERR (bit 8), SPECIAL (3); MASTER, MEMORY, IO read 1
 *     f1, f2: MASTER (2), IO (0); f3: IO (0), the SMBus I/O space only
 * 06h PCISTS  16 bit  PCI_STATUS        (4.1.4, 5.1.4, 6.1.4, 7.1.4)
 *     SIG_SYSTEM_ERROR f0, REC_MASTER_ABORT and REC_TARGET_ABORT f0-f2,
 *     SIG_TARGET_ABORT (R/WC); DEVSEL_MEDIUM and FAST_BACK (RO)
 * 08h RID      8 bit  PCI_REVISION_ID   stepping (4.1.5)
 * 09h CLASSC  24 bit  PCI_CLASS_PROG    060100h f0 (068000h positive decode),
 *                                       010180h f1, 0C0300h f2, 068000h f3
 * 0Dh MLT      8 bit  PCI_LATENCY_TIMER f1, f2; bits 7:4 (5.1.7, 6.1.7)
 * 0Eh HEDT     8 bit  PCI_HEADER_TYPE   80h f0, 00h f1-f3 (4.1.7)
 * 3Ch INTLN    8 bit  PCI_INTERRUPT_LINE f2, f3 (6.1.9, 7.1.8)
 * 3Dh INTPN    8 bit  PCI_INTERRUPT_PIN f2 04h (PIRQD#), f3 01h (PIRQA#)
 */

#define IORT		0x4c	/* ISA I/O recovery timer, 8 bit (4.1.8) */
#define   IORT_DMAAC		(1 << 7)	/* No 90h-9Fh alias of 80h-8Fh */
#define   IORT_8BIT_EN		(1 << 6)	/* 8-bit I/O recovery enable */
#define   IORT_8BIT_SHIFT	3		/* SYSCLKs added, 1-7, 0 = 8 */
#define   IORT_8BIT_MASK	(7 << 3)
#define   IORT_16BIT_EN		(1 << 2)	/* 16-bit I/O recovery enable */
#define   IORT_16BIT_SHIFT	0		/* SYSCLKs added: 1-3 = 1, 2, 4; 0 = 3 */
#define   IORT_16BIT_MASK	(3 << 0)
/* XBCS: 16 bit (4.1.9) */
#define XBCS		0x4e	/* X-Bus chip select register */
#define   RTCCS_RTCALE_ENABLE	(1 << 0)	/* RTCCS#/RTCALE for 70h-77h */
#define   KBCCS_ENABLE		(1 << 1)	/* KBCCS# for 60h/64h */
#define   WRITE_PROTECT_ENABLE	(1 << 2)  /* Write Protect Enable */
#define   PORT61_ALIAS_ENABLE	(1 << 3)	/* Alias 63h, 65h, 67h to 61h */
#define   MOUSEFUNC_ENABLE	(1 << 4)  /* IRQ12/M mouse function */
#define   COPROC_ERROR_ENABLE	(1 << 5)  /* FERR# -> IRQ13 */
#define   LOWER_BIOS_ENABLE	(1 << 6)  /* Lower BIOS Enable */
#define   EXT_BIOS_ENABLE	(1 << 7)  /* Extended BIOS Enable */
#define   APIC_CS_ENABLE	(1 << 8)	/* APICCS#; 0 = GPIO pins */
#define   EXT_BIOS_ENABLE_1MB	(1 << 9)  /* 1-Meg Extended BIOS Enable */
#define   MCCS_ENABLE		(1 << 10)	/* MCCS# for 62h/66h */
/* PIRQRC_A-D: 8 bit each (4.1.10) */
#define PIRQRC_A	0x60	/* PIRQ[A-D] route control */
#define PIRQRC_B	0x61
#define PIRQRC_C	0x62
#define PIRQRC_D	0x63
#define   PIRQRC_ROUTING_DISABLE	(1 << 7)	/* 0 = routed to the IRQ below */
#define   PIRQRC_IRQ_MASK	0x0f		/* IRQ 3-7, 9-12, 14, 15 */
/* SERIRQC: 8 bit (4.1.11) */
#define SERIRQC		0x64	/* Serial IRQ control */
#define   SERIRQ_ENABLE		(1 << 7)
#define   SERIRQ_CONTINUOUS	(1 << 6)
#define   SERIRQ_FRAME_SIZE_MASK	(0xf << 2)	/* Frame size */
#define   SERIRQ_FRAME_SIZE_21	(4 << 2)	/* 17 + 4, the only one supported */
#define   SERIRQ_START_PULSE_MASK	(3 << 0)	/* Start frame pulse width */
#define   SERIRQ_START_PULSE_4CLK	(0 << 0)	/* PCI clocks */
#define   SERIRQ_START_PULSE_6CLK	(1 << 0)
#define   SERIRQ_START_PULSE_8CLK	(2 << 0)
/* TOM: 8 bit (4.1.12) */
#define TOM		0x69	/* Top of memory (ISA/DMA forwarding) */
#define   TOM_SHIFT		4		/* Top of memory, in MB - 1 */
#define   TOM_MASK		(0xf << 4)
#define   TOM_LOWER_BIOS_FWD	(1 << 3)	/* ISA/DMA E0000h-EFFFFh to PCI */
#define   TOM_AB_SEG_FWD	(1 << 2)	/* ISA/DMA A0000h-BFFFFh to PCI */
#define   TOM_512_640K_FWD	(1 << 1)	/* ISA/DMA 80000h-9FFFFh to PCI */
#define MSTAT		0x6a	/* Miscellaneous status, 16 bit (4.1.13) */
#define   MSTAT_SERR_DT		(1 << 15)	/* SERR# by delayed transaction, R/WC */
#define   MSTAT_HOST_RETRY	(1 << 7)	/* Retry host cycles, no delayed transaction */
#define MBDMA0		0x76	/* Motherboard device DMA 0, 8 bit (4.1.14) */
#define MBDMA1		0x77	/* Motherboard device DMA 1, 8 bit */
#define   MBDMA_FAST		(1 << 7)	/* Type F DMA and buffer enable */
#define   MBDMA_CHNL_MASK	(7 << 0)	/* DMA channel, 4 = none */
#define APICBASE	0x80	/* APIC base address relocation, 8 bit (4.1.15) */
#define   APICBASE_A12_MASK	(1 << 6)	/* APICCS# for two ranges, AD12 ignored */
#define   APICBASE_X_SHIFT	2		/* AD[15:12]: FEC0_x000h */
#define   APICBASE_X_MASK	(0xf << 2)
#define   APICBASE_Y_SHIFT	0		/* AD[11:10]: FEC0_0y00h, y = 0, 4, 8, Ch */
#define   APICBASE_Y_MASK	(3 << 0)
/* DLC: 8 bit (4.1.16) */
#define DLC		0x82	/* Deterministic latency control */
#define   DLC_DELAYED_TRANSACTION	(1 << 0)
#define   DLC_PASSIVE_RELEASE		(1 << 1)
#define   DLC_USB_PASSIVE_RELEASE	(1 << 2)
#define   DLC_SERR_DT_EN	(1 << 3)	/* SERR# on delayed-transaction time-out */
#define PDMACFG		0x90	/* PCI DMA configuration, 16 bit (4.1.17) */
#define   PDMACFG_CH0_SHIFT	0		/* Per channel, 2 bits */
#define   PDMACFG_CH1_SHIFT	2
#define   PDMACFG_CH2_SHIFT	4
#define   PDMACFG_CH3_SHIFT	6
#define   PDMACFG_CH5_SHIFT	10
#define   PDMACFG_CH6_SHIFT	12
#define   PDMACFG_CH7_SHIFT	14
#define   PDMACFG_MASK		3
#define   PDMACFG_ISA		0		/* Normal ISA DMA */
#define   PDMACFG_PCPCI		1		/* PC/PCI DMA */
#define   PDMACFG_DDMA		2		/* Distributed DMA */
#define DDMABP0		0x92	/* DDMA slave base pointer, ch 0-3, 16 bit (4.1.18) */
#define DDMABP1		0x94	/* DDMA slave base pointer, ch 5-7, 16 bit */
#define   DDMABP_MASK		0xffc0		/* I/O base AD[15:6], 16 bytes per channel */
/* GENCFG: 32 bit (4.1.19) */
#define GENCFG		0xb0	/* General configuration register */
#define   ISA			(1 << 0)  /* Select ISA */
#define   POSITIVE_DECODE	(1 << 1)	/* Positive decode, 0 = subtractive */
#define   CONFIG1_STS		(1 << 2)	/* CONFIG1 pin, RO: 1 = Pentium II */
#define   CONFIG2_STS		(1 << 3)	/* CONFIG2 pin, RO */
#define   IDE_PRI_DRIVE_SPLIT	(1 << 4)	/* IDE pins as primary drive 0/1 channels */
#define   ALT_ACCESS_MODE	(1 << 5)	/* Shadow register reads */
#define   PNP_DECODE		(1 << 6)  /* PnP address positive decode */
#define   REQAGNTA		(1 << 8)  /* REQA/GNTA or GPI2/GPO9 */
#define   REQBGNTB		(1 << 9)	/* REQB/GNTB or GPI3/GPO10 */
#define   REQCGNTC		(1 << 10)	/* REQC/GNTC or GPI4/GPO11 */
#define   PRI_IDE_TRISTATE	(1 << 11)	/* Primary IDE pins tri-stated */
#define   SEC_IDE_TRISTATE	(1 << 12)	/* Secondary IDE pins tri-stated */
#define   IRQ8_EN		(1 << 14)	/* IRQ8# or GPI6 */
#define   GPI11			(1 << 15)	/* GPI11 or SMBALERT# */
#define   GPI7SERIRQ		(1 << 16) /* SERIRQ or GPI7 */
#define   GPO1516		(1 << 17)	/* GPO15/16 or SUSB#/SUSC# */
#define   GPO17			(1 << 18) /* GPO17 or CPU_STP# */
#define   GPO18			(1 << 19) /* GPO18 or PCI_STP# */
#define   GPO19			(1 << 20) /* GPO19 or ZZ */
#define   GPO20			(1 << 21) /* GPO20 or SUS_STAT1# */
#define   GPO21			(1 << 22) /* GPO21 or SUS_STAT2# */
#define   GPI8			(1 << 23)	/* GPI8 or THRM# */
#define   GPI9			(1 << 24)	/* GPI9 or BATLOW# */
#define   GPI10			(1 << 25)	/* GPI10 or LID */
#define   GPI12			(1 << 27)	/* GPI12 or RI# */
#define   GPO2223		(1 << 28) /* GPO22/23 or XDIR#/XOE# */
#define   GPO24			(1 << 29) /* GPO24 or RTCCS# */
#define   GPO25			(1 << 30) /* GPO25 or RTCALE */
#define   GPO26			(1 << 31) /* GPO26 or KBCCS# */
/* RTCCFG: 8 bit (4.1.20) */
#define RTCCFG		0xcb	/* Real time clock configuration register */
#define   RTC_POS_DECODE	(1 << 5)
#define   RTC_LOCK_UPPER_RAM	(1 << 4)	/* Lock extended bank 38h-3Fh, write-once */
#define   RTC_LOCK_LOWER_RAM	(1 << 3)	/* Lock standard bank 38h-3Fh, write-once */
#define   UPPER_RAM_EN		(1 << 2)
#define   RTC_ENABLE		(1 << 0)

/* ========== Function 1: IDE, PCI configuration (5.1) ========== */
/* 00h-0Eh: PCI header, see function 0 (5.1.1-5.1.8) */
#define BMIBA		0x20	/* Bus master interface base address, 32 bit (5.1.9) */
#define   BMIBA_MASK		0xfff0		/* I/O base AD[15:4], 16 bytes */
#define   BMIBA_RTE		(1 << 0)	/* I/O space, RO 1 */
/* IDETIM_PRI, IDETIM_SEC: 16 bit each (5.1.10) */
#define IDETIM_PRI	0x40	/* IDE timing register, primary channel */
#define IDETIM_SEC	0x42	/* IDE timing register, secondary channel */
#define IDE_DECODE_ENABLE	(1 << 15) /* IDE Decode Enable */
#define   IDETIM_SITRE		(1 << 14)	/* Use SIDETIM for drive 1 */
#define   IDETIM_ISP_SHIFT	12		/* IORDY sample point: 0-3 = 5-2 clocks */
#define   IDETIM_ISP_MASK	(3 << 12)
#define   IDETIM_RTC_SHIFT	8		/* Recovery time: 0-3 = 4-1 clocks */
#define   IDETIM_RTC_MASK	(3 << 8)
#define DTE1			(1 << 7)  /* DMA Timing Enable Only, drive 1 */
#define   IDETIM_PPE1		(1 << 6)	/* Prefetch and posting, drive 1 */
#define   IDETIM_IE1		(1 << 5)	/* IORDY sample point enable, drive 1 */
#define   IDETIM_TIME1		(1 << 4)	/* Fast timing, drive 1 */
#define DTE0			(1 << 3)  /* DMA Timing Enable Only, drive 0 */
#define   IDETIM_PPE0		(1 << 2)	/* Prefetch and posting, drive 0 */
#define   IDETIM_IE0		(1 << 1)	/* IORDY sample point enable, drive 0 */
#define   IDETIM_TIME0		(1 << 0)	/* Fast timing, drive 0 */
#define SIDETIM		0x44	/* Slave IDE timing, 8 bit (5.1.11) */
#define   SIDETIM_SISP1_SHIFT	6		/* Secondary drive 1 IORDY sample point */
#define   SIDETIM_SISP1_MASK	(3 << 6)
#define   SIDETIM_SRTC1_SHIFT	4		/* Secondary drive 1 recovery time */
#define   SIDETIM_SRTC1_MASK	(3 << 4)
#define   SIDETIM_PISP1_SHIFT	2		/* Primary drive 1 IORDY sample point */
#define   SIDETIM_PISP1_MASK	(3 << 2)
#define   SIDETIM_PRTC1_SHIFT	0		/* Primary drive 1 recovery time */
#define   SIDETIM_PRTC1_MASK	(3 << 0)
/* UDMACTL: 8 bit (5.1.12) */
#define UDMACTL		0x48	/* Ultra DMA/33 control register */
#define PSDE0			(1 << 0)  /* Primary Drive 0 UDMA/33 */
#define PSDE1			(1 << 1)  /* Primary Drive 1 UDMA/33 */
#define SSDE0			(1 << 2)  /* Secondary Drive 0 UDMA/33 */
#define SSDE1			(1 << 3)  /* Secondary Drive 1 UDMA/33 */
/* UDMATIM: 16 bit (5.1.13) */
#define UDMATIM		0x4a	/* Ultra DMA/33 timing register */
#define   UDMATIM_PCT0_SHIFT	0		/* Primary drive 0 cycle time */
#define   UDMATIM_PCT1_SHIFT	4		/* Primary drive 1 cycle time */
#define   UDMATIM_SCT0_SHIFT	8		/* Secondary drive 0 cycle time */
#define   UDMATIM_SCT1_SHIFT	12		/* Secondary drive 1 cycle time */
#define   UDMATIM_CT_MASK	3
#define   UDMATIM_CT4_RP6	0		/* Mode 0, in PCI clocks */
#define   UDMATIM_CT3_RP5	1		/* Mode 1 */
#define   UDMATIM_CT2_RP4	2		/* Mode 2 */

/* Function 1: bus master IDE I/O, offset from BMIBA (5.2) */
#define BMICP		0x00	/* Command, primary, 8 bit (5.2.1) */
#define BMISP		0x02	/* Status, primary, 8 bit (5.2.2) */
#define BMIDTPP		0x04	/* Descriptor table pointer, primary, 32 bit (5.2.3) */
#define BMICS		0x08	/* Command, secondary */
#define BMISS		0x0a	/* Status, secondary */
#define BMIDTPS		0x0c	/* Descriptor table pointer, secondary */
#define   BMIC_RWCON		(1 << 3)	/* BMICx: 1 = write to memory */
#define   BMIC_SSBM		(1 << 0)	/* BMICx: start bus master */
#define   BMIS_DMA1CAP		(1 << 6)	/* BMISx: drive 1 DMA capable */
#define   BMIS_DMA0CAP		(1 << 5)	/* BMISx: drive 0 DMA capable */
#define   BMIS_IDEINTS		(1 << 2)	/* BMISx: IDE interrupt, R/WC */
#define   BMIS_ERROR		(1 << 1)	/* BMISx: IDE DMA error, R/WC */
#define   BMIS_BMIDEA		(1 << 0)	/* BMISx: bus master active, RO */
#define   BMIDTP_MASK		0xfffffffc	/* BMIDTPx: table address A[31:2] */

/* ========== Function 2: USB (UHCI), PCI configuration (6.1) ========== */
/* 00h-0Eh, 3Ch-3Dh: PCI header, see function 0 (6.1.1-6.1.10) */
#define USBBA		0x20	/* USB I/O base address, 32 bit (6.1.13) */
#define   USBBA_MASK		0xffe0		/* I/O base AD[15:5], 32 bytes */
#define   USBBA_RTE		(1 << 0)	/* I/O space, RO 1 */
#define SBRNUM		0x60	/* Serial bus release number, 8 bit, RO 10h (6.1.11) */
#define LEGSUP		0xc0	/* Legacy support, 16 bit (6.1.12) */
#define   LEGSUP_A20PTS		(1 << 15)	/* End of A20GATE pass-through, R/WC */
#define   LEGSUP_USBPIRQDEN	(1 << 13)	/* USB interrupt to PIRQD# */
#define   LEGSUP_USBIRQS	(1 << 12)	/* USB IRQ active, RO */
#define   LEGSUP_TBY64W		(1 << 11)	/* Trap by 64h write, R/WC */
#define   LEGSUP_TBY64R		(1 << 10)	/* Trap by 64h read, R/WC */
#define   LEGSUP_TBY60W		(1 << 9)	/* Trap by 60h write, R/WC */
#define   LEGSUP_TBY60R		(1 << 8)	/* Trap by 60h read, R/WC */
#define   LEGSUP_SMIEPTE	(1 << 7)	/* SMI at end of pass-through */
#define   LEGSUP_PSS		(1 << 6)	/* Pass-through in progress, RO */
#define   LEGSUP_A20PTEN	(1 << 5)	/* A20GATE pass-through enable */
#define   LEGSUP_USBSMIEN	(1 << 4)	/* SMI on USB IRQ */
#define   LEGSUP_64WEN		(1 << 3)	/* Trap/SMI on 64h write */
#define   LEGSUP_64REN		(1 << 2)	/* Trap/SMI on 64h read */
#define   LEGSUP_60WEN		(1 << 1)	/* Trap/SMI on 60h write */
#define   LEGSUP_60REN		(1 << 0)	/* Trap/SMI on 60h read */
#define MISCSUP		0xff	/* Miscellaneous support, 8 bit, byte access (6.1.14) */
#define   MISCSUP_RTCIREN	(1 << 4)	/* Port 70h reads return the RTC index */

/* Function 2: USB I/O, offset from USBBA (6.2) */
#define USBCMD		0x00	/* USB command, 16 bit, word writes (6.2.1) */
#define   USBCMD_MAXP		(1 << 7)	/* Max packet 64 bytes, 0 = 32 */
#define   USBCMD_CF		(1 << 6)	/* Configure flag, software only */
#define   USBCMD_SWDBG		(1 << 5)	/* Software debug */
#define   USBCMD_FGR		(1 << 4)	/* Force global resume */
#define   USBCMD_EGSM		(1 << 3)	/* Enter global suspend mode */
#define   USBCMD_GRESET		(1 << 2)	/* Global reset */
#define   USBCMD_HCRESET	(1 << 1)	/* Host controller reset */
#define   USBCMD_RS		(1 << 0)	/* Run/stop */
#define USBSTS		0x02	/* USB status, 16 bit, R/WC (6.2.2) */
#define   USBSTS_HCHALTED	(1 << 5)	/* Host controller halted */
#define   USBSTS_HCPE		(1 << 4)	/* Host controller process error */
#define   USBSTS_HSE		(1 << 3)	/* Host system error */
#define   USBSTS_RD		(1 << 2)	/* Resume detect */
#define   USBSTS_ERRINT		(1 << 1)	/* USB error interrupt */
#define   USBSTS_USBINT		(1 << 0)	/* USB interrupt */
#define USBINTR		0x04	/* USB interrupt enable, 16 bit (6.2.3) */
#define   USBINTR_SPIE		(1 << 3)	/* Short packet */
#define   USBINTR_IOCE		(1 << 2)	/* Interrupt on complete */
#define   USBINTR_RIE		(1 << 1)	/* Resume */
#define   USBINTR_TOCRCIE	(1 << 0)	/* Time-out/CRC */
#define FRNUM		0x06	/* Frame number, 16 bit, word writes (6.2.4) */
#define   FRNUM_MASK		0x07ff		/* Bits 9:0: frame list index */
#define FLBASEADD	0x08	/* Frame list base address, 32 bit (6.2.5) */
#define   FLBASEADD_MASK	0xfffff000	/* 4 KB aligned */
#define SOFMOD		0x0c	/* Start of frame modify, 8 bit (6.2.6) */
#define   SOFMOD_MASK		0x7f		/* Frame = 11936 + n 12 MHz clocks, 64 = 1 ms */
#define PORTSC0		0x10	/* Port 0 status and control, 16 bit, word writes (6.2.7) */
#define PORTSC1		0x12	/* Port 1 status and control */
#define   PORTSC_SUSP		(1 << 12)	/* Suspend */
#define   PORTSC_OCC		(1 << 11)	/* Over-current indicator change, R/WC */
#define   PORTSC_OCI		(1 << 10)	/* Over-current (OC# low), RO */
#define   PORTSC_PR		(1 << 9)	/* Port reset */
#define   PORTSC_LSDA		(1 << 8)	/* Low-speed device attached, RO */
#define   PORTSC_RSVD1		(1 << 7)	/* Reserved, reads 1 */
#define   PORTSC_RD		(1 << 6)	/* Resume detect */
#define   PORTSC_LS_SHIFT	4		/* Line status, RO: bit 4 D+, bit 5 D- */
#define   PORTSC_LS_MASK	(3 << 4)
#define   PORTSC_PEDC		(1 << 3)	/* Port enable change, R/WC */
#define   PORTSC_PE		(1 << 2)	/* Port enabled */
#define   PORTSC_CSC		(1 << 1)	/* Connect status change, R/WC */
#define   PORTSC_CCS		(1 << 0)	/* Current connect status, RO */

/* ========== Function 3: power management, PCI configuration (7.1) ========== */
/* 00h-0Eh, 3Ch-3Dh: PCI header, see function 0 (7.1.1-7.1.9) */
/* PMBA: 32 bit (7.1.10) */
#define PMBA		0x40	/* Power management base address */
#define   DEFAULT_PMBASE	CONFIG_SOUTHBRIDGE_INTEL_I82371EB_PMBASE
#define   PM_IO_BASE DEFAULT_PMBASE
#define   PMBA_MASK		0xffc0		/* I/O base AD[15:6], 64 bytes */
#define   PMBA_RTE		(1 << 0)	/* I/O space, RO 1 */
#define CNTA		0x44	/* Count A, 32 bit (7.1.11) */
#define   SB_CNT_MASK		0xf0000000	/* Slow burst count */
#define   IDL_CNTD_MASK		(0x1f << 23)	/* Device 11 idle count */
#define   IDL_SEL_DEV11		(1 << 22)	/* Device 11 timer: 1 = 1 min, 0 = 1 s */
#define   IDL_CNTC_MASK		(0x1f << 17)	/* Devices 9-10 idle count */
#define   IDL_CNTB_MASK		(0x1f << 12)	/* Devices 4-7 idle count */
#define   SW_CNT_MASK		(0xf << 8)	/* Device 3 idle count */
#define   IDL_SEL_DEV3		(1 << 7)	/* Device 3 timer: 1 = 1 ms, 0 = 8 s */
#define   IDL_SEL_DEV2		(1 << 6)	/* Device 2 timer: 1 = 1 s, 0 = 8 s */
#define   IDL_SEL_DEV1		(1 << 5)	/* Device 1 timer: 1 = 1 s, 0 = 8 s */
#define   IDL_SEL_DEV0		(1 << 4)	/* Device 0 timer: 1 = 1 s, 0 = 8 s */
#define   IDL_CNTA_MASK		(0xf << 0)	/* Devices 0-2 idle count */
#define CNTB		0x48	/* Count B, 32 bit (7.1.12) */
#define   VID_STS		(1 << 24)	/* Video (PCI utilization) event, R/WC */
#define   BM_CNT_MASK		(0x1f << 18)	/* Device 8 idle count */
#define   IDL_SEL_DEV8		(1 << 15)	/* Device 8 timer: 1 = 1 ms, 0 = 1 s */
#define   ZZ_EN			(1 << 14)	/* ZZ assertion enable */
#define   THRM_DTY_SHIFT	11		/* Thermal throttle duty, n x 12.5 % */
#define   THRM_DTY_MASK		(7 << 11)
#define   CPU_LCK_MASK		(0x1f << 6)	/* CPU PLL lock count */
#define   CPU_SEL		(1 << 5)	/* CPU PLL lock timer: 1 = 1 us, 0 = 1 ms */
#define   FB_CNT_MASK		(0x1f << 0)	/* Fast burst count */
#define GPICTL		0x4c	/* General purpose input control, 32 bit (7.1.13) */
#define   GPI_EDG_DEV13		(1 << 27)	/* Device 13 GPI edge, 0 = level */
#define   GPI_EDG_DEV12		(1 << 26)	/* Device 12 GPI edge, 0 = level */
#define   GPI_POL_DEV_SHIFT	13		/* Bit 13 + n - 1: device n active low */
#define   GPI_POL_DEV_MASK	(0x1fff << 13)
#define   GPI_EN_DEV_SHIFT	0		/* Bit n - 1: device n GPI enable */
#define   GPI_EN_DEV_MASK	(0x1fff << 0)
/* DEVRESD: 24 bit at 50h-52h (7.1.14) */
#define DEVRESD		0x50	/* Device resource D */
#define   LPT_DMA_SEL_SHIFT	21		/* Device 8 DACK: 0 DACK0, 1 DACK1, 2 DACK3 */
#define   LPT_DMA_SEL_MASK	(3 << 21)
#define   IRQ12_EN_DEV11	(1 << 20)	/* IRQ12/M is a device 11 event */
#define   IRQ1_EN_DEV11		(1 << 19)	/* IRQ1 is a device 11 event */
#define   LPT_MON_EN		(1 << 18)	/* Parallel port decode, device 8 */
#define   RES_EN_DEV8		(1 << 17)	/* LPT DACK, device 8 */
#define   SB_MON_EN		(1 << 16)	/* Serial port B decode, device 7 */
#define   SA_MON_EN		(1 << 14)	/* Serial port A decode, device 6 */
#define   FDC_MON_EN		(1 << 12)	/* Floppy decode, device 5 */
#define   RES_EN_DEV5		(1 << 11)	/* DACK2#, device 5 */
#define   DACK7_EN_DEV4		(1 << 5)	/* DACK7#, device 4 */
#define   DACK6_EN_DEV4		(1 << 4)	/* DACK6#, device 4 */
#define   DACK5_EN_DEV4		(1 << 3)	/* DACK5#, device 4 */
#define   DACK3_EN_DEV4		(1 << 2)	/* DACK3#, device 4 */
#define   DACK1_EN_DEV4		(1 << 1)	/* DACK1#, device 4 */
#define   DACK0_EN_DEV4		(1 << 0)	/* DACK0#, device 4 */
#define DEVACTA		0x54	/* Device activity A, 32 bit (7.1.15) */
#define   BRLD_SEL_DEV5		0x80000000	/* Device 5 reloads the fast burst timer */
#define   BRLD_SEL_DEV3		(1 << 30)	/* Device 3 reloads the fast burst timer */
#define   BRLD_SEL_DEV2		(1 << 29)	/* Device 2 reloads the fast burst timer */
#define   BRLD_SEL_DEV1		(1 << 28)	/* Device 1 reloads the fast burst timer */
#define   BRLD_EN_DEV_SHIFT	14		/* Bit 14 + n: device n burst reload */
#define   BRLD_EN_DEV_MASK	(0x3fff << 14)
#define   GRLD_EN_DEV_SHIFT	0		/* Bit n: device n global standby reload */
#define   GRLD_EN_DEV_MASK	(0x3fff << 0)
#define DEVACTB		0x58	/* Device activity B, 32 bit (7.1.16) */
#define   APMC_EN		(1 << 25)	/* SMI# on APMC (B2h) write (4.2.6.1) */
#define   VIDEO_EN		(1 << 24)	/* PCI utilization event, device 11 */
#define   PCT_BUS_UTIL_SHIFT	16		/* %BUS_UTIL: slices of 256 */
#define   PCT_BUS_UTIL_MASK	(0xff << 16)
#define   BUS_UTIL_SHIFT	8		/* Data phases per 256-clock slice */
#define   BUS_UTIL_MASK		(0xff << 8)
#define   GRLD_EN_IRQ		(1 << 6)	/* IRQ, NMI, INIT reload global standby */
#define   BRLD_EN_IRQ8		(1 << 5)	/* IRQ8# burst/break event */
#define   BRLD_EN_PME		(1 << 4)	/* SMI#, GPI1#, PWRBTN#, LID burst/break */
#define   GRLD_EN_KBC_MS	(1 << 2)	/* IRQ1, IRQ12/M reload global standby */
#define   BRLD_EN_IRQ		(1 << 1)	/* IRQ, NMI, INIT burst/break event */
#define   BRLD_EN_IRQ0		(1 << 0)	/* IRQ0 burst/break event */
/* DEVRESA: 32 bit (7.1.17) */
#define DEVRESA		0x5c	/* Device resource A */
#define   EIO_EN_DEV8		0x80000000	/* Device 8 ranges to ISA/EIO */
#define   EIO_EN_DEV13		(1 << 30)	/* Device 13 ranges to ISA/EIO */
#define   EIO_EN_DEV12		(1 << 29)	/* Device 12 ranges to ISA/EIO */
#define   KBC_EN_DEV11		(1 << 28)	/* 60h/64h decode, device 11 */
#define   GRAPH_AB_EN		(1 << 27)	/* A/B segment decode, device 11 */
#define   GRAPH_IO_EN		(1 << 26)	/* 3B0h-3DFh decode, device 11 */
#define   SB_EIO_EN		(1 << 25)	/* Sound Blaster ranges to ISA/EIO */
#define   LFB_DEC_EN		(1 << 24)	/* Linear frame buffer decode, device 11 */
#define   LFB_MASK_DEV11_MASK	(3 << 22)	/* LFB mask, AD[21:20] */
#define   LFB_BASE_DEV11_MASK	(0xfff << 10)	/* LFB base, AD[31:20] */
#define   MSS_SEL_SHIFT		8		/* MSS: 0 530h, 1 604h, 2 E80h, 3 F40h */
#define   MSS_SEL_MASK		(3 << 8)
#define   MSS_EN		(1 << 7)	/* Microsoft Sound System decode, device 4 */
#define   SB_SEL_SHIFT		5		/* SB: 0 220h, 1 240h, 2 260h, 3 280h */
#define   SB_SEL_MASK		(3 << 5)
#define   GAME_EN		(1 << 4)	/* 200h-207h decode, device 4 */
#define   SB_EN			(1 << 3)	/* SB and 388h-38Bh decode, device 4 */
#define   MIDI_SEL_SHIFT	1		/* MIDI: 0 300h, 1 310h, 2 320h, 3 330h */
#define   MIDI_SEL_MASK		(3 << 1)
#define   MIDI_EN		(1 << 0)	/* MIDI decode, device 4 */
/* DEVRESB: 32 bit (7.1.18) */
#define DEVRESB		0x60	/* Device resource B */
#define   GAME_EIO_EN		0x80000000	/* Game port to ISA/EIO */
#define   KBC_EIO_EN		(1 << 30)	/* 60h/64h to ISA/EIO */
#define   EIO_EN_DEV5		(1 << 29)	/* Floppy to ISA/EIO */
#define   FDC_DEC_SEL		(1 << 28)	/* Floppy at 370h, 0 = 3F0h */
#define   LPT_DEC_SEL_SHIFT	25		/* LPT: 0 3BCh, 1 378h, 2 278h */
#define   LPT_DEC_SEL_MASK	(3 << 25)
#define   MSS_EIO_EN		(1 << 24)	/* MSS to ISA/EIO */
#define   CS_EN_DEV9		(1 << 23)	/* PCS0# for device 9 */
#define   EIO_EN_DEV9		(1 << 22)	/* Device 9 range to ISA/EIO */
#define   GDEC_MON_DEV9		(1 << 21)	/* Device 9 generic decode */
#define   MIDI_EIO_EN		(1 << 20)	/* MIDI to ISA/EIO */
#define   MASK_DEV9_MASK	(0xf << 16)	/* Device 9 I/O mask, AD[3:0] */
#define   BASE_DEV9_MASK	(0xffff << 0)	/* Device 9 I/O base */
/* DEVRESC: 32 bit (7.1.19) */
#define DEVRESC		0x64	/* Device resource C */
#define   EIO_EN_DEV7		0x80000000	/* Serial port B to ISA/EIO */
#define   COMB_DEC_SEL_SHIFT	28		/* Serial port B range, COM_DEC_* */
#define   COMB_DEC_SEL_MASK	(7 << 28)
#define   EIO_EN_DEV6		(1 << 27)	/* Serial port A to ISA/EIO */
#define   COMA_DEC_SEL_SHIFT	24		/* Serial port A range, COM_DEC_* */
#define   COMA_DEC_SEL_MASK	(7 << 24)
#define   COM_DEC_3F8		0
#define   COM_DEC_2F8		1
#define   COM_DEC_220		2
#define   COM_DEC_228		3
#define   COM_DEC_238		4
#define   COM_DEC_2E8		5
#define   COM_DEC_338		6
#define   COM_DEC_3E8		7
#define   CS_EN_DEV10		(1 << 23)	/* PCS1# for device 10 */
#define   EIO_EN_DEV10		(1 << 22)	/* Device 10 range to ISA/EIO */
#define   GDEC_MON_DEV10	(1 << 21)	/* Device 10 generic decode */
#define   MASK_DEV10_MASK	(0xf << 16)	/* Device 10 I/O mask, AD[3:0] */
#define   BASE_DEV10_MASK	(0xffff << 0)	/* Device 10 I/O base */
/* DEVRESE: 24 bit (7.1.20) */
#define DEVRESE		0x68	/* Device resource E */
#define   IO_EN_DEV12		(1 << 20)	/* Device 12 I/O decode */
#define   IMASK_DEV12_MASK	(0xf << 16)	/* Device 12 I/O mask, AD[3:0] */
#define   IBASE_DEV12_MASK	(0xffff << 0)	/* Device 12 I/O base */
/* DEVRESF: 32 bit (7.1.21) */
#define DEVRESF		0x6c	/* Device resource F */
#define   MBASE_DEV12_MASK	0xffff8000	/* Device 12 memory base, AD[31:15] */
#define   MEM_EN_DEV12		(1 << 7)	/* Device 12 memory decode */
#define   MMASK_DEV12_MASK	(0x7f << 0)	/* Device 12 memory mask, AD[21:15] */
/* DEVRESG: 24 bit (7.1.22) */
#define DEVRESG		0x70	/* Device resource G */
#define   IO_EN_DEV13		(1 << 20)	/* Device 13 I/O decode */
#define   IMASK_DEV13_MASK	(0xf << 16)	/* Device 13 I/O mask, AD[3:0] */
#define   IBASE_DEV13_MASK	(0xffff << 0)	/* Device 13 I/O base */
/* DEVRESH: 32 bit (7.1.23) */
#define DEVRESH		0x74	/* Device resource H */
#define   MBASE_DEV13_MASK	0xffff8000	/* Device 13 memory base, AD[31:15] */
#define   MEM_EN_DEV13		(1 << 7)	/* Device 13 memory decode */
#define   MMASK_DEV13_MASK	(0x7f << 0)	/* Device 13 memory mask, AD[21:15] */
/* DEVRESI: 32 bit (7.1.24) */
#define DEVRESI		0x78	/* Device resource I */
#define   IO_EN_GDEC0		(1 << 20)	/* Generic decode 0 to ISA/EIO */
#define   IO_MASK_GDEC0_MASK	(0xf << 16)	/* Generic decode 0 mask, AD[3:0] */
#define   IO_BASE_GDEC0_MASK	(0xffff << 0)	/* Generic decode 0 base */
/* DEVRESJ: 32 bit (7.1.25) */
#define DEVRESJ		0x7c	/* Device resource J */
#define   IO_EN_GDEC1		(1 << 20)	/* Generic decode 1 to ISA/EIO */
#define   IO_MASK_GDEC1_MASK	(0xf << 16)	/* Generic decode 1 mask, AD[3:0] */
#define   IO_BASE_GDEC1_MASK	(0xffff << 0)	/* Generic decode 1 base */
/* PMREGMISC: 8 bit (7.1.26) */
#define PMREGMISC	0x80	/* Miscellaneous power management */
#define   PMIOSE	(1 << 0) /* PM I/O Space Enable */
/* SMBBA: 32 bit (7.1.27) */
#define SMBBA		0x90	/* SMBus base address */
#define   SMBUS_IO_BASE	CONFIG_SOUTHBRIDGE_INTEL_I82371EB_SMBUS_BASE
#define   SMBBA_MASK		0xfff0		/* I/O base AD[15:4], 16 bytes */
#define   SMBBA_RTE		(1 << 0)	/* I/O space, RO 1 */
/* SMBHSTCFG: 8 bit (7.1.28) */
#define SMBHSTCFG	0xd2	/* SMBus host configuration */
#define   SMB_INTRSEL_MASK	(7 << 1)	/* SMBus interrupt */
#define   SMB_INTRSEL_SMI	(0 << 1)	/* SMI# */
#define   SMB_INTRSEL_IRQ9	(4 << 1)	/* IRQ9 */
#define SMB_HST_EN		(1 << 0)  /* Host Interface Enable */
/* D3h-D6h per 7.1.29-7.1.32; table 10 lists SMBREV at D3h instead */
#define SMBSLVC		0xd3	/* SMBus slave command, 8 bit (7.1.29) */
#define SMBSHDW1	0xd4	/* SMBus slave shadow port 1, 8 bit (7.1.30) */
#define SMBSHDW2	0xd5	/* SMBus slave shadow port 2, 8 bit (7.1.31) */
#define   SMBSHDW_ADDR_MASK	0xfe		/* Slave address, bits 7:1 */
#define   SMBSHDW_RW		(1 << 0)	/* Must be 0 */
#define SMBREV		0xd6	/* SMBus revision ID, 8 bit, RO (7.1.32) */

/* Function 3: power management I/O, offset from PMBA (7.2) */
/* PMSTS: 16 bit (7.2.1) */
#define PMSTS		0x00	/* Power Management Status */
#define   RSM_STS		(1 << 15)	/* Resume event, R/WC */
#define   PWRBTNOR_STS		(1 << 11)	/* Power button override, R/WC */
#define   RTC_STS		(1 << 10)	/* RTC alarm, R/WC */
#define   PWRBTN_STS		(1 << 8)	/* Power button, R/WC */
#define   GBL_STS		(1 << 5)	/* SCI by BIOS_RLS, R/WC */
#define   BM_STS		(1 << 4)	/* Bus master request, R/WC */
#define   TMROF_STS		(1 << 0)	/* PM timer bit 23 toggled, R/WC */
/* PMEN: 16 bit (7.2.2) */
#define PMEN		0x02	/* Power Management Resume Enable */
#define   RTC_EN		(1 << 10)	/* Resume on RTC_STS */
#define   PWRBTN_EN	(1<<8)
#define   GBL_EN	(1<<5)
#define   TMROF_EN		(1 << 0)	/* SCI on TMROF_STS */
/* PMCNTRL: 16 bit (7.2.3) */
#define PMCNTRL		0x04	/* Power Management Control */
#define   SUS_EN	(1<<13)	/* S0-S5 trigger */
#define   SUS_TYP_SHIFT		10		/* Suspend type */
#define   SUS_TYP_MSK	(7<<10)
#define   SUS_TYP_S0	(5<<10)
#define   SUS_TYP_S1	(4<<10)
#define   SUS_TYP_S2	(3<<10) /* S2 may also map as 2<<10 */
#define   SUS_TYP_POSCL		(2 << 10)	/* Powered on suspend, context lost */
#define   SUS_TYP_S3	(1<<10)
#define   SUS_TYP_S5	(0<<10)
#define   GBL_RLS		(1 << 2)	/* SMI# to the BIOS, sets BIOS_STS */
#define   BRLD_EN_BM		(1 << 1)	/* BM_STS burst/break event */
#define   SCI_EN	(1<<0)
/* PMTMR: 24 bit, RO (7.2.4) */
#define PMTMR		0x08	/* Power Management Timer */
#define   TMR_VAL_MASK		0x00ffffff	/* 3.579545 MHz count */
/* GPSTS: 16 bit (7.2.5) */
#define GPSTS		0x0c	/* General Purpose Status */
#define   LID_STS		(1 << 11)	/* LID, R/WC */
#define   RI_STS		(1 << 10)	/* RI#, R/WC */
#define   GPI_STS		(1 << 9)	/* GPI1#, R/WC */
#define   USB_STS		(1 << 8)	/* USB resume, R/WC */
#define   THRMOR_STS		(1 << 7)	/* Thermal override, R/WC */
#define   THRM_STS		(1 << 0)	/* THRM#, R/WC */
/* GPEN: 16 bit (7.2.6) */
#define GPEN		0x0e	/* General Purpose Enable */
#define   LID_EN		(1 << 11)	/* SMI#, SCI or resume on LID_STS */
#define   RI_EN			(1 << 10)	/* Resume on RI_STS */
#define   GPI_EN		(1 << 9)	/* SMI#, SCI or resume on GPI_STS */
#define   USB_EN		(1 << 8)	/* Resume on USB_STS */
#define   THRM_EN	(1<<0)
/* PCNTRL: 32 bit (7.2.7) */
#define PCNTRL		0x10	/* Processor control */
#define   CC_STS		(1 << 17)	/* Clock control active, RO */
#define   CLKRUN_EN		(1 << 13)	/* CLKRUN# protocol */
#define   STPCLK_EN		(1 << 12)	/* Stop host clock in LVL3 */
#define   SLEEP_EN		(1 << 11)	/* SLP# in LVL3 */
#define   BST_EN		(1 << 10)	/* Clock control bursting */
#define   CC_EN			(1 << 9)	/* LVL2/LVL3 reads enter clock control */
#define   THT_EN		(1 << 4)	/* Throttling */
#define   THTL_DTY_SHIFT	1		/* Throttle duty, n x 12.5 % */
#define   THTL_DTY_MASK		(7 << 1)
#define PLVL2		0x14	/* Processor level 2, 8 bit, read enters LVL2 (7.2.8) */
#define PLVL3		0x15	/* Processor level 3, 8 bit, read enters LVL3 (7.2.9) */
/* GLBSTS: 16 bit (7.2.10) */
#define GLBSTS		0x18	/* Global Status */
#define   IRQ_RSM_STS	(1<<11)
#define   EXTSMI_STS	(1<<10)
#define   GSTBY_STS	(1<<8)
#define   GP_STS	(1<<7)
#define   PM1_STS	(1<<6)
#define   PIIX4_APM_STS		(1 << 5)	/* APM_STS (<cpu/x86/smm.h> has APM_STS = port B3h) */
#define   DEV_STS	(1<<4)
#define   P4MA_STS		(1 << 2)	/* SMI# on PIIX4 master abort, R/WC */
#define   LEGACY_USB_STS (1<<1)
#define   BIOS_STS	(1<<0)
/* DEVSTS: 32 bit (7.2.11) */
#define DEVSTS		0x1c	/* Device Status */
#define   TRP_STS_DEV_SHIFT	16		/* Bit 16 + n: device n trap SMI#, R/WC */
#define   TRP_STS_DEV_MASK	(0x3fff << 16)
#define   IDL_STS_DEV_SHIFT	0		/* Bit n: device n idle SMI#, R/WC */
#define   IDL_STS_DEV_MASK	(0xfff << 0)
/* GLBEN: 16 bit (7.2.12) */
#define GLBEN		0x20	/* Global Enable */
#define   BATLOW_EN		(1 << 15)	/* BATLOW# prevents resume */
#define   IRQ_RSM_EN		(1 << 11)	/* Resume from POS on IRQ */
#define   EXTSMI_EN	(1<<10)	/* EXTSMI# signal triggers SMI */
#define   GSTBY_EN	(1<<8)
#define   P4MA_EN		(1 << 4)	/* SMI# on P4MA_STS */
#define   BM_TRP_EN	(1 << 3)	/* Bus master trap enable (7.2.12) */
#define   BIOS_EN	(1<<1)	/* GBL_RLS write triggers SMI */
#define   LEGACY_USB_EN	(1<<0)	/* Keyboard controller access triggers SMI */
/* GLBCTL: 32 bit (7.2.13) */
#define GLBCTL		0x28	/* Global Control */
#define   GSTBY_SELB		(1 << 26)	/* Global standby clock, with GSTBY_SELA */
#define   LID_POL		(1 << 25)	/* LID active low */
#define   SM_FREEZE		(1 << 24)	/* Stop idle and global standby timers */
#define   EOS		(1<<16)	/* End of SMI */
#define   GSTBY_CNT_SHIFT	9		/* Global standby count */
#define   GSTBY_CNT_MASK	(0x7f << 9)
#define   GSTBY_SELA		(1 << 8)	/* SELB,A: 00 32 s, 01 4 min, 10 4 ms, 11 4 s */
#define   THRM_POL		(1 << 2)	/* THRM# active low */
#define   BIOS_RLS		(1 << 1)	/* SCI to the OS, sets GBL_STS */
#define   SMI_EN	(1<<0)	/* SMI enable */
/* DEVCTL: 32 bit (7.2.14) */
#define DEVCTL		0x2c	/* Device Control */
#define   BM_RLD_DEV8		(1 << 27)	/* Bus master request reloads device 8 */
#define   IDL_RLD_EN_DEV3	(1 << 26)	/* Device 3 idle reload */
#define   TRP_EN_DEV13		(1 << 25)	/* Trap SMI#, device 13 */
#define   TRP_EN_DEV12	(1<<24)	/* SMI on dev12 trap */
#define   TRP_EN_DEV11		(1 << 23)	/* Trap SMI#, device 11 */
#define   IDL_EN_DEV11		(1 << 22)	/* Idle reload, device 11 */
#define   TRP_EN_DEV10		(1 << 21)	/* Trap SMI#, device 10 */
#define   IDL_EN_DEV10		(1 << 20)	/* Idle reload, device 10 */
#define   TRP_EN_DEV9		(1 << 19)	/* Trap SMI#, device 9 */
#define   IDL_EN_DEV9		(1 << 18)	/* Idle reload, device 9 */
#define   TRP_EN_DEV8		(1 << 17)	/* Trap SMI#, device 8 */
#define   IDL_EN_DEV8		(1 << 16)	/* Idle reload, device 8 */
#define   TRP_EN_DEV7		(1 << 15)	/* Trap SMI#, device 7 */
#define   IDL_EN_DEV7		(1 << 14)	/* Idle reload, device 7 */
#define   TRP_EN_DEV6		(1 << 13)	/* Trap SMI#, device 6 */
#define   IDL_EN_DEV6		(1 << 12)	/* Idle reload, device 6 */
#define   TRP_EN_DEV5		(1 << 11)	/* Trap SMI#, device 5 */
#define   IDL_EN_DEV5		(1 << 10)	/* Idle reload, device 5 */
#define   TRP_EN_DEV4		(1 << 9)	/* Trap SMI#, device 4 */
#define   IDL_EN_DEV4		(1 << 8)	/* Idle reload, device 4 */
#define   TRP_EN_DEV3		(1 << 7)	/* Trap SMI#, device 3 */
#define   IDL_EN_DEV3		(1 << 6)	/* Idle reload, device 3 */
#define   TRP_EN_DEV2		(1 << 5)	/* Trap SMI#, device 2 */
#define   IDL_EN_DEV2		(1 << 4)	/* Idle reload, device 2 */
#define   TRP_EN_DEV1		(1 << 3)	/* Trap SMI#, device 1 */
#define   IDL_EN_DEV1		(1 << 2)	/* Idle reload, device 1 */
#define   TRP_EN_DEV0		(1 << 1)	/* Trap SMI#, device 0 */
#define   IDL_EN_DEV0		(1 << 0)	/* Idle reload, device 0 */
#define GPIREG		0x30	/* GPI[21:0], 24 bit, byte reads (7.2.15) */
#define GPOREG		0x34	/* GPO[30:0], 32 bit, byte access (7.2.16) */
#define GPO0		0x34
#define GPO1		0x35
#define GPO2		0x36
#define GPO3		0x37

/* Function 3: SMBus I/O, offset from SMBBA (7.3) */
#define SMBHSTSTS	0x00	/* Host status, 8 bit (7.3.1) */
#define   SMB_FAILED		(1 << 4)	/* Killed, R/WC */
#define   SMB_BUS_ERR		(1 << 3)	/* Bus collision, R/WC */
#define   SMB_DEV_ERR		(1 << 2)	/* Device error, R/WC */
#define   SMB_INTER		(1 << 1)	/* Command completed, R/WC */
#define   SMB_HOST_BUSY		(1 << 0)	/* Host busy, RO */
#define SMBSLVSTS	0x01	/* Slave status, 8 bit (7.3.2) */
#define   SMB_ALERT_STS		(1 << 5)	/* SMBALERT#, R/WC */
#define   SMB_SHDW2_STS		(1 << 4)	/* Shadow port 2 match, R/WC */
#define   SMB_SHDW1_STS		(1 << 3)	/* Shadow port 1 match, R/WC */
#define   SMB_SLV_STS		(1 << 2)	/* Slave event match, R/WC */
#define   SMB_SLV_BSY		(1 << 0)	/* Slave busy, RO */
#define SMBHSTCNT	0x02	/* Host control, 8 bit (7.3.3) */
#define   SMB_START		(1 << 6)	/* Start, reads 0 */
#define   SMB_CMD_PROT_SHIFT	2		/* Command protocol */
#define   SMB_CMD_PROT_MASK	(7 << 2)
#define   SMB_CMD_QUICK		(0 << 2)
#define   SMB_CMD_BYTE		(1 << 2)
#define   SMB_CMD_BYTE_DATA	(2 << 2)
#define   SMB_CMD_WORD_DATA	(3 << 2)
#define   SMB_CMD_BLOCK		(5 << 2)
#define   SMB_KILL		(1 << 1)	/* Stop the current transaction */
#define   SMB_INTEREN		(1 << 0)	/* Interrupt on completion */
#define SMBHSTCMD	0x03	/* Host command, 8 bit (7.3.4) */
#define SMBHSTADD	0x04	/* Host address, 8 bit (7.3.5) */
#define   SMB_ADDRESS_MASK	0xfe		/* Slave address, bits 7:1 */
#define   SMB_RW		(1 << 0)	/* 1 = read */
#define SMBHSTDAT0	0x05	/* Host data 0, block count, 8 bit (7.3.6) */
#define SMBHSTDAT1	0x06	/* Host data 1, 8 bit (7.3.7) */
#define SMBBLKDAT	0x07	/* Block data, 32-byte array, 8 bit (7.3.8) */
#define SMBSLVCNT	0x08	/* Slave control, 8 bit (7.3.9) */
#define   SMB_ALERT_EN		(1 << 3)	/* Event on SMBALERT# */
#define   SMB_SHDW2_EN		(1 << 2)	/* Event on shadow port 2 match */
#define   SMB_SHDW1_EN		(1 << 1)	/* Event on shadow port 1 match */
#define   SMB_SLV_EN		(1 << 0)	/* Event on slave port 10h match */
#define SMBSHDWCMD	0x09	/* Shadow command, 8 bit, RO (7.3.10) */
#define SMBSLVEVT	0x0a	/* Slave event, 16 bit (7.3.11) */
#define SMBSLVDAT	0x0c	/* Slave data, 16 bit, RO (7.3.12) */

#endif /* SOUTHBRIDGE_INTEL_I82371EB_I82371EB_H */
