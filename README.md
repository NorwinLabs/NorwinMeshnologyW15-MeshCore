# NorwinMeshnologyW15-MeshCore

[MeshCore](https://github.com/meshcore-dev/MeshCore) firmware for the
**Meshnology W15** (ESP32-S3R8, 8 MB flash, 8 MB PSRAM, Semtech LR2021 radio,
SSD1315 OLED).

## Download

Get the latest images from the
[Releases page](https://github.com/NorwinLabs/NorwinMeshnologyW15-MeshCore/releases).
Every release has two files for each role:

| Role | Use it for |
|---|---|
| `meshnology_w15_companion_radio_ble` | Phone companion over Bluetooth (MeshCore app) |
| `meshnology_w15_companion_radio_usb` | Companion over USB serial (desktop / web client) |
| `meshnology_w15_repeater` | Stand-alone repeater |
| `meshnology_w15_room_server` | Room server (shared message board) |

- **`…-merged.bin`**: the full image (bootloader, partition table and app).
  Use this for a first install, or to switch from Meshtastic or another
  firmware. Write it to address `0x0`.
- **`….bin`** (not merged): the app only. Use this to update a W15 that
  already runs MeshCore. Write it to address `0x10000`.

`SHA256SUMS.txt` lists the checksum of every file. To check a download on
Windows:

```powershell
Get-FileHash .\meshnology_w15_companion_radio_ble-merged.bin -Algorithm SHA256
```

## Put the W15 in download mode

Usually flashing over USB works without this step. If the flasher can't
connect, or the port doesn't appear:

1. Connect the W15 to your computer with a USB-C data cable. If no serial
   port appears, try the board's other USB-C port.
2. Hold **BOOT**.
3. Press and release **RST**.
4. Release **BOOT**.

The screen stays blank in download mode. That is expected.

## Flash with the web flasher (easiest)

1. Open <https://flasher.meshcore.io> in Chrome or Edge (Web Serial is needed).
2. Choose the custom firmware option and select the `-merged.bin` for the
   role you want.
3. Pick the W15's serial port and start flashing. Erase the flash first if
   you're coming from a different firmware.
4. Press **RST** when it finishes.

## Flash with esptool

Install esptool once:

```powershell
pip install esptool
```

Find the W15's COM port in Device Manager (under *Ports (COM & LPT)*), then
use it in place of `COM5` below.

**First install / switching firmware.** Erase, then write the merged image to
`0x0`:

```powershell
esptool --chip esp32s3 --port COM5 erase_flash
```

```powershell
esptool --chip esp32s3 --port COM5 --baud 921600 write_flash 0x0 meshnology_w15_companion_radio_ble-merged.bin
```

**Update an existing MeshCore install.** Write the plain image to `0x10000`.
Settings, keys and contacts are kept:

```powershell
esptool --chip esp32s3 --port COM5 --baud 921600 write_flash 0x10000 meshnology_w15_companion_radio_ble.bin
```

Press **RST** (or unplug and replug) afterwards. On older esptool versions the
command is `esptool.py` instead of `esptool`.

Erasing wipes the node's identity, contacts and settings. Skip `erase_flash`
when you only want to update.

## After flashing

- **Companion (BLE):** pair from the MeshCore app. The pairing PIN is shown on
  the OLED.
- **Companion (USB):** connect from a MeshCore client over USB serial.
- **Repeater / room server:** configure over USB serial (115200 baud) or
  remotely from the MeshCore app. Set the radio region and frequency before
  deploying.

## Troubleshooting

- **No serial port:** use a data cable (not charge-only), try the other USB-C
  port, or enter download mode as above.
- **`Failed to connect` / `No serial data received`:** enter download mode and
  retry. Drop `--baud 921600` if writes fail partway through.
- **Board stuck after flashing:** press **RST**. If it boot-loops, erase and
  write the merged image again.
- **Wrong role flashed:** flash the merged image of the role you want. Erase
  first if settings from the old role get in the way.

## Hardware notes

- The LR2021 runs from a crystal. This board has no TCXO, so
  `LR2021_TCXO_VOLTAGE=0.0f`.
- The OLED reset is not wired to its own pin (GPIO38 is the radio's reset), so
  the display driver doesn't drive a reset pin.
- Maximum transmit power is +22 dBm (no external PA).

## Building

Releases are built by GitHub Actions
([`.github/workflows/release.yml`](.github/workflows/release.yml)) on every
push to `main` that changes `variant/`, `meshcore.ref`, `scripts/build.sh` or
the workflow itself. The workflow can also be started by hand from the
Actions tab.

To build locally you need Python and PlatformIO, with `pio` on your PATH:

```bash
pip install platformio
bash scripts/build.sh                      # all four roles
bash scripts/build.sh repeater room_server # just these roles
```

Output goes to `dist/`. The MeshCore version is pinned by the commit in
`meshcore.ref`. To move to a newer MeshCore, change that commit and merge
to `main`.

The W15 board definition and variant live in `variant/`. The build copies them
into a MeshCore checkout before compiling.
