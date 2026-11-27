/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Virtual i.MX boot ROMs for QEMU
 */

#ifndef __BOARD_QEMU_IMX_ROM_H
#define __BOARD_QEMU_IMX_ROM_H

#include <asm/global_data.h>
#include <linux/types.h>

/**
 * struct rom_boot_dev - Boot device as determined by the ROM
 *
 * @type: BOOT_TYPE_SD or BOOT_TYPE_MMC
 * @port: (u)SDHC instance, starting at 0 for (u)SDHC1
 * @try_all: The boot device is a default rather than configured, so try all
 *	     (u)SDHC instances enabled in the ROM's device tree in turn
 */
struct rom_boot_dev {
	u8 type;
	u8 port;
	bool try_all;
};

extern struct rom_boot_dev rom_boot_dev;

/**
 * rom_detect_boot_device() - Determine the boot device and fill rom_boot_dev
 *
 * SoC specific.
 */
void rom_detect_boot_device(void);

/**
 * rom_mmc_devnum() - U-Boot MMC device number of the boot device
 *
 * SoC specific since it depends on the (u)SDHC instances enabled in the ROM's
 * device tree.
 *
 * Return: device number, or -ENODEV if the boot device is not supported
 */
int rom_mmc_devnum(void);

/**
 * rom_init_soc() - Set up SoC state which the real ROM leaves behind
 *
 * E.g. the clocks which later boot stages expect to be running. SoC specific,
 * the default does nothing.
 */
void rom_init_soc(void);

/* End of the boot ROM, which cannot be the target of images */
#if IS_ENABLED(CONFIG_ARCH_IMX8M)
#define ROM_END			0x40000
#elif IS_ENABLED(CONFIG_MX53)
#define ROM_END			0x10000
#else
#define ROM_END			0x18000
#endif

/**
 * rom_hab_closed() - Whether the device is closed for High Assurance Boot
 *
 * SoC specific, determined by the SEC_CONFIG fuse.
 *
 * Return: true if the device is closed, false if it is open
 */
bool rom_hab_closed(void);

/*
 * Global data pointer of the ROM. Services which the ROM provides to later boot
 * stages switch to it, since they are executed in the context of their caller.
 */
extern gd_t *rom_gd;

#endif
