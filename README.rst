FSBL
====

FSBL is First Stage Boot Loader.
Act as ATF BL2.

FSBL project for cv18xx series SOC.
Builds the FSBL and combines all into a single fip.bin bootable image.  Copy it to a FAT partitioned SD card.

Build example for Milk V Duo
----------------------------

RISC-V C906 FSBL that runs a standalone helloworld program:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duo OD_CLK_SEL=y BUILD_MODE=nomon LOADER_2ND_PATH=../bl33/hello_riscv/hello.bin

RISC-V C906 FSBL for JTAG that boots to an infinity loop:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duo OD_CLK_SEL=y BUILD_MODE=jtag

Build example for Milk V Duo 256M
---------------------------------

RISC-V C906 FSBL that runs a standalone helloworld program:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duo256m OD_CLK_SEL=y BUILD_MODE=nomon LOADER_2ND_PATH=../bl33/hello_riscv/hello.bin

Arm Cortex-A53 FSBL that runs a standalone helloworld program:
make CROSS_COMPILE=aarch64-none-elf- BOOT_CPU=aarch64 BOARD=duo256m OD_CLK_SEL=y BUILD_MODE=nomon LOADER_2ND_PATH=../bl33/hello_aarch64/hello.bin

RISC-V C906 FSBL for JTAG that boots to an infinity loop:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duo256m OD_CLK_SEL=y BUILD_MODE=jtag

Arm Cortex-A53 FSBL for JTAG that boots to an infinity loop:
make CROSS_COMPILE=aarch64-none-elf- BOOT_CPU=aarch64 BOARD=duo256m OD_CLK_SEL=y BUILD_MODE=jtag

Build example for Milk V Duo S
------------------------------

RISC-V C906 FSBL that runs a standalone helloworld program:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duos OD_CLK_SEL=y BUILD_MODE=nomon LOADER_2ND_PATH=../bl33/hello_riscv/hello.bin

Arm Cortex-A53 FSBL that runs a standalone helloworld program:
make CROSS_COMPILE=aarch64-none-elf- BOOT_CPU=aarch64 BOARD=duos OD_CLK_SEL=y BUILD_MODE=nomon LOADER_2ND_PATH=../bl33/hello_aarch64/hello.bin

RISC-V C906 FSBL for JTAG that boots to an infinity loop:
make CROSS_COMPILE=riscv-none-elf- BOOT_CPU=riscv BOARD=duos OD_CLK_SEL=y BUILD_MODE=jtag

Arm Cortex-A53 FSBL for JTAG that boots to an infinity loop:
make CROSS_COMPILE=aarch64-none-elf- BOOT_CPU=aarch64 BOARD=duos OD_CLK_SEL=y BUILD_MODE=jtag

License
=======

Project license: GPL-2.0-or-later (SPDX: GPL-2.0-or-later).

Unless stated otherwise at file level, original code authored by Sophgo
Technologies in this repository is licensed under GPL-2.0-or-later
(see LICENSE at repository root).

This project contains code derived from U-Boot (SPDX: GPL-2.0+) which is
compiled into the FSBL image. The project as a whole is therefore
distributed under the GPL; BSD licensing is not applicable.

Third-party components
----------------------

- ARM Trusted Firmware (TF-A) derived code
  Copyright (c) 2013-2017, ARM Limited and Contributors
  License: BSD-3-Clause (SPDX: BSD-3-Clause)

- U-Boot derived code: Designware DWC2 USB device controller
  plat/cv180x/usb/dwc2_udc_otg*.c
  plat/cv180x/include/usb/dwc2_udc*.h
  Copyright (C) 2008 Samsung Electronics, ported to U-Boot by
  Marek Szyprowski and Lukasz Majewski
  License: GPL-2.0-or-later (SPDX: GPL-2.0+)

- lib/crc/crc16.c
  License: eCos-2.0 (GPL-2.0 with linking exception)

- lib/libtommath/
  License: Unlicense (public domain)

- lib/libtomcrypt/
  License: public domain

- lib/BigDigits/
  License: MPL-2.0 (see lib/BigDigits/LICENSE.txt)

- lib/lz4/
  License: BSD-2-Clause

- lib/lzma/
  License: public domain

File-level SPDX headers remain authoritative for each individual file.
