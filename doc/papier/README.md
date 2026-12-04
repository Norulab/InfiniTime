# Papier for PineTime

Papier is a free Norulab watch face for the 240 × 240 PineTime display. The screen shows the time, English weekday and day/month. It follows the watch’s 12- or 24-hour setting.

## Installing the experimental firmware

The [Norulab preview release](https://github.com/Norulab/InfiniTime/releases/tag/papier-v1.0.0) contains a complete replacement for the application firmware on a PineTime running InfiniTime with a compatible MCUboot bootloader. Use the DFU ZIP on a test watch. The bootloader is not included. Follow the [update, validation and recovery guide](../gettingStarted/updating-software.md). Open **Settings → Watch face → Papier** after installation. Keep access to your previous firmware until you have checked the new version.

Norulab checked the Nordic CRC16 and MCUboot SHA-256, rendered noon and midnight in InfiniSim, and ran the release image on an emulated PineTime with the stock MCUboot bootloader. The menu, time change, 12-hour setting and wake after sleep worked there. A cold restart in the emulator returned to the default Digital face. An installation over Bluetooth, settings persistence and operation on a physical watch remain untested.

## Building the source

Use the attached source archive, which includes the three pinned Git submodules, or clone this fork with `git clone --branch papier-v1.0.0 --recurse-submodules https://github.com/Norulab/InfiniTime.git`. The upstream base is `840348c7541c78adbc996c905528debaf5d46669`. Follow the [InfiniTime build instructions](../buildAndProgram.md) for the Nordic nRF5 SDK 15.3.0 and toolchain. Norulab used Arm GNU 14.2.1, Ninja, CMake 3.31.10, lv_font_conv 1.5.3 and adafruit-nrfutil 0.5.3.post16.

From the source root, configure the build with the absolute toolchain and SDK directories:

```sh
cmake -S . -B build -G Ninja -DCMAKE_SYSTEM_NAME=Generic -DCMAKE_BUILD_TYPE=Release \
  -DARM_NONE_EABI_TOOLCHAIN_PATH="$ARM_TOOLCHAIN" -DNRF5_SDK_PATH="$NRF_SDK" \
  -DTARGET_DEVICE=PINETIME -DBUILD_DFU=1 -DBUILD_RESOURCES=0
cmake --build build --target pinetime-mcuboot-app
```

The DFU ZIP is generated in `build/src/`. Norulab distributes its watch face code under [GPL version 3](../../LICENSE). The digit masks carry their [original Bitstream/DejaVu notice](FONT-LICENSE.txt). The upstream project and third-party components retain their respective licenses.
