/* SPDX-License-Identifier: GPL-2.0-only */

#include <console/console.h>
#include <cpu/x86/mp.h>
#include <device/pci_ops.h>
#include <device/device.h>
#include <device/pci.h>
#include <device/pci_ids.h>
#include <stdint.h>
#include "i440bx.h"

static void northbridge_init(struct device *dev)
{
	printk(BIOS_SPEW, "Northbridge Init\n");
}

static struct device_operations northbridge_operations = {
	.read_resources   = pci_dev_read_resources,
	.set_resources    = pci_dev_set_resources,
	.enable_resources = pci_dev_enable_resources,
	.init             = northbridge_init,
};

static const struct pci_driver northbridge_driver __pci_driver = {
	.ops = &northbridge_operations,
	.vendor = PCI_VID_INTEL,
	.device = 0x7190,
};

/*
 * With VGA forwarding on (BCTRL[3], set_vga_bridge_bits() runs before the
 * allocator), the AGP bridge takes every I/O address whose A[9:0] are in
 * 3B0h-3BBh or 3C0h-3DFh: A[15:10] are not decoded (datasheet 3.4.21,
 * 4.2.1). Keep I/O allocations off these aliases (the allocator itself
 * only keeps 3B0h-3DFh free), or a PCI device there is unreachable: the
 * PIIX4 USB controller at FFC0h with the onboard VGA of an IBM 300GL.
 */
static void reserve_agp_vga_io_aliases(struct device *dev)
{
	const struct device *agp = pcidev_on_root(1, 0);
	unsigned int n;

	if (!agp || !agp->enabled || !agp->link_list ||
	    !(agp->link_list->bridge_ctrl & PCI_BRIDGE_CTL_VGA))
		return;

	for (n = 1; n < 64; n++)
		fixed_io_range_reserved(dev, 0x1000 + n, n * 0x400 + 0x3b0, 0x30);
	printk(BIOS_DEBUG, "AGP VGA: I/O aliases of 3B0h-3DFh reserved\n");
}

static void i440bx_domain_read_resources(struct device *dev)
{
	struct device *mc_dev;
	uint32_t pci_tolm;

	pci_domain_read_resources(dev);
	reserve_agp_vga_io_aliases(dev);

	pci_tolm = find_pci_tolm(dev->link_list);
	mc_dev = dev->link_list->children;
	if (mc_dev) {
		unsigned long tomk, tolmk;
		int idx;

		/* Figure out which areas are/should be occupied by RAM. The
		 * value of the highest DRB denotes the end of the physical
		 * memory (in units of 8MB).
		 */
		tomk = ((unsigned long)pci_read_config8(mc_dev, DRB7));

		/* Convert to KB. */
		tomk *= (8 * 1024);

		printk(BIOS_DEBUG, "Setting RAM size to %ld MB\n", tomk / 1024);

		/* Compute the top of low memory. */
		tolmk = pci_tolm / 1024;

		printk(BIOS_DEBUG, "Top of Low Memory: %ld KiB\n", tolmk);

		if (tolmk >= tomk) {
			/* The PCI hole does not overlap the memory. */
			tolmk = tomk;
		}

		/* Report the memory regions. */
		idx = 10;
		ram_range(dev, idx++, 0, 0xa0000);

		/*
		 * FDHC (68h) 15-16 MB hole, set by raminit: host cycles there
		 * go to PCI/ISA and the DRAM behind it is not remapped
		 * (datasheet 3.3.19), so it is no RAM.
		 */
		if ((pci_read_config8(mc_dev, FDHC) & 0xc0) == 0x80 &&
		    tolmk > 15 * KiB) {
			printk(BIOS_DEBUG, "Memory hole at 15-16 MB\n");
			ram_from_to(dev, idx++, 0xc0000, 15 * MiB);
			if (tolmk > 16 * KiB)
				ram_from_to(dev, idx++, 16 * MiB, tolmk * KiB);
		} else {
			ram_from_to(dev, idx++, 0xc0000, tolmk * KiB);
		}
	}
}

static struct device_operations pci_domain_ops = {
	.read_resources		= i440bx_domain_read_resources,
	.set_resources		= pci_domain_set_resources,
	.scan_bus		= pci_domain_scan_bus,
};

static int get_cpu_count(void)
{
	return CONFIG_MAX_CPUS;
}

static const struct mp_ops mp_ops = {
	.get_cpu_count = get_cpu_count,
};

void mp_init_cpus(struct bus *cpu_bus)
{
	/* TODO: Handle mp_init_with_smm failure? */
	mp_init_with_smm(cpu_bus, &mp_ops);
}

static struct device_operations cpu_bus_ops = {
	.read_resources   = noop_read_resources,
	.set_resources    = noop_set_resources,
	.init             = mp_cpu_bus_init,
};

static void enable_dev(struct device *dev)
{
	/* Set the operations if it is a special bus type */
	if (dev->path.type == DEVICE_PATH_DOMAIN) {
		dev->ops = &pci_domain_ops;
	}
	else if (dev->path.type == DEVICE_PATH_CPU_CLUSTER) {
		dev->ops = &cpu_bus_ops;
	}
}

struct chip_operations northbridge_intel_i440bx_ops = {
	CHIP_NAME("Intel 82443BX (440BX) Northbridge")
	.enable_dev = enable_dev,
};
