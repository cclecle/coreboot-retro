/* SPDX-License-Identifier: GPL-2.0-or-later */

#include <arch/io.h>
#include <bootblock_common.h>
#include <superio/smsc/smscsuperio/smscsuperio.h>

#define SIO_PORT	0x370
#define SERIAL_DEV	PNP_DEV(SIO_PORT, SMSCSUPERIO_SP1)

static void sio_write(u8 reg, u8 val)
{
	outb(reg, SIO_PORT);
	outb(val, SIO_PORT + 1);
}

static void sio_write_ld(u8 ld, u8 reg, u8 val)
{
	sio_write(0x07, ld);
	sio_write(reg, val);
}

/*
 * SMSC FDC37C67x settings the IBM BIOS makes and that differ from the
 * chip's reset values (measured on a 300GL 6285, datasheet tables 54-64).
 * Power Control (0x22) resets to 0x00 on every reset: FDC, parallel port
 * and both UARTs are powered off until it is written.
 */
static void sio_ibm_setup(void)
{
	outb(0x55, SIO_PORT);		/* Enter configuration mode */
	sio_write(0x22, 0x39);		/* Power on: FDC, LPT, UART1, UART2 */
	sio_write_ld(3, 0xf0, 0x3a);	/* Parallel port mode, as IBM */
	sio_write_ld(5, 0xf1, 0x02);	/* UART2 options, as IBM */
	sio_write_ld(5, 0xf2, 0x03);
	outb(0xaa, SIO_PORT);		/* Exit configuration mode */
}

void bootblock_mainboard_early_init(void)
{
	sio_ibm_setup();
	/*
	 * COM1 for the serial console only: without it TTYS0_BASE has no
	 * value (0), which would put the UART on the DMA controller's ports.
	 * ramstage sets up COM1 from the devicetree and the CMOS options.
	 */
	if (CONFIG(CONSOLE_SERIAL))
		smscsuperio_enable_serial(SERIAL_DEV, CONFIG_TTYS0_BASE);
}
