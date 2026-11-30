/* SPDX-License-Identifier: GPL-2.0-only */

#include <southbridge/intel/i82371eb/i82371eb.h>

/* Intel 82371AB/EB (PIIX4) functions and the legacy devices behind them. */

/* Device 2, function 0: PCI/ISA bridge */
Device (PX40)
{
	Name (_ADR, 0x00020000)
	OperationRegion (PIRQ, PCI_Config, 0x60, 0x04)
	Field (PIRQ, ByteAcc, NoLock, Preserve)
	{
		PIRA,   8,
		PIRB,   8,
		PIRC,   8,
		PIRD,   8
	}

	/* 8259-compatible programmable interrupt controller */
	Device (PIC)
	{
		Name (_HID, EisaId ("PNP0000"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x0020, 0x0020, 0x01, 0x02)
			IO (Decode16, 0x00A0, 0x00A0, 0x01, 0x02)
			IRQNoFlags () {2}
		})
	}

	/* PC-class DMA controller */
	Device (DMA1)
	{
		Name (_HID, EisaId ("PNP0200"))
		Name (_CRS, ResourceTemplate () {
			DMA (Compatibility, BusMaster, Transfer8) {4}
			IO (Decode16, 0x0000, 0x0000, 0x01, 0x10)
			IO (Decode16, 0x0080, 0x0080, 0x01, 0x11)
			IO (Decode16, 0x0094, 0x0094, 0x01, 0x0C)
			IO (Decode16, 0x00C0, 0x00C0, 0x01, 0x20)
		})
	}

	/* PC-class system timer */
	Device (TMR)
	{
		Name (_HID, EisaId ("PNP0100"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x0040, 0x0040, 0x01, 0x04)
			IRQNoFlags () {0}
		})
	}

	/* AT real-time clock */
	Device (RTC)
	{
		Name (_HID, EisaId ("PNP0B00"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x0070, 0x0070, 0x01, 0x04)
			IRQNoFlags () {8}
		})
	}

	Device (SPKR)
	{
		Name (_HID, EisaId ("PNP0800"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x0061, 0x0061, 0x01, 0x01)
		})
	}

	/* x87-compatible floating point unit (FERR# -> IRQ13 enabled in XBCS) */
	Device (COPR)
	{
		Name (_HID, EisaId ("PNP0C04"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x00F0, 0x00F0, 0x01, 0x10)
			IRQNoFlags () {13}
		})
	}

	/*
	 * Motherboard resources not owned by another device: ELCR, PIIX4
	 * power management and SMBus blocks, Super I/O configuration port.
	 * Same set as the IBM BIOS.
	 */
	Device (SYSR)
	{
		Name (_HID, EisaId ("PNP0C02"))
		Name (_UID, 0x01)
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x04D0, 0x04D0, 0x01, 0x02)
			IO (Decode16, DEFAULT_PMBASE, DEFAULT_PMBASE, 0x01, 0x40)
			IO (Decode16, SMBUS_IO_BASE, SMBUS_IO_BASE, 0x01, 0x10)
			IO (Decode16, 0x0370, 0x0370, 0x01, 0x02)
		})
	}

	/*
	 * SMSC FDC37C67x Super I/O: the keyboard is always on; the floppy
	 * controller, PS/2 mouse, serial and parallel ports follow the CMOS
	 * options and are described in the SSDT (devices.c).
	 */
	Device (PS2K)
	{
		Name (_HID, EisaId ("PNP0303"))
		Name (_CID, EisaId ("PNP030B"))
		Name (_CRS, ResourceTemplate () {
			IO (Decode16, 0x0060, 0x0060, 0x01, 0x01)
			IO (Decode16, 0x0064, 0x0064, 0x01, 0x01)
			IRQNoFlags () {1}
		})
	}
}

/* Device 2, function 1: IDE controller (legacy mode, resources from PCI) */
Device (PX41)
{
	Name (_ADR, 0x00020001)
}

/* Device 2, function 2: USB controller */
Device (PX42)
{
	Name (_ADR, 0x00020002)
}

/* Device 2, function 3: power management (resources claimed in SYSR) */
Device (PX43)
{
	Name (_ADR, 0x00020003)
}

/* System board memory: BIOS shadow areas and the flash chip, as IBM */
Device (ROM)
{
	Name (_HID, EisaId ("PNP0C01"))
	Name (_UID, 0x02)
	Name (_CRS, ResourceTemplate () {
		Memory32Fixed (ReadOnly, 0x000E0000, 0x00020000)
		Memory32Fixed (ReadOnly, 0xFFFC0000, 0x00040000)
	})
}
