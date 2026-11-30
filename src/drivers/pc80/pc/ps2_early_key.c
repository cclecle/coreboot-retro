/* SPDX-License-Identifier: GPL-2.0-only */

#include <arch/io.h>
#include <commonlib/helpers.h>
#include <console/console.h>
#include <delay.h>
#include <pc80/keyboard.h>
#include <types.h>

/*
 * Early PS/2 key check (PS2_EARLY_KEY), for romstage: is a key held down
 * at power-on? The keyboard is reset here, as the payload does later:
 * some keyboards say nothing before a reset command (no power-on self-test
 * reply, no make codes), so listening alone misses the key. Polled, no
 * interrupt. The payload initialises the controller and the keyboard again
 * (SeaBIOS: flush, self-test AAh, command byte, keyboard reset FFh with BAT
 * wait, scan code set, LEDs, interfaces on).
 */

#define KBD_DATA	0x60
#define KBD_STATUS	0x64
#define   KBD_OBF	(1 << 0)
#define   KBD_IBF	(1 << 1)
#define KBD_CMD_RESET	0xff
#define KBD_REPLY_ACK	0xfa
#define KBD_REPLY_POR	0xaa	/* keyboard self-test (BAT) passed */
#define KBD_REPLY_BAD	0xfc	/* keyboard self-test (BAT) failed */
#define KBD_REPLY_RESEND 0xfe

/* No ACK to the reset command within this time: send it again. */
#define RESEND_MS	500
/* After the BAT reply: wait for the make code of a held key. */
#define MAKE_WAIT_MS	300
/* The PS/2 default typematic delay is 500 ms (+-20 %). */
#define REPEAT_WAIT_MS	750

/* At least 64 ms: an ISA I/O read takes about 1 us. */
static bool kbc_wait(u8 mask, u8 val)
{
	for (unsigned int i = 0; i < 0x10000; i++)
		if ((inb(KBD_STATUS) & mask) == val)
			return true;
	return false;
}

static void kbc_cmd(u8 cmd)
{
	if (kbc_wait(KBD_IBF, 0))
		outb(cmd, KBD_STATUS);
}

static int kbc_read(void)
{
	return kbc_wait(KBD_OBF, KBD_OBF) ? inb(KBD_DATA) : -1;
}

/*
 * A controller reply that can take long (self-test just after power-on;
 * SeaBIOS allows 10 s): -1 after timeout_ms, else the byte, *ms the time.
 */
static int kbc_read_slow(unsigned int timeout_ms, unsigned int *ms)
{
	for (*ms = 0; *ms < timeout_ms; (*ms)++) {
		if (inb(KBD_STATUS) & KBD_OBF)
			return inb(KBD_DATA);
		udelay(1000);
	}
	return -1;
}

static void kbc_drain(void)
{
	for (unsigned int i = 0; i < 16 && (inb(KBD_STATUS) & KBD_OBF); i++)
		inb(KBD_DATA);
}

/*
 * Return true when the key with make code `set1` (scan code set 1, as the
 * controller translates it) or `set2` (set 2, translation off) arrives
 * twice (make and typematic repeat) after a keyboard reset. The reset
 * command is sent again every RESEND_MS until the keyboard acknowledges
 * it; the wait for its BAT reply ends at PS2_EARLY_KEY_WINDOW_MS. After
 * the BAT reply the key's make code is awaited MAKE_WAIT_MS, its repeat
 * REPEAT_WAIT_MS more. The keyboard interface is left enabled and the
 * output buffer empty; the command byte is not changed.
 */
bool ps2_early_key_held(u8 set1, u8 set2)
{
	unsigned int ms = 0, end = CONFIG_PS2_EARLY_KEY_WINDOW_MS;
	unsigned int sent = 0, bat_ms = 0, hits = 0, n = 0, ready, test_ms = 0;
	bool acked = false, bat = false;
	u8 key = set2, seen[8];
	const u8 status0 = inb(KBD_STATUS);
	int st = -1;

	/*
	 * Just after power-on the controller may still be starting (status
	 * FFh or input buffer full): wait until it is idle.
	 */
	for (ready = 0; ready < CONFIG_PS2_EARLY_KEY_WINDOW_MS; ready++) {
		const u8 s = inb(KBD_STATUS);
		if (s != 0xff && !(s & KBD_IBF))
			break;
		udelay(1000);
	}
	if (ready == CONFIG_PS2_EARLY_KEY_WINDOW_MS)
		goto out;

	kbc_cmd(0xad);			/* keyboard interface off */
	kbc_drain();
	kbc_cmd(0xaa);			/* controller self-test */
	st = kbc_read_slow(CONFIG_PS2_EARLY_KEY_WINDOW_MS, &test_ms);
	/* No reply at all: try the keyboard anyway, the payload tests again. */
	if (st == 0x55 || st < 0) {
		kbc_cmd(0x20);		/* command byte, bit 6: translation */
		if (kbc_read() & 0x40)
			key = set1;
		kbc_cmd(0xae);		/* keyboard interface on */
		for (ms = 0; ms < end; ms++) {
			if (!acked && (ms == 0 || ms - sent >= RESEND_MS) &&
			    kbc_wait(KBD_IBF, 0)) {
				outb(KBD_CMD_RESET, KBD_DATA);
				sent = ms;
			}
			udelay(1000);
			if (!(inb(KBD_STATUS) & KBD_OBF))
				continue;
			const u8 c = inb(KBD_DATA);
			if (n < ARRAY_SIZE(seen))
				seen[n] = c;
			n++;
			if (!bat) {
				if (c == KBD_REPLY_ACK) {
					acked = true;
				} else if (c == KBD_REPLY_RESEND) {
					acked = false;
					sent = ms - RESEND_MS;
				} else if (acked && (c == KBD_REPLY_POR || c == KBD_REPLY_BAD)) {
					bat = true;
					bat_ms = ms;
					end = ms + MAKE_WAIT_MS;
				}
				continue;
			}
			if (c == key) {
				if (++hits == 2)
					break;
				end = ms + REPEAT_WAIT_MS;
			}
		}
	}
out:
	printk(BIOS_DEBUG, "Early key: status %02x, idle at %u ms, KBC %02x after %u ms,"
	       " BAT %s at %u ms, %u ms, %u bytes:", status0, ready, st & 0xff, test_ms,
	       bat ? "ok" : "none", bat_ms, ms, n);
	for (unsigned int i = 0; i < MIN(n, ARRAY_SIZE(seen)); i++)
		printk(BIOS_DEBUG, " %02x", seen[i]);
	printk(BIOS_DEBUG, "%s\n", hits == 2 ? " -> held" : "");
	kbc_cmd(0xae);
	kbc_drain();
	return hits == 2;
}
