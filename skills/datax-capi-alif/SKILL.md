---
name: datax-capi-alif
description: Set up the CAPI toolchain for an Alif devkit (workspace, Arm GNU toolchain, Alif CMSIS DFP and the Alif Security Toolkit), then build, flash and run a CAPI app for one ADI Click board (ISO ADC 2 with AD7091R, Surface Temp 2 with ADT7420, or Accel 22 with ADXL367) on an Alif DK-B1 or DK-E8 and show the Click's readings on the board console. Also runs the CAPI hello-world app to prove the board and toolchain. Use when the user wants to install or set up CAPI or the Alif SETOOLS for a DK-B1 or DK-E8, read a Click sensor on an Alif board with CAPI or no-OS-click, get a Click working on a DK-B1 or DK-E8, or try hello world on one of those boards. Do NOT use for Zephyr applications (use alif-zephyr-bringup), for IIO or libiio on the board, for other boards or Click boards, or for writing drivers.
license: BSD-3-Clause
compatibility: Linux host (x86-64, or arm64 with an x86-64 emulator for the SETOOLS binaries) with git, cmake 3.27 or later, ninja, python3 and arm-none-eabi-gcc. Installing missing parts needs network access to github.com and alifsemi.com, and some host steps need sudo, which the user runs. The user downloads the Alif SETOOLS archive. The board's PRG USB port is connected to the host, and the user is at the board to set switches and press RESET.
metadata:
  displayName: "CAPI Click apps on Alif DK-B1 and DK-E8 (ADI DataX™)"
  program: datax
  version: "0.3.0"
  owner: "@DeaconescuDaniel"
  maintainers: "@DeaconescuDaniel"
---

# CAPI Click apps on Alif DK-B1 and DK-E8

Take a connected Alif devkit from "plugged in" to "a CAPI app for the Click in its socket runs
on it and prints readings on the console". The connected board and the files on disk are the
truth; this file only says where to look. Never guess a part number, revision, preset, jumper
position or tool flag from memory: read it from the board, the tree, the app's presets or the
tool's `--help`.

Before each step, tell the user in one plain sentence what it does and why. Say exactly which
cable, switch, jumper or button, in plain words. Show the commands you run; report outcomes,
not raw output. Change nothing outside the workspace and SETOOLS folders, the app folder you
create in `no-OS-click/examples` and its build folder, the SETOOLS board setting
(`tools-config`), temporary files in `/tmp`, and the serial-log files in the home folder. Do
not edit shell startup files.

`SKILL_DIR` is the folder holding this file. `<ws>` is the CAPI workspace folder.

## Output contract

The first line of the final answer is one of:

```
ADI DATAX CAPI ALIF: READY - <board> <click or hello-world>, <one reading line from the console>
ADI DATAX CAPI ALIF: INCOMPLETE - <first step that failed or was skipped>
```

READY only when the app was built and flashed in this run and a reading from the flashed app
appeared on the console after the user set SW4 to U2 and pressed RESET.

## Procedure

1. **Host tools and workspace. Check first, install only what is missing.** Run the version
   command of each tool: `git --version`, `python3 --version`, `cmake --version` (3.27 or
   later), `ninja --version` and `arm-none-eabi-gcc --version`. Then look for the workspace: a
   folder holding `capi`, `capi-alif`, `no-OS-click`, `alif_ensemble-cmsis-dfp` and `CMSIS_6`
   (ask where, or use the folder of `$CAPI_WORKSPACE`), and for each folder run
   `git -C <folder> rev-parse HEAD` to compare it with the pin in `references/install.md`.
   Report the result in one short list, present or missing for each item with its version, and
   skip everything that is present and recent enough: do not reinstall it and do not ask about
   it. If everything is present, say so and go to 2. For what is missing, tell the user in one
   message what would be installed and where, give the download link from
   `references/install.md` for each tool, and ask whether to go ahead (yes or no). Install only
   after the yes, helping with each step: the packages, the toolchain, the pinned clones and
   the serial group. Commands that need `sudo` are the user's to run: give the command and
   wait for their reply. Check again after each install and stop at the first one that does
   not report a version. capi-alif must include `780042d` and `c2f3f20`
   (`git -C <ws>/capi-alif merge-base --is-ancestor c2f3f20 HEAD`). Set the environment in the
   same command line as each build (`references/install.md`, section 5); a shell does not keep
   it between commands.
2. **SETOOLS. Check first.** Look for an existing install: a folder holding `tools-config`,
   `app-write-mram` and `version.txt` (check `$ALIF_SETOOLS_PATH`, `<ws>/setools`,
   `~/tools/alif-setools`, ask the user). If one is there and `./tools-config -h` runs, use it
   as `ALIF_SETOOLS_PATH`, report its `version.txt` and skip the rest of this step. If none, the
   user downloads the **Linux** "Alif Security Toolkit" archive from
   https://alifsemi.com/support/software-tools/ (it needs a login, so you cannot fetch it) and
   gives you its path; you unpack it into a new empty folder, find the folder that holds
   `tools-config`, fix a lost execute bit and read `version.txt`
   (`references/install.md`, section 3). Use that folder as `ALIF_SETOOLS_PATH`. The binaries
   are x86-64.
3. **Connect.** The board's **PRG USB** port must be connected, not the other USB port. List
   `ls /dev/serial/by-id/ | grep -i segger` (the Alif DKs appear as a SEGGER J-Link) and
   resolve it with `readlink -f` to `<port>`. If nothing is listed, ask the user to plug the
   cable into the PRG USB port, check that the board is powered, and reply when it is in; list
   once more, then ask them to unplug it, wait 5 s, replug and reply. Nothing else may hold
   the port.
4. **Console window.** Ask the user to open a second terminal, run
   `SKILL_DIR/scripts/serial-log.sh <port>` and leave it running, and to reply when it is. They
   watch the console there; it also appends to `~/serial.log`, which survives power cycles. Do
   not open the serial port yourself.
5. **Identify the board. The SETOOLS setting is not the truth; the board is.** With **SW4 on
   SE** (the switch that routes the USB UART to the Secure Enclave on the DK-B1 and DK-E8; for
   any other board read its user guide), run
   `cd "$ALIF_SETOOLS_PATH" && ./tools-config -a -c <port> </dev/null`, then
   `grep -E 'Part#|Revision' utils/global-cfg.db`. Always run `tools-config` with input
   closed; any prompt, `Operation cancelled` or `EOFError` in the output means it failed and
   `global-cfg.db` is stale, so do not read it. The first try after plugging in often times
   out: retry. Never pipe answers into its prompts. Do this again after every attach or board
   swap and before every flash. The keys of `utils/devicesDB.db` are the parts SETOOLS knows.
6. **Find the board and the preset.** Match the part and revision from step 5 to a board
   folder under `<ws>/capi-alif/boards/`, and to a preset in the table in
   `SKILL_DIR/assets/apps/README.md` (the generated app's `CMakePresets.json` has the same
   presets). Expect the DK-B1
   (`AB1C1F4M51820PH0`, preset `dk-b1-rtss-he`) and the DK-E8 (`AE822FA0E5597LS0`, preset
   `dk-e8-rtss-hp`); the tree is the truth.
   - **The connected board wins.** If the user said B1 and an E8 answers, tell them and carry
     on with the E8.
   - **Core.** The DK-E8 runs the **HP** core only. Build `rtss_hp` and nothing else: with an
     `rtss_he` build dir present the flash writes it too, both cores print to one console and
     share the Click bus.
   - **Revision.** The `tools-config -r` value is the part's `Revision` from step 5 (the DK-B1
     comes as A7 or A8). Ask if unsure.
   - **No preset for this part** (the DK-E1C has a board folder but no preset in the apps'
     preset table): say so and stop. Do not write a preset on a guess.
   - **Socket jumper.** The Click's I/O voltage jumper must be on 3-4 (3.3 V): JP9 on the
     DK-B1, JP7 on the DK-E8. On the DK-B1 JP9 is the jumper right next to the Click socket; a
     fitted Click covers its label.
7. **Collect the inputs.** Ask both as multiple-choice questions in the same round, **every
   run**, even when the user already named them. Offer exactly these options. If the assistant
   has no multiple-choice feature, show each list numbered and ask for the number.
   - **Board:** `DK-B1`, `DK-E8`. Put the board step 5 identified first and mark it
     "(detected)".
   - **Click:** `ISO ADC 2`, `Surface Temp 2`, `Accel 22`, `Hello world (no Click)`.

   Every other question here is also multiple choice: yes or no for installing what is missing,
   for overwriting an existing app folder and for going ahead with the flash. The app code is not
   shipped: `SKILL_DIR/assets/apps/README.md` and `SKILL_DIR/assets/apps/<app>/README.md`
   (`ad7091r`, `adt7420`, `adxl367`) say how to generate each app, with its bus, address, chip
   select and critical code. Known facts: ISO ADC 2 (AD7091R) is **SPI**, Surface Temp 2 (the
   ADT7420 driver, an ADT7422 chip) is **I2C** and answers at 0x48 (the app probes 0x48 to
   0x4B), Accel 22 (ADXL367) is **SPI only** (`-6` means the app is on I2C), and the AD7091R's
   volts are code / 4096 × 2.5. Hello world is `<ws>/capi-hello-world`: same steps,
   it prints `Hello, World! (#n)` once a second.
8. **Build.** The app is generated for this run, not copied. Read
   `SKILL_DIR/assets/apps/README.md` and `SKILL_DIR/assets/apps/<app>/README.md`, tell the user
   in one sentence which app you are creating and for which Click and bus, then create the
   files they describe in `<ws>/no-OS-click/examples/<app>/`. Follow them literally: the CMake
   order, the preset names and build directories, the I3C defines and the printed strings all
   matter. Do not copy another folder as a shortcut, and do not leave out a critical segment
   because it looks optional. Then build:
   ```bash
   cd <ws>/no-OS-click/examples/<app>
   rm -rf build-alif
   cmake --preset <preset> -DALIF_SEUART_DEVICE=<port>
   cmake --build <binaryDir from the preset>
   ```
   If the app folder already exists, ask whether to overwrite it (yes or no). The app has to
   sit under `no-OS-click/examples/`, because its CMake uses `../../drivers` and
   `../../util`. If the build fails, compare your files with the README and fix them to match
   it. Do not edit the drivers.
   `-DALIF_SEUART_DEVICE` tells the flash target which port to use (default
   `/dev/ttyACM0`). For hello world, build in `<ws>/capi-hello-world`. Read the first real
   error, not the last line (`references/troubleshooting.md`).
9. **Flash.** Flashing writes the board's MRAM. Every step at the board is the user's: plugging
   a cable, a switch, a jumper, a Click, a button. For each one, say exactly what to do in one
   plain sentence, ask them to reply when it is done, and wait. Do not watch the board, the
   serial port or a log to decide they are done. After their reply check once with a single
   command, never a loop or a background watcher. Steps that leave no trace on the host (SW4,
   a jumper, seating a Click) are confirmed by name; a replug does not confirm them.
   1. Ask the user to confirm by name: "Is the <Click> in the socket? Is the socket jumper on
      pins 3-4? Is SW4 on SE?" Then show the board, the app and the build directory, say that
      flashing overwrites the app on the board, and ask whether to go ahead (yes or no). Wait
      for both replies. Re-run `tools-config -a` (step 5) if anything was replugged.
   2. Start the flash and pause the console window's port:
      ```bash
      touch ~/.serial-log.pause
      cmake --build <build dir> --target flash > /tmp/flash.log 2>&1 &
      ```
      Tell the user it takes about 20 seconds to get ready and that you will say when to press
      RESET. Wait about 20 seconds, then read `tr '\r' '\n' < /tmp/flash.log | tail -8`. If
      "PRESS THE RESET" is not there, wait 10 seconds and read once more. Never pipe the
      flash itself through `tail`, because that hides prompts.
   3. On "PRESS THE RESET", ask the user to press RESET **once**, now, and to reply. A press
      before this line is ignored, and a second press during the transfer corrupts the write
      (`ISP_CHECKSUM_ERROR`). Tell them the write takes about a minute.
   4. After their reply, wait about 60 seconds and read the end of the log once. On
      "[flash] done" the flash worked, even if the log also says "timed out waiting for a
      reset"; clean up and unpause:
      ```bash
      ps -eo pid,args | awk '$2 ~ /python3$/ && $0 ~ /alif_seuart_bridge|alif_flash_multicore/ {print $1}
                             $2 ~ /app-write-mram|maintenance/ {print $1}' | xargs -r kill
      rm -f ~/.serial-log.pause
      ```
      The flash leaves its serial bridge running and it swallows the console until it is
      killed. Kill by PID as shown: `pkill -f` matches your own shell. On "Part Revision
      mismatch", kill the flash, set the detected revision with `tools-config` and flash
      again; never answer `y`. Each SETOOLS config holds one part and revision, so switching
      boards means switching it. Still running after 3 minutes in total, or an error: treat it
      as failed (`references/troubleshooting.md`). If the flash fails twice with the same
      error, stop and report the first error. Do not erase or change boot settings.
10. **Run and show the readings.** `serial-log.sh` must already be running, because an app that
    fails its probe prints once and halts. Note where the log ends (`wc -l < ~/serial.log`),
    then ask the user to move **SW4 to U2** (the application UART), press **RESET** once, and
    reply. Wait a few seconds, then read only the new lines, once:
    ```bash
    tr -d '\r' < ~/serial.log | tail -n +$((<N> + 1)) | grep -a -E "\*\*\*|found|failed|AD7091R|ADT7420|ADXL367|Hello" | tail -15
    ```
    `grep -a` is needed because boot noise can make grep treat the log as binary. Show a few
    readings. Healthy, with the Click lying flat at room temperature: `AD7091R: v = 1.7975 V
    (code 2945)` (the value depends on the input); `ADT7420 found at 0x48`, then `t = ~24.5 C`;
    `ADXL367 found on the Click SPI`, then `z = ~9.66 m/s^2` with x and y near 0.1;
    `Hello, World! (#n)`. With no new lines, do not open the port yourself: ask what the
    serial-log window shows and go to `references/troubleshooting.md`.
11. **Close.** After the contract line give: the board, the part and revision `tools-config -a`
    reported, the Click and the app, what was installed in this run and where, the SETOOLS
    version, the build directory, the flash result and whether the revision setting was
    switched, a few console lines, and the switch positions the board was left in (SW4 on U2).
    The console window can stay open.

## Fallback

- **A prerequisite is missing and the user declines to install it, or an install fails**: say
  which one, show the error and stop. Do not work around a missing piece, and do not install
  anything that `references/install.md` does not list.
- **No network, or no SETOOLS archive**: say so and ask the user for the missing pieces by
  path. Alif's SETOOLS user guide (the PDF in the SETOOLS folder) and the alif-zephyr-bringup
  skill describe the toolkit in more detail.
- **`tools-config -a` never answers** after the fixes in `references/troubleshooting.md`:
  wrong USB port (needs PRG USB), board not in SE mode (SW4), another program holding the
  port, or a port setting: if it asks for a port name, set the `comport` line in
  `isp_config_data.cfg`. Report `INCOMPLETE` with the step, and ask the user to check the
  board's user guide. Never invent a reading.
- **The build is for another part than the board**: rebuild for the connected board; never
  edit `global-cfg.db` by hand to make them agree.
- **`Permission denied` on a tool**: the execute-bit fix in step 2. On the serial port: the
  group fix in `references/install.md`, section 4.
- **Nothing on the console after flashing**: SW4 back on U2 and RESET pressed once? Is the
  serial-log window running and not paused? Was an `rtss_he` image flashed on the DK-E8?

## Limitations

- Only the Alif DK-B1 and DK-E8, and only ISO ADC 2, Surface Temp 2 and Accel 22, one Click at
  a time. The DK-E1C has a board folder in capi-alif but no preset in the apps' preset table, so
  it is not covered.
- The DK-E8 runs the HP core only. One core at a time.
- Linux hosts only. The SETOOLS binaries are x86-64.
- Flashes only after the user says yes, and needs the user at the board for SW4, the socket
  jumper, the Click and the RESET presses.
- Pinned to the commits in `references/install.md`. Newer capi, no-OS-click or Alif DFP
  revisions are not tested, and the current DFP head is known to break the build.
- The skill does not watch the board or open the serial port itself, and relies on the user
  running `serial-log.sh`.
- The user downloads SETOOLS; the skill does not fetch it. It never provisions, writes OTP,
  changes secure-debug or erases the SE.
- Console output only.
