/* SPDX-License-Identifier: GPL-2.0-only */

/*
 * Onboard devices of the IBM 300GL set from CMOS options, and the device
 * lists the operating systems read, built at boot from the same settings:
 * the PnP BIOS system device nodes (Windows 9x, handed to SeaBIOS in CBMEM)
 * and the ACPI devices of the Super I/O (SSDT).
 */

#include <acpi/acpigen.h>
#include <arch/cpu.h>
#include <arch/io.h>
#include <arch/pirq_routing.h>
#include <bootstate.h>
#include <cbmem.h>
#include <console/console.h>
#include <cpu/intel/l2_cache.h>
#include <cpu/x86/cache.h>
#include <cpu/x86/msr.h>
#include <device/device.h>
#include <device/pci.h>
#include <device/pnp.h>
#include <option.h>
#include <pc80/i8259.h>
#include <southbridge/intel/i82371eb/chip.h>
#include <southbridge/intel/i82371eb/i82371eb.h>
#include <string.h>

#include "board.h"

#define SIO_PORT	0x370
/* FDC37C67x logical devices */
#define SIO_FDC		0
#define SIO_PP		3
#define SIO_SP1		4
#define SIO_SP2		5
#define SIO_KBC		7

static struct device *sio_dev(u8 ldn)
{
	return (struct device *)dev_find_slot_pnp(SIO_PORT, ldn);
}

static void set_res(struct device *dev, unsigned int index, u16 base)
{
	struct resource *res = dev ? probe_resource(dev, index) : NULL;

	if (res)
		res->base = base;
}

static u16 res_base(struct device *dev, unsigned int index, u16 none)
{
	struct resource *res = probe_resource(dev, index);

	return res ? res->base : none;
}

static void sio_write_ld(u8 ld, u8 reg, u8 val)
{
	outb(0x55, SIO_PORT);		/* Enter configuration mode */
	outb(0x07, SIO_PORT);
	outb(ld, SIO_PORT + 1);
	outb(reg, SIO_PORT);
	outb(val, SIO_PORT + 1);
	outb(0xaa, SIO_PORT);		/* Exit configuration mode */
}

/* Serial ports: values of serial_a / serial_b, base and IRQ. */
struct com_choice {
	u16 base;
	u8 irq;
};

static const struct com_choice com_a[] = {
	{ 0x3f8, 4 }, { 0x2f8, 3 }, { 0x3e8, 4 }, { 0x2e8, 3 },
};
static const struct com_choice com_b[] = {
	{ 0x2f8, 3 }, { 0x3f8, 4 }, { 0x3e8, 4 }, { 0x2e8, 3 },
};

static u16 serial_option(u8 ldn, const char *name, const struct com_choice *c,
			 u16 taken)
{
	struct device *dev = sio_dev(ldn);
	unsigned int v = get_uint_option(name, 0);

	if (!dev)
		return 0;
	if (v >= 4 || c[v].base == taken) {
		if (v < 4)
			printk(BIOS_WARNING, "%s: 0x%x already used, port off\n",
			       name, c[v].base);
		dev->enabled = 0;
		return 0;
	}
	set_res(dev, PNP_IDX_IO0, c[v].base);
	set_res(dev, PNP_IDX_IRQ0, c[v].irq);
	printk(BIOS_INFO, "%s: 0x%x IRQ %d\n", name, c[v].base, c[v].irq);
	return c[v].base;
}

/*
 * Parallel port mode, FDC37C67x LD3 register F0h bits 2:0 (datasheet
 * table 60). Value 0 = ECP, as the IBM BIOS. Bits 6:3 = ECP FIFO threshold 7.
 */
static const u8 lpt_modes[] = { 0x2, 0x3, 0x1, 0x0, 0x4 };
enum { LPT_ECP, LPT_ECP_EPP, LPT_EPP, LPT_BIDIR, LPT_SPP };

static unsigned int lpt_mode(void)
{
	unsigned int m = get_uint_option("parallel_mode", LPT_ECP);

	return m < ARRAY_SIZE(lpt_modes) ? m : LPT_ECP;
}

static void parallel_option(void)
{
	static const u16 bases[] = { 0x378, 0x278, 0x3bc };
	static const u8 irqs[] = { 7, 5, 0 };
	static const u8 dmas[] = { 3, 1, 4 };	/* 4 = no DMA channel */
	struct device *dev = sio_dev(SIO_PP);
	unsigned int v = get_uint_option("parallel", 0);
	unsigned int irq = get_uint_option("parallel_irq", 0);
	unsigned int dma = get_uint_option("parallel_dma", 0);
	unsigned int mode = lpt_mode();

	if (!dev)
		return;
	if (v >= ARRAY_SIZE(bases)) {
		dev->enabled = 0;
		printk(BIOS_INFO, "parallel: off\n");
		return;
	}
	if (irq >= ARRAY_SIZE(irqs))
		irq = 0;
	if (dma >= ARRAY_SIZE(dmas))
		dma = 0;
	set_res(dev, PNP_IDX_IO0, bases[v]);
	set_res(dev, PNP_IDX_IRQ0, irqs[irq]);
	set_res(dev, PNP_IDX_DRQ0, dmas[dma]);
	sio_write_ld(SIO_PP, 0xf0, 0x38 | lpt_modes[mode]);
	printk(BIOS_INFO, "parallel: 0x%x IRQ %d DMA %d mode %u\n",
	       bases[v], irqs[irq], dmas[dma], mode);
}

/* Enable/Disable options: value 0 = Enable (the board's default). */
static bool on(const char *name)
{
	return get_uint_option(name, 0) == 0;
}

/*
 * Called from the mainboard's enable_dev, before the PCI and Super I/O
 * devices are scanned: the devicetree entries still decide everything.
 */
void board_devices_from_cmos(void)
{
	struct device *isa = pcidev_on_root(2, 0);
	struct southbridge_intel_i82371eb_config *sb =
		isa ? (struct southbridge_intel_i82371eb_config *)isa->chip_info : NULL;

	u16 com1 = serial_option(SIO_SP1, "serial_a", com_a, 0);
	serial_option(SIO_SP2, "serial_b", com_b, com1);
	parallel_option();

	if (!on("floppy")) {
		struct device *fdc = sio_dev(SIO_FDC);
		if (fdc)
			fdc->enabled = 0;
		printk(BIOS_INFO, "floppy controller: off\n");
	}

	if (!on("ps2_mouse")) {
		/* No IRQ 12 from the keyboard controller, IRQ 12 free for ISA */
		set_res(sio_dev(SIO_KBC), PNP_IDX_IRQ1, 0);
		if (sb)
			sb->mousefunction_enable = 0;
		printk(BIOS_INFO, "PS/2 mouse: off\n");
	}

	if (sb) {
		sb->ide0_enable = on("ide_primary");
		sb->ide1_enable = on("ide_secondary");
	}
}

bool board_floppy_enabled(void)
{
	struct device *fdc = sio_dev(SIO_FDC);

	return fdc && fdc->enabled;
}

/****************************************************************
 * Super I/O devices as the operating systems see them
 ****************************************************************/

struct io_range {
	u16 base;
	u8 len;
};

struct board_dev {
	const char *hid;
	u8 type[3];			/* PnP BIOS device type code */
	const char *acpi;		/* ACPI name for the SSDT, or NULL */
	u8 uid;
	u8 nio;
	struct io_range io[11];
	s8 irq;				/* -1: none */
	s8 dma;				/* -1: none */
	u8 nmem;
	struct { u32 base, len; bool rw; } mem[2];
};

#define MAX_SIO_DEVS	6

/* The Super I/O functions that are on, with their current resources. */
static int sio_devices(struct board_dev *d)
{
	struct device *dev;
	int n = 0;

	dev = sio_dev(SIO_KBC);
	if (dev && dev->enabled && res_base(dev, PNP_IDX_IRQ1, 0)) {
		d[n] = (struct board_dev){ "PNP0F13", { 0x09, 0x02, 0x00 }, "PS2M",
			0, 0, {}, res_base(dev, PNP_IDX_IRQ1, 12), -1 };
		n++;
	}

	dev = sio_dev(SIO_FDC);
	if (dev && dev->enabled) {
		u16 b = res_base(dev, PNP_IDX_IO0, 0x3f0);
		d[n] = (struct board_dev){ "PNP0700", { 0x01, 0x02, 0x00 }, "FDC0",
			0, 2, { { b, 6 }, { b + 7, 1 } },
			res_base(dev, PNP_IDX_IRQ0, 6), res_base(dev, PNP_IDX_DRQ0, 2) };
		n++;
	}

	for (int i = 0; i < 2; i++) {
		dev = sio_dev(i ? SIO_SP2 : SIO_SP1);
		if (!dev || !dev->enabled)
			continue;
		d[n] = (struct board_dev){ "PNP0501", { 0x07, 0x00, 0x02 },
			i ? "UAR2" : "UAR1", i + 1, 1,
			{ { res_base(dev, PNP_IDX_IO0, 0), 8 } },
			res_base(dev, PNP_IDX_IRQ0, 0), -1 };
		n++;
	}

	dev = sio_dev(SIO_PP);
	if (dev && dev->enabled) {
		const unsigned int mode = lpt_mode();
		const bool ecp = mode == LPT_ECP || mode == LPT_ECP_EPP;
		u16 b = res_base(dev, PNP_IDX_IO0, 0x378);
		u8 len = b == 0x3bc ? 4 : 8;	/* 3BCh: no EPP registers */
		int irq = res_base(dev, PNP_IDX_IRQ0, 0);
		int dma = res_base(dev, PNP_IDX_DRQ0, 4);

		d[n] = (struct board_dev){ ecp ? "PNP0401" : "PNP0400",
			{ 0x07, 0x01, ecp ? 0x02 : 0x00 }, "LPT0", 0,
			ecp ? 2 : 1, { { b, len }, { b + 0x400, len } },
			irq ? irq : -1, ecp && dma < 4 ? dma : -1 };
		n++;
	}
	return n;
}

/****************************************************************
 * PCI interrupt routing
 ****************************************************************/

/*
 * PIRQA-D are given IRQs at boot, as PC BIOSes of the time do (Award on a
 * 440BX: only the lines a device uses, kept off the ISA IRQs), instead of
 * IBM's fixed 9/10/11/5: IRQ 5 and 7 stay free for ISA cards and the
 * parallel port. A line no device uses stays off. Candidates: 11, 10, 12
 * (only without the PS/2 mouse), 9 (shared with the ACPI SCI); each used
 * line goes to the least loaded one. Only the IRQs PCI gets are level
 * triggered (9 stays level for the SCI). isa_init() programs the PIIX4
 * from the devicetree values set here; mainboard_final() then writes the
 * Interrupt Line registers from the PIIX4.
 */
static const struct irq_info *pir_slot(unsigned int bus, unsigned int devfn)
{
	const struct irq_routing_table *rt = &intel_irq_routing_table;

	for (int i = 0; i < CONFIG_IRQ_SLOT_COUNT; i++)
		if (rt->slots[i].bus == bus
		    && PCI_SLOT(rt->slots[i].devfn) == PCI_SLOT(devfn))
			return &rt->slots[i];
	return NULL;
}

static void route_pci_irqs(void *unused)
{
	struct device *isa = pcidev_on_root(2, 0);
	struct southbridge_intel_i82371eb_config *sb =
		isa ? (struct southbridge_intel_i82371eb_config *)isa->chip_info : NULL;
	struct board_dev sio[MAX_SIO_DEVS];
	unsigned int users[4] = { 0 }, load[16] = { 0 };
	u8 pool[4], irq[4] = { 0 };
	int npool = 0, nsio, i, j;
	struct device *dev;

	if (!sb)
		return;

	/* Lines in use: every enabled PCI function with an interrupt pin. */
	for (dev = all_devices; dev; dev = dev->next) {
		const struct irq_info *s;
		u8 pin, link;

		if (dev->path.type != DEVICE_PATH_PCI || !dev->enabled || !dev->bus)
			continue;
		pin = pci_read_config8(dev, PCI_INTERRUPT_PIN);
		if (pin < 1 || pin > 4)
			continue;
		s = pir_slot(dev->bus->secondary, dev->path.pci.devfn);
		if (!s)
			continue;
		link = s->irq[pin - 1].link;
		if (link >= PIRQRC_A && link <= PIRQRC_D)
			users[link - PIRQRC_A]++;
	}

	/* Candidate IRQs, minus those of the onboard ISA devices. */
	static const u8 candidates[] = { 11, 10, 12, 9 };
	nsio = sio_devices(sio);
	for (i = 0; i < ARRAY_SIZE(candidates); i++) {
		bool taken = false;

		if (candidates[i] == 12 && res_base(sio_dev(SIO_KBC), PNP_IDX_IRQ1, 12))
			continue;	/* PS/2 mouse on */
		for (j = 0; j < nsio; j++)
			taken |= sio[j].irq == candidates[i];
		if (!taken)
			pool[npool++] = candidates[i];
	}

	for (i = 0; i < 4 && npool; i++) {
		int best = 0;

		if (!users[i])
			continue;
		for (j = 1; j < npool; j++)
			if (load[pool[j]] < load[pool[best]])
				best = j;
		irq[i] = pool[best];
		load[irq[i]] += users[i];
	}

	sb->pirqa_routing = irq[0];
	sb->pirqb_routing = irq[1];
	sb->pirqc_routing = irq[2];
	sb->pirqd_routing = irq[3];
	for (i = 0; i < 4; i++) {
		if (!irq[i])	/* route_pirq() leaves unrouted lines alone */
			pci_write_config8(isa, PIRQRC_A + i, 0x80);
		printk(BIOS_INFO, "PIRQ%c: %d device(s), IRQ %d\n", 'A' + i,
		       users[i], irq[i]);
	}

	/* Edge for every candidate (and 5) PCI does not get, except 9. */
	static const u8 isa_irqs[] = { 5, 10, 11, 12 };
	for (i = 0; i < ARRAY_SIZE(isa_irqs); i++)
		if (!load[isa_irqs[i]])
			i8259_configure_irq_trigger(isa_irqs[i], IRQ_EDGE_TRIGGERED);
}

BOOT_STATE_INIT_ENTRY(BS_DEV_INIT, BS_ON_ENTRY, route_pci_irqs, NULL);

/****************************************************************
 * PnP BIOS system device nodes (CBMEM, read by SeaBIOS)
 ****************************************************************/

/*
 * Devices of the IBM BIOS PnP list (as recorded by Windows 98) and its
 * ACPI tables, with the resources of this port: Super I/O configuration
 * port 0x370, PIIX4 PM I/O and SMBus blocks at the Kconfig bases (the
 * IBM addresses 0xfd00 and 0xfe00).
 */
static const struct board_dev system_devs[] = {
	{ "PNP0000", { 0x08, 0x00, 0x01 }, NULL, 0, 2,
	  { { 0x20, 2 }, { 0xa0, 2 } }, 2, -1 },
	{ "PNP0200", { 0x08, 0x01, 0x01 }, NULL, 0, 3,
	  { { 0x00, 16 }, { 0x81, 15 }, { 0xc0, 32 } }, -1, 4 },
	{ "PNP0100", { 0x08, 0x02, 0x01 }, NULL, 0, 1, { { 0x40, 4 } }, 0, -1 },
	{ "PNP0B00", { 0x08, 0x03, 0x01 }, NULL, 0, 1, { { 0x70, 2 } }, 8, -1 },
	{ "PNP0303", { 0x09, 0x00, 0x00 }, NULL, 0, 2,
	  { { 0x60, 1 }, { 0x64, 1 } }, 1, -1 },
	{ "PNP0800", { 0x08, 0x80, 0x00 }, NULL, 0, 1, { { 0x61, 1 } }, -1, -1 },
	{ "PNP0C04", { 0x0b, 0x80, 0x00 }, NULL, 0, 1, { { 0xf0, 16 } }, 13, -1 },
	{ "PNP0A03", { 0x06, 0x00, 0x00 }, NULL, 0, 1, { { 0xcf8, 8 } }, -1, -1 },
	/* Motherboard resources: ELCR, PIIX4 PM I/O, SMBus, Super I/O config */
	{ "PNP0C02", { 0x08, 0x80, 0x00 }, NULL, 0, 4,
	  { { 0x4d0, 2 }, { DEFAULT_PMBASE, 0x40 }, { SMBUS_IO_BASE, 0x10 },
	    { SIO_PORT, 2 } },
	  -1, -1 },
	/*
	 * Other ports decoded by the PIIX4: DMA page register aliases,
	 * extended CMOS, POST code, port 92h, the rest of the PIC and PIT.
	 */
	{ "PNP0C02", { 0x08, 0x80, 0x00 }, NULL, 0, 11,
	  { { 0x10, 16 }, { 0x22, 30 }, { 0x50, 4 }, { 0x62, 2 }, { 0x65, 11 },
	    { 0x72, 2 }, { 0x74, 12 }, { 0x80, 1 }, { 0x91, 3 }, { 0xa2, 30 },
	    { 0xe0, 16 } }, -1, -1 },
	/* BIOS area (SeaBIOS code and runtime data) and the flash chip */
	{ "PNP0C01", { 0x05, 0x00, 0x00 }, NULL, 0, 0, {}, -1, -1, 2,
	  { { 0xe0000, 0x20000, false }, { 0xfffc0000, 0x40000, false } } },
};

static u8 *put16(u8 *p, u16 v)
{
	*p++ = v;
	*p++ = v >> 8;
	return p;
}

static u8 *put32(u8 *p, u32 v)
{
	return put16(put16(p, v), v >> 16);
}

/* Compressed EISA ID ("PNP0501"), as in ISA PnP and the PnP BIOS. */
static u8 *put_eisa_id(u8 *p, const char *s)
{
	u16 v = ((s[0] - 64) << 10) | ((s[1] - 64) << 5) | (s[2] - 64);
	u16 n = 0;

	for (int i = 3; i < 7; i++)
		n = (n << 4) | (s[i] <= '9' ? s[i] - '0' : (s[i] | 0x20) - 'a' + 10);
	*p++ = v >> 8;
	*p++ = v;
	*p++ = n >> 8;
	*p++ = n;
	return p;
}

#define PNP_NODE_MAX	(12 + 11 * 8 + 3 + 3 + 2 * 12 + 6)

/* One PnP BIOS 1.0a node: static (cannot be disabled or configured). */
static int pnp_node(u8 *buf, const struct board_dev *d)
{
	u8 *p = buf + 3;		/* u16 size, u8 handle (SeaBIOS) */
	int i;

	p = put_eisa_id(p, d->hid);
	memcpy(p, d->type, 3);
	p += 3;
	p = put16(p, 0x0003);
	for (i = 0; i < d->nio; i++) {
		*p++ = 0x47;		/* I/O port, 16-bit decode, fixed base */
		*p++ = 0x01;
		p = put16(p, d->io[i].base);
		p = put16(p, d->io[i].base);
		*p++ = 1;
		*p++ = d->io[i].len;
	}
	if (d->irq >= 0) {
		*p++ = 0x22;
		p = put16(p, 1 << d->irq);
	}
	if (d->dma >= 0) {
		*p++ = 0x2a;
		*p++ = 1 << d->dma;
		*p++ = 0x00;
	}
	for (i = 0; i < d->nmem; i++) {
		*p++ = 0x86;		/* 32-bit fixed memory range */
		p = put16(p, 9);
		*p++ = d->mem[i].rw ? 1 : 0;
		p = put32(p, d->mem[i].base);
		p = put32(p, d->mem[i].len);
	}
	for (i = 0; i < 3; i++) {	/* allocated, possible, compatible IDs */
		*p++ = 0x79;
		*p++ = 0x00;
	}
	put16(buf, p - buf);
	buf[2] = 0;
	return p - buf;
}

static void write_pnpbios_nodes(void *unused)
{
	struct board_dev sio[MAX_SIO_DEVS];
	const int nsio = sio_devices(sio);
	const int count = ARRAY_SIZE(system_devs) + nsio;
	static u8 buf[(ARRAY_SIZE(system_devs) + MAX_SIO_DEVS) * PNP_NODE_MAX];
	int len = 0, i;
	void *dst;

	for (i = 0; i < ARRAY_SIZE(system_devs); i++)
		len += pnp_node(buf + len, &system_devs[i]);
	for (i = 0; i < nsio; i++)
		len += pnp_node(buf + len, &sio[i]);

	dst = cbmem_add(CBMEM_ID_PNPBIOS, len);
	if (!dst) {
		printk(BIOS_ERR, "PnP BIOS nodes: no CBMEM space\n");
		return;
	}
	memcpy(dst, buf, len);
	printk(BIOS_INFO, "PnP BIOS: %d device nodes, %d bytes\n", count, len);
}

BOOT_STATE_INIT_ENTRY(BS_WRITE_TABLES, BS_ON_ENTRY, write_pnpbios_nodes, NULL);

/****************************************************************
 * ACPI: the Super I/O devices (SSDT)
 ****************************************************************/

void board_fill_ssdt(const struct device *unused)
{
	struct board_dev sio[MAX_SIO_DEVS];
	const int n = sio_devices(sio);

	acpigen_write_scope("\\_SB.PCI0.PX40");
	for (int i = 0; i < n; i++) {
		const struct board_dev *d = &sio[i];

		acpigen_write_device(d->acpi);
		acpigen_write_name_string("_HID", d->hid);
		if (d->uid)
			acpigen_write_name_byte("_UID", d->uid);
		acpigen_write_name("_CRS");
		acpigen_write_resourcetemplate_header();
		for (int j = 0; j < d->nio; j++)
			acpigen_write_io16(d->io[j].base, d->io[j].base, 1,
					   d->io[j].len, 1);
		if (d->irq >= 0)
			acpigen_write_irq(1 << d->irq);
		if (d->dma >= 0) {
			acpigen_emit_byte(0x2a);	/* DMA, 8-bit, compatible */
			acpigen_emit_byte(1 << d->dma);
			acpigen_emit_byte(0x00);
		}
		acpigen_write_resourcetemplate_footer();
		acpigen_write_device_end();
	}
	acpigen_write_scope_end();
}

/****************************************************************
 * CPU L2 cache (l2_cache)
 ****************************************************************/

/*
 * l2_cache Disable clears the L2 enable bit of the Pentium II/III (Klamath
 * to Katmai) cartridge L2 controller (BBL_CR_CTL3). Applied right before
 * SeaBIOS starts, once it is loaded.
 */
static void cpu_cache_options(void *unused)
{
	const u32 sig = cpuid_eax(1);
	const unsigned int family = (sig >> 8) & 0xf, model = (sig >> 4) & 0xf;
	msr_t msr;

	if (on("l2_cache"))
		return;
	if (family != 6 || model < 3 || model > 7) {
		printk(BIOS_INFO, "CPU L2 cache: cannot be turned off on this CPU\n");
		return;
	}
	disable_cache();
	msr = rdmsr(BBL_CR_CTL3);
	msr.lo &= ~BBLCR3_L2_ENABLED;
	wrmsr(BBL_CR_CTL3, msr);
	wbinvd();
	enable_cache();
	printk(BIOS_INFO, "CPU L2 cache: off\n");
}

BOOT_STATE_INIT_ENTRY(BS_PAYLOAD_BOOT, BS_ON_ENTRY, cpu_cache_options, NULL);
