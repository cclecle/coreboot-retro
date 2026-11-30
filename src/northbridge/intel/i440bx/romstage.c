/* SPDX-License-Identifier: GPL-2.0-or-later */

#include <arch/romstage.h>
#include <cbmem.h>
#include <pc80/mc146818rtc.h>
#include <southbridge/intel/i82371eb/i82371eb.h>
#include <northbridge/intel/i440bx/raminit.h>

void mainboard_romstage_entry(void)
{
	/* Before raminit reads the CMOS options. */
	cmos_option_defaults_key();
	cmos_option_failsafe();

	i82371eb_early_init();

	sdram_initialize(0);
	cbmem_initialize_empty();
}
