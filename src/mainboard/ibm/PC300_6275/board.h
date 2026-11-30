/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef MAINBOARD_IBM_PC300_6275_BOARD_H
#define MAINBOARD_IBM_PC300_6275_BOARD_H

#include <arch/pirq_routing.h>
#include <device/device.h>
#include <types.h>

/* The $PIR table (irq_tables.c) */
extern const struct irq_routing_table intel_irq_routing_table;

void board_devices_from_cmos(void);
bool board_floppy_enabled(void);
void board_fill_ssdt(const struct device *dev);

#endif
