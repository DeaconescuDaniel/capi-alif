/*
 * Copyright (c) 2026 Analog Devices, Inc.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/***************************************************************************//**
 *   @file   main.c
 *   @brief  Accel 22 Click (ADXL367) application for CAPI.
 *
 *   Read the ADXL367 on the Click socket SPI bus and print the acceleration
 *   on the console UART once a second.
*******************************************************************************/
#include "capi_platform.h"
#include "capi_time.h"
#include "capi_uart.h"
#include "capi_spi.h"
#include "parameters.h"
#include "adxl367.h"
#include <stdio.h>

/* The Click socket CS, the controller's SS0. */
#define ADXL367_CLICK_SPI_CS	0x1

/**
 * @brief Convert an ADXL367 fractional value (10^-9 units) to a float.
 * @param val - The value.
 * @return The value as a float.
 */
static float adxl367_val_to_float(const struct adxl367_fractional_val *val)
{
	return (float)val->integer + (float)val->fractional / 1000000000.0f;
}

/**
 * @brief Initialize the console UART and the ADXL367, then print its
 *        acceleration.
 * @return This function does not return.
 */
int main(void)
{
	struct capi_uart_handle *uart = NULL;
	struct capi_spi_controller_handle *spi = NULL;
	struct capi_spi_device dev_spi = {
		.max_speed_hz = 1000000,
		.mode = CAPI_SPI_MODE_0,
		.native_cs = ADXL367_CLICK_SPI_CS,
	};
	struct adxl367_init_param param = {
		.spi_dev = &dev_spi,
		.id = ADXL367_ID,
		.comm_type = ADXL367_SPI_COMM,
	};
	struct adxl367_dev *adxl367 = NULL;
	struct adxl367_fractional_val x, y, z;
	int ret;

	capi_platform_init();

	/* bsp_uart_cfg comes from the board bsp (parameters.h). */
	capi_uart_init(&uart, &bsp_uart_cfg);
	/* printf() reaches the console UART only after capi_stdio_init(). */
	capi_stdio_init(uart);

	printf("\r\n*** adxl367: Accel 22 Click over SPI ***\r\n\r\n");

	ret = capi_spi_init(&spi, &bsp_spi_cfg);
	if (ret) {
		printf("Click SPI init failed (%d)\r\n", ret);
		goto halt;
	}
	dev_spi.controller = spi;

	ret = adxl367_init(&adxl367, param);
	if (!ret)
		ret = adxl367_set_range(adxl367, ADXL367_2G_RANGE);
	if (!ret)
		ret = adxl367_set_power_mode(adxl367, ADXL367_OP_MEASURE);
	if (ret) {
		printf("ADXL367 setup failed on the Click SPI (%d)\r\n", ret);
		goto halt;
	}
	printf("ADXL367 found on the Click SPI\r\n\r\n");

	while (1) {
		ret = adxl367_get_g_xyz(adxl367, &x, &y, &z);
		if (ret)
			printf("ADXL367: read failed (%d)\r\n", ret);
		else
			printf("ADXL367: x = %6.3f m/s^2, y = %6.3f m/s^2, z = %6.3f m/s^2\r\n",
			       adxl367_val_to_float(&x),
			       adxl367_val_to_float(&y),
			       adxl367_val_to_float(&z));
		capi_wait_ms(1000);
	}

halt:
	while (1)
		capi_wait_ms(1000);

	return 0;
}
