/* SPDX-License-Identifier: GPL-2.0-only */

#include <arch/io.h>
#include <arch/pirq_routing.h>
#include <bootstate.h>
#include <console/console.h>
#include <device/device.h>
#include <device/pci.h>
#include <device/pci_ids.h>
#include <device/pci_ops.h>
#include <option.h>
#include <pc80/i8259.h>
#include <pc80/mc146818rtc.h>
#include <southbridge/intel/i82371eb/i82371eb.h>

#include "board.h"

/*
 * Write the Interrupt Line register of every PCI function described by the
 * $PIR table, using the PIRQ routing programmed into the PIIX4. Operating
 * systems that trust the BIOS (Windows 9x, DOS drivers) read it from there.
 * Routed IRQs are also set level triggered in the ELCR. A pin with no route
 * gets 0xff ("unknown"), never IRQ 0.
 */
static void assign_slot_irqs(struct device *dev, const unsigned char irqs[4])
{
	const unsigned int slot = PCI_SLOT(dev->path.pci.devfn);

	for (; dev; dev = dev->sibling) {
		u8 pin, irq;

		if (dev->path.type != DEVICE_PATH_PCI ||
		    PCI_SLOT(dev->path.pci.devfn) != slot)
			break;
		if (!dev->enabled)
			continue;

		pin = pci_read_config8(dev, PCI_INTERRUPT_PIN);
		if (pin < 1 || pin > 4)
			continue;

		irq = irqs[pin - 1];
		if (irq) {
			pci_write_config8(dev, PCI_INTERRUPT_LINE, irq);
			i8259_configure_irq_trigger(irq, IRQ_LEVEL_TRIGGERED);
			printk(BIOS_DEBUG, "%s INT%c -> IRQ%d\n", dev_path(dev),
			       'A' + pin - 1, irq);
		} else {
			pci_write_config8(dev, PCI_INTERRUPT_LINE, 0xff);
		}
	}
}

static void assign_pci_irqs(void)
{
	const struct irq_routing_table *rt = &intel_irq_routing_table;
	const struct device *router = pcidev_on_root(0x02, 0);
	int i, pin;

	if (!router) {
		printk(BIOS_ERR, "PIIX4 not found, PCI IRQs not assigned\n");
		return;
	}

	for (i = 0; i < CONFIG_IRQ_SLOT_COUNT; i++) {
		const struct irq_info *slot = &rt->slots[i];
		struct device *dev;
		unsigned char irqs[4] = { 0, 0, 0, 0 };

		dev = (struct device *)pcidev_path_on_bus(slot->bus, slot->devfn);
		if (!dev)
			continue;

		for (pin = 0; pin < 4; pin++) {
			u8 link = slot->irq[pin].link;
			u8 route;

			if (link < PIRQRC_A || link > PIRQRC_D)
				continue;
			route = pci_read_config8(router, link);
			if (route & 0x80)	/* Routing disabled */
				continue;
			irqs[pin] = route & 0x0f;
		}
		assign_slot_irqs(dev, irqs);
	}
}

/*
 * Standard PC CMOS floppy information. Operating systems and DOS-era
 * drivers (Linux floppy driver, Windows 9x) read the drive types from CMOS
 * 0x10 and the drive count from the equipment byte 0x14; coreboot never
 * set them, SeaBIOS takes its own copy from CBFS (etc/floppy0).
 * Drive A: 1.44 MB 3.5" (type 4), no drive B; none when the CMOS option
 * floppy turns the controller off. Keeps the standard CMOS
 * checksum (bytes 0x10-0x2d, stored at 0x2e/0x2f) valid.
 */
#define CMOS_FLOPPY_TYPES	0x10
#define CMOS_EQUIPMENT		0x14
#define CMOS_STD_CKS_HI		0x2e
#define CMOS_STD_CKS_LO		0x2f

static void cmos_set_floppy(void)
{
	const bool fdc = board_floppy_enabled();
	u16 sum = 0;
	u8 eq;
	int i;

	cmos_write(fdc ? 0x40 : 0x00, CMOS_FLOPPY_TYPES);

	eq = cmos_read(CMOS_EQUIPMENT);
	if (fdc)
		eq |= 0x01;	/* Floppy drive(s) installed */
	else
		eq &= ~0x01;
	eq |= 0x02;		/* Math coprocessor present */
	eq &= ~0xc0;		/* Bits 7:6 = 0: one floppy drive */
	eq &= ~0x30;		/* Bits 5:4 = 0: EGA/VGA (option ROM) */
	cmos_write(eq, CMOS_EQUIPMENT);

	for (i = 0x10; i <= 0x2d; i++)
		sum += cmos_read(i);
	cmos_write(sum >> 8, CMOS_STD_CKS_HI);
	cmos_write(sum & 0xff, CMOS_STD_CKS_LO);

	printk(BIOS_DEBUG, "CMOS: floppy A %s, equipment 0x%02x\n",
	       fdc ? "1.44 MB" : "none (controller off)", eq);
}

/*
 * Onboard S3 Trio3D on the AGP bus (01:01.0, behind the 440BX AGP bridge
 * 00:01.0). CMOS option onboard_vga: Auto (default) turns it off when a
 * graphics card sits in a PCI slot, Enable keeps both, Disable turns it off,
 * Primary keeps both with the S3 as the primary display. With both on, a
 * card is primary (the S3 is a devicetree device: onboard), and only the
 * primary's video BIOS runs.
 *
 * The 440BX cannot hide device 1 from software (PMCR AGP_DIS is a read-only
 * hardware strap), so "off" leaves the AGP bridge unconfigured: decoding
 * off and secondary/subordinate bus numbers 0, so no configuration cycle
 * reaches bus 1 and operating systems that keep the BIOS bus numbers
 * (Windows 98) do not see the S3.
 */
enum { ONBOARD_VGA_AUTO, ONBOARD_VGA_ENABLE, ONBOARD_VGA_DISABLE,
       ONBOARD_VGA_PRIMARY };

static unsigned int onboard_vga_mode(void)
{
	return get_uint_option("onboard_vga", ONBOARD_VGA_AUTO);
}

bool mainboard_onboard_vga_is_primary(void)
{
	return onboard_vga_mode() == ONBOARD_VGA_PRIMARY;
}

/*
 * The default PCI operations without the subsystem ID write that coreboot
 * does for devicetree devices: the S3 reports 0000:0000, as under the IBM
 * BIOS, and a new ID would give Windows 98 a new device.
 */
struct device_operations onboard_s3_ops = {
	.read_resources   = pci_dev_read_resources,
	.set_resources    = pci_dev_set_resources,
	.enable_resources = pci_dev_enable_resources,
	.init             = pci_dev_init,
};

static bool pci_slot_vga_present(void)
{
	unsigned int slot, fn;

	for (slot = 2; slot < 32; slot++) {
		for (fn = 0; fn < 8; fn++) {
			const pci_devfn_t d = PCI_DEV(0, slot, fn);
			const u32 id = pci_s_read_config32(d, PCI_VENDOR_ID);
			if (id == 0xffffffff || id == 0) {
				if (!fn)
					break;
				continue;
			}
			if ((pci_s_read_config32(d, PCI_CLASS_REVISION) >> 16)
			    == PCI_CLASS_DISPLAY_VGA) {
				printk(BIOS_INFO, "Onboard VGA: graphics card at 00:%02x.%x\n",
				       slot, fn);
				return true;
			}
			if (!fn && !(pci_s_read_config8(d, PCI_HEADER_TYPE) & 0x80))
				break;
		}
	}
	return false;
}

static void onboard_vga_select(void)
{
	struct device *agp = pcidev_on_root(1, 0);
	const unsigned int mode = onboard_vga_mode();
	bool off = mode == ONBOARD_VGA_DISABLE
		|| (mode == ONBOARD_VGA_AUTO && pci_slot_vga_present());

	printk(BIOS_INFO, "Onboard VGA (S3 on AGP): %s (option %u)\n",
	       off ? "off" : mode == ONBOARD_VGA_PRIMARY ? "primary" : "on",
	       mode);
	if (!off)
		return;
	if (agp) {
		agp->enabled = 0;
		/* The device init pass also walks the children of a
		   disabled bridge. */
		struct device *s3 = pcidev_path_behind(agp->link_list,
						       PCI_DEVFN(1, 0));
		if (s3)
			s3->enabled = 0;
	}
	const pci_devfn_t bridge = PCI_DEV(0, 1, 0);
	pci_s_write_config16(bridge, PCI_COMMAND, 0);
	pci_s_write_config16(bridge, PCI_BRIDGE_CONTROL, 0);
	pci_s_write_config8(bridge, PCI_SUBORDINATE_BUS, 0);
	pci_s_write_config8(bridge, PCI_SECONDARY_BUS, 0);
}

/*
 * Latency timer of every PCI device and bridge (pci_dev_set_resources()),
 * from CMOS pci_latency_timer. Value 0 is coreboot's default of 64 PCI
 * clocks; bits 2:0 of the register are reserved (82443BX 3.3.8), so 248
 * is the largest count.
 */
u8 pci_latency_timer(void)
{
	static const u8 clocks[8] = { 64, 96, 128, 160, 192, 224, 248, 32 };

	return clocks[get_uint_option("pci_latency_timer", 0) & 7];
}

/*
 * NMI sources (port 61h): PCI SERR# masked, IOCHK# from CMOS option nmi.
 * The option also sets the NMI enable bit of port 70h, but that bit does
 * not stay: every later CMOS access (coreboot, SeaBIOS, the OS) writes
 * port 70h again. Runs right before the PIIX4's isa_init().
 */
static void nmi_setup(void *unused)
{
	const bool nmi = get_uint_option("nmi", 1);
	u8 reg8;

	reg8 = inb(0x61);
	reg8 &= 0x0f;		/* Higher nibble must be 0 */
	if (nmi)
		reg8 &= ~(1 << 3);	/* IOCHK# NMI enable */
	else
		reg8 |= (1 << 3);	/* IOCHK# NMI disable */
	reg8 |= (1 << 2);	/* PCI SERR# NMI disable */
	outb(reg8, 0x61);

	reg8 = inb(0x70);
	if (nmi) {
		printk(BIOS_INFO, "NMI sources enabled.\n");
		reg8 &= ~(1 << 7);	/* Set NMI. */
	} else {
		printk(BIOS_INFO, "NMI sources disabled.\n");
		reg8 |= (1 << 7);	/* Disable NMI. */
	}
	outb(reg8, 0x70);
}

BOOT_STATE_INIT_ENTRY(BS_DEV_INIT, BS_ON_ENTRY, nmi_setup, NULL);

static void mainboard_enable(struct device *dev)
{
	onboard_vga_select();
	board_devices_from_cmos();
	dev->ops->acpi_fill_ssdt = board_fill_ssdt;
}

static void mainboard_final(void *chip_info)
{
	assign_pci_irqs();
	cmos_set_floppy();
}

struct chip_operations mainboard_ops = {
	.enable_dev = mainboard_enable,
	.final = mainboard_final
};
