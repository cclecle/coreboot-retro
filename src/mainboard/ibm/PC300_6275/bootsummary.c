/* SPDX-License-Identifier: GPL-2.0-only */

/*
 * Boot summary: the CPU and memory lines SeaBIOS shows above its boot menu
 * prompt (CONFIG_BOOT_SUMMARY in config_seabios), as ready-made text in the
 * CBMEM entry "BSUM", 13 column labels:
 *
 *   CPU          Pentium III
 *   Memory       256 MB SDRAM CL3-3-2
 *
 * CPU: the name only; SeaBIOS adds the clock it measured, rounded as its
 * own "CPU Mhz" line (coreboot's tsc_freq_mhz() rounds up, for delays).
 * Memory: size from DRB7, type from DRAMC, CAS latency - RAS# to CAS# -
 * RAS# precharge as raminit programmed them in SDRAMC.
 */

#include <arch/cpu.h>
#include <bootstate.h>
#include <cbmem.h>
#include <console/console.h>
#include <device/pci_ops.h>
#include <northbridge/intel/i440bx/i440bx.h>
#include <smbios.h>
#include <string.h>

/* ramstage: the pci_s_ accessors take a bus/device/function, not a device */
#define HOST	PCI_DEV(0, 0, 0)

/* "Intel(R) Pentium(R) III processor" -> "Pentium III". */
static void short_cpu_name(char *dst, size_t size, const char *src)
{
	static const char *const drop[] = { "Intel(R) ", "(R)", "(TM)", " processor" };
	size_t n = 0;

	while (*src && n + 1 < size) {
		size_t i, len = 0;

		for (i = 0; i < ARRAY_SIZE(drop); i++) {
			len = strlen(drop[i]);
			if (!strncmp(src, drop[i], len))
				break;
		}
		if (i < ARRAY_SIZE(drop)) {
			src += len;
			continue;
		}
		if (*src == ' ' && (n == 0 || dst[n - 1] == ' ')) {
			src++;
			continue;
		}
		dst[n++] = *src++;
	}
	while (n && dst[n - 1] == ' ')
		n--;
	dst[n] = '\0';
}

static void write_boot_summary(void *unused)
{
	char name[49], text[128];
	const char *p6 = cpu_have_cpuid() ? intel_p6_name() : NULL;
	const u8 dt = pci_s_read_config8(HOST, DRAMC) & DRAMC_DT_MASK;
	const u16 sdramc = pci_s_read_config16(HOST, SDRAMC);
	const unsigned int mb = pci_s_read_config8(HOST, DRB7) * 8;
	int len;
	char *dst;

	if (cpu_have_cpuid() && cpu_cpuid_extended_level() >= 0x80000004) {
		u32 brand[13];
		for (int i = 0; i < 3; i++) {
			struct cpuid_result r = cpuid(0x80000002 + i);
			brand[i * 4] = r.eax;
			brand[i * 4 + 1] = r.ebx;
			brand[i * 4 + 2] = r.ecx;
			brand[i * 4 + 3] = r.edx;
		}
		brand[12] = 0;
		short_cpu_name(name, sizeof(name), (const char *)brand);
	} else {
		short_cpu_name(name, sizeof(name), p6 ? p6 : "Unknown CPU");
	}
	len = snprintf(text, sizeof(text), "CPU          %s\nMemory       %u MB ",
		       name, mb);
	if (len >= sizeof(text) - 1)
		return;
	if (dt == DRAMC_DT_EDO)
		len += snprintf(text + len, sizeof(text) - len, "EDO\n");
	else
		len += snprintf(text + len, sizeof(text) - len, "SDRAM CL%d-%d-%d\n",
				sdramc & SDRAMC_CL ? 2 : 3, sdramc & SDRAMC_SRCD ? 2 : 3,
				sdramc & SDRAMC_SRP ? 2 : 3);
	if (len >= sizeof(text))
		len = sizeof(text) - 1;

	dst = cbmem_add(CBMEM_ID_BOOTSUMMARY, len + 1);
	if (!dst)
		return;
	memcpy(dst, text, len + 1);
}

BOOT_STATE_INIT_ENTRY(BS_WRITE_TABLES, BS_ON_ENTRY, write_boot_summary, NULL);
