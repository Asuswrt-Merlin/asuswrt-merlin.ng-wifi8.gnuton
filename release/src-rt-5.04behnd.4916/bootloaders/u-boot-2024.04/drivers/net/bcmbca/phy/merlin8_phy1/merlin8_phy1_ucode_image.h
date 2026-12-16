// SPDX-License-Identifier: GPL-2.0+
/*
   Copyright (c) 2024 Broadcom Corporation
   All Rights Reserved
*/

#define MERLIN8_PHY1_UCODE_IMAGE_VERSION "1_0_1_rc3"  /* matches the version number from microcode */
#define MERLIN8_PHY1_UCODE_IMAGE_SIZE    27520
#define MERLIN8_PHY1_UCODE_STACK_SIZE    0x00
#define MERLIN8_PHY1_UCODE_IMAGE_CRC     0x3070

#define MERLIN8_PHY1_UCODE_TXPRESET_ADDR     0x18

extern
unsigned char merlin8_phy1_ucode_image[MERLIN8_PHY1_UCODE_IMAGE_SIZE];

