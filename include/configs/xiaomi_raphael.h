/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Configuration for Xiaomi Redmi K20 Pro (raphael)
 * Based on Snapdragon 855 (SM8150) SoC
 *
 * (C) Copyright 2025 Piyush Raj Chouhan <piyushchouhan1598@gmail.com>
 */

#ifndef __XIAOMI_RAPHAEL_H
#define __XIAOMI_RAPHAEL_H

#include <configs/qcom-common.h>

/* Generic Timer Definitions */
#define COUNTER_FREQUENCY		19200000

/* SDRAM Bank #1 starts at 0x80000000 */
#define CONFIG_SYS_SDRAM_BASE		0x80000000
#define PHYS_SDRAM_1			CONFIG_SYS_SDRAM_BASE
/* 6GB RAM - we can detect more at runtime */
#define PHYS_SDRAM_1_SIZE		0x180000000

/* Environment */
#define CONFIG_ENV_OVERWRITE

/* USB */
#define CONFIG_USB_MAX_CONTROLLER_COUNT	2

/* Fastboot */
#define CONFIG_FASTBOOT_USB_DEV		0

/* Android boot image */
#define CONFIG_ANDROID_BOOT_IMAGE

/* Console */
#define CONFIG_SYS_BAUDRATE_TABLE	{ 115200, 230400, 460800, 921600 }

/* Memory layout for fastboot/Android */
#define CONFIG_FASTBOOT_BUF_SIZE	0x20000000	/* 512MB */

/* Board-specific defines */
#define CONFIG_MISC_INIT_R
#define CONFIG_BOARD_LATE_INIT

/* FDT */
#define CONFIG_OF_BOARD_SETUP

#endif /* __XIAOMI_RAPHAEL_H */
