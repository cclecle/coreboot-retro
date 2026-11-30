## SPDX-License-Identifier: GPL-2.0-only

bootblock-y += bootblock.c

ramstage-y += mainboard.c
ramstage-y += devices.c
ramstage-y += bootsummary.c

# SeaBIOS runtime settings:
# - floppy0: drive type from CBFS, not CMOS (4 = 1.44 MB 3.5")
# - boot-menu-wait: 6 s to press ESC
# - cdrom-medium-wait: up to 10 s for the CD drive to spin up the disc
# - cmos-hd-types: 1 = record the hard disks in the CMOS disk type bytes (type
#   47), as the IBM BIOS; Windows 98 needs it to use its own IDE driver
# - PnP BIOS device nodes: built at boot (devices.c, CBMEM), not in CBFS
# - cmos-menu: sections of the F2/DEL CMOS setup (CONFIG_CMOS_SETUP in
#   config_seabios); ":Title" lines and option names from cmos.layout
ifeq ($(CONFIG_PAYLOAD_SEABIOS),y)
$(call add_intermediate, ibm_pc300_seabios_files, $(CBFSTOOL))
	@printf "    SeaBIOS    cmos-hd-types, cdrom-medium-wait, floppy0, boot-menu-wait\n"
	$(if $(CONFIG_UPDATE_IMAGE),-$(CBFSTOOL) $< remove -n etc/cmos-hd-types 2>/dev/null)
	$(CBFSTOOL) $< add-int -i 1 -n etc/cmos-hd-types
	$(if $(CONFIG_UPDATE_IMAGE),-$(CBFSTOOL) $< remove -n etc/cdrom-medium-wait 2>/dev/null)
	$(CBFSTOOL) $< add-int -i 10000 -n etc/cdrom-medium-wait
	$(if $(CONFIG_UPDATE_IMAGE),-$(CBFSTOOL) $< remove -n etc/floppy0 2>/dev/null)
	$(CBFSTOOL) $< add-int -i 4 -n etc/floppy0
	$(if $(CONFIG_UPDATE_IMAGE),-$(CBFSTOOL) $< remove -n etc/boot-menu-wait 2>/dev/null)
	$(CBFSTOOL) $< add-int -i 6000 -n etc/boot-menu-wait
	@printf "    SeaBIOS    cmos-menu (CMOS setup sections)\n"
	$(if $(CONFIG_UPDATE_IMAGE),-$(CBFSTOOL) $< remove -n etc/cmos-menu 2>/dev/null)
	$(CBFSTOOL) $< add -f $(top)/src/mainboard/$(MAINBOARDDIR)/cmos-menu -n etc/cmos-menu -t raw
endif
