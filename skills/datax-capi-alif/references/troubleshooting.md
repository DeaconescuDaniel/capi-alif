# Troubleshooting

Read this when a step of `SKILL.md` fails. Say the most likely fix as an instruction ("Move SW4
to SE now"), ask the user to reply when it is done, check once, and give the next fix if that
does not work. Do not report the failure and ask whether the user has done X.

## At the board

| Failure | Tell the user |
|---|---|
| `tools-config`: "Device not responding" 3 times | "Move SW4 to SE." If already on SE: "Unplug the USB, wait 5 s, plug it back in." |
| Board missing from `/dev/serial/by-id` | "Plug the cable into the board's PRG USB port", then "unplug, wait 5 s, replug" |
| Serial port: "Permission denied" | The user's login lacks the serial group: `references/install.md`, section 4 |
| Console silent after RESET | "Move SW4 to U2 and press RESET once" |
| Click probe fails | "Unplug the USB, press the Click firmly into the socket, check the jumper on 3-4, replug" |

## By symptom

| Symptom | Cause and action |
|---|---|
| Console silent | SW4 still on SE; `serial-log.sh` not running or paused; the flash bridge still holding the port (kill it, see the flash step); or the banner was missed: ask for RESET again |
| Garbled double banner on the DK-E8 | An `rtss_he` build was flashed too: `rm -rf build-alif/rtss_he`, reflash |
| I2C probe `-1` or `-5` on the DK-B1 | capi-alif older than `780042d` (no repeated START on the B1): update it (`references/install.md`, section 2) |
| ADXL367 `-19` on the DK-E8 | capi-alif older than `c2f3f20` (E8 Click CS not muxed): same fix |
| ADXL367 `-19` on the DK-B1 | Click not seated, some pins outside the socket holes. "Unplug the USB, pull the Click out, check every pin goes into a hole, press it in, replug." No reflash needed |
| ADXL367 `-6` | The app is using I2C. The Accel 22 is SPI only: regenerate the `adxl367` app from its README |
| Surface Temp 2 `-6` at every address | Click not seated, or the socket jumper not on 3-4 |
| Build fails in `Driver_I2C.c` on `RTE_I2C*_SPIKE_LENGTH_NS` | The Alif DFP is newer than the pinned one: check out the pinned commit (`references/install.md`, section 2) |
| Build fails with an undeclared `RTE_I3C_SLAVE_HOT_JOIN_ENABLE` | The app's `CMakeLists.txt` lacks the I3C hot-join defines: regenerate it from `assets/apps/README.md` |
| Flash: "No such file /dev/ttyACM0" | The flash target is using the default port: reconfigure with `-DALIF_SEUART_DEVICE=<port>`. With two boards plugged in the port may be `/dev/ttyACM1` |

## Flash prompts

| Log line | Meaning |
|---|---|
| `PRESS THE RESET` | Ask for one press of RESET. A press before this line is ignored |
| `[flash] done` | The flash worked, even if the log also says "timed out waiting for a reset" |
| `Part Revision mismatch ... Expected: X Detected: Y [y/n]?` | The tool waits forever. Kill the flash, set the detected revision with `tools-config`, flash again. Never answer `y` |
| `ISP_CHECKSUM_ERROR` | RESET was pressed more than once, or during the transfer. Flash again and say "once" |
| `ERROR`, `FAILED`, `Target did not respond` | The flash did not work: SW4 on SE? RESET pressed once and only after the prompt? |
