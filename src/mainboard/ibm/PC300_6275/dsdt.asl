/* SPDX-License-Identifier: GPL-2.0-only */

#include <southbridge/intel/i82371eb/i82371eb.h>
#include <acpi/acpi.h>

DefinitionBlock (
	"dsdt.aml",
	"DSDT",
	ACPI_DSDT_REV_2,
	OEM_ID,
	ACPI_TABLE_CREATOR,
	1
	) {

	#include <acpi/dsdt_top.asl>
	/* \_SB scope defining the main processor is generated in SSDT. */

	#include <arch/x86/acpi/post.asl>

	/*
	 * Sleep types, PIIX4 PMCNTRL.SUS_TYP (datasheet 7.2.3), as the IBM
	 * BIOS declares them:
	 * 5 = working, 4 = powered on suspend with context kept (S1),
	 * 0 = soft off (S4 and S5).
	 */
	Name (\_S0, Package () { 0x05, 0x00, 0x00, 0x00 })
	Name (\_S1, Package () { 0x04, 0x00, 0x00, 0x00 })
	Name (\_S4, Package () { 0x00, 0x00, 0x00, 0x00 })
	Name (\_S5, Package () { 0x00, 0x00, 0x00, 0x00 })

	/* Prepare To Sleep, Arg0 is the target S-state */
	Method (\_PTS, 1, NotSerialized) {
		/* Put out a POST code */
		DBG0 = Arg0 | 0xF0
	}

	Method (\_WAK, 1, NotSerialized) {
		Return (Package (0x02) { 0x00, 0x00 })
	}

	/* Root of the bus hierarchy */
	Scope (\_SB) {
		/* IRQ 9 too: route_pci_irqs() (devices.c) can give it to PCI */
		#define PCI_INTX_IRQS 3, 4, 5, 6, 7, 9, 10, 11, 12, 14, 15
		#include <southbridge/intel/i82371eb/acpi/intx.asl>

		PCI_INTX_DEV(LNKA, \_SB.PCI0.PX40.PIRA, 1)
		PCI_INTX_DEV(LNKB, \_SB.PCI0.PX40.PIRB, 2)
		PCI_INTX_DEV(LNKC, \_SB.PCI0.PX40.PIRC, 3)
		PCI_INTX_DEV(LNKD, \_SB.PCI0.PX40.PIRD, 4)

		/* Top PCI device */
		Device (PCI0) {
			Name (_HID, EisaId ("PNP0A03"))
			Name (_UID, 0x00)
			Name (_BBN, 0x00)

			/* PCI routing table, same entries as the IBM BIOS */
			Name (_PRT, Package () {
				/* AGP bridge (onboard video and AGP slot behind it) */
				Package (0x04) { 0x0001FFFF, 0, LNKA, 0 },
				Package (0x04) { 0x0001FFFF, 1, LNKB, 0 },

				/* PIIX4: INTA, and INTD for the USB controller */
				Package (0x04) { 0x0002FFFF, 0, LNKA, 0 },
				Package (0x04) { 0x0002FFFF, 3, LNKD, 0 },

				/* PCI slot 3 */
				Package (0x04) { 0x0010FFFF, 0, LNKC, 0 },
				Package (0x04) { 0x0010FFFF, 1, LNKD, 0 },
				Package (0x04) { 0x0010FFFF, 2, LNKA, 0 },
				Package (0x04) { 0x0010FFFF, 3, LNKB, 0 },

				/* PCI slot 2 */
				Package (0x04) { 0x0012FFFF, 0, LNKB, 0 },
				Package (0x04) { 0x0012FFFF, 1, LNKC, 0 },
				Package (0x04) { 0x0012FFFF, 2, LNKD, 0 },
				Package (0x04) { 0x0012FFFF, 3, LNKA, 0 },

				/* PCI slot 1 */
				Package (0x04) { 0x0014FFFF, 0, LNKA, 0 },
				Package (0x04) { 0x0014FFFF, 1, LNKB, 0 },
				Package (0x04) { 0x0014FFFF, 2, LNKC, 0 },
				Package (0x04) { 0x0014FFFF, 3, LNKD, 0 },
			})
			#include <northbridge/intel/i440bx/acpi/sb_pci0_crs.asl>
			#include <mainboard/ibm/PC300_6275/i82371eb.asl>
		}
	}
}
