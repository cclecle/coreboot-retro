/* SPDX-License-Identifier: GPL-2.0-or-later */

#include <stdint.h>
#include <console/console.h>
#include <device/device.h>
#include <device/pci.h>
#include <device/pci_ops.h>
#include <device/pci_ids.h>
#include <option.h>
#include <pc80/i8254.h>
#include <pc80/i8259.h>
#include <pc80/isa-dma.h>
#include <pc80/mc146818rtc.h>
#include <arch/ioapic.h>
#if CONFIG(HAVE_ACPI_TABLES)
#include <acpi/acpi.h>
#include <acpi/acpigen.h>
#endif
#include "i82371eb.h"
#include "chip.h"

static void route_pirq(struct device *dev, int reg, u8 irq)
{
	if (!irq)
		return;
	if (irq > 15 || irq < 3 || irq == 8 || irq == 13) {
		printk(BIOS_ERR, "PIRQ%c: IRQ%d cannot be routed, skipped\n",
		       'A' + reg - PIRQRC_A, irq);
		return;
	}
	/* Bit 7 clear = routing enabled, bits 3:0 = ISA IRQ. */
	pci_write_config8(dev, reg, irq);
	/* PCI interrupts are level triggered, shared, active low. */
	i8259_configure_irq_trigger(irq, IRQ_LEVEL_TRIGGERED);
	printk(BIOS_DEBUG, "PIRQ%c -> IRQ%d (level)\n", 'A' + reg - PIRQRC_A, irq);
}

/*
 * One DLC bit from a CMOS option (0 = on, 1 = off). Without the option
 * (no option table, option missing, bad checksum) the devicetree bit stays.
 */
static u8 dlc_option(u8 dlc, const char *name, u8 bit)
{
	return get_uint_option(name, !(dlc & bit)) ? dlc & ~bit : dlc | bit;
}

static void isa_init(struct device *dev)
{
	u32 reg32;
	u16 reg16;
	u8 reg8;
	struct southbridge_intel_i82371eb_config *sb = dev->chip_info;

	/* Mouse and coprocessor error functions. */
	reg16 = pci_read_config16(dev, XBCS);
	reg16 = ONOFF(sb->mousefunction_enable, reg16, MOUSEFUNC_ENABLE);
	reg16 = ONOFF(sb->coproc_error_enable, reg16, COPROC_ERROR_ENABLE);
	pci_write_config16(dev, XBCS, reg16);
	printk(BIOS_DEBUG, "PIIX4 XBCS = 0x%04x\n", reg16);

	/* Initialize the real time clock (RTC). */
	cmos_init(0);

	/*
	 * PIT counter 1 drives the refresh request toggle (port 61h bit 4)
	 * every 15 us. A PC BIOS always starts it: DOS programs use the
	 * toggle as a time base (MS-DOS KEYB waits for it to change and
	 * hangs forever when it never does).
	 */
	setup_i8254();

	/*
	 * Enable special cycles, needed for soft poweroff.
	 */
	pci_or_config16(dev, PCI_COMMAND, PCI_COMMAND_SPECIAL);

	/*
	 * The PIIX4 can support the full ISA bus, or the Extended I/O (EIO)
	 * bus, which is a subset of ISA. We select the full ISA bus here.
	 * The other bits select the function of multiplexed pins.
	 */
	reg32 = pci_read_config32(dev, GENCFG);
	reg32 |= ISA;
	reg32 = ONOFF(sb->pnp_decode_enable, reg32, PNP_DECODE);
	reg32 = ONOFF(sb->serirq_enable, reg32, GPI7SERIRQ);
	reg32 = ONOFF(sb->gpo17_enable, reg32, GPO17);
	reg32 = ONOFF(sb->gpo18_enable, reg32, GPO18);
	reg32 = ONOFF(sb->gpo19_enable, reg32, GPO19);
	reg32 = ONOFF(sb->gpo20_enable, reg32, GPO20);
	reg32 = ONOFF(sb->gpo21_enable, reg32, GPO21);
	reg32 = ONOFF(sb->gpo22_enable, reg32, GPO2223);
	reg32 = ONOFF(sb->gpo24_enable, reg32, GPO24);
	reg32 = ONOFF(sb->gpo25_enable, reg32, GPO25);
	reg32 = ONOFF(sb->gpo26_enable, reg32, GPO26);
	reg32 = ONOFF(sb->reqa_gnta_enable, reg32, REQAGNTA);
	pci_write_config32(dev, GENCFG, reg32);
	printk(BIOS_DEBUG, "PIIX4 GENCFG = 0x%08x\n", reg32);

	/* Serial IRQ: enable (needs GENCFG bit 16) and mode. */
	reg8 = pci_read_config8(dev, SERIRQC);
	reg8 = ONOFF(sb->serirq_enable, reg8, SERIRQ_ENABLE);
	reg8 = ONOFF(sb->serirq_continuous, reg8, SERIRQ_CONTINUOUS);
	pci_write_config8(dev, SERIRQC, reg8);

	/* PCI interrupt routing, and level trigger for the routed IRQs. */
	route_pirq(dev, PIRQRC_A, sb->pirqa_routing);
	route_pirq(dev, PIRQRC_B, sb->pirqb_routing);
	route_pirq(dev, PIRQRC_C, sb->pirqc_routing);
	route_pirq(dev, PIRQRC_D, sb->pirqd_routing);

	/*
	 * ISA/DMA forwarding to main memory. With the northbridge's 15-16 MB
	 * hole (CMOS memory_hole) the top must be 15 MB (datasheet 4.1.12).
	 */
	reg8 = sb->top_of_memory;
	if (reg8 && (reg8 >> 4) > 0xe && get_uint_option("memory_hole", 0) == 1)
		reg8 = (reg8 & 0x0f) | 0xe0;
	if (reg8)
		pci_write_config8(dev, TOM, reg8);

	/* PCI 2.1 latency features (4.1.16), CMOS options over devicetree. */
	reg8 = sb->dlc;
	reg8 = dlc_option(reg8, "delayed_transaction", DLC_DELAYED_TRANSACTION);
	reg8 = dlc_option(reg8, "passive_release", DLC_PASSIVE_RELEASE);
	reg8 = dlc_option(reg8, "usb_passive_release", DLC_USB_PASSIVE_RELEASE);
	pci_write_config8(dev, DLC, reg8);
	printk(BIOS_DEBUG, "PIIX4 TOM = 0x%02x, DLC = 0x%02x\n",
	       pci_read_config8(dev, TOM), reg8);

	/* Initialize ISA DMA. */
	isa_dma_init();

	/*
	 * Unlike most other southbridges the 82371EB doesn't have a built-in
	 * IOAPIC. Instead, 82371EB-based boards that support multiple CPUs
	 * have a discrete IOAPIC (Intel 82093AA) soldered onto the board.
	 *
	 * Thus, we can/must only enable the IOAPIC if it actually exists,
	 * i.e. the respective mainboard does "select IOAPIC".
	 */
	if (CONFIG(IOAPIC)) {
		u8 ioapic_id = 2;

		/* Enable IOAPIC. */
		reg16 = pci_read_config16(dev, XBCS);
		reg16 |= (1 << 8); /* APIC Chip Select */
		pci_write_config16(dev, XBCS, reg16);

		/* Set and verify the IOAPIC ID. */
		setup_ioapic(VIO_APIC_VADDR, ioapic_id);
		if (ioapic_id != get_ioapic_id(VIO_APIC_VADDR))
			die("IOAPIC error!\n");
	}
}

#define ACPI_SCI_IRQ	9

void ioapic_get_sci_pin(u8 *gsi, u8 *irq, u8 *flags)
{
	*gsi = ACPI_SCI_IRQ;
	*irq = ACPI_SCI_IRQ;
	*flags = MP_IRQ_TRIGGER_LEVEL | MP_IRQ_POLARITY_HIGH;
}

static void sb_read_resources(struct device *dev)
{
	struct resource *res;

	pci_dev_read_resources(dev);

	res = new_resource(dev, 1);
	res->base = 0x0UL;
	res->size = 0x1000UL;
	res->limit = 0xffffUL;
	res->flags = IORESOURCE_IO | IORESOURCE_ASSIGNED | IORESOURCE_FIXED;

	res = new_resource(dev, 2);
	res->base = 0xff800000UL;
	res->size = 0x00800000UL; /* 8 MB for flash */
	res->flags = IORESOURCE_MEM | IORESOURCE_ASSIGNED | IORESOURCE_FIXED |
		IORESOURCE_RESERVE;

	res = new_resource(dev, 3); /* IOAPIC */
	res->base = IO_APIC_ADDR;
	res->size = 0x00001000;
	res->flags = IORESOURCE_MEM | IORESOURCE_ASSIGNED | IORESOURCE_FIXED |
		IORESOURCE_RESERVE;
}

static const struct device_operations isa_ops = {
	.read_resources		= sb_read_resources,
	.set_resources		= pci_dev_set_resources,
	.enable_resources	= pci_dev_enable_resources,
#if CONFIG(HAVE_ACPI_TABLES)
	/* No HPET table: the PIIX4 has no HPET. */
	.acpi_fill_ssdt		= generate_cpu_entries,
#endif
	.init			= isa_init,
	.scan_bus		= scan_static_bus,
	.ops_pci		= 0, /* No subsystem IDs on 82371EB! */
};

static const struct pci_driver isa_driver __pci_driver = {
	.ops	= &isa_ops,
	.vendor	= PCI_VID_INTEL,
	.device	= PCI_DID_INTEL_82371AB_ISA,
};

static const struct pci_driver isa_SB_driver __pci_driver = {
	.ops	= &isa_ops,
	.vendor	= PCI_VID_INTEL,
	.device	= PCI_DID_INTEL_82371SB_ISA,
};
