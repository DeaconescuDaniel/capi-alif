/*
 * Copyright (c) 2026 Analog Devices, Inc.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/***************************************************************************//**
 *   @file   main.c
 *   @brief  Surface Temp 2 Click (ADT7420) application for CAPI.
 *
 *   Read the ADT7420 on the Click socket I2C bus and print the temperature
 *   on the console UART once a second.
*******************************************************************************/
#include "capi_platform.h"
#include "capi_time.h"
#include "capi_uart.h"
#include "capi_i2c.h"
#include "parameters.h"
#include "adt7420.h"
#include <stdio.h>

/* A1, A0 set by the Click jumpers: 0x48 to 0x4B. Probed in this order. */
static const uint16_t adt7420_click_i2c_addr[] = {
	ADT7420_ADDRESS(0, 0), ADT7420_ADDRESS(0, 1),
	ADT7420_ADDRESS(1, 0), ADT7420_ADDRESS(1, 1),
};

/**
 * @brief Initialize the console UART and the ADT7420, then print its
 *        temperature.
 * @return This function does not return.
 */
int main(void)
{
	struct capi_uart_handle *uart = NULL;
	struct capi_i2c_controller_handle *i2c = NULL;
	struct capi_i2c_device dev_i2c = {
		.speed = CAPI_I2C_SPEED_STANDARD,
	};
	struct adt7420_init_param param = {
		.interface_init.i2c_dev = &dev_i2c,
		/* 16-bit: 0.0078 C/LSB. */
		.resolution_setting = 1,
		.active_device = ID_ADT7420,
	};
	struct adt7420_dev *adt7420 = NULL;
	unsigned int i;
	int ret;

	capi_platform_init();

	/* bsp_uart_cfg comes from the board bsp (parameters.h). */
	capi_uart_init(&uart, &bsp_uart_cfg);
	/* printf() reaches the console UART only after capi_stdio_init(). */
	capi_stdio_init(uart);

	printf("\r\n*** adt7420: Surface Temp 2 Click over I2C ***\r\n\r\n");

	ret = capi_i2c_init(&i2c, &bsp_i2c_cfg);
	if (ret) {
		printf("Click I2C init failed (%d)\r\n", ret);
		goto halt;
	}
	dev_i2c.controller = i2c;

	for (i = 0; i < sizeof(adt7420_click_i2c_addr) /
	     sizeof(adt7420_click_i2c_addr[0]); i++) {
		dev_i2c.address = adt7420_click_i2c_addr[i];
		ret = adt7420_init(&adt7420, param);
		if (!ret)
			break;
		printf("ADT7420 not found at 0x%02x (%d)\r\n",
		       dev_i2c.address, ret);
		adt7420 = NULL;
	}
	if (!adt7420)
		goto halt;
	printf("ADT7420 found at 0x%02x\r\n\r\n", dev_i2c.address);

	while (1) {
		printf("ADT7420: t = %7.3f C\r\n",
		       adt7420_get_temperature(adt7420));
		capi_wait_ms(1000);
	}

halt:
	while (1)
		capi_wait_ms(1000);

	return 0;
}
