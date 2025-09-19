// SPDX-License-Identifier: GPL-2.0+
/*
 * Board init file for Xiaomi Redmi K20 Pro (raphael)
 * Based on Snapdragon 855 (SM8150) SoC
 *
 * (C) Copyright 2025 Piyush Raj Chouhan <piyushchouhan1598@gmail.com>
 */

#include <button.h>
#include <cpu_func.h>
#include <init.h>
#include <env.h>
#include <asm/cache.h>
#include <asm/global_data.h>
#include <linux/arm-smccc.h>
#include <linux/psci.h>
#include <dm.h>
#include <asm/io.h>
#include <linux/bitops.h>
#include <asm/psci.h>
#include <fastboot.h>
#include <usb.h>
#include <asm/types.h>
#include <asm/gpio.h>
#include <mmc.h>
#include <power/pmic.h>

DECLARE_GLOBAL_DATA_PTR;

/* Board initialization handled by generic Snapdragon board */

/* Check for vol- button pressed */
int misc_init_r(void)
{
	struct udevice *btn;
	int ret;
	enum button_state_t state;

	ret = button_get_by_label("vol-", &btn);
	if (ret < 0) {
		debug("Volume down button not found\n");
		return 0;
	}

	state = button_get_state(btn);
	if (state == BUTTON_ON) {
		env_set("bootdelay", "30");
		env_set("bootmenu_0", "Boot Android=bootefi bootmgr; fastboot usb 0");
		env_set("bootmenu_1", "Recovery=bootefi bootmgr recovery; fastboot usb 0");
		env_set("bootmenu_2", "Bootloader=fastboot usb 0");
		env_set("bootmenu_3", "Power off=poweroff");
		env_set("bootcmd", "bootmenu 60");
	}

	return 0;
}

/* Reset function handled by sysreset-uclass.c */

/*
 * Board specific fastboot response for oem commands
 */
int fastboot_set_reboot_flag(enum fastboot_reboot_reason reason)
{
	/* Set reboot reason for the bootloader */
	switch (reason) {
	case FASTBOOT_REBOOT_REASON_BOOTLOADER:
		env_set("fastboot_bootcmd", "bootmenu");
		break;
	case FASTBOOT_REBOOT_REASON_RECOVERY:
		env_set("fastboot_bootcmd", "run recovery_boot");
		break;
	default:
		env_set("fastboot_bootcmd", "run boot_android");
		break;
	}
	return 0;
}

/* USB initialization handled by generic Snapdragon board */

/* MMC, memory initialization handled by generic Snapdragon board */

/*
 * Return the current mallinfo as a flat size.
 */
/*
 * Device tree board setup - required for CONFIG_OF_BOARD_SETUP
 */
int ft_board_setup(void *blob, struct bd_info *bd)
{
	/* Device tree modifications for Xiaomi K20 Pro if needed */
	return 0;
}

phys_addr_t board_get_usable_ram_top(phys_size_t total_size)
{
	/*
	 * Ensure U-Boot stays below reserved memory regions
	 * TrustZone @ 0x86200000 - 0x8b700000 (~85MB)
	 */
	if (gd->ram_top > 0x86200000)
		return 0x86200000;

	return gd->ram_top;
}
