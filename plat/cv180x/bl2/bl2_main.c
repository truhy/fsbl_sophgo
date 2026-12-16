#include <debug.h>
#include <console.h>
#include <platform.h>
#include <bl2.h>
#include <string.h>
#include <delay_timer.h>
#include <rom_api.h>
#include <cv180x_pinlist_swconfig.h>
#include <cv180x_reg_fmux_gpio.h>

#define PINMUX_CONFIG(PIN_NAME, FUNC_NAME) \
	mmio_clrsetbits_32(PINMUX_BASE + FMUX_GPIO_FUNCSEL_##PIN_NAME, \
		FMUX_GPIO_FUNCSEL_##PIN_NAME##_MASK << FMUX_GPIO_FUNCSEL_##PIN_NAME##_OFFSET, \
		PIN_NAME##__##FUNC_NAME)

enum CHIP_CLK_MODE chip_clk_mode = CLK_ND;

#ifdef RTOS_ENABLE_FREERTOS
int init_comm_info(int ret)
{
	struct transfer_config_t *transfer_config = (struct transfer_config_t *)MAILBOX_FIELD;
	struct transfer_config_t transfer_config_s;
	unsigned char *ptr = (unsigned char *)&transfer_config_s;
	unsigned short checksum = 0;
	/* mailbox field is 4 byte write access, and can not access byte by byte.
	 * so init parameters and copy all to mailbox field together.
	 */
	transfer_config_s.conf_magic = RTOS_MAGIC_HEADER;
	transfer_config_s.conf_size = ((uint64_t)&transfer_config_s.checksum - (uint64_t)&transfer_config_s.conf_magic);
	transfer_config_s.isp_buffer_addr = CVIMMAP_ISP_MEM_BASE_ADDR;
	transfer_config_s.isp_buffer_size = CVIMMAP_ISP_MEM_BASE_SIZE;
	transfer_config_s.encode_img_addr = CVIMMAP_H26X_BITSTREAM_ADDR;
	transfer_config_s.encode_img_size = CVIMMAP_H26X_BITSTREAM_SIZE;
	transfer_config_s.encode_buf_addr = CVIMMAP_H26X_ENC_BUFF_ADDR;
	transfer_config_s.encode_buf_size = CVIMMAP_H26X_ENC_BUFF_SIZE;
	transfer_config_s.dump_print_enable = RTOS_DUMP_PRINT_ENABLE;
	transfer_config_s.dump_print_size_idx = RTOS_DUMP_PRINT_SZ_IDX;
	transfer_config_s.image_type = RTOS_FAST_IMAGE_TYPE;
	transfer_config_s.mcu_status = MCU_STATUS_NONOS_DONE;
	for (int i = 0; i < transfer_config_s.conf_size; i++) {
		checksum += ptr[i];
	}

	transfer_config_s.checksum = checksum;
	memcpy(transfer_config, &transfer_config_s, sizeof(struct transfer_config_t));

	return ret;
}
#endif


#if !FSBL_SECURE_BOOT_SUPPORT
int dec_verify_image(const void *image, size_t size, size_t dec_skip, struct fip_param1 *fip_param1)
{
	return 0;
}
#endif

void __attribute__((optimize("O0"))) jtag_wait(void){
	while(1) __asm__ __volatile__("");  // prevent optimization
}

void jtag_setup(void){
	// Init sys PLL and switch clocks to PLL
	sys_pll_init();
	sys_switch_all_to_pll();

	// Enable RISC-V C906 small CPU but leave it in non-run mode
	mmio_clrbits_32(0x020b0004, 1 << 13);  // Put C906 small CPU into halt mode, stays halted even after reset release
	mmio_setbits_32(0x03003024, 1 << 6);	// Reset release RISC-V C906 small CPU

	/* set pinmux for uart4 and jtag */
	PINMUX_CONFIG(SD1_GPIO1, UART4_TX);
	PINMUX_CONFIG(SD1_GPIO0, UART4_RX);
	PINMUX_CONFIG(UART0_TX, JTAG_TMS);
	PINMUX_CONFIG(UART0_RX, JTAG_TCK);
	PINMUX_CONFIG(IIC0_SCL, JTAG_TDI);
	PINMUX_CONFIG(IIC0_SDA, JTAG_TDO);

	NOTICE("JTAG mode\n");
	jtag_wait();
}

void bl2_main(void)
{
	if (p_rom_api_get_boot_src() != BOOT_SRC_UART)
		console_init(0, PLAT_UART_CLK_IN_HZ, PLAT_CONSOLE_BAUDRATE);
	
	ATF_STATE = ATF_STATE_BL2_MAIN;
	time_records->fsbl_start = read_time_ms();

	NOTICE("\nFSBL %s:%s\n", version_string, build_message);

	INFO("sw_info=0x%x\n", get_sw_info()->value);
	INFO("fip_param1: param_cksum=0x%x param2_loadaddr=0x%x\n", fip_param1->param_cksum,
	     fip_param1->param2_loadaddr);

	INFO("CP_STATE_REG=0x%x\n", mmio_read_32(0x0E000018));

	// print_sram_log();
	//lock_efuse_chipsn();

	setup_dl_flag();

#ifdef SWITCH_32K_XTAL
	switch_rtc_mode_1st_stage();
#endif

	set_rtc_en_registers();

#ifdef OD_CLK_SEL
	chip_clk_mode = CLK_OD;
#else
#ifdef VC_CLK_OVERDRIVE
	chip_clk_mode = CLK_VC_OD;
#endif
#endif

#ifdef CONFIG_SUSPEND
#ifndef NO_DDR_CFG //for fpga
	jump_to_warmboot_entry();
#endif
#endif

	load_ddr();

// Build only for JTAG?
#ifdef BUILD_JTAG
	jtag_setup();
#else
	load_rest();
	NOTICE("BL2 end.\n");
#endif

	while (1)
		;
}
