---
name: datax-capi-alif
description: Build, flash and run a CAPI app for one ADI Click board (ISO ADC 2 with AD7091R, Surface Temp 2 with ADT7420, or Accel 22 with ADXL367) on an Alif DK-B1 or DK-E8 devkit, using the CAPI and no-OS-click sources on the ADI DataX workshop Raspberry Pi, and show the Click's readings on the board console. Also runs the CAPI hello-world app to prove the board and toolchain first. Use when the user is in the CAPI workshop, or asks to read a Click sensor on an Alif board with CAPI or no-OS-click, to get a Click working on a DK-B1 or DK-E8, or to try hello world on one of those boards. Do NOT use for IIO or libiio on the board (use datax-capi-iio), for Zephyr applications, for other boards or Click boards, or for writing drivers.
compatibility: ADI DataX workshop image (Raspberry Pi 5, Debian 13 arm64) with the CAPI workspace in ~/workshops/CAPI, the Alif SETOOLS (x86-64, run through box64), the Arm GNU toolchain, cmake and ninja. Needs no network access. The board's PRG USB port is connected to the Pi, and the user is at the board to set switches and press RESET.
license: BSD-3-Clause
metadata:
  displayName: "CAPI Click workshop on Alif DK-B1 and DK-E8 (ADI DataX™)"
  program: datax
  version: "0.1.0"
  owner: "@Nicolae-daniel-Deaconescu_adi"
  maintainers: "@Nicolae-daniel-Deaconescu_adi"
---

# ADI DataX™ CAPI workshop: Click boards on Alif DK-B1 and DK-E8

Goal: a CAPI app for the Click in the board's socket is built, flashed to the user's Alif DK-B1
or DK-E8, and its readings show on the board's console. The board has one Click socket, so it
is always one Click.

This runs on the workshop Raspberry Pi. The board's **PRG USB** port plugs straight into the
Pi, so nothing needs forwarding. The workspace is `~/workshops/CAPI`; its environment
(`CAPI_WORKSPACE`, `CAPI_DIR`, `ALIF_SETOOLS_PATH`, `ALIF_CMSIS_DFP_PATH`, `CMSIS_6_PATH`) is
already set in the Pi's login shell.

Before each step, tell the user in one plain sentence what it does and why. Participants are
not experienced developers: say exactly which cable, switch, jumper or button, in plain words.
Show the commands you run; report outcomes, not raw output. Change only the app folder you
copy into `no-OS-click/examples`, its build folder, the SETOOLS board setting (`tools-config`),
temporary files in `/tmp`, and the serial-log files in the home folder.

`SKILL_DIR` is the folder holding this file (normally `~/.claude/skills/datax-capi-alif`).

## Output contract

The first line of the final answer is one of:

```
ADI DATAX CAPI ALIF: READY - <board> <click or hello-world>, <one reading line from the console>
ADI DATAX CAPI ALIF: INCOMPLETE - <first step that failed or was skipped>
```

READY only when the app was built and flashed in this run and a reading from the flashed app
appeared on the console after the user set SW4 to U2 and pressed RESET.

## 1. Supported combinations

| Click | Chip | Bus | App | Notes |
|---|---|---|---|---|
| ISO ADC 2 | AD7091R | SPI | `ad7091r` | CS = SS0 (`native_cs = 0x1`), CONVST on socket RST, 2.5 V internal reference. Volts = code / 4096 × 2.5 |
| Surface Temp 2 | ADT7422 (ADT7420 driver) | I2C | `adt7420` | 0x48 (the app probes 0x48 to 0x4B) |
| Accel 22 | ADXL367 | **SPI only** | `adxl367` | `native_cs = 0x1`, 1 MHz, mode 0. It never answers on I2C, and has no jumpers |

| Board | Preset | Build dir | SETOOLS `tools-config` | Socket I/O jumper |
|---|---|---|---|---|
| DK-B1 | `dk-b1-rtss-he` | `build-alif/dk-b1` | `-p "B1 (AB1C1F4M51820PH0) - 1.8 MRAM / 2.0 SRAM" -r <A7 or A8>` | JP9 on 3-4 (3.3 V). JP9 is the jumper right next to the Click socket; a fitted Click covers its silkscreen label |
| DK-E8 | `dk-e8-rtss-hp` (**HP only**) | `build-alif/rtss_hp` | `-p "E8 (AE822FA0E5597LS0) - 5.5 MRAM / 9.75 SRAM" -r A1` | JP7 on 3-4 (3.3 V) |

All six board and Click combinations have been run on hardware. The apps are in
`SKILL_DIR/assets/apps/<app>`; `SKILL_DIR/scripts/serial-log.sh` shows the console in the user's own
terminal and appends it to `~/serial.log`.

To prove the board and toolchain first ("get started", "hello world"), use
`~/workshops/CAPI/capi-hello-world` instead of a Click app: same steps, preset from the table
above. It prints `Hello, World! (#n)` once a second, and the Click question is skipped.

## 2. Check the prerequisites

Shells that do not load the login environment lack it, so set it on every build command:
`export CAPI_WORKSPACE=$HOME/workshops/CAPI CAPI_DIR=$HOME/workshops/CAPI/capi`

- **Workspace:** `~/workshops/CAPI` holds `capi`, `capi-alif` and `no-OS-click`.
- **Versions:** capi-alif must include `780042d` (I2C register reads on B1) and `c2f3f20` (E8
  Click SPI CS mux). Check with
  `git -C <workspace>/capi-alif merge-base --is-ancestor c2f3f20 HEAD`. The image ships both.
  If one is missing, tell the user the image is wrong. Do not pull: there is no network at the
  workshop.
- **Tools:** `ALIF_SETOOLS_PATH`, `ALIF_CMSIS_DFP_PATH` and `CMSIS_6_PATH` are set, and
  `arm-none-eabi-gcc`, `cmake` and `ninja` are on PATH.
- **Board on USB:** `ls /dev/serial/by-id/ | grep -i segger` shows it (the Alif DKs appear as a
  SEGGER J-Link), and only when the cable is in the board's **PRG USB** port. If nothing is
  listed, ask the user to plug the cable into the PRG USB port (not the other USB port), to
  check that the board is powered, and to reply when it is in. Then list once more. If it is
  still missing, ask them to unplug it, wait 5 s, plug it in again and reply.
- **Console window:** ask the user to open a second terminal, run `SKILL_DIR/scripts/serial-log.sh`
  and leave it running, and to reply when it is. They watch the console there; it also appends
  to `~/serial.log`, which survives power cycles. Do not open the serial port yourself.
- **Identify the board.** With the board attached and **SW4 on SE**, run
  `cd "$ALIF_SETOOLS_PATH" && ./tools-config -a -c /dev/ttyACM0 </dev/null` (the first try can
  time out; retry), then `grep 'Part#' "$ALIF_SETOOLS_PATH"/utils/global-cfg.db`. The stored
  board says nothing about the board in front of you, so do this after every attach or board
  swap. The connected board wins: if the user said B1 and an E8 answers, tell them and carry
  on with the E8. If `-a` cannot decide, set it by hand with the `tools-config` string in 1.

### Hardware steps are manual

Every step at the board is the user's: plugging a cable, a switch, a jumper, a Click, a button.
For each one, say exactly what to do in one plain sentence, ask them to reply when it is done,
and wait for the reply. Do not watch the board, the serial port or a log to decide that they are
done, and do not start the next step on a guess. After their reply, check the result once with a
single command (a listing or one read of a log, never a loop or a background watcher) and say
what you saw. If it is not what you expect, go to 7.

Steps that leave no trace on the Pi (SW4, a jumper, seating a Click) are confirmed by name: "Is
the Accel 22 Click in the socket, and JP9 on 3-4?" A later event does not confirm them: a
replug says nothing about the Click or a jumper.

## 3. Collect the inputs

Ask both as multiple-choice questions, in the same round, **every run**: even when the user
already named a board or a Click in their request, and even when 2 already identified the
board. Use your harness's multiple-choice question feature with exactly these options, and do
not ask in free text. If the harness has no such feature, show each list numbered and ask the
user to reply with the number.

- **Board:** `DK-B1`, `DK-E8`. If 2 identified the board, put it first and mark it "(detected)".
  The connected board wins: if the user picks the other one, tell them which board answered and
  carry on with that one.
- **Click:** `ISO ADC 2`, `Surface Temp 2`, `Accel 22`, `Hello world (no Click)`. The last one
  runs the hello-world app from 1.

Every other question in this skill is also a multiple-choice question: yes or no for
overwriting an existing app folder (4) and for going ahead with the flash (5).

## 4. Build

```bash
cp -r SKILL_DIR/assets/apps/<app> <workspace>/no-OS-click/examples/<app>   # must sit under examples/
cd <workspace>/no-OS-click/examples/<app>
rm -rf build-alif
cmake --preset <preset>
cmake --build <build dir>
```

If the app folder already exists there, ask whether to overwrite it (yes or no). The app has
to sit under `no-OS-click/examples/`, because its CMake uses `../../drivers` and `../../util`.

On the **DK-E8, build only `rtss_hp`.** If an `rtss_he` build dir exists, the flash writes it
too: both cores then print to the same console (garbled output) and share the Click bus. With
no HE build, the flash stubs that core ("rtss_he not built -- it will be stubbed"), which is
what you want.

## 5. Flash

Flashing writes the board's MRAM. Follow these steps:

1. Ask the user to confirm by name the steps that leave no trace: "Is the <Click> in the
   socket? Is the socket jumper (JP9 on the DK-B1, JP7 on the DK-E8) on pins 3-4? Is SW4 on
   SE?" On the DK-B1, say where JP9 is: the jumper right next to the Click socket. A fitted
   Click covers its "JP9" label, so the user cannot find it by reading the board. Then show the
   board, the app and the build directory, say that flashing overwrites the app on the board,
   and ask whether to go ahead (yes or no). Wait for the replies.
2. Start the flash:

   ```bash
   touch ~/.serial-log.pause            # serial-log.sh releases the port
   cmake --build <build dir> --target flash > /tmp/flash.log 2>&1 &
   ```

   Tell the user it takes about 20 seconds to get ready and that you will say when to press
   RESET. Wait about 20 seconds, then read the end of the log:
   `tr '\r' '\n' < /tmp/flash.log | tail -8`. If the line "PRESS THE RESET" is not there yet,
   wait 10 seconds and read once more. Never pipe the flash itself through `tail`, because that
   hides prompts.
3. When the log shows "PRESS THE RESET", ask the user to press RESET once, now, and to reply
   when they have. The tool waits up to 120 s for the press. A press before this line is
   ignored, so do not ask earlier. A second press during the transfer restarts the board and
   corrupts the write (`ISP_CHECKSUM_ERROR`), so say "once". Tell them the write takes about a
   minute.
4. After their reply, wait about 60 seconds and read the end of the log once. Then:
   - **"[flash] done"**: the flash worked, even if the log also says "timed out waiting for a
     reset". Clean up and unpause:

     ```bash
     ps -eo pid,args | awk '$2 ~ /python3$/ && $0 ~ /alif_seuart_bridge|alif_flash_multicore/ {print $1}
                            $2 ~ /app-write-mram|maintenance/ {print $1}' | xargs -r kill
     rm -f ~/.serial-log.pause
     ```

     The flash leaves its serial bridge running, and it swallows the console until it is
     killed. Kill by PID as shown: `pkill -f` matches your own shell and kills it.
   - **"Part Revision mismatch ... Expected: X Detected: Y [y/n]?"**: the tool waits forever.
     Kill the flash, run `./tools-config` in `$ALIF_SETOOLS_PATH` with the detected revision
     (table in 1), tell the user you switched it, and flash again from step 2. Never answer
     `y`. Each SETOOLS config holds one part and revision, so switching boards (B1 A7, B1 A8,
     E8) means switching it.
   - **"ERROR", "FAILED" or "Target did not respond"**: the flash did not work. Tell the user
     the most likely fix (7), ask whether they pressed RESET exactly once and only after you
     asked, and flash again from step 2.
   - **Still running**: wait another 60 seconds and read once more. After 3 minutes in total,
     treat it as failed.

If the flash fails twice with the same error, stop and report the first error. Do not erase or
change boot settings.

## 6. Run and show the readings

`serial-log.sh` must already be running (2), because an app that fails its probe prints once and
halts. Note where the log ends (`wc -l < ~/serial.log`), then ask the user to move **SW4 to U2**,
press **RESET** once, and reply when they have. Wait a few seconds, then read only the new
lines, once:

```bash
tr -d '\r' < ~/serial.log | tail -n +$((<N> + 1)) | grep -a -E "\*\*\*|found|failed|AD7091R|ADT7420|ADXL367|Hello" | tail -15
```

`<N>` is the line count you noted. `grep -a` is needed because boot noise can make grep treat the
log as binary. Show the user a few readings. If there are no new lines, do not open the serial
port yourself: ask the user what their serial-log window shows and go to 7. Expected, with the
Click lying flat at room temperature:

| App | Healthy output |
|---|---|
| ad7091r | `AD7091R: v = 1.7975 V (code 2945)`: the value depends on the input |
| adt7420 | `ADT7420 found at 0x48`, then `t = ~24.5 C` |
| adxl367 | `ADXL367 found on the Click SPI`, then `z = ~9.66 m/s^2`, x/y ≈ 0.1 |
| hello-world | `Hello, World! (#n)` once a second |

## 7. If something fails

When something fails, do not report it and ask whether the user has done X. Say the most
likely fix as an instruction ("Move SW4 to SE now"), ask them to reply when it is done, check
once, and give the next fix to try if that does not work.

| Failure | Tell the user |
|---|---|
| `tools-config`: "Device not responding" 3 times | "Move SW4 to SE." If already on SE: "Unplug the USB, wait 5 s, plug it back in." |
| Board missing from `/dev/serial/by-id` | "Plug the cable into the board's PRG USB port", then "unplug, wait 5 s, replug" |
| Console silent after RESET | "Move SW4 to U2 and press RESET once" |
| Click probe fails | "Unplug the USB, press the Click firmly into the socket, check the jumper on 3-4, replug" |

| Symptom | Cause and action |
|---|---|
| Console silent | SW4 still on SE; serial-log.sh not running or paused; the flash bridge still holding the port (kill it, see 5); or the banner was missed: ask for RESET again |
| Garbled double banner on E8 | An `rtss_he` build was flashed too: `rm -rf build-alif/rtss_he`, reflash |
| I2C probe `-1` or `-5` on DK-B1 | capi-alif older than `780042d` (no repeated START on B1): tell the user the image is wrong |
| ADXL367 `-19` on DK-E8 | capi-alif older than `c2f3f20` (E8 Click CS not muxed): tell the user the image is wrong |
| ADXL367 `-19` on DK-B1 | Click not seated, some pins outside the socket holes. "Unplug the USB, pull the Click out, check every pin goes into a hole, press it in, replug." No reflash needed |
| ADXL367 `-6` | The app is using I2C. Accel 22 is SPI only: use `assets/apps/adxl367` |
| Surface Temp 2 `-6` at every address | Click not seated, or the socket jumper not on 3-4 |
| Build fails with an undeclared `RTE_I3C_SLAVE_HOT_JOIN_ENABLE` | The app's `CMakeLists.txt` lacks the I3C hot-join defines: copy the app from `SKILL_DIR/assets/apps` again |
| Flash: "No such file /dev/ttyACM0" | Board not on USB: the cable must be in the board's PRG USB port; check the cable. With two boards plugged in the port may be `/dev/ttyACM1` |

## 8. Report

Start with the output contract line, then tell the user:

- The board and the part and revision `tools-config -a` reported, the Click and the app.
- The build command and build directory, or the first error.
- Whether the image was flashed and the result, and whether the revision setting was switched.
- A few console lines from the running app.
- The switch positions the board was left in (SW4 should be on U2) and that the console window
  can stay open.

## Fallback

- A prerequisite in 2 is missing (workspace, SETOOLS, toolchain, a capi-alif commit): say which
  one and stop. Do not install or pull anything: there is no network at the workshop. If the
  host has no Alif SETOOLS at all, the alif-zephyr-bringup skill describes installing it, but
  the workshop image is meant to ship it.
- The board never answers `tools-config -a` after the fixes in 7: report `INCOMPLETE` with the
  step, and ask the user to call a helper. Never invent a reading.

## Limitations

- Only the Alif DK-B1 and DK-E8, and only ISO ADC 2, Surface Temp 2 and Accel 22, one Click at
  a time.
- The DK-E8 runs the HP core only.
- Flashes only after the user says yes, and needs the user at the board for SW4, the socket
  jumper, the Click and the RESET presses.
- Written for the workshop Raspberry Pi image; paths and environment variables are specific to it.
- Every hardware step is confirmed by the user's reply; the skill does not watch the board or open the serial port itself, and relies on the user running `serial-log.sh`.
- Console output only; for IIO and libiio use datax-capi-iio.
