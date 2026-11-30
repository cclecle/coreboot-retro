/* SPDX-License-Identifier: GPL-2.0-or-later */

#include <stdint.h>
#include <arch/bootblock.h>
#include <arch/io.h>
#include <device/pci_ops.h>
#include <device/pci_ids.h>
#include <device/pci_type.h>
#include <halt.h>
#include "i82371eb.h"

#define PCI_ID(VENDOR_ID, DEVICE_ID) \
	((((DEVICE_ID) & 0xFFFF) << 16) | ((VENDOR_ID) & 0xFFFF))

static pci_devfn_t pci_locate_device(unsigned int pci_id, pci_devfn_t dev)
{
	for (; dev <= PCI_DEV(255, 31, 7); dev += PCI_DEV(0, 0, 1)) {
		unsigned int id;
		id = pci_read_config32(dev, 0);
		if (id == pci_id)
			return dev;
	}
	return PCI_DEV_INVALID;
}

/*
 * A CPU-only reset (the keyboard controller reset operating systems use to
 * restart, or a jump to the reset vector) leaves the chipset and the PCI
 * cards as the operating system left them: a network card put in D3 by its
 * driver returns FFFFh for its boot ROM (no PXE) and hangs iPXE. Turn it into
 * a full reset through the PIIX4 reset control register, as PC BIOSes do.
 * The host bridge's PAM0 register (0x59 on the 430/440 chipsets used with
 * the PIIX4) is 0 after a hardware reset and set later by the firmware
 * (i440bx raminit), so a non-zero value here means only the CPU was reset.
 */
#define HOST_BRIDGE_PAM0	0x59
#define PIIX4_RST_CNT		0xcf9
#define   RST_CNT_SYS_RST	(1 << 1)	/* hard reset, PCIRST# */
#define   RST_CNT_RST_CPU	(1 << 2)	/* 0->1 starts the reset */

static void full_reset_after_cpu_reset(void)
{
	if (!pci_read_config8(PCI_DEV(0, 0, 0), HOST_BRIDGE_PAM0))
		return;
	/*
	 * Never loop: should the reset below not reach the host bridge, the
	 * next pass finds PAM0 clear and boots on.
	 */
	pci_write_config8(PCI_DEV(0, 0, 0), HOST_BRIDGE_PAM0, 0);
	outb(RST_CNT_SYS_RST, PIIX4_RST_CNT);
	outb(RST_CNT_SYS_RST | RST_CNT_RST_CPU, PIIX4_RST_CNT);
	halt();
}

/* TODO: Does not need to happen before console init. */
/* The whole rom is not accessible before this so limit
   the bootblock size. */
#if CONFIG_C_ENV_BOOTBLOCK_SIZE > 0x10000
#error "CONFIG_C_ENV_BOOTBLOCK_SIZE needs to be below 64KiB"
#endif
void bootblock_early_southbridge_init(void)
{
	u16 reg16;

	/*
	 * Note: The Intel 82371AB/EB/MB ISA device can be on different
	 * PCI bus:device.function locations on different boards.
	 * Examples we encountered: 00:07.0, 00:04.0, or 00:14.0.
	 * But scanning for the PCI IDs (instead of hardcoding
	 * bus/device/function numbers) works on all boards.
	 */
	const pci_devfn_t dev = pci_locate_device(PCI_ID(PCI_VID_INTEL,
				       PCI_DID_INTEL_82371AB_ISA), 0);

	full_reset_after_cpu_reset();

	/* Enable access to the whole ROM, disable ROM write access. */
	reg16 = pci_read_config16(dev, XBCS);
	reg16 |= LOWER_BIOS_ENABLE | EXT_BIOS_ENABLE | EXT_BIOS_ENABLE_1MB;
	reg16 &= ~(WRITE_PROTECT_ENABLE);	/* Disable ROM write access. */
	pci_write_config16(dev, XBCS, reg16);

	/* Enable (RTC and) upper NVRAM bank. */
	pci_write_config8(dev, RTCCFG, RTC_POS_DECODE | UPPER_RAM_EN | RTC_ENABLE);
}
