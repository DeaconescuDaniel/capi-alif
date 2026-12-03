# Install the CAPI workspace and the Alif tooling

Read this when step 2 or 3 of `SKILL.md` finds something missing. Skip every part that is
already present. Each missing part is installed only after the user says yes, and only into the
places listed here. Do not edit shell startup files: set the environment in the same command
line that uses it.

`<ws>` is the workspace folder. Use an existing one if the user has it (a folder holding
`capi` and `capi-alif`), otherwise suggest `~/capi-workspace`.

## 1. Host tools

| Tool | Needed for | Check | Download |
|---|---|---|---|
| `git` | cloning | `git --version` | https://git-scm.com/downloads |
| `python3` | the flash scripts | `python3 --version` | https://www.python.org/downloads/ |
| `cmake` 3.27 or later | building | `cmake --version` | https://cmake.org/download/ |
| `ninja` | building | `ninja --version` | https://github.com/ninja-build/ninja/releases |
| `arm-none-eabi-gcc` with newlib | compiling for the Cortex-M55 | `arm-none-eabi-gcc --version` | https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads |

Check each tool and install only the ones that report no version (or CMake older than 3.27).
Give the user the link in the last column for each missing tool.

- **Debian or Ubuntu:** the packages come from `apt`: `git python3 cmake ninja-build
  gcc-arm-none-eabi libnewlib-arm-none-eabi`. Give the user the command for just the missing
  ones, for example `sudo apt install cmake ninja-build`, and wait for their reply. Do not run
  `sudo` yourself. Other distributions use their own package manager: ask the user, or give the
  link.
- **CMake too old, or no packaged compiler:** use Arm's GNU toolchain from the link above (the
  `arm-none-eabi` build for the host; 14.2.rel1 and 14.3.rel1 were used) and CMake from its
  download page. The user downloads and unpacks them into a folder you agree on, for example
  `~/toolchains`, and you put their `bin` folders on `PATH` in the commands you run.
- **Check again** after each install with the version command, and tell the user the version
  found.

## 2. Sources

For each folder, skip it when it exists and `git -C <folder> rev-parse HEAD` already matches the
pin. Otherwise clone into `<ws>`, then check out the pinned commit. These are the commits the apps generated from
`assets/apps` were built against, for both boards.

| Folder | URL | Commit |
|---|---|---|
| `capi` | https://github.com/analogdevicesinc/capi | `1d15755afe4abf8e53123a7f337bf116b5d7ea5a` |
| `capi-alif` | https://github.com/analogdevicesinc/capi-alif | `c2f3f20656b60a9b323674e10548f72ed14d6b91` or later on `main` |
| `no-OS-click` | https://github.com/analogdevicesinc/no-OS-click | `eb3889d8d37e9aef6307a275d0e03cc2c49e6460` |
| `capi-hello-world` (only for the hello-world app) | https://github.com/analogdevicesinc/capi-hello-world | `73a77529d4e96afb4f9ff6a6eab04d3b9973eaa5` |
| `alif_ensemble-cmsis-dfp` | https://github.com/alifsemi/alif_ensemble-cmsis-dfp | `c355e210c43f7e3e780a556b42f5141345cbc996` |
| `CMSIS_6` | https://github.com/ARM-software/CMSIS_6 | `272b2925397e6e7b7a10c1e0d96a7c90bf6743e1` |

```bash
git clone <url> <ws>/<folder> && git -C <ws>/<folder> checkout <commit>
```

- Pin the DFP. Its current head needs `RTE_I2Cx_FS_SPIKE_LENGTH_NS` settings that capi-alif's
  `RTE_Device.h` does not define yet, and `Driver_I2C.c` then fails to compile.
- Use the Alif **CMSIS DFP** (`alif_ensemble-cmsis-dfp`), not `sdk-alif` or `hal_alif`: those
  are the Zephyr SDK and HAL and have no bare-metal startup or drivers.
- If a folder already exists at another commit, do not move it. Show the user the difference
  and ask which to do.
- capi-alif must include `780042d` (I2C register reads on the DK-B1) and `c2f3f20` (DK-E8 Click
  SPI chip select). Check with `git -C <ws>/capi-alif merge-base --is-ancestor c2f3f20 HEAD`.

## 3. Alif Security Toolkit (SETOOLS)

`ALIF_SETOOLS_PATH` must name the folder that holds `tools-config`, `app-write-mram` and
`version.txt`.

1. **Look for an existing install:** `$ALIF_SETOOLS_PATH`, `<ws>/setools`,
   `~/tools/alif-setools`, then ask the user. Use it if found.
2. **Otherwise the user downloads it.** The download is behind a login: ask them to get the
   **Linux** "Alif Security Toolkit" archive for their part family from
   https://alifsemi.com/support/software-tools/ and tell you the path of the file. Do not try
   to fetch it yourself.
3. **Unpack** into a new, empty folder (suggest `<ws>/setools`). The archive usually unpacks
   into a subfolder such as `app-release-exec-linux`: find the folder with `tools-config` and
   `version.txt` and use that as `ALIF_SETOOLS_PATH`. Do not move files out of it. Read
   `version.txt` for the SETOOLS version.
4. **Execute bit.** Archives that passed through Windows lose it. If `./tools-config -h` says
   `Permission denied`, run `chmod +x` on the `app-*` files, `tools-config`, `maintenance`,
   `updateSystemPackage` and `utils/lzf-lnx`. Delete nothing, including the `Zone.Identifier`
   files.
5. **Host architecture.** The SETOOLS binaries are x86-64 Linux. On an arm64 host they run
   only under an emulator such as `box64`; ask the user to install it (needs `sudo`) and run the
   tools through it. Check by running `./tools-config -h` once.
6. Run every `tools-config` command with input closed (`</dev/null`). It asks questions when
   it lacks something and fails with `Operation cancelled by the user` or an `EOFError`
   without a terminal. If it asks for a port name, set the `comport` line in
   `isp_config_data.cfg` in the SETOOLS folder to the board's port, and pass `-c <port>`.
   Never pipe answers into its prompts.

SETOOLS holds one part and revision at a time. Switching boards means running `tools-config`
again (step 3 of `SKILL.md`).

## 4. Serial port access

The board shows up as `/dev/ttyACM*`. If opening it says `Permission denied`, the user's login
needs the group that owns it (`dialout` on Debian and Ubuntu, `uucp` on Arch): the user runs
`sudo usermod -aG <group> "$USER"` and logs in again. Give the command; do not run it.

## 5. Environment for the commands

Set this in the same command line as each build or flash (adjust the toolchain `PATH` line if
the compiler is already on `PATH`):

```bash
export CAPI_WORKSPACE=<ws> CAPI_DIR=<ws>/capi \
       ALIF_CMSIS_DFP_PATH=<ws>/alif_ensemble-cmsis-dfp CMSIS_6_PATH=<ws>/CMSIS_6 \
       ALIF_SETOOLS_PATH=<path from section 3> PATH=<toolchain>/bin:$PATH
```

If the user wants it permanent, show them these lines to add to their own profile. Do not add
them.
