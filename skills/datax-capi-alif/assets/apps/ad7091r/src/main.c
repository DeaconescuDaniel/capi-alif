/*
 * Copyright (c) 2026 Analog Devices, Inc.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/***************************************************************************//**
 *   @file   main.c
 *   @brief  ISO ADC 2 Click (AD7091R) application for CAPI.
 *
 *   Sample the AD7091R on the Click socket SPI bus and print the input
 *   voltage on the console UART once a second.
*******************************************************************************/
#include "capi_platform.h"
#include "capi_time.h"
#include "capi_uart.h"
#include "capi_spi.h"
#include "capi_gpio.h"
#include "parameters.h"
#include "ad7091r.h"
#include <stdio.h>

/* The Click socket CS, the controller's SS0. */
#define AD7091R_CLICK_SPI_CS	0x1
/* The AD7091R internal reference, in volts. */
#define AD7091R_CLICK_VREF	2.5f

/**
 * @brief Initialize the console UART and the AD7091R, then print its input
 *        voltage.
 * @return This function does not return.
 */
int main(void)
{
	struct capi_uart_handle *uart = NULL;
	struct capi_spi_controller_handle *spi = NULL;
	struct capi_gpio_port_handle *ctl_port = NULL;
	struct capi_spi_device ad7091r_spi = {
		.max_speed_hz = 1000000,
		.mode = CAPI_SPI_MODE_0,
		.native_cs = AD7091R_CLICK_SPI_CS,
	};
	struct ad7091r_init_param ad7091r_param = {
		.spi_dev = &ad7091r_spi,
		/* ISO ADC 2 Click: CONVST is on the socket RST pin. */
		.convst = &bsp_click_rst,
	};
	struct ad7091r_dev *ad7091r = NULL;
	uint16_t code;
	int ret;

	capi_platform_init();

	/* bsp_uart_cfg comes from the board bsp (parameters.h). */
	capi_uart_init(&uart, &bsp_uart_cfg);
	/* printf() reaches the console UART only after capi_stdio_init(). */
	capi_stdio_init(uart);

	printf("\r\n*** ad7091r: ISO ADC 2 Click over SPI ***\r\n\r\n");

	ret = capi_gpio_port_init(&ctl_port, &bsp_click_ctl_port_cfg);
	if (ret) {
		printf("Click RST/INT GPIO port init failed (%d)\r\n", ret);
		goto halt;
	}
	bsp_click_rst.port_handle = ctl_port;

	ret = capi_spi_init(&spi, &bsp_spi_cfg);
	if (ret) {
		printf("Click SPI init failed (%d)\r\n", ret);
		goto halt;
	}
	ad7091r_spi.controller = spi;

	/* The AD7091R has no ID to read back, so it is only bound. */
	ret = ad7091r_init(&ad7091r, ad7091r_param);
	if (ret) {
		printf("AD7091R init failed (%d)\r\n", ret);
		goto halt;
	}
	printf("AD7091R on the Click SPI\r\n\r\n");

	while (1) {
		ret = ad7091r_read_sample(ad7091r, &code);
		if (ret)
			printf("AD7091R: read failed (%d)\r\n", ret);
		else
			printf("AD7091R: v = %6.4f V (code %u)\r\n",
			       ad7091r_convert_to_volts(code,
							AD7091R_CLICK_VREF),
			       code);
		capi_wait_ms(1000);
	}

halt:
	while (1)
		capi_wait_ms(1000);

	return 0;
}
