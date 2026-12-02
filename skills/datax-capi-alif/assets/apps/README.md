# CAPI Click apps: how to generate them

These apps are not shipped as code. Generate the files for the chosen app from this page and
the app's own README (`<app>/README.md`), then build it. The result is a small CAPI application
that prints one Click's readings on the console UART once a second.

| App | Click | Chip | Bus | Driver in `no-OS-click/drivers` |
|---|---|---|---|---|
| `ad7091r` | ISO ADC 2 | AD7091R | **SPI** | `adc/ad7091r` |
| `adt7420` | Surface Temp 2 | ADT7422 (ADT7420 driver) | **I2C** | `temperature/adt7420` |
| `adxl367` | Accel 22 | ADXL367 | **SPI only** (it never answers on I2C) | `accel/adxl367` |

## Where it goes

Create the app folder at `<ws>/no-OS-click/examples/<app>/`. It has to sit there,
because the CMake uses `../../drivers` and `../../util`. The folder holds exactly these files:

```
CMakeLists.txt   CMakePresets.json   module.yml   project.conf   .gitignore   src/main.c
```

Start `main.c`, `CMakeLists.txt`, `module.yml` and `project.conf` with the ADI header,
`Copyright (c) 2026 Analog Devices, Inc.` and `SPDX-License-Identifier: BSD-3-Clause`, as a
`/* */` comment in C and `#` comments in the others. `CMakePresets.json` (no comments in JSON)
and `.gitignore` get no header.

## CMakeLists.txt

The order matters. `<app>`, `<driver>` and the project name come from the app's README.

```cmake
cmake_minimum_required(VERSION 3.27)

if(NOT DEFINED CAPI_DIR)
    if(NOT DEFINED ENV{CAPI_DIR})
        message(FATAL_ERROR "CAPI_DIR not set. Export CAPI_DIR=/path/to/capi or pass -DCAPI_DIR=...")
    endif()
    set(CAPI_DIR "$ENV{CAPI_DIR}")
endif()
include("${CAPI_DIR}/sdk/cmake/capi_create_application.cmake")

# Before project(): CMake reads the toolchain file there. project() must be a
# literal call in this file, not inside a macro.
capi_resolve_platform()
project(<app>_click LANGUAGES C ASM)

# Workaround: the pinned Alif DFP (c355e21, see references/install.md) is newer than
# capi-alif's board RTE_Device.h (c2f3f20) and reads I3C hot-join settings that file does
# not define. Alif's default is disabled. Must come before capi_create_application.
add_compile_definitions(RTE_I3C_SLAVE_HOT_JOIN_ENABLE=0 RTE_LPI3C_SLAVE_HOT_JOIN_ENABLE=0)

get_filename_component(NO_OS_CLICK_DRIVERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../drivers" ABSOLUTE)
get_filename_component(NO_OS_CLICK_UTIL_DIR    "${CMAKE_CURRENT_SOURCE_DIR}/../../util"    ABSOLUTE)
set(NO_OS_CLICK_DRIVERS <driver>)

set(NO_OS_CLICK_DRIVER_SRCS "")
set(NO_OS_CLICK_DRIVER_INCS "")
foreach(_drv IN LISTS NO_OS_CLICK_DRIVERS)
    set(_drv_dir "${NO_OS_CLICK_DRIVERS_DIR}/${_drv}")
    if(NOT IS_DIRECTORY "${_drv_dir}")
        message(FATAL_ERROR "no-os-click: driver '${_drv}' not found at ${_drv_dir}")
    endif()
    file(GLOB _drv_srcs CONFIGURE_DEPENDS "${_drv_dir}/*.c")
    list(APPEND NO_OS_CLICK_DRIVER_SRCS ${_drv_srcs})
    list(APPEND NO_OS_CLICK_DRIVER_INCS "${_drv_dir}")
endforeach()
file(GLOB NO_OS_CLICK_UTIL_SRCS CONFIGURE_DEPENDS "${NO_OS_CLICK_UTIL_DIR}/src/*.c")

capi_create_application(<app>_click
    SOURCES src/main.c ${NO_OS_CLICK_UTIL_SRCS} ${NO_OS_CLICK_DRIVER_SRCS})
target_include_directories(<app>_click PRIVATE
    "${NO_OS_CLICK_UTIL_DIR}/include" ${NO_OS_CLICK_DRIVER_INCS})
```

## CMakePresets.json

Version 7, `cmakeMinimumRequired` 3.27, three configure presets with generator `Ninja`. The
`binaryDir` values are what the flash step and `workshop-flash-alif` look for, so keep them.

| Preset | `binaryDir` | `PLATFORM` | `BOARD` | `TARGET` |
|---|---|---|---|---|
| `dk-e8-rtss-hp` | `${sourceDir}/build-alif/rtss_hp` | `alif` | `dk-e8/rtss_hp` | `dk-e8_rtss_hp` |
| `dk-e8-rtss-he` | `${sourceDir}/build-alif/rtss_he` | `alif` | `dk-e8/rtss_he` | `dk-e8_rtss_he` |
| `dk-b1-rtss-he` | `${sourceDir}/build-alif/dk-b1` | `alif` | `dk-b1/rtss_he` | `dk-b1_rtss_he` |

`PLATFORM`, `BOARD` and `TARGET` go in `cacheVariables`, as plain strings. On the DK-E8 build
only `rtss_hp`. Layout, shown for one preset:

```json
{ "version": 7,
  "cmakeMinimumRequired": { "major": 3, "minor": 27, "patch": 0 },
  "configurePresets": [
    { "name": "dk-b1-rtss-he", "generator": "Ninja",
      "binaryDir": "${sourceDir}/build-alif/dk-b1",
      "cacheVariables": { "PLATFORM": "alif", "BOARD": "dk-b1/rtss_he", "TARGET": "dk-b1_rtss_he" } }
  ] }
```

## module.yml

```yaml
name: <app>_click
type: application
version: "0.9.0"
description: "CAPI application for the <Click> Click (<CHIP>) using the no-OS-click driver"
capi_version_requirement: ">=0.9.0"
depends:
  platform:
    alif: {git: "https://github.com/analogdevicesinc/capi-alif.git", checkout: main}
```

## .gitignore

One pattern per line: `build/`, `build-*/`, `capi.lock.yml`, `*.o`, `*.d`, `*.a`, `*.elf`,
`*.hex`, `*.bin`, `*.map`, `__pycache__/`, `*.pyc`, `.vscode/`, `.idea/`, `.DS_Store`.

## src/main.c: the same start and end in every app

Every app opens with this, then does its own setup, then loops. The banner and messages must be
printed exactly as the app README gives them: the workshop reads them from the console.

```c
#include "capi_platform.h"
#include "capi_time.h"
#include "capi_uart.h"
#include "parameters.h"          /* bsp_uart_cfg and the Click bus configs */
#include <stdint.h>
#include <stdio.h>

int main(void)
{
	struct capi_uart_handle *uart = NULL;
	int ret;

	capi_platform_init();
	capi_uart_init(&uart, &bsp_uart_cfg);   /* bsp_uart_cfg comes from the board bsp */
	capi_stdio_init(uart);                  /* printf() reaches the console only after this */

	printf("\r\n*** <banner from the app README> ***\r\n\r\n");

	/* ... bus init, driver init, each step: on error print it and goto halt ... */

	while (1) {
		/* ... read and print once ... */
		capi_wait_ms(1000);
	}

halt:                                    /* a failed setup prints once and stops */
	while (1)
		capi_wait_ms(1000);
	return 0;
}
```

Declare the locals from the app README at the top of `main()`, next to `uart` and `ret`; put
helper functions and tables as `static` above `main()`. Use `\r\n` in every printf (the console is
a raw UART). Include each driver's own header
(`adt7420.h`, `ad7091r.h`, `adxl367.h`) and the bus header the app uses (`capi_i2c.h`,
`capi_spi.h`, and `capi_gpio.h` for the AD7091R).

## Build

Set the environment from `references/install.md`, section 5 (`CAPI_WORKSPACE`, `CAPI_DIR`,
`ALIF_SETOOLS_PATH`, `ALIF_CMSIS_DFP_PATH`, `CMSIS_6_PATH` and the toolchain on `PATH`) in the
same command line as the build: the configure fails without `ALIF_CMSIS_DFP_PATH`.

```bash
cd <ws>/no-OS-click/examples/<app>
cmake --preset <preset> -DALIF_SEUART_DEVICE=<port>
cmake --build <build dir>
```

The build must finish without errors for the DK-B1 preset (`dk-b1-rtss-he`) and the DK-E8
preset (`dk-e8-rtss-hp`).
