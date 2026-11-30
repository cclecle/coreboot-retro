/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef SOUTHBRIDGE_INTEL_I82371EB_CHIP_H
#define SOUTHBRIDGE_INTEL_I82371EB_CHIP_H

#include <device/device.h>
#include <types.h>

struct southbridge_intel_i82371eb_config {
	bool ide0_enable;
	bool ide0_drive0_udma33_enable;
	bool ide0_drive1_udma33_enable;
	bool ide1_enable;
	bool ide1_drive0_udma33_enable;
	bool ide1_drive1_udma33_enable;
	bool ide_legacy_enable;
	bool usb_enable;
	u16 ide_bm_base;	/* Fixed bus master IDE I/O base (BAR4), 0 = allocator */
	/* XBCS (X-Bus chip select), see PIIX4 datasheet 4.1.9 */
	bool mousefunction_enable;	/* IRQ12/M mouse function (bit 4) */
	bool coproc_error_enable;	/* FERR# -> IRQ13 (bit 5) */
	/* GENCFG, see PIIX4 datasheet 4.1.19 */
	bool serirq_enable;  /* SERIRQ (1) vs. GPI7 (0); also SERIRQC enable */
	bool gpo17_enable; /* GPO17 (1) vs. CPU_STP# (0) */
	bool gpo18_enable; /* GPO18 (1) vs. PCI_STP# (0) */
	bool gpo19_enable; /* GPO19 (1) vs. ZZ (0) */
	bool gpo20_enable; /* GPO20 (1) vs. SUS_STAT1# (0) */
	bool gpo21_enable; /* GPO21 (1) vs. SUS_STAT2# (0) */
	bool gpo22_enable; /* GPO22/GPO23 (1) vs. XDIR#/XOE# (0) */
	bool gpo24_enable; /* GPO24 (1) vs. RTCCS# (0) */
	bool gpo25_enable; /* GPO25 (1) vs. RTCALE (0) */
	bool gpo26_enable; /* GPO26 (1) vs. KBCCS# (0) */
	bool reqa_gnta_enable;  /* PCI REQA and GNTA (1) vs GPI2, GPO9 (0) */
	bool pnp_decode_enable; /* Enable PnP address positive decode */
	bool serirq_continuous;	/* SERIRQC: continuous (1) vs. quiet (0) mode */
	/* Raw register values, 0 = leave the reset value (datasheet 4.1.12/4.1.16) */
	u8 top_of_memory;	/* TOM (69h): ISA/DMA forwarding to PCI, top in MB */
	u8 dlc;			/* DLC (82h): delayed transaction, passive release */
	/* PIRQ[A-D] route control: ISA IRQ number, 0 = leave disabled */
	u8 pirqa_routing;
	u8 pirqb_routing;
	u8 pirqc_routing;
	u8 pirqd_routing;

	/* acpi */
	u32 gpo; /* gpio output default */
	u8 lid_polarity;
	u8 thrm_polarity;
};

#endif /* SOUTHBRIDGE_INTEL_I82371EB_CHIP_H */
